#include "global.h"

// JP retains this ROM block after the EWRAM image. Its original purpose is unknown.
static const u8 sEmpty0[0x399B1] = {0};
static const u8 sUnused0[]       = {0x02};
static const u8 sEmpty1[0x5D62]  = {0};
static const u8 sUnused1[]       = {0xBC, 0x00, 0x00, 0x00, 0xBC};
static const u8 sEmpty2[0xAF]    = {0};
