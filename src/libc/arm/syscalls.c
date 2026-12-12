#include "../rom_init.h"

const char gArmMonitorTerminalName[4] = ":tt";
const char gSbrkHeapStackCollision[36] = "_sbrk: Heap and stack collision\n";

#include <reent.h>
#include <errno.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/times.h>

#define FILE_HANDLE_OFFSET 0x20
#define MAX_OPEN_FILES 20

typedef struct
{
    int handle;
    int pos;
} poslog;

#define LIBC_MONITOR_RUNTIME_DATA __attribute__((section(".iwram.libc_monitor_runtime"), aligned(4)))

// JP inline assembly references these SDK runtime objects by symbol.
char *heap_end LIBC_MONITOR_RUNTIME_DATA = 0;
int monitor_stdin LIBC_MONITOR_RUNTIME_DATA = 0;
int monitor_stdout LIBC_MONITOR_RUNTIME_DATA = 0;
int monitor_stderr LIBC_MONITOR_RUNTIME_DATA = 0;
poslog openfiles[MAX_OPEN_FILES] LIBC_MONITOR_RUNTIME_DATA = {0};

LIBC_INIT_ASSERT(sizeof(poslog) == 8, LibcMonitorPoslogJpSize);
LIBC_INIT_ASSERT(sizeof(openfiles) == 0xA0, LibcMonitorOpenFilesJpSize);

#undef LIBC_MONITOR_RUNTIME_DATA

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


__attribute__((naked)) void initialise_monitor_handles(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "push {r4, r5, lr}\n\t"
        "sub sp, #0xc\n\t"
        "ldr r4, _0829B894\n\t"
        "str r4, [sp]\n\t"
        "movs r3, #3\n\t"
        "str r3, [sp, #8]\n\t"
        "movs r0, #0\n\t"
        "str r0, [sp, #4]\n\t"
        "movs r5, #1\n\t"
        "adds r0, r5, #0\n\t"
        "mov r1, sp\n\t"
        "svc #0xab\n\t"
        "adds r2, r0, #0\n\t"
        "ldr r5, _0829B898\n\t"
        "str r2, [r5]\n\t"
        "str r4, [sp]\n\t"
        "str r3, [sp, #8]\n\t"
        "movs r0, #4\n\t"
        "str r0, [sp, #4]\n\t"
        "ldr r3, _0829B89C\n\t"
        "movs r4, #1\n\t"
        "adds r0, r4, #0\n\t"
        "mov r1, sp\n\t"
        "svc #0xab\n\t"
        "adds r2, r0, #0\n\t"
        "ldr r0, _0829B8A0\n\t"
        "str r2, [r0]\n\t"
        "str r2, [r3]\n\t"
        "ldr r2, _0829B8A4\n\t"
        "adds r1, r2, #0\n\t"
        "subs r4, #2\n\t"
        "adds r0, r2, #0\n\t"
        "adds r0, #0x98\n\t"
        "_0829B87A:\n\t"
        "str r4, [r0]\n\t"
        "subs r0, #8\n\t"
        "cmp r0, r1\n\t"
        "bge _0829B87A\n\t"
        "movs r0, #0\n\t"
        "ldr r1, [r5]\n\t"
        "str r1, [r2]\n\t"
        "str r0, [r2, #4]\n\t"
        "ldr r1, [r3]\n\t"
        "str r1, [r2, #8]\n\t"
        "str r0, [r2, #0xc]\n\t"
        "add sp, #0xc\n\t"
        "pop {r4, r5, pc}\n\t"
        ".align 2, 0\n\t"
        "_0829B894: .4byte gArmMonitorTerminalName\n\t"
        "_0829B898: .4byte monitor_stdin\n\t"
        "_0829B89C: .4byte monitor_stdout\n\t"
        "_0829B8A0: .4byte monitor_stderr\n\t"
        "_0829B8A4: .4byte openfiles\n\t"
        ".syntax divided\n\t"
    );
}


__attribute__((naked)) int get_errno(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "push {r4, lr}\n\t"
        "movs r3, #0x13\n\t"
        "movs r4, #0\n\t"
        "adds r0, r3, #0\n\t"
        "adds r1, r4, #0\n\t"
        "svc #0xab\n\t"
        "adds r2, r0, #0\n\t"
        "adds r0, r2, #0\n\t"
        "pop {r4, pc}\n\t"
        ".syntax divided\n\t"
    );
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


__attribute__((naked)) int _swiread(int fd, void *ptr, unsigned int len)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "push {r4, r5, lr}\n\t"
        "sub sp, #0xc\n\t"
        "adds r4, r1, #0\n\t"
        "adds r5, r2, #0\n\t"
        "bl remap_handle\n\t"
        "str r0, [sp]\n\t"
        "str r4, [sp, #4]\n\t"
        "str r5, [sp, #8]\n\t"
        "movs r3, #6\n\t"
        "adds r0, r3, #0\n\t"
        "mov r1, sp\n\t"
        "svc #0xab\n\t"
        "adds r2, r0, #0\n\t"
        "adds r0, r2, #0\n\t"
        "add sp, #0xc\n\t"
        "pop {r4, r5, pc}\n\t"
        ".syntax divided\n\t"
    );
}

// agbcc materializes the _swiread result in r2 before testing it; JP tests r0.
__attribute__((naked)) int _read(int fd, void *ptr, size_t len)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "push {r4, r5, r6, r7, lr}\n\t"
        "adds r4, r0, #0\n\t"
        "adds r5, r1, #0\n\t"
        "adds r7, r2, #0\n\t"
        "bl remap_handle\n\t"
        "bl findslot\n\t"
        "adds r6, r0, #0\n\t"
        "adds r0, r4, #0\n\t"
        "adds r1, r5, #0\n\t"
        "adds r2, r7, #0\n\t"
        "bl _swiread\n\t"
        "cmp r0, #0\n\t"
        "bge _0829B936\n\t"
        "movs r0, #1\n\t"
        "rsbs r0, r0, #0\n\t"
        "bl error\n\t"
        "b _0829B94C\n\t"
        "_0829B936:\n\t"
        "subs r2, r7, r0\n\t"
        "cmp r6, #0x14\n\t"
        "beq _0829B94A\n\t"
        "ldr r0, _0829B950\n\t"
        "lsls r1, r6, #3\n\t"
        "adds r0, #4\n\t"
        "adds r1, r1, r0\n\t"
        "ldr r0, [r1]\n\t"
        "adds r0, r0, r2\n\t"
        "str r0, [r1]\n\t"
        "_0829B94A:\n\t"
        "adds r0, r2, #0\n\t"
        "_0829B94C:\n\t"
        "pop {r4, r5, r6, r7, pc}\n\t"
        ".align 2, 0\n\t"
        "_0829B950: .4byte openfiles\n\t"
        ".syntax divided\n\t"
    );
}


__attribute__((naked)) int _swilseek(int fd, long ptr, int dir)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "push {r4, r5, r6, r7, lr}\n\t"
        "mov r7, r8\n\t"
        "push {r7}\n\t"
        "sub sp, #8\n\t"
        "mov r8, r0\n\t"
        "adds r5, r1, #0\n\t"
        "adds r4, r2, #0\n\t"
        "bl remap_handle\n\t"
        "adds r7, r0, #0\n\t"
        "bl findslot\n\t"
        "adds r6, r0, #0\n\t"
        "cmp r4, #1\n\t"
        "bne _0829B98A\n\t"
        "cmp r6, #0x14\n\t"
        "bne _0829B97C\n\t"
        "movs r0, #1\n\t"
        "rsbs r0, r0, #0\n\t"
        "b _0829B9CC\n\t"
        "_0829B97C:\n\t"
        "ldr r0, _0829B9D4\n\t"
        "lsls r1, r6, #3\n\t"
        "adds r0, #4\n\t"
        "adds r1, r1, r0\n\t"
        "ldr r0, [r1]\n\t"
        "adds r5, r5, r0\n\t"
        "movs r4, #0\n\t"
        "_0829B98A:\n\t"
        "cmp r4, #2\n\t"
        "bne _0829B99C\n\t"
        "str r7, [sp]\n\t"
        "movs r3, #0xc\n\t"
        "adds r0, r3, #0\n\t"
        "mov r1, sp\n\t"
        "svc #0xab\n\t"
        "adds r2, r0, #0\n\t"
        "adds r5, r5, r2\n\t"
        "_0829B99C:\n\t"
        "mov r0, r8\n\t"
        "bl remap_handle\n\t"
        "str r0, [sp]\n\t"
        "str r5, [sp, #4]\n\t"
        "movs r3, #0xa\n\t"
        "adds r0, r3, #0\n\t"
        "mov r1, sp\n\t"
        "svc #0xab\n\t"
        "adds r2, r0, #0\n\t"
        "cmp r6, #0x14\n\t"
        "beq _0829B9C2\n\t"
        "cmp r2, #0\n\t"
        "bne _0829B9C2\n\t"
        "ldr r0, _0829B9D4\n\t"
        "lsls r1, r6, #3\n\t"
        "adds r0, #4\n\t"
        "adds r1, r1, r0\n\t"
        "str r5, [r1]\n\t"
        "_0829B9C2:\n\t"
        "movs r0, #1\n\t"
        "rsbs r0, r0, #0\n\t"
        "cmp r2, #0\n\t"
        "bne _0829B9CC\n\t"
        "adds r0, r5, #0\n\t"
        "_0829B9CC:\n\t"
        "add sp, #8\n\t"
        "pop {r3}\n\t"
        "mov r8, r3\n\t"
        "pop {r4, r5, r6, r7, pc}\n\t"
        ".align 2, 0\n\t"
        "_0829B9D4: .4byte openfiles\n\t"
        ".syntax divided\n\t"
    );
}


off_t _lseek(int fd, off_t ptr, int dir)
{
    return wrap(_swilseek(fd, ptr, dir));
}


__attribute__((naked)) int _swiwrite(int fd, char *ptr, int len)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "push {r4, r5, lr}\n\t"
        "sub sp, #0xc\n\t"
        "adds r4, r1, #0\n\t"
        "adds r5, r2, #0\n\t"
        "bl remap_handle\n\t"
        "str r0, [sp]\n\t"
        "str r4, [sp, #4]\n\t"
        "str r5, [sp, #8]\n\t"
        "movs r3, #5\n\t"
        "adds r0, r3, #0\n\t"
        "mov r1, sp\n\t"
        "svc #0xab\n\t"
        "adds r2, r0, #0\n\t"
        "adds r0, r2, #0\n\t"
        "add sp, #0xc\n\t"
        "pop {r4, r5, pc}\n\t"
        ".syntax divided\n\t"
    );
}

// agbcc materializes the _swiwrite result in r2; JP branches directly on r0.
__attribute__((naked)) int _write(int fd, const void *ptr, size_t len)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "push {r4, r5, r6, r7, lr}\n\t"
        "adds r4, r0, #0\n\t"
        "adds r5, r1, #0\n\t"
        "adds r6, r2, #0\n\t"
        "bl remap_handle\n\t"
        "bl findslot\n\t"
        "adds r7, r0, #0\n\t"
        "adds r0, r4, #0\n\t"
        "adds r1, r5, #0\n\t"
        "adds r2, r6, #0\n\t"
        "bl _swiwrite\n\t"
        "movs r1, #1\n\t"
        "rsbs r1, r1, #0\n\t"
        "cmp r0, r1\n\t"
        "beq _0829BA30\n\t"
        "cmp r0, r6\n\t"
        "bne _0829BA38\n\t"
        "_0829BA30:\n\t"
        "adds r0, r1, #0\n\t"
        "bl error\n\t"
        "b _0829BA4E\n\t"
        "_0829BA38:\n\t"
        "subs r2, r6, r0\n\t"
        "cmp r7, #0x14\n\t"
        "beq _0829BA4C\n\t"
        "ldr r0, _0829BA50\n\t"
        "lsls r1, r7, #3\n\t"
        "adds r0, #4\n\t"
        "adds r1, r1, r0\n\t"
        "ldr r0, [r1]\n\t"
        "adds r0, r0, r2\n\t"
        "str r0, [r1]\n\t"
        "_0829BA4C:\n\t"
        "adds r0, r2, #0\n\t"
        "_0829BA4E:\n\t"
        "pop {r4, r5, r6, r7, pc}\n\t"
        ".align 2, 0\n\t"
        "_0829BA50: .4byte openfiles\n\t"
        ".syntax divided\n\t"
    );
}


__attribute__((naked)) int _swiopen(const char *path, int flags, int mode)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "push {r4, r5, r6, r7, lr}\n\t"
        "mov r7, r8\n\t"
        "push {r7}\n\t"
        "sub sp, #0xc\n\t"
        "adds r7, r0, #0\n\t"
        "adds r4, r1, #0\n\t"
        "movs r5, #0\n\t"
        "movs r6, #1\n\t"
        "rsbs r6, r6, #0\n\t"
        "adds r0, r6, #0\n\t"
        "bl findslot\n\t"
        "mov r8, r0\n\t"
        "cmp r0, #0x14\n\t"
        "bne _0829BA76\n\t"
        "adds r0, r6, #0\n\t"
        "b _0829BAEA\n\t"
        "_0829BA76:\n\t"
        "movs r0, #2\n\t"
        "ands r0, r4\n\t"
        "cmp r0, #0\n\t"
        "beq _0829BA80\n\t"
        "movs r5, #2\n\t"
        "_0829BA80:\n\t"
        "movs r0, #0x80\n\t"
        "lsls r0, r0, #2\n\t"
        "ands r0, r4\n\t"
        "cmp r0, #0\n\t"
        "beq _0829BA8E\n\t"
        "movs r0, #4\n\t"
        "orrs r5, r0\n\t"
        "_0829BA8E:\n\t"
        "movs r0, #0x80\n\t"
        "lsls r0, r0, #3\n\t"
        "ands r0, r4\n\t"
        "cmp r0, #0\n\t"
        "beq _0829BA9C\n\t"
        "movs r0, #4\n\t"
        "orrs r5, r0\n\t"
        "_0829BA9C:\n\t"
        "movs r1, #8\n\t"
        "ands r4, r1\n\t"
        "cmp r4, #0\n\t"
        "beq _0829BAAC\n\t"
        "movs r0, #5\n\t"
        "rsbs r0, r0, #0\n\t"
        "ands r5, r0\n\t"
        "orrs r5, r1\n\t"
        "_0829BAAC:\n\t"
        "str r7, [sp]\n\t"
        "adds r0, r7, #0\n\t"
        "bl strlen\n\t"
        "str r0, [sp, #8]\n\t"
        "str r5, [sp, #4]\n\t"
        "movs r2, #1\n\t"
        "adds r0, r2, #0\n\t"
        "mov r1, sp\n\t"
        "svc #0xab\n\t"
        "adds r3, r0, #0\n\t"
        "cmp r3, #0\n\t"
        "blt _0829BAE4\n\t"
        "ldr r0, _0829BAE0\n\t"
        "mov r1, r8\n\t"
        "lsls r2, r1, #3\n\t"
        "adds r1, r2, r0\n\t"
        "str r3, [r1]\n\t"
        "adds r0, #4\n\t"
        "adds r2, r2, r0\n\t"
        "movs r0, #0\n\t"
        "str r0, [r2]\n\t"
        "adds r0, r3, #0\n\t"
        "adds r0, #0x20\n\t"
        "b _0829BAEA\n\t"
        ".align 2, 0\n\t"
        "_0829BAE0: .4byte openfiles\n\t"
        "_0829BAE4:\n\t"
        "adds r0, r3, #0\n\t"
        "bl error\n\t"
        "_0829BAEA:\n\t"
        "add sp, #0xc\n\t"
        "pop {r3}\n\t"
        "mov r8, r3\n\t"
        "pop {r4, r5, r6, r7, pc}\n\t"
        ".syntax divided\n\t"
    );
}

// agbcc omits the JP wrapper's argument-save and stack-alignment sequence.
__attribute__((naked)) int _open(const char *path, int flags, int mode)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "push {r1, r2, r3}\n\t"
        "push {lr}\n\t"
        "ldr r1, [sp, #4]\n\t"
        "bl _swiopen\n\t"
        "bl wrap\n\t"
        "pop {r3}\n\t"
        "add sp, #0xc\n\t"
        "bx r3\n\t"
        ".syntax divided\n\t"
    );
}


__attribute__((naked)) int _swiclose(int fd)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "push {lr}\n\t"
        "sub sp, #4\n\t"
        "bl remap_handle\n\t"
        "str r0, [sp]\n\t"
        "bl findslot\n\t"
        "adds r1, r0, #0\n\t"
        "cmp r1, #0x14\n\t"
        "beq _0829BB28\n\t"
        "ldr r0, _0829BB38\n\t"
        "lsls r1, r1, #3\n\t"
        "adds r1, r1, r0\n\t"
        "movs r0, #1\n\t"
        "rsbs r0, r0, #0\n\t"
        "str r0, [r1]\n\t"
        "_0829BB28:\n\t"
        "movs r3, #2\n\t"
        "adds r0, r3, #0\n\t"
        "mov r1, sp\n\t"
        "svc #0xab\n\t"
        "adds r2, r0, #0\n\t"
        "adds r0, r2, #0\n\t"
        "add sp, #4\n\t"
        "pop {pc}\n\t"
        ".align 2, 0\n\t"
        "_0829BB38: .4byte openfiles\n\t"
        ".syntax divided\n\t"
    );
}


int _close(int fd)
{
    return wrap(_swiclose(fd));
}


__attribute__((naked)) void _exit(int status)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "mov ip, r3\n\t"
        "mov r3, r8\n\t"
        "push {r3}\n\t"
        "mov r3, ip\n\t"
        "movs r2, #0x18\n\t"
        "ldr r3, _0829BB64\n\t"
        "adds r0, r2, #0\n\t"
        "adds r1, r3, #0\n\t"
        "svc #0xab\n\t"
        "mov r8, r0\n\t"
        "pop {r3}\n\t"
        "mov r8, r3\n\t"
        "bx lr\n\t"
        ".align 2, 0\n\t"
        "_0829BB64: .4byte 0x00020026\n\t"
        ".syntax divided\n\t"
    );
}


__attribute__((naked)) int _kill(int pid, int sig)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "mov ip, r3\n\t"
        "mov r3, r8\n\t"
        "push {r3}\n\t"
        "mov r3, ip\n\t"
        "movs r2, #0x18\n\t"
        "ldr r3, _0829BB84\n\t"
        "adds r0, r2, #0\n\t"
        "adds r1, r3, #0\n\t"
        "svc #0xab\n\t"
        "mov r8, r0\n\t"
        "pop {r3}\n\t"
        "mov r8, r3\n\t"
        "bx lr\n\t"
        ".align 2, 0\n\t"
        "_0829BB84: .4byte 0x00020026\n\t"
        ".syntax divided\n\t"
    );
}


int _getpid(void)
{
    return 1;
}

// The JP heap bound check reads sp directly; standard C cannot preserve that ABI sequence.
__attribute__((naked)) void *_sbrk(size_t incr)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "push {r4, r5, r6, lr}\n\t"
        "adds r6, r0, #0\n\t"
        "ldr r4, _0829BBBC\n\t"
        "ldr r0, [r4]\n\t"
        "cmp r0, #0\n\t"
        "bne _0829BB9C\n\t"
        "ldr r0, _0829BBC0\n\t"
        "str r0, [r4]\n\t"
        "_0829BB9C:\n\t"
        "ldr r5, [r4]\n\t"
        "adds r0, r5, r6\n\t"
        "cmp r0, sp\n\t"
        "bls _0829BBB2\n\t"
        "ldr r1, _0829BBC4\n\t"
        "movs r0, #1\n\t"
        "movs r2, #0x20\n\t"
        "bl _write\n\t"
        "bl abort\n\t"
        "_0829BBB2:\n\t"
        "ldr r0, [r4]\n\t"
        "adds r0, r0, r6\n\t"
        "str r0, [r4]\n\t"
        "adds r0, r5, #0\n\t"
        "pop {r4, r5, r6, pc}\n\t"
        ".align 2, 0\n\t"
        "_0829BBBC: .4byte heap_end\n\t"
        // JP newlib end-marker literal coincides with this real song header.
        "_0829BBC0: .4byte mus_end\n\t"
        "_0829BBC4: .4byte gSbrkHeapStackCollision\n\t"
        ".syntax divided\n\t"
    );
}


int _fstat(int fd, struct stat *st)
{
    *(int *)((char *)st + 4) = 0x2000;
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


__attribute__((naked)) int _gettimeofday(void *ptimeval, void *ptimezone)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "push {r4, r5, lr}\n\t"
        "adds r2, r0, #0\n\t"
        "adds r3, r1, #0\n\t"
        "cmp r2, #0\n\t"
        "beq _0829BBFE\n\t"
        "movs r4, #0x11\n\t"
        "movs r5, #0\n\t"
        "adds r0, r4, #0\n\t"
        "adds r1, r5, #0\n\t"
        "svc #0xab\n\t"
        "adds r5, r0, #0\n\t"
        "adds r4, r5, #0\n\t"
        "str r4, [r2]\n\t"
        "movs r0, #0\n\t"
        "str r0, [r2, #4]\n\t"
        "_0829BBFE:\n\t"
        "cmp r3, #0\n\t"
        "beq _0829BC08\n\t"
        "movs r0, #0\n\t"
        "str r0, [r3]\n\t"
        "str r0, [r3, #4]\n\t"
        "_0829BC08:\n\t"
        "movs r0, #0\n\t"
        "pop {r4, r5, pc}\n\t"
        ".syntax divided\n\t"
    );
}


__attribute__((naked)) int _times(void *buf)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "push {r4, r5, lr}\n\t"
        "adds r2, r0, #0\n\t"
        "movs r4, #0x10\n\t"
        "movs r5, #0\n\t"
        "adds r0, r4, #0\n\t"
        "adds r1, r5, #0\n\t"
        "svc #0xab\n\t"
        "adds r3, r0, #0\n\t"
        "cmp r2, #0\n\t"
        "beq _0829BC2A\n\t"
        "str r3, [r2]\n\t"
        "movs r0, #0\n\t"
        "str r0, [r2, #4]\n\t"
        "str r0, [r2, #8]\n\t"
        "str r0, [r2, #0xc]\n\t"
        "_0829BC2A:\n\t"
        "adds r0, r3, #0\n\t"
        "pop {r4, r5, pc}\n\t"
        ".syntax divided\n\t"
    );
}
