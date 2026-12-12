#include "../rom_init.h"
#include <reent.h>

struct _reent impure_data = _REENT_INIT(impure_data);
struct _reent *_impure_ptr = &impure_data;

// JP retains the newlib initializer image in ROM; runtime storage remains NOLOAD EWRAM.
#define LIBC_REENT_INIT_DATA __attribute__((section(".rodata.libc_reent_init"), aligned(4)))

static const struct _reent sImpureDataInit LIBC_REENT_INIT_DATA = _REENT_INIT(impure_data);
static struct _reent *const sImpurePtrInit LIBC_REENT_INIT_DATA = &impure_data;

LIBC_INIT_ASSERT(sizeof(struct _reent) == 748, LibcReentJpLayout);
LIBC_INIT_ASSERT(sizeof(impure_data.__sf[0]) == 88, LibcFileJpLayout);

#undef LIBC_REENT_INIT_DATA
