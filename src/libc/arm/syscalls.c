#include <reent.h>
#include <errno.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/fcntl.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/times.h>

#define STATIC_ASSERT(expr, id) typedef char id[(expr) ? 1 : -1]
#define FILE_HANDLE_OFFSET 0x20
#define MAX_OPEN_FILES 20

typedef struct
{
    int handle;
    int pos;
} poslog;

const char gArmMonitorTerminalName[4] = ":tt";
const char gSbrkHeapStackCollision[36] = "_sbrk: Heap and stack collision\n";

// The JP monitor uses the address of the mus_end song header as its heap base.
extern char mus_end[];
register char *stack_ptr asm ("sp");

static char *heap_end;
static int monitor_stdin;
static int monitor_stdout;
static int monitor_stderr;
static poslog openfiles[MAX_OPEN_FILES];

STATIC_ASSERT(sizeof(poslog) == 8, LibcMonitorPoslogJpSize);
STATIC_ASSERT(sizeof(openfiles) == 0xA0, LibcMonitorOpenFilesJpSize);

// Thumb Angel monitor calls use r0 for the reason and result, r1 for the argument.
#define AngelSWI 0xAB
#define AngelSWI_Reason_Open 0x01
#define AngelSWI_Reason_Close 0x02
#define AngelSWI_Reason_Write 0x05
#define AngelSWI_Reason_Read 0x06
#define AngelSWI_Reason_Seek 0x0A
#define AngelSWI_Reason_FLen 0x0C
#define AngelSWI_Reason_Clock 0x10
#define AngelSWI_Reason_Time 0x11
#define AngelSWI_Reason_Errno 0x13
#define AngelSWI_Reason_ReportException 0x18
#define ADP_Stopped_ApplicationExit ((2 << 16) + 38)

static inline int do_AngelSWI(int reason, void *arg)
{
    int value;

    asm volatile ("mov r0, %1; mov r1, %2; swi %a3; mov %0, r0"
                  : "=r" (value)
                  : "r" (reason), "r" (arg), "i" (AngelSWI)
                  : "r0", "r1", "lr");
    return value;
}

int findslot(int fd)
{
    int i;

    for (i = 0; i < MAX_OPEN_FILES; i++)
    {
        if (openfiles[i].handle == fd)
            break;
    }
    return i;
}

int remap_handle(int fd)
{
    if (fd == _impure_ptr->_stdin->_file)
        return monitor_stdin;
    if (fd == _impure_ptr->_stdout->_file)
        return monitor_stdout;
    if (fd == _impure_ptr->_stderr->_file)
        return monitor_stderr;
    return fd - FILE_HANDLE_OFFSET;
}

void initialise_monitor_handles(void)
{
    int i;
    int block[3];

    block[0] = (int)gArmMonitorTerminalName;
    block[2] = 3;
    block[1] = 0;
    monitor_stdin = do_AngelSWI(AngelSWI_Reason_Open, block);

    block[0] = (int)gArmMonitorTerminalName;
    block[2] = 3;
    block[1] = 4;
    monitor_stdout = monitor_stderr = do_AngelSWI(AngelSWI_Reason_Open, block);

    for (i = 0; i < MAX_OPEN_FILES; i++)
        openfiles[i].handle = -1;

    openfiles[0].handle = monitor_stdin;
    openfiles[0].pos = 0;
    openfiles[1].handle = monitor_stdout;
    openfiles[1].pos = 0;
}

int get_errno(void)
{
    return do_AngelSWI(AngelSWI_Reason_Errno, NULL);
}

int error(int err)
{
    int *errnoPtr = __errno();

    *errnoPtr = get_errno();
    return err;
}

int wrap(int err)
{
    if (err == -1)
        return error(err);
    return err;
}

int _swiread(int fd, void *ptr, int len)
{
    int handle = remap_handle(fd);
    int block[3];

    block[0] = handle;
    block[1] = (int)ptr;
    block[2] = len;
    return do_AngelSWI(AngelSWI_Reason_Read, block);
}

int _read(int fd, void *ptr, size_t len)
{
    int slot = findslot(remap_handle(fd));
    int remaining = _swiread(fd, ptr, len);

    if (remaining < 0)
        return error(-1);
    if (slot != MAX_OPEN_FILES)
        openfiles[slot].pos += len - remaining;
    return len - remaining;
}

int _swilseek(int fd, long ptr, int dir)
{
    int result;
    int handle = remap_handle(fd);
    int slot = findslot(handle);
    int block[2];

    if (dir == SEEK_CUR)
    {
        if (slot == MAX_OPEN_FILES)
            return -1;
        ptr = openfiles[slot].pos + ptr;
        dir = SEEK_SET;
    }
    if (dir == SEEK_END)
    {
        block[0] = handle;
        ptr += do_AngelSWI(AngelSWI_Reason_FLen, block);
    }

    block[0] = remap_handle(fd);
    block[1] = ptr;
    result = do_AngelSWI(AngelSWI_Reason_Seek, block);
    if (slot != MAX_OPEN_FILES && result == 0)
        openfiles[slot].pos = ptr;
    return result == 0 ? ptr : -1;
}

off_t _lseek(int fd, off_t ptr, int dir)
{
    return wrap(_swilseek(fd, ptr, dir));
}

int _swiwrite(int fd, const void *ptr, int len)
{
    int handle = remap_handle(fd);
    int block[3];

    block[0] = handle;
    block[1] = (int)ptr;
    block[2] = len;
    return do_AngelSWI(AngelSWI_Reason_Write, block);
}

int _write(int fd, const void *ptr, size_t len)
{
    int slot = findslot(remap_handle(fd));
    int remaining = _swiwrite(fd, ptr, len);

    if (remaining == -1 || remaining == len)
        return error(-1);
    if (slot != MAX_OPEN_FILES)
        openfiles[slot].pos += len - remaining;
    return len - remaining;
}

int _swiopen(const char *path, int flags)
{
    int mode = 0, handle;
    int block[3];
    int slot = findslot(-1);

    if (slot == MAX_OPEN_FILES)
        return -1;

#ifdef O_BINARY
    if (flags & O_BINARY)
        mode |= 1;
#endif
    if (flags & O_RDWR)
        mode |= 2;
    if (flags & O_CREAT)
        mode |= 4;
    if (flags & O_TRUNC)
        mode |= 4;
    if (flags & O_APPEND)
    {
        mode &= ~4;
        mode |= 8;
    }

    block[0] = (int)path;
    block[2] = strlen(path);
    block[1] = mode;
    handle = do_AngelSWI(AngelSWI_Reason_Open, block);
    if (handle >= 0)
    {
        openfiles[slot].handle = handle;
        openfiles[slot].pos = 0;
    }
    return handle >= 0 ? handle + FILE_HANDLE_OFFSET : error(handle);
}

int _open(const char *path, int flags, ...)
{
    return wrap(_swiopen(path, flags));
}

int _swiclose(int fd)
{
    int handle = remap_handle(fd);
    int slot = findslot(handle);

    if (slot != MAX_OPEN_FILES)
        openfiles[slot].handle = -1;
    return do_AngelSWI(AngelSWI_Reason_Close, &handle);
}

int _close(int fd)
{
    return wrap(_swiclose(fd));
}

void _exit(int status)
{
    do_AngelSWI(AngelSWI_Reason_ReportException, (void *)ADP_Stopped_ApplicationExit);
#if MODERN
    // A monitor may return even though newlib declares _exit as noreturn.
    for (;;)
        ;
#endif
}

int _kill(int pid, int sig)
{
    do_AngelSWI(AngelSWI_Reason_ReportException, (void *)ADP_Stopped_ApplicationExit);
#if MODERN
    errno = ENOSYS;
    return -1;
#endif
}

int _getpid(void)
{
    return 1;
}

void *_sbrk(size_t incr)
{
    char *prevHeapEnd;

    if (heap_end == NULL)
        heap_end = mus_end;

    prevHeapEnd = heap_end;
    if (heap_end + incr > stack_ptr)
    {
        _write(1, gSbrkHeapStackCollision, 32);
        abort();
    }
    heap_end += incr;
    return prevHeapEnd;
}

int _fstat(int fd, struct stat *st)
{
    st->st_mode = S_IFCHR;
    return 0;
}

int _unlink(const char *path)
{
    return -1;
}

int _raise(int sig)
{
    return sig;
}

int _gettimeofday(void *ptimeval, void *ptimezone)
{
    struct timeval *tp = ptimeval;
    struct timezone *tzp = ptimezone;

    if (tp)
    {
        tp->tv_sec = do_AngelSWI(AngelSWI_Reason_Time, NULL);
        tp->tv_usec = 0;
    }
    if (tzp)
    {
        tzp->tz_minuteswest = 0;
        tzp->tz_dsttime = 0;
    }
    return 0;
}

int _times(void *buf)
{
    struct tms *tp = buf;
    clock_t ticks = do_AngelSWI(AngelSWI_Reason_Clock, NULL);

    if (tp)
    {
        tp->tms_utime = ticks;
        tp->tms_stime = 0;
        tp->tms_cutime = 0;
        tp->tms_cstime = 0;
    }
    return ticks;
}
