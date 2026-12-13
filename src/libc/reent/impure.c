#include "../rom_init.h"
#include <reent.h>

struct _reent impure_data = _REENT_INIT(impure_data);
struct _reent *_impure_ptr = &impure_data;

LIBC_INIT_ASSERT(sizeof(struct _reent) == 748, LibcReentJpLayout);
LIBC_INIT_ASSERT(sizeof(impure_data.__sf[0]) == 88, LibcFileJpLayout);
