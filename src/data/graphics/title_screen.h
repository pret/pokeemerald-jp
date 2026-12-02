// The localized JP Press Start tile stream is byte-exact source data.
const u16 gTitleScreenPressStartPal[] = INCGFX_U16("graphics/title_screen/press_start.png", ".gbapal");
const u32 gTitleScreenPressStartGfx[] = INCGFX_U32("graphics/title_screen/press_start.png", ".4bpp.lz", "-mwidth 4 -mheight 1 -num_tiles 48 -Wnum_tiles");

// JP retains an alternate affine logo tilemap at this position.
static const u32 sUnusedPokemonLogoTilemap[] = INCGFX_U32("graphics/title_screen/unused_pokemon_logo.bin", ".lz");

const u32 gTitleScreenPokemonLogoTilemap[] = INCGFX_U32("graphics/title_screen/pokemon_logo.bin", ".lz");
const u16 gTitleScreenBgPalettes[] = INCBIN_U16("build/pokeemerald-jp/incgfx/graphics/title_screen/pokemon_logo.pal.gbapal", "build/pokeemerald-jp/incgfx/graphics/title_screen/rayquaza_and_clouds.pal.gbapal");
const u32 gTitleScreenPokemonLogoGfx[] = INCGFX_U32("graphics/title_screen/pokemon_logo.png", ".8bpp.lz");
const u32 gTitleScreenEmeraldVersionGfx[] = INCGFX_U32("graphics/title_screen/emerald_version.png", ".8bpp.lz", "-mwidth 8 -mheight 4");

static const u16 sUnusedUnknownPal[] = INCGFX_U16("graphics/title_screen/unused.pal", ".gbapal");
static const u32 sTitleScreenRayquazaGfx[] = INCGFX_U32("graphics/title_screen/rayquaza.png", ".4bpp.lz");
static const u32 sTitleScreenRayquazaTilemap[] = INCGFX_U32("graphics/title_screen/rayquaza.bin", ".lz");
static const u32 sTitleScreenLogoShineGfx[] = INCGFX_U32("graphics/title_screen/logo_shine.png", ".4bpp.lz");
static const u32 sTitleScreenCloudsGfx[] = INCGFX_U32("graphics/title_screen/clouds.png", ".4bpp.lz");

const u32 gTitleScreenCloudsTilemap[] = INCGFX_U32("graphics/title_screen/clouds.bin", ".lz");
