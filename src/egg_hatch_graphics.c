#include "global.h"
#include "egg_hatch.h"

// JP places this halfword-aligned resource unit before the word-aligned hatch tables.
const u16 gEggPalette[]  = INCGFX_U16("graphics/pokemon/egg/normal.pal", ".gbapal");
const u8 gEggHatchTiles[] = INCGFX_U8("graphics/pokemon/egg/hatch.png", ".4bpp");
const u8 gEggShardTiles[] = INCGFX_U8("graphics/pokemon/egg/shard.png", ".4bpp");
