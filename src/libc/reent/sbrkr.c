#include <reent.h>
#include <unistd.h>
#include "../rom_init.h"
#include "gba/defines.h"

#undef errno
COMMON_DATA int errno = 0;

LIBC_INIT_ASSERT(sizeof(errno) == 4, LibcSystemErrnoJpSize);

void *_sbrk_r(struct _reent *ptr, size_t incr)
{
    int *err = &errno;
    void *result;

    *err = 0;
    result = _sbrk(incr);
    if (result == (void *)-1 && *err)
        ptr->_errno = *err;

    return result;
}
