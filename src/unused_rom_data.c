#include "global.h"

// JP retains this block at 0x08F00000. Its original purpose is unknown.
static const u8 sUnusedRomData[0x3F7C8] =
{
    [0x399B1] = 0x02,
    [0x3F714] = 0xBC,
    [0x3F718] = 0xBC,
};
