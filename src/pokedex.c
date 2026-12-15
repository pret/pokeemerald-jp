#include "global.h"
#include "battle_main.h"
#include "bg.h"
#include "data.h"
#include "decompress.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "graphics.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "m4a.h"
#include "overworld.h"
#include "palette.h"
#include "pokedex.h"
#include "pokedex_area_screen.h"
#include "pokedex_cry_screen.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text_window.h"
#include "trainer_pokemon_sprites.h"
#include "trig.h"
#include "window.h"
#include "constants/rgb.h"
#include "constants/songs.h"

enum
{
    PAGE_MAIN,
    PAGE_INFO,
    PAGE_SEARCH,
    PAGE_SEARCH_RESULTS,
    PAGE_UNK,
    PAGE_AREA,
    PAGE_CRY,
    PAGE_SIZE
};

enum
{
    AREA_SCREEN,
    CRY_SCREEN,
    SIZE_SCREEN,
    CANCEL_SCREEN,
    SCREEN_COUNT
};

enum
{
    SEARCH_NAME,
    SEARCH_COLOR,
    SEARCH_TYPE_LEFT,
    SEARCH_TYPE_RIGHT,
    SEARCH_ORDER,
    SEARCH_MODE,
    SEARCH_OK,
    SEARCH_COUNT
};

enum
{
    SEARCH_TOPBAR_SEARCH,
    SEARCH_TOPBAR_SHIFT,
    SEARCH_TOPBAR_CANCEL,
    SEARCH_TOPBAR_COUNT
};

enum
{
   ORDER_NUMERICAL,
   ORDER_ALPHABETICAL,
   ORDER_HEAVIEST,
   ORDER_LIGHTEST,
   ORDER_TALLEST,
   ORDER_SMALLEST
};

enum
{
    NAME_ABC = 1,
    NAME_DEF,
    NAME_GHI,
    NAME_JKL,
    NAME_MNO,
    NAME_PQR,
    NAME_STU,
    NAME_VWX,
    NAME_YZ,
};

enum {
    WIN_INFO,
    WIN_FOOTPRINT,
    WIN_CRY_WAVE,
    WIN_VU_METER,
};

// For scrolling search parameter
#define MAX_SEARCH_PARAM_ON_SCREEN   6
#define MAX_SEARCH_PARAM_CURSOR_POS  (MAX_SEARCH_PARAM_ON_SCREEN - 1)

#define MAX_MONS_ON_SCREEN 4

#define LIST_SCROLL_STEP         16

#define POKEBALL_ROTATION_TOP    64
#define POKEBALL_ROTATION_BOTTOM (POKEBALL_ROTATION_TOP - 16)

// Coordinates of the Pokémon sprite on its page (info/cry screens)
#define MON_PAGE_X 48
#define MON_PAGE_Y 56

static EWRAM_DATA struct PokedexView *sPokedexView = NULL;
static EWRAM_DATA u16 sLastSelectedPokemon = 0;
static EWRAM_DATA u8 sPokeBallRotation = 0;
static EWRAM_DATA struct PokedexListItem *sPokedexListItem = NULL;

// This is written to, but never read.
COMMON_DATA u8 gUnusedPokedexU8 = 0;
COMMON_DATA void (*gPokedexVBlankCB)(void) = NULL;

struct SearchOptionText
{
    const u8 *description;
    const u8 *title;
};

struct SearchOption
{
    const struct SearchOptionText *texts;
    u8 taskDataCursorPos;
    u8 taskDataScrollOffset;
    u16 numOptions;
};

struct SearchMenuTopBarItem
{
    const u8 *description;
    u8 highlightX;
    u8 highlightY;
    u8 highlightWidth;
};

struct SearchMenuItem
{
    const u8 *description;
    u8 titleBgX;
    u8 titleBgY;
    u8 titleBgWidth;
    u8 selectionBgX;
    u8 selectionBgY;
    u8 selectionBgWidth;
};

struct PokedexListItem
{
    u16 dexNum;
    u16 seen:1;
    u16 owned:1;
};

struct PokedexView
{
    struct PokedexListItem pokedexList[NATIONAL_DEX_COUNT + 1];
    u16 pokemonListCount;
    u16 selectedPokemon;
    u16 selectedPokemonBackup;
    u16 dexMode;
    u16 dexModeBackup;
    u16 dexOrder;
    u16 dexOrderBackup;
    u16 seenCount;
    u16 ownCount;
    u16 monSpriteIds[MAX_MONS_ON_SCREEN];
    u16 selectedMonSpriteId;
    u16 pokeBallRotationStep;
    u16 pokeBallRotationBackup;
    u8 pokeBallRotation;
    u8 initialVOffset;
    u8 scrollTimer;
    u8 scrollDirection;
    s16 listVOffset;
    s16 listMovingVOffset;
    u16 scrollMonIncrement;
    u16 maxScrollTimer;
    u16 scrollSpeed;
    u16 unkArr1[4]; // Cleared, never read
    u8 filler[8];
    u8 currentPage;
    u8 currentPageBackup;
    bool8 isSearchResults:1;
    u8 selectedScreen;
    u8 screenSwitchState;
    u8 menuIsOpen;
    u16 menuCursorPos;
    s16 menuY;     //Menu Y position (inverted because we use REG_BG0VOFS for this)
    u8 unkArr2[8]; // Cleared, never read
    u8 unkArr3[8]; // Cleared, never read
};

// this file's functions
static void CB2_Pokedex(void);
static void Task_OpenPokedexMainPage(u8);
static void Task_HandlePokedexInput(u8);
static void Task_WaitForScroll(u8);
static void Task_HandlePokedexStartMenuInput(u8);
static void Task_OpenInfoScreenAfterMonMovement(u8);
static void Task_WaitForExitInfoScreen(u8);
static void Task_WaitForExitSearch(u8);
static void Task_ClosePokedex(u8);
static void Task_OpenSearchResults(u8);
static void Task_HandleSearchResultsInput(u8);
static void Task_WaitForSearchResultsScroll(u8);
static void Task_HandleSearchResultsStartMenuInput(u8);
static void Task_OpenSearchResultsInfoScreenAfterMonMovement(u8);
static void Task_WaitForExitSearchResultsInfoScreen(u8);
static void Task_ReturnToPokedexFromSearchResults(u8);
static void Task_ClosePokedexFromSearchResultsStartMenu(u8);
static bool8 LoadPokedexListPage(u8);
static void LoadPokedexBgPalette(bool8);
static void FreeWindowAndBgBuffers(void);
static void CreatePokedexList(u8, u8);
static void CreateMonDexNum(u16, u8, u8, u16);
static void CreateCaughtBall(u16, u8, u8, u16);
static u8 CreateMonName(u16, u8, u8);
static void ClearMonListEntry(u8 x, u8 y, u16 unused);
static void CreateMonSpritesAtPos(u16, u16);
static bool8 UpdateDexListScroll(u8, u8, u8);
static u16 TryDoPokedexScroll(u16, u16);
static void UpdateSelectedMonSpriteId(void);
static bool8 TryDoInfoScreenScroll(void);
static u8 ClearMonSprites(void);
static u16 GetPokemonSpriteToDisplay(u16);
static u32 CreatePokedexMonSprite(u16, s16, s16);
static void CreateInterfaceSprites(u8);
static void SpriteCB_MoveMonForInfoScreen(struct Sprite *sprite);
static void SpriteCB_Scrollbar(struct Sprite *sprite);
static void SpriteCB_ScrollArrow(struct Sprite *sprite);
static void SpriteCB_DexListInterfaceText(struct Sprite *sprite);
static void SpriteCB_RotatingPokeBall(struct Sprite *sprite);
static void SpriteCB_SeenOwnInfo(struct Sprite *sprite);
static void SpriteCB_DexListStartMenuCursor(struct Sprite *sprite);
static void SpriteCB_PokedexListMonSprite(struct Sprite *sprite);
static u8 LoadInfoScreen(struct PokedexListItem *, u8 monSpriteId);
static bool8 IsInfoScreenScrolling(u8);
static u8 StartInfoScreenScroll(struct PokedexListItem *, u8);
static void Task_LoadInfoScreen(u8);
static void Task_HandleInfoScreenInput(u8);
static void Task_SwitchScreensFromInfoScreen(u8);
static void Task_LoadInfoScreenWaitForFade(u8);
static void Task_ExitInfoScreen(u8);
static void Task_LoadAreaScreen(u8);
static void Task_WaitForAreaScreenInput(u8 taskId);
static void Task_SwitchScreensFromAreaScreen(u8);
static void Task_LoadCryScreen(u8);
static void Task_HandleCryScreenInput(u8);
static void Task_SwitchScreensFromCryScreen(u8);
static void LoadPlayArrowPalette(bool8);
static void Task_LoadSizeScreen(u8);
static void Task_HandleSizeScreenInput(u8);
static void Task_SwitchScreensFromSizeScreen(u8);
static void LoadScreenSelectBarMain(u16);
static void LoadScreenSelectBarSubmenu(u16);
static void HighlightScreenSelectBarItem(u8, u16);
static void HighlightSubmenuScreenSelectBarItem(u8, u16);
static void Task_DisplayCaughtMonDexPage(u8);
static void Task_HandleCaughtMonPageInput(u8);
static void Task_ExitCaughtMonPage(u8);
static void SpriteCB_SlideCaughtMonToCenter(struct Sprite *sprite);
static void ResetOtherVideoRegisters(u16);
static u8 PrintCryScreenSpeciesName(u8, u16, u8, u8);
static void PrintDecimalNum(u8 windowId, u16 num, u8 left, u8 top);
static void DrawFootprint(u8 windowId, u16 dexNum);
static u16 CreateSizeScreenTrainerPic(u16, s16, s16, s8);
static u16 GetNextPosition(u8, u16, u16, u16);
static u8 LoadSearchMenu(void);
static void Task_LoadSearchMenu(u8);
static void Task_SwitchToSearchMenuTopBar(u8);
static void Task_HandleSearchTopBarInput(u8);
static void Task_SwitchToSearchMenu(u8);
static void Task_HandleSearchMenuInput(u8);
static void Task_StartPokedexSearch(u8);
static void Task_WaitAndCompleteSearch(u8);
static void Task_SearchCompleteWaitForInput(u8);
static void Task_SelectSearchMenuItem(u8);
static void Task_HandleSearchParameterInput(u8);
static void Task_ExitSearch(u8);
static void Task_ExitSearchWaitForFade(u8);
static void HighlightSelectedSearchTopBarItem(u8);
static void HighlightSelectedSearchMenuItem(u8, u8);
static void PrintSelectedSearchParameters(u8);
static void DrawOrEraseSearchParameterBox(bool8);
static void PrintSearchParameterText(u8);
static u8 GetSearchModeSelection(u8 taskId, u8 option);
static void SetDefaultSearchModeAndOrder(u8);
static void CreateSearchParameterScrollArrows(u8);

// const rom data
const u16 gPokedexBgHoenn_Pal[] = INCGFX_U16("graphics/pokedex/bg_hoenn.pal", ".gbapal");
const u16 gPokedexSearchResults_Pal[] = INCGFX_U16("graphics/pokedex/search_results_bg.pal", ".gbapal");
const u16 gPokedexBgNational_Pal[] = INCGFX_U16("graphics/pokedex/bg_national.pal", ".gbapal");
const u32 gPokedexStartMenuMain_Tilemap[] = INCGFX_U32("graphics/pokedex/start_menu_main.bin", ".lz");
const u32 gPokedexStartMenuSearchResults_Tilemap[] = INCGFX_U32("graphics/pokedex/start_menu_search_results.bin", ".lz");
const u32 gPokedexList_Tilemap[] = INCGFX_U32("graphics/pokedex/list.bin", ".lz");
const u32 gPokedexListUnderlay_Tilemap[] = INCGFX_U32("graphics/pokedex/list_underlay.bin", ".lz");

const u32 gPokedexInfoScreen_Tilemap[] = INCGFX_U32("graphics/pokedex/info_screen.bin", ".lz");
const u32 gPokedexCryScreen_Tilemap[] = INCGFX_U32("graphics/pokedex/cry_screen.bin", ".lz");
const u32 gPokedexSizeScreen_Tilemap[] = INCGFX_U32("graphics/pokedex/size_screen.bin", ".lz");
const u32 gPokedexScreenSelectBarMain_Tilemap[] = INCGFX_U32("graphics/pokedex/screen_select_bar_main.bin", ".lz");
const u32 gPokedexScreenSelectBarSubmenu_Tilemap[] = INCGFX_U32("graphics/pokedex/screen_select_bar_submenu.bin", ".lz");

const u32 gUnused_PokedexNoBall[] = INCGFX_U32("graphics/pokedex/noball_unused.png", ".4bpp.lz");

const u32 gPokedexMenu_Gfx[] = INCGFX_U32("graphics/pokedex/menu.png", ".4bpp.lz");
const u32 gPokedexInterface_Gfx[] = INCGFX_U32("graphics/pokedex/interface.png", ".4bpp.lz");

#include "data/pokemon/pokedex_orders.h"

static const struct OamData sOamData_ScrollBar =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x8),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0
};

static const struct OamData sOamData_ScrollArrow =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(16x8),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0
};

static const struct OamData sOamData_InterfaceText =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x16),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0
};

static const struct OamData sOamData_RotatingPokeBall =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_WINDOW,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0
};

static const struct OamData sOamData_SeenOwnText =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x32),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0
};

static const struct OamData sOamData_Dex8x16 =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x16),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0
};

static const union AnimCmd sSpriteAnim_ScrollBar[] =
{
    ANIMCMD_FRAME(3, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_ScrollArrow[] =
{
    ANIMCMD_FRAME(1, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_RotatingPokeBall[] =
{
    ANIMCMD_FRAME(16, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_StartButton[] =
{
    ANIMCMD_FRAME(48, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_SearchText[] =
{
    ANIMCMD_FRAME(40, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_SelectButton[] =
{
    ANIMCMD_FRAME(32, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_MenuText[] =
{
    ANIMCMD_FRAME(56, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_SeenText[] =
{
    ANIMCMD_FRAME(64, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_OwnText[] =
{
    ANIMCMD_FRAME(96, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_HoennText[] =
{
    ANIMCMD_FRAME(160, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_NationalText[] =
{
    ANIMCMD_FRAME(168, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_HoennSeenOwnDigit0[] =
{
    ANIMCMD_FRAME(128, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_HoennSeenOwnDigit1[] =
{
    ANIMCMD_FRAME(130, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_HoennSeenOwnDigit2[] =
{
    ANIMCMD_FRAME(132, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_HoennSeenOwnDigit3[] =
{
    ANIMCMD_FRAME(134, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_HoennSeenOwnDigit4[] =
{
    ANIMCMD_FRAME(136, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_HoennSeenOwnDigit5[] =
{
    ANIMCMD_FRAME(138, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_HoennSeenOwnDigit6[] =
{
    ANIMCMD_FRAME(140, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_HoennSeenOwnDigit7[] =
{
    ANIMCMD_FRAME(142, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_HoennSeenOwnDigit8[] =
{
    ANIMCMD_FRAME(144, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_HoennSeenOwnDigit9[] =
{
    ANIMCMD_FRAME(146, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_NationalSeenOwnDigit0[] =
{
    ANIMCMD_FRAME(176, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_NationalSeenOwnDigit1[] =
{
    ANIMCMD_FRAME(178, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_NationalSeenOwnDigit2[] =
{
    ANIMCMD_FRAME(180, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_NationalSeenOwnDigit3[] =
{
    ANIMCMD_FRAME(182, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_NationalSeenOwnDigit4[] =
{
    ANIMCMD_FRAME(184, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_NationalSeenOwnDigit5[] =
{
    ANIMCMD_FRAME(186, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_NationalSeenOwnDigit6[] =
{
    ANIMCMD_FRAME(188, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_NationalSeenOwnDigit7[] =
{
    ANIMCMD_FRAME(190, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_NationalSeenOwnDigit8[] =
{
    ANIMCMD_FRAME(192, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_NationalSeenOwnDigit9[] =
{
    ANIMCMD_FRAME(194, 30),
    ANIMCMD_END
};

static const union AnimCmd sSpriteAnim_DexListStartMenuCursor[] =
{
    ANIMCMD_FRAME(4, 30),
    ANIMCMD_END
};

static const union AnimCmd *const sSpriteAnimTable_ScrollBar[] =
{
    sSpriteAnim_ScrollBar
};

static const union AnimCmd *const sSpriteAnimTable_ScrollArrow[] =
{
    sSpriteAnim_ScrollArrow
};

static const union AnimCmd *const sSpriteAnimTable_RotatingPokeBall[] =
{
    sSpriteAnim_RotatingPokeBall
};

static const union AnimCmd *const sSpriteAnimTable_InterfaceText[] =
{
    sSpriteAnim_StartButton,
    sSpriteAnim_SearchText,
    sSpriteAnim_SelectButton,
    sSpriteAnim_MenuText
};

static const union AnimCmd *const sSpriteAnimTable_SeenOwnText[] =
{
    sSpriteAnim_SeenText,
    sSpriteAnim_OwnText
};

static const union AnimCmd *const sSpriteAnimTable_HoennNationalText[] =
{
    sSpriteAnim_HoennText,
    sSpriteAnim_NationalText
};

static const union AnimCmd *const sSpriteAnimTable_HoennSeenOwnNumber[] =
{
    sSpriteAnim_HoennSeenOwnDigit0,
    sSpriteAnim_HoennSeenOwnDigit1,
    sSpriteAnim_HoennSeenOwnDigit2,
    sSpriteAnim_HoennSeenOwnDigit3,
    sSpriteAnim_HoennSeenOwnDigit4,
    sSpriteAnim_HoennSeenOwnDigit5,
    sSpriteAnim_HoennSeenOwnDigit6,
    sSpriteAnim_HoennSeenOwnDigit7,
    sSpriteAnim_HoennSeenOwnDigit8,
    sSpriteAnim_HoennSeenOwnDigit9
};

static const union AnimCmd *const sSpriteAnimTable_NationalSeenOwnNumber[] =
{
    sSpriteAnim_NationalSeenOwnDigit0,
    sSpriteAnim_NationalSeenOwnDigit1,
    sSpriteAnim_NationalSeenOwnDigit2,
    sSpriteAnim_NationalSeenOwnDigit3,
    sSpriteAnim_NationalSeenOwnDigit4,
    sSpriteAnim_NationalSeenOwnDigit5,
    sSpriteAnim_NationalSeenOwnDigit6,
    sSpriteAnim_NationalSeenOwnDigit7,
    sSpriteAnim_NationalSeenOwnDigit8,
    sSpriteAnim_NationalSeenOwnDigit9
};

static const union AnimCmd *const sSpriteAnimTable_DexListStartMenuCursor[] =
{
    sSpriteAnim_DexListStartMenuCursor
};

#define TAG_DEX_INTERFACE 4096 // Tile and pal tag used for all interface sprites.

static const struct SpriteTemplate sScrollBarSpriteTemplate =
{
    .tileTag = TAG_DEX_INTERFACE,
    .paletteTag = TAG_DEX_INTERFACE,
    .oam = &sOamData_ScrollBar,
    .anims = sSpriteAnimTable_ScrollBar,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Scrollbar,
};

static const struct SpriteTemplate sScrollArrowSpriteTemplate =
{
    .tileTag = TAG_DEX_INTERFACE,
    .paletteTag = TAG_DEX_INTERFACE,
    .oam = &sOamData_ScrollArrow,
    .anims = sSpriteAnimTable_ScrollArrow,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_ScrollArrow,
};

static const struct SpriteTemplate sInterfaceTextSpriteTemplate =
{
    .tileTag = TAG_DEX_INTERFACE,
    .paletteTag = TAG_DEX_INTERFACE,
    .oam = &sOamData_InterfaceText,
    .anims = sSpriteAnimTable_InterfaceText,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_DexListInterfaceText,
};

static const struct SpriteTemplate sRotatingPokeBallSpriteTemplate =
{
    .tileTag = TAG_DEX_INTERFACE,
    .paletteTag = TAG_DEX_INTERFACE,
    .oam = &sOamData_RotatingPokeBall,
    .anims = sSpriteAnimTable_RotatingPokeBall,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_RotatingPokeBall,
};

static const struct SpriteTemplate sSeenOwnTextSpriteTemplate =
{
    .tileTag = TAG_DEX_INTERFACE,
    .paletteTag = TAG_DEX_INTERFACE,
    .oam = &sOamData_SeenOwnText,
    .anims = sSpriteAnimTable_SeenOwnText,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_SeenOwnInfo,
};

static const struct SpriteTemplate sHoennNationalTextSpriteTemplate =
{
    .tileTag = TAG_DEX_INTERFACE,
    .paletteTag = TAG_DEX_INTERFACE,
    .oam = &sOamData_InterfaceText,
    .anims = sSpriteAnimTable_HoennNationalText,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_SeenOwnInfo,
};

static const struct SpriteTemplate sHoennDexSeenOwnNumberSpriteTemplate =
{
    .tileTag = TAG_DEX_INTERFACE,
    .paletteTag = TAG_DEX_INTERFACE,
    .oam = &sOamData_Dex8x16,
    .anims = sSpriteAnimTable_HoennSeenOwnNumber,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_SeenOwnInfo,
};

static const struct SpriteTemplate sNationalDexSeenOwnNumberSpriteTemplate =
{
    .tileTag = TAG_DEX_INTERFACE,
    .paletteTag = TAG_DEX_INTERFACE,
    .oam = &sOamData_Dex8x16,
    .anims = sSpriteAnimTable_NationalSeenOwnNumber,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_SeenOwnInfo,
};

static const struct SpriteTemplate sDexListStartMenuCursorSpriteTemplate =
{
    .tileTag = TAG_DEX_INTERFACE,
    .paletteTag = TAG_DEX_INTERFACE,
    .oam = &sOamData_Dex8x16,
    .anims = sSpriteAnimTable_DexListStartMenuCursor,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_DexListStartMenuCursor,
};

static const struct CompressedSpriteSheet sInterfaceSpriteSheet[] =
{
    {gPokedexInterface_Gfx, 0x2000, TAG_DEX_INTERFACE},
    {0}
};

static const struct SpritePalette sInterfaceSpritePalette[] =
{
    {gPokedexBgHoenn_Pal, TAG_DEX_INTERFACE},
    {0}
};

// By scroll speed. Last element of each unused
static const u8 sScrollMonIncrements[] = {4, 8, 16, 32, 32};
static const u8 sScrollTimers[] = {8, 4, 2, 1, 1};

static const struct BgTemplate sPokedex_BgTemplate[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 12,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 1,
        .charBaseIndex = 0,
        .mapBaseIndex = 13,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    },
    {
        .bg = 2,
        .charBaseIndex = 2,
        .mapBaseIndex = 14,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0
    },
    {
        .bg = 3,
        .charBaseIndex = 0,
        .mapBaseIndex = 15,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 3,
        .baseTile = 0
    }
};

static const struct WindowTemplate sPokemonList_WindowTemplate[] =
{
    {
        .bg = 2,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 32,
        .height = 32,
        .paletteNum = 0,
        .baseBlock = 1,
    },
    DUMMY_WIN_TEMPLATE
};

static const u8 sText_No000[] = _("{NO}000");
static const u8 sCaughtBall_Gfx[] = INCGFX_U8("graphics/pokedex/caught_ball.png", ".4bpp");

ALIGNED(4) static const u8 sExpandedPlaceholder_PokedexDescription[] = _("");

#include "data/pokemon/pokedex_text.h"
#include "data/pokemon/pokedex_entries.h"

static const u16 sSizeScreenSilhouette_Pal[] = INCGFX_U16("graphics/pokedex/size_silhouette.pal", ".gbapal");

static const struct BgTemplate sInfoScreen_BgTemplate[] =
{
    {
        .bg = 0,
        .charBaseIndex = 2,
        .mapBaseIndex = 12,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 3,
        .baseTile = 0
    },
    {
        .bg = 1,
        .charBaseIndex = 0,
        .mapBaseIndex = 13,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 2,
        .charBaseIndex = 2,
        .mapBaseIndex = 14,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    },
    {
        .bg = 3,
        .charBaseIndex = 0,
        .mapBaseIndex = 15,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0
    }
};

static const struct WindowTemplate sInfoScreen_WindowTemplates[] =
{
    [WIN_INFO] =
    {
        .bg = 2,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 32,
        .height = 20,
        .paletteNum = 0,
        .baseBlock = 1,
    },
    [WIN_FOOTPRINT] =
    {
        .bg = 2,
        .tilemapLeft = 25,
        .tilemapTop = 8,
        .width = 2,
        .height = 2,
        .paletteNum = 15,
        .baseBlock = 641,
    },
    [WIN_CRY_WAVE] =
    {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 12,
        .width = 32,
        .height = 7,
        .paletteNum = 8,
        .baseBlock = 645,
    },
    [WIN_VU_METER] =
    {
        .bg = 2,
        .tilemapLeft = 18,
        .tilemapTop = 3,
        .width = 10,
        .height = 8,
        .paletteNum = 9,
        .baseBlock = 869,
    },
    DUMMY_WIN_TEMPLATE
};

static const struct BgTemplate sNewEntryInfoScreen_BgTemplate[] =
{
    {
        .bg = 2,
        .charBaseIndex = 2,
        .mapBaseIndex = 14,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0
    },
    {
        .bg = 3,
        .charBaseIndex = 1,
        .mapBaseIndex = 15,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 3,
        .baseTile = 0
    },
};

static const struct WindowTemplate sNewEntryInfoScreen_WindowTemplates[] =
{
    [WIN_INFO] =
    {
        .bg = 2,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 32,
        .height = 20,
        .paletteNum = 0,
        .baseBlock = 1,
    },
    [WIN_FOOTPRINT] =
    {
        .bg = 2,
        .tilemapLeft = 25,
        .tilemapTop = 8,
        .width = 2,
        .height = 2,
        .paletteNum = 15,
        .baseBlock = 641,
    },
    DUMMY_WIN_TEMPLATE
};

#include "data/pokemon_graphics/footprint_table.h"

const u16 gPokedexSearchMenu_Pal[] = INCGFX_U16("graphics/pokedex/search_menu.pal", ".gbapal");
const u32 gPokedexSearchMenu_Gfx[] = INCGFX_U32("graphics/pokedex/search_menu.png", ".4bpp.lz");
const u32 gPokedexSearchMenuNational_Tilemap[] = INCGFX_U32("graphics/pokedex/search_menu_national.bin", ".lz");
const u32 gPokedexSearchMenuHoenn_Tilemap[] = INCGFX_U32("graphics/pokedex/search_menu_hoenn.bin", ".lz");

// Each row holds two pairs of starting kana and character count.
// The second range covers voiced kana, semi-voiced kana, or the ワ row.
static const u8 sLetterSearchRanges[][4] =
{
    {}, // Name not specified, shouldn't be reached
    [NAME_ABC] = {CHAR_KATAKANA_A, 5, 0x00, 0}, // ア-オ
    [NAME_DEF] = {CHAR_KATAKANA_KA, 5, CHAR_KATAKANA_GA, 5}, // カ-コ / ガ-ゴ
    [NAME_GHI] = {CHAR_KATAKANA_SA, 5, CHAR_KATAKANA_ZA, 5}, // サ-ソ / ザ-ゾ
    [NAME_JKL] = {CHAR_KATAKANA_TA, 5, CHAR_KATAKANA_DA, 5}, // タ-ト / ダ-ド
    [NAME_MNO] = {CHAR_KATAKANA_NA, 5, 0x00, 0}, // ナ-ノ
    [NAME_PQR] = {CHAR_KATAKANA_HA, 5, CHAR_KATAKANA_BA, 10}, // ハ-ホ / バ-ボ・パ-ポ
    [NAME_STU] = {CHAR_KATAKANA_MA, 5, 0x00, 0}, // マ-モ
    [NAME_VWX] = {CHAR_KATAKANA_RA, 5, 0x00, 0}, // ラ-ロ
    [NAME_YZ]  = {CHAR_KATAKANA_YA, 3, CHAR_KATAKANA_WA, 3}, // ヤ-ヨ / ワ-ン
};

static const struct SearchMenuTopBarItem sSearchMenuTopBarItems[SEARCH_TOPBAR_COUNT] =
{
    [SEARCH_TOPBAR_SEARCH] =
    {
        .description = gText_SearchForPkmnBasedOnParameters,
        .highlightX = 0,
        .highlightY = 0,
        .highlightWidth = 5,
    },
    [SEARCH_TOPBAR_SHIFT] =
    {
        .description = gText_SwitchPokedexListings,
        .highlightX = 6,
        .highlightY = 0,
        .highlightWidth = 5,
    },
    [SEARCH_TOPBAR_CANCEL] =
    {
        .description = gText_ReturnToPokedex,
        .highlightX = 12,
        .highlightY = 0,
        .highlightWidth = 5,
    },
};

static const struct SearchMenuItem sSearchMenuItems[SEARCH_COUNT] =
{
    [SEARCH_NAME] =
    {
        .description = gText_ListByFirstLetter,
        .titleBgX = 0,
        .titleBgY = 2,
        .titleBgWidth = 5,
        .selectionBgX = 5,
        .selectionBgY = 2,
        .selectionBgWidth = 12,
    },
    [SEARCH_COLOR] =
    {
        .description = gText_ListByBodyColor,
        .titleBgX = 0,
        .titleBgY = 4,
        .titleBgWidth = 5,
        .selectionBgX = 5,
        .selectionBgY = 4,
        .selectionBgWidth = 12,
    },
    [SEARCH_TYPE_LEFT] =
    {
        .description = gText_ListByType,
        .titleBgX = 0,
        .titleBgY = 6,
        .titleBgWidth = 5,
        .selectionBgX = 5,
        .selectionBgY = 6,
        .selectionBgWidth = 6,
    },
    [SEARCH_TYPE_RIGHT] =
    {
        .description = gText_ListByType,
        .titleBgX = 0,
        .titleBgY = 6,
        .titleBgWidth = 5,
        .selectionBgX = 11,
        .selectionBgY = 6,
        .selectionBgWidth = 6,
    },
    [SEARCH_ORDER] =
    {
        .description = gText_SelectPokedexListingMode,
        .titleBgX = 0,
        .titleBgY = 8,
        .titleBgWidth = 5,
        .selectionBgX = 5,
        .selectionBgY = 8,
        .selectionBgWidth = 12,
    },
    [SEARCH_MODE] =
    {
        .description = gText_SelectPokedexMode,
        .titleBgX = 0,
        .titleBgY = 10,
        .titleBgWidth = 5,
        .selectionBgX = 5,
        .selectionBgY = 10,
        .selectionBgWidth = 12,
    },
    [SEARCH_OK] =
    {
        .description = gText_ExecuteSearchSwitch,
        .titleBgX = 0,
        .titleBgY = 12,
        .titleBgWidth = 5,
        .selectionBgX = 0,
        .selectionBgY = 0,
        .selectionBgWidth = 0,
    },
};

// Left, Right, Up, Down
static const u8 sSearchMovementMap_SearchNatDex[SEARCH_COUNT][4] =
{
    [SEARCH_NAME] =
    {
        0xFF,
        0xFF,
        0xFF,
        SEARCH_COLOR
    },
    [SEARCH_COLOR] =
    {
        0xFF,
        0xFF,
        SEARCH_NAME,
        SEARCH_TYPE_LEFT
    },
    [SEARCH_TYPE_LEFT] =
    {
        0xFF,
        SEARCH_TYPE_RIGHT,
        SEARCH_COLOR,
        SEARCH_ORDER
    },
    [SEARCH_TYPE_RIGHT] =
    {   SEARCH_TYPE_LEFT,
        0xFF,
        SEARCH_COLOR,
        SEARCH_ORDER
    },
    [SEARCH_ORDER] =
    {
        0xFF,
        0xFF,
        SEARCH_TYPE_LEFT,
        SEARCH_MODE
    },
    [SEARCH_MODE] =
    {
        0xFF,
        0xFF,
        SEARCH_ORDER,
        SEARCH_OK
    },
    [SEARCH_OK] =
    {
        0xFF,
        0xFF,
        SEARCH_MODE,
        0xFF
    },
};

// Left, Right, Up, Down
static const u8 sSearchMovementMap_ShiftNatDex[SEARCH_COUNT][4] =
{
    [SEARCH_NAME] =
    {
        0xFF,
        0xFF,
        0xFF,
        0xFF
    },
    [SEARCH_COLOR] =
    {
        0xFF,
        0xFF,
        0xFF,
        0xFF
    },
    [SEARCH_TYPE_LEFT] =
    {
        0xFF,
        0xFF,
        0xFF,
        0xFF
    },
    [SEARCH_TYPE_RIGHT] =
    {
        0xFF,
        0xFF,
        0xFF,
        0xFF
    },
    [SEARCH_ORDER] =
    {
        0xFF,
        0xFF,
        0xFF,
        SEARCH_MODE
    },
    [SEARCH_MODE] =
    {
        0xFF,
        0xFF,
        SEARCH_ORDER,
        SEARCH_OK
    },
    [SEARCH_OK] =
    {
        0xFF,
        0xFF,
        SEARCH_MODE,
        0xFF
    },
};

// Left, Right, Up, Down
static const u8 sSearchMovementMap_SearchHoennDex[SEARCH_COUNT][4] =
{
    [SEARCH_NAME] =
    {
        0xFF,
        0xFF,
        0xFF,
        SEARCH_COLOR
    },
    [SEARCH_COLOR] =
    {
        0xFF,
        0xFF,
        SEARCH_NAME,
        SEARCH_TYPE_LEFT
    },
    [SEARCH_TYPE_LEFT] =
    {
        0xFF,
        SEARCH_TYPE_RIGHT,
        SEARCH_COLOR,
        SEARCH_ORDER
    },
    [SEARCH_TYPE_RIGHT] =
    {   SEARCH_TYPE_LEFT,
        0xFF,
        SEARCH_COLOR,
        SEARCH_ORDER
    },
    [SEARCH_ORDER] =
    {
        0xFF,
        0xFF,
        SEARCH_TYPE_LEFT,
        SEARCH_OK
    },
    [SEARCH_MODE] =
    {
        0xFF,
        0xFF,
        0xFF,
        0xFF
    },
    [SEARCH_OK] =
    {
        0xFF,
        0xFF,
        SEARCH_ORDER,
        0xFF
    },
};

// Left, Right, Up, Down
static const u8 sSearchMovementMap_ShiftHoennDex[SEARCH_COUNT][4] =
{
    [SEARCH_NAME] =
    {
        0xFF,
        0xFF,
        0xFF,
        0xFF
    },
    [SEARCH_COLOR] =
    {
        0xFF,
        0xFF,
        0xFF,
        0xFF
    },
    [SEARCH_TYPE_LEFT] =
    {
        0xFF,
        0xFF,
        0xFF,
        0xFF
    },
    [SEARCH_TYPE_RIGHT] =
    {
        0xFF,
        0xFF,
        0xFF,
        0xFF
    },
    [SEARCH_ORDER] =
    {
        0xFF,
        0xFF,
        0xFF,
        SEARCH_OK
    },
    [SEARCH_MODE] =
    {
        0xFF,
        0xFF,
        0xFF,
        0xFF
    },
    [SEARCH_OK] =
    {
        0xFF,
        0xFF,
        SEARCH_ORDER,
        0xFF
    },
};

static const struct SearchOptionText sDexModeOptions[] =
{
    [DEX_MODE_HOENN]    = {gText_DexHoennDescription, gText_DexHoennTitle},
    [DEX_MODE_NATIONAL] = {gText_DexNatDescription,   gText_DexNatTitle},
    {},
};

static const struct SearchOptionText sDexOrderOptions[] =
{
    [ORDER_NUMERICAL]    = {gText_DexSortNumericalDescription, gText_DexSortNumericalTitle},
    [ORDER_ALPHABETICAL] = {gText_DexSortAtoZDescription,      gText_DexSortAtoZTitle},
    [ORDER_HEAVIEST]     = {gText_DexSortHeaviestDescription,  gText_DexSortHeaviestTitle},
    [ORDER_LIGHTEST]     = {gText_DexSortLightestDescription,  gText_DexSortLightestTitle},
    [ORDER_TALLEST]      = {gText_DexSortTallestDescription,   gText_DexSortTallestTitle},
    [ORDER_SMALLEST]     = {gText_DexSortSmallestDescription,  gText_DexSortSmallestTitle},
    {},
};

static const struct SearchOptionText sDexSearchNameOptions[] =
{
    {gText_DexEmptyString, gText_DexSearchDontSpecify},
    [NAME_ABC] = {gText_DexEmptyString, gText_DexSearchAlphaABC},
    [NAME_DEF] = {gText_DexEmptyString, gText_DexSearchAlphaDEF},
    [NAME_GHI] = {gText_DexEmptyString, gText_DexSearchAlphaGHI},
    [NAME_JKL] = {gText_DexEmptyString, gText_DexSearchAlphaJKL},
    [NAME_MNO] = {gText_DexEmptyString, gText_DexSearchAlphaMNO},
    [NAME_PQR] = {gText_DexEmptyString, gText_DexSearchAlphaPQR},
    [NAME_STU] = {gText_DexEmptyString, gText_DexSearchAlphaSTU},
    [NAME_VWX] = {gText_DexEmptyString, gText_DexSearchAlphaVWX},
    [NAME_YZ]  = {gText_DexEmptyString, gText_DexSearchAlphaYZ},
    {},
};

static const struct SearchOptionText sDexSearchColorOptions[] =
{
    {gText_DexEmptyString, gText_DexSearchDontSpecify},
    [BODY_COLOR_RED + 1]    = {gText_DexEmptyString, gText_DexSearchColorRed},
    [BODY_COLOR_BLUE + 1]   = {gText_DexEmptyString, gText_DexSearchColorBlue},
    [BODY_COLOR_YELLOW + 1] = {gText_DexEmptyString, gText_DexSearchColorYellow},
    [BODY_COLOR_GREEN + 1]  = {gText_DexEmptyString, gText_DexSearchColorGreen},
    [BODY_COLOR_BLACK + 1]  = {gText_DexEmptyString, gText_DexSearchColorBlack},
    [BODY_COLOR_BROWN + 1]  = {gText_DexEmptyString, gText_DexSearchColorBrown},
    [BODY_COLOR_PURPLE + 1] = {gText_DexEmptyString, gText_DexSearchColorPurple},
    [BODY_COLOR_GRAY + 1]   = {gText_DexEmptyString, gText_DexSearchColorGray},
    [BODY_COLOR_WHITE + 1]  = {gText_DexEmptyString, gText_DexSearchColorWhite},
    [BODY_COLOR_PINK + 1]   = {gText_DexEmptyString, gText_DexSearchColorPink},
    {},
};

static const struct SearchOptionText sDexSearchTypeOptions[NUMBER_OF_MON_TYPES + 1] = // + 2 for "None" and terminator, - 1 for Mystery
{
    {gText_DexEmptyString, gText_DexSearchTypeNone},
    {gText_DexEmptyString, gTypeNames[TYPE_NORMAL]},
    {gText_DexEmptyString, gTypeNames[TYPE_FIGHTING]},
    {gText_DexEmptyString, gTypeNames[TYPE_FLYING]},
    {gText_DexEmptyString, gTypeNames[TYPE_POISON]},
    {gText_DexEmptyString, gTypeNames[TYPE_GROUND]},
    {gText_DexEmptyString, gTypeNames[TYPE_ROCK]},
    {gText_DexEmptyString, gTypeNames[TYPE_BUG]},
    {gText_DexEmptyString, gTypeNames[TYPE_GHOST]},
    {gText_DexEmptyString, gTypeNames[TYPE_STEEL]},
    {gText_DexEmptyString, gTypeNames[TYPE_FIRE]},
    {gText_DexEmptyString, gTypeNames[TYPE_WATER]},
    {gText_DexEmptyString, gTypeNames[TYPE_GRASS]},
    {gText_DexEmptyString, gTypeNames[TYPE_ELECTRIC]},
    {gText_DexEmptyString, gTypeNames[TYPE_PSYCHIC]},
    {gText_DexEmptyString, gTypeNames[TYPE_ICE]},
    {gText_DexEmptyString, gTypeNames[TYPE_DRAGON]},
    {gText_DexEmptyString, gTypeNames[TYPE_DARK]},
    {},
};

static const u8 sPokedexModes[] = {DEX_MODE_HOENN, DEX_MODE_NATIONAL};
static const u8 sOrderOptions[] =
{
    ORDER_NUMERICAL,
    ORDER_ALPHABETICAL,
    ORDER_HEAVIEST,
    ORDER_LIGHTEST,
    ORDER_TALLEST,
    ORDER_SMALLEST,
};

static const u8 sDexSearchTypeIds[NUMBER_OF_MON_TYPES] =
{
    TYPE_NONE,
    TYPE_NORMAL,
    TYPE_FIGHTING,
    TYPE_FLYING,
    TYPE_POISON,
    TYPE_GROUND,
    TYPE_ROCK,
    TYPE_BUG,
    TYPE_GHOST,
    TYPE_STEEL,
    TYPE_FIRE,
    TYPE_WATER,
    TYPE_GRASS,
    TYPE_ELECTRIC,
    TYPE_PSYCHIC,
    TYPE_ICE,
    TYPE_DRAGON,
    TYPE_DARK,
};

// Number pairs are the task data for tracking the cursor pos and scroll offset of each option list
// See task data defines above Task_LoadSearchMenu
static const struct SearchOption sSearchOptions[] =
{
    [SEARCH_NAME]       = {sDexSearchNameOptions,  6,  7, ARRAY_COUNT(sDexSearchNameOptions) - 1},
    [SEARCH_COLOR]      = {sDexSearchColorOptions, 8,  9, ARRAY_COUNT(sDexSearchColorOptions) - 1},
    [SEARCH_TYPE_LEFT]  = {sDexSearchTypeOptions, 10, 11, ARRAY_COUNT(sDexSearchTypeOptions) - 1},
    [SEARCH_TYPE_RIGHT] = {sDexSearchTypeOptions, 12, 13, ARRAY_COUNT(sDexSearchTypeOptions) - 1},
    [SEARCH_ORDER]      = {sDexOrderOptions,       4,  5, ARRAY_COUNT(sDexOrderOptions) - 1},
    [SEARCH_MODE]       = {sDexModeOptions,        2,  3, ARRAY_COUNT(sDexModeOptions) - 1},
};

static const struct BgTemplate sSearchMenu_BgTemplate[] =
{
    {
        .bg = 0,
        .charBaseIndex = 2,
        .mapBaseIndex = 12,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    },
    {
        .bg = 1,
        .charBaseIndex = 0,
        .mapBaseIndex = 13,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    },
    {
        .bg = 2,
        .charBaseIndex = 2,
        .mapBaseIndex = 14,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0
    },
    {
        .bg = 3,
        .charBaseIndex = 0,
        .mapBaseIndex = 15,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 3,
        .baseTile = 0
    }
};

static const struct WindowTemplate sSearchMenu_WindowTemplate[] =
{
    {
        .bg = 2,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 32,
        .height = 20,
        .paletteNum = 0,
        .baseBlock = 0x0001,
    },
    DUMMY_WIN_TEMPLATE
};

// .text

void ResetPokedex(void)
{
    u16 i;

    sLastSelectedPokemon = 0;
    sPokeBallRotation = POKEBALL_ROTATION_TOP;
    gUnusedPokedexU8 = 0;
    gSaveBlock2Ptr->pokedex.mode = DEX_MODE_HOENN;
    gSaveBlock2Ptr->pokedex.order = 0;
    gSaveBlock2Ptr->pokedex.nationalMagic = 0;
    gSaveBlock2Ptr->pokedex.unknown2 = 0;
    gSaveBlock2Ptr->pokedex.unownPersonality = 0;
    gSaveBlock2Ptr->pokedex.spindaPersonality = 0;
    gSaveBlock2Ptr->pokedex.unknown3 = 0;
    DisableNationalPokedex();
    for (i = 0; i < NUM_DEX_FLAG_BYTES; i++)
    {
        gSaveBlock2Ptr->pokedex.owned[i] = 0;
        gSaveBlock2Ptr->pokedex.seen[i] = 0;
        gSaveBlock1Ptr->seen1[i] = 0;
        gSaveBlock1Ptr->seen2[i] = 0;
    }
}

void ResetPokedexScrollPositions(void)
{
    sLastSelectedPokemon = 0;
    sPokeBallRotation = POKEBALL_ROTATION_TOP;
}

static void VBlankCB_Pokedex(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void ResetPokedexView(struct PokedexView *pokedexView)
{
    u16 i;

    for (i = 0; i < NATIONAL_DEX_COUNT; i++)
    {
        pokedexView->pokedexList[i].dexNum = 0xFFFF;
        pokedexView->pokedexList[i].seen = FALSE;
        pokedexView->pokedexList[i].owned = FALSE;
    }
    pokedexView->pokedexList[NATIONAL_DEX_COUNT].dexNum = 0;
    pokedexView->pokedexList[NATIONAL_DEX_COUNT].seen = FALSE;
    pokedexView->pokedexList[NATIONAL_DEX_COUNT].owned = FALSE;
    pokedexView->pokemonListCount = 0;
    pokedexView->selectedPokemon = 0;
    pokedexView->selectedPokemonBackup = 0;
    pokedexView->dexMode = DEX_MODE_HOENN;
    pokedexView->dexModeBackup = DEX_MODE_HOENN;
    pokedexView->dexOrder = ORDER_NUMERICAL;
    pokedexView->dexOrderBackup = ORDER_NUMERICAL;
    pokedexView->seenCount = 0;
    pokedexView->ownCount = 0;
    for (i = 0; i < MAX_MONS_ON_SCREEN; i++)
        pokedexView->monSpriteIds[i] = 0xFFFF;
    pokedexView->pokeBallRotationStep = 0;
    pokedexView->pokeBallRotationBackup = 0;
    pokedexView->pokeBallRotation = 0;
    pokedexView->initialVOffset = 0;
    pokedexView->scrollTimer = 0;
    pokedexView->scrollDirection = 0;
    pokedexView->listVOffset = 0;
    pokedexView->listMovingVOffset = 0;
    pokedexView->scrollMonIncrement = 0;
    pokedexView->maxScrollTimer = 0;
    pokedexView->scrollSpeed = 0;
    for (i = 0; i < ARRAY_COUNT(pokedexView->unkArr1); i++)
        pokedexView->unkArr1[i] = 0;
    pokedexView->currentPage = PAGE_MAIN;
    pokedexView->currentPageBackup = PAGE_MAIN;
    pokedexView->isSearchResults = FALSE;
    pokedexView->selectedScreen = AREA_SCREEN;
    pokedexView->screenSwitchState = 0;
    pokedexView->menuIsOpen = 0;
    pokedexView->menuCursorPos = 0;
    pokedexView->menuY = 0;
    for (i = 0; i < ARRAY_COUNT(pokedexView->unkArr2); i++)
        pokedexView->unkArr2[i] = 0;
    for (i = 0; i < ARRAY_COUNT(pokedexView->unkArr3); i++)
        pokedexView->unkArr3[i] = 0;
}

void CB2_OpenPokedex(void)
{
    switch (gMain.state)
    {
    case 0:
    default:
        SetVBlankCallback(NULL);
        ResetOtherVideoRegisters(0);
        DmaClearLarge16(3, (void *)VRAM, VRAM_SIZE, 0x1000);
        DmaClear32(3, OAM, OAM_SIZE);
        DmaClear16(3, PLTT, PLTT_SIZE);
        gMain.state = 1;
        break;
    case 1:
        ScanlineEffect_Stop();
        ResetTasks();
        ResetSpriteData();
        ResetPaletteFade();
        FreeAllSpritePalettes();
        gReservedSpritePaletteCount = 8;
        ResetAllPicSprites();
        gMain.state++;
        break;
    case 2:
        sPokedexView = AllocZeroed(sizeof(struct PokedexView));
        ResetPokedexView(sPokedexView);
        CreateTask(Task_OpenPokedexMainPage, 0);
        sPokedexView->dexMode = gSaveBlock2Ptr->pokedex.mode;
        if (!IsNationalPokedexEnabled())
            sPokedexView->dexMode = DEX_MODE_HOENN;
        sPokedexView->dexOrder = gSaveBlock2Ptr->pokedex.order;
        sPokedexView->selectedPokemon = sLastSelectedPokemon;
        sPokedexView->pokeBallRotation = sPokeBallRotation;
        sPokedexView->selectedScreen = AREA_SCREEN;
        if (!IsNationalPokedexEnabled())
        {
            sPokedexView->seenCount = GetHoennPokedexCount(FLAG_GET_SEEN);
            sPokedexView->ownCount = GetHoennPokedexCount(FLAG_GET_CAUGHT);
        }
        else
        {
            sPokedexView->seenCount = GetNationalPokedexCount(FLAG_GET_SEEN);
            sPokedexView->ownCount = GetNationalPokedexCount(FLAG_GET_CAUGHT);
        }
        sPokedexView->initialVOffset = 8;
        gMain.state++;
        break;
    case 3:
        EnableInterrupts(1);
        SetVBlankCallback(VBlankCB_Pokedex);
        SetMainCallback2(CB2_Pokedex);
        CreatePokedexList(sPokedexView->dexMode, sPokedexView->dexOrder);
        m4aMPlayVolumeControl(&gMPlayInfo_BGM, TRACKS_ALL, 0x80);
        break;
    }
}

static void CB2_Pokedex(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

void Task_OpenPokedexMainPage(u8 taskId)
{
    sPokedexView->isSearchResults = FALSE;
    if (LoadPokedexListPage(PAGE_MAIN))
        gTasks[taskId].func = Task_HandlePokedexInput;
}

#define tLoadScreenTaskId data[0]

static void Task_HandlePokedexInput(u8 taskId)
{
    SetGpuReg(REG_OFFSET_BG0VOFS, sPokedexView->menuY);

    if (sPokedexView->menuY)
    {
        sPokedexView->menuY -= 8;
    }
    else
    {
        if (JOY_NEW(A_BUTTON) && sPokedexView->pokedexList[sPokedexView->selectedPokemon].seen)
        {
            UpdateSelectedMonSpriteId();
            BeginNormalPaletteFade(~(1 << (gSprites[sPokedexView->selectedMonSpriteId].oam.paletteNum + 16)), 0, 0, 0x10, RGB_BLACK);
            gSprites[sPokedexView->selectedMonSpriteId].callback = SpriteCB_MoveMonForInfoScreen;
            gTasks[taskId].func = Task_OpenInfoScreenAfterMonMovement;
            PlaySE(SE_PIN);
            FreeWindowAndBgBuffers();
        }
        else if (JOY_NEW(START_BUTTON))
        {
            sPokedexView->menuY = 0;
            sPokedexView->menuIsOpen = TRUE;
            sPokedexView->menuCursorPos = 0;
            gTasks[taskId].func = Task_HandlePokedexStartMenuInput;
            PlaySE(SE_SELECT);
        }
        else if (JOY_NEW(SELECT_BUTTON))
        {
            PlaySE(SE_SELECT);
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
            gTasks[taskId].tLoadScreenTaskId = LoadSearchMenu();
            sPokedexView->screenSwitchState = 0;
            sPokedexView->pokeBallRotationBackup = sPokedexView->pokeBallRotation;
            sPokedexView->selectedPokemonBackup = sPokedexView->selectedPokemon;
            sPokedexView->dexModeBackup = sPokedexView->dexMode;
            sPokedexView->dexOrderBackup = sPokedexView->dexOrder;
            gTasks[taskId].func = Task_WaitForExitSearch;
            PlaySE(SE_PC_LOGIN);
            FreeWindowAndBgBuffers();
        }
        else if (JOY_NEW(B_BUTTON))
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
            gTasks[taskId].func = Task_ClosePokedex;
            PlaySE(SE_PC_OFF);
        }
        else
        {
            //Handle D-pad
            sPokedexView->selectedPokemon = TryDoPokedexScroll(sPokedexView->selectedPokemon, 0xE);
            if (sPokedexView->scrollTimer)
                gTasks[taskId].func = Task_WaitForScroll;
        }
    }
}

static void Task_WaitForScroll(u8 taskId)
{
    if (UpdateDexListScroll(sPokedexView->scrollDirection, sPokedexView->scrollMonIncrement, sPokedexView->maxScrollTimer))
        gTasks[taskId].func = Task_HandlePokedexInput;
}

static void Task_HandlePokedexStartMenuInput(u8 taskId)
{
    SetGpuReg(REG_OFFSET_BG0VOFS, sPokedexView->menuY);

    //If menu is not open, slide it up, on screen
    if (sPokedexView->menuY != 80)
    {
        sPokedexView->menuY += 8;
    }
    else
    {
        if (JOY_NEW(A_BUTTON))
        {
            switch (sPokedexView->menuCursorPos)
            {
            case 0: //BACK TO LIST
            default:
                gMain.newKeys |= START_BUTTON;  //Exit menu
                break;
            case 1: //LIST TOP
                sPokedexView->selectedPokemon = 0;
                sPokedexView->pokeBallRotation = POKEBALL_ROTATION_TOP;
                ClearMonSprites();
                CreateMonSpritesAtPos(sPokedexView->selectedPokemon, 0xE);
                gMain.newKeys |= START_BUTTON;  //Exit menu
                break;
            case 2: //LIST BOTTOM
                sPokedexView->selectedPokemon = sPokedexView->pokemonListCount - 1;
                sPokedexView->pokeBallRotation = sPokedexView->pokemonListCount * 16 + POKEBALL_ROTATION_BOTTOM;
                ClearMonSprites();
                CreateMonSpritesAtPos(sPokedexView->selectedPokemon, 0xE);
                gMain.newKeys |= START_BUTTON;  //Exit menu
                break;
            case 3: //CLOSE POKéDEX
                BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
                gTasks[taskId].func = Task_ClosePokedex;
                PlaySE(SE_PC_OFF);
                break;
            }
        }

        //Exit menu when Start or B is pressed
        if (JOY_NEW(START_BUTTON | B_BUTTON))
        {
            sPokedexView->menuIsOpen = FALSE;
            gTasks[taskId].func = Task_HandlePokedexInput;
            PlaySE(SE_SELECT);
        }
        else if (JOY_REPEAT(DPAD_UP) && sPokedexView->menuCursorPos != 0)
        {
            sPokedexView->menuCursorPos--;
            PlaySE(SE_SELECT);
        }
        else if (JOY_REPEAT(DPAD_DOWN) && sPokedexView->menuCursorPos < 3)
        {
            sPokedexView->menuCursorPos++;
            PlaySE(SE_SELECT);
        }
    }
}

// Opening the info screen from list view. Pokémon sprite is moving to its new position, wait for it to arrive
static void Task_OpenInfoScreenAfterMonMovement(u8 taskId)
{
    if (gSprites[sPokedexView->selectedMonSpriteId].x == MON_PAGE_X && gSprites[sPokedexView->selectedMonSpriteId].y == MON_PAGE_Y)
    {
        sPokedexView->currentPageBackup = sPokedexView->currentPage;
        gTasks[taskId].tLoadScreenTaskId = LoadInfoScreen(&sPokedexView->pokedexList[sPokedexView->selectedPokemon], sPokedexView->selectedMonSpriteId);
        gTasks[taskId].func = Task_WaitForExitInfoScreen;
    }
}

static void Task_WaitForExitInfoScreen(u8 taskId)
{
    if (gTasks[gTasks[taskId].tLoadScreenTaskId].isActive)
    {
        // While active, handle scroll input
        if (sPokedexView->currentPage == PAGE_INFO && !IsInfoScreenScrolling(gTasks[taskId].tLoadScreenTaskId) && TryDoInfoScreenScroll())
            StartInfoScreenScroll(&sPokedexView->pokedexList[sPokedexView->selectedPokemon], gTasks[taskId].tLoadScreenTaskId);
    }
    else
    {
        // Exiting, back to list view
        sLastSelectedPokemon = sPokedexView->selectedPokemon;
        sPokeBallRotation = sPokedexView->pokeBallRotation;
        gTasks[taskId].func = Task_OpenPokedexMainPage;
    }
}

static void Task_WaitForExitSearch(u8 taskId)
{
    if (!gTasks[gTasks[taskId].tLoadScreenTaskId].isActive)
    {
        ClearMonSprites();

        // Search produced results
        if (sPokedexView->screenSwitchState != 0)
        {
            sPokedexView->selectedPokemon = 0;
            sPokedexView->pokeBallRotation = POKEBALL_ROTATION_TOP;
            gTasks[taskId].func = Task_OpenSearchResults;
        }
        // Search didn't produce results
        else
        {
            sPokedexView->pokeBallRotation = sPokedexView->pokeBallRotationBackup;
            sPokedexView->selectedPokemon = sPokedexView->selectedPokemonBackup;
            sPokedexView->dexMode = sPokedexView->dexModeBackup;
            if (!IsNationalPokedexEnabled())
                sPokedexView->dexMode = DEX_MODE_HOENN;
            sPokedexView->dexOrder = sPokedexView->dexOrderBackup;
            gTasks[taskId].func = Task_OpenPokedexMainPage;
        }
    }
}

static void Task_ClosePokedex(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        gSaveBlock2Ptr->pokedex.mode = sPokedexView->dexMode;
        if (!IsNationalPokedexEnabled())
            gSaveBlock2Ptr->pokedex.mode = DEX_MODE_HOENN;
        gSaveBlock2Ptr->pokedex.order = sPokedexView->dexOrder;
        ClearMonSprites();
        FreeWindowAndBgBuffers();
        DestroyTask(taskId);
        SetMainCallback2(CB2_ReturnToFieldWithOpenMenu);
        m4aMPlayVolumeControl(&gMPlayInfo_BGM, TRACKS_ALL, 0x100);
        Free(sPokedexView);
    }
}

static void Task_OpenSearchResults(u8 taskId)
{
    sPokedexView->isSearchResults = TRUE;
    if (LoadPokedexListPage(PAGE_SEARCH_RESULTS))
        gTasks[taskId].func = Task_HandleSearchResultsInput;
}

static void Task_HandleSearchResultsInput(u8 taskId)
{
    SetGpuReg(REG_OFFSET_BG0VOFS, sPokedexView->menuY);

    if (sPokedexView->menuY)
    {
        sPokedexView->menuY -= 8;
    }
    else
    {
        if (JOY_NEW(A_BUTTON) && sPokedexView->pokedexList[sPokedexView->selectedPokemon].seen)
        {
            u32 a;

            UpdateSelectedMonSpriteId();
            a = (1 << (gSprites[sPokedexView->selectedMonSpriteId].oam.paletteNum + 16));
            gSprites[sPokedexView->selectedMonSpriteId].callback = SpriteCB_MoveMonForInfoScreen;
            BeginNormalPaletteFade(~a, 0, 0, 0x10, RGB_BLACK);
            gTasks[taskId].func = Task_OpenSearchResultsInfoScreenAfterMonMovement;
            PlaySE(SE_PIN);
            FreeWindowAndBgBuffers();
        }
        else if (JOY_NEW(START_BUTTON))
        {
            sPokedexView->menuY = 0;
            sPokedexView->menuIsOpen = TRUE;
            sPokedexView->menuCursorPos = 0;
            gTasks[taskId].func = Task_HandleSearchResultsStartMenuInput;
            PlaySE(SE_SELECT);
        }
        else if (JOY_NEW(SELECT_BUTTON))
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
            gTasks[taskId].tLoadScreenTaskId = LoadSearchMenu();
            sPokedexView->screenSwitchState = 0;
            gTasks[taskId].func = Task_WaitForExitSearch;
            PlaySE(SE_PC_LOGIN);
            FreeWindowAndBgBuffers();
        }
        else if (JOY_NEW(B_BUTTON))
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
            gTasks[taskId].func = Task_ReturnToPokedexFromSearchResults;
            PlaySE(SE_PC_OFF);
        }
        else
        {
            //Handle D-pad
            sPokedexView->selectedPokemon = TryDoPokedexScroll(sPokedexView->selectedPokemon, 0xE);
            if (sPokedexView->scrollTimer)
                gTasks[taskId].func = Task_WaitForSearchResultsScroll;
        }
    }
}

static void Task_WaitForSearchResultsScroll(u8 taskId)
{
    if (UpdateDexListScroll(sPokedexView->scrollDirection, sPokedexView->scrollMonIncrement, sPokedexView->maxScrollTimer))
        gTasks[taskId].func = Task_HandleSearchResultsInput;
}

static void Task_HandleSearchResultsStartMenuInput(u8 taskId)
{
    SetGpuReg(REG_OFFSET_BG0VOFS, sPokedexView->menuY);

    if (sPokedexView->menuY != 96)
    {
        sPokedexView->menuY += 8;
    }
    else
    {
        if (JOY_NEW(A_BUTTON))
        {
            switch (sPokedexView->menuCursorPos)
            {
            case 0: //BACK TO LIST
            default:
                gMain.newKeys |= START_BUTTON;
                break;
            case 1: //LIST TOP
                sPokedexView->selectedPokemon = 0;
                sPokedexView->pokeBallRotation = POKEBALL_ROTATION_TOP;
                ClearMonSprites();
                CreateMonSpritesAtPos(sPokedexView->selectedPokemon, 0xE);
                gMain.newKeys |= START_BUTTON;
                break;
            case 2: //LIST BOTTOM
                sPokedexView->selectedPokemon = sPokedexView->pokemonListCount - 1;
                sPokedexView->pokeBallRotation = sPokedexView->pokemonListCount * 16 + POKEBALL_ROTATION_BOTTOM;
                ClearMonSprites();
                CreateMonSpritesAtPos(sPokedexView->selectedPokemon, 0xE);
                gMain.newKeys |= START_BUTTON;
                break;
            case 3: //BACK TO POKéDEX
                BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
                gTasks[taskId].func = Task_ReturnToPokedexFromSearchResults;
                PlaySE(SE_TRUCK_DOOR);
                break;
            case 4: //CLOSE POKéDEX
                BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
                gTasks[taskId].func = Task_ClosePokedexFromSearchResultsStartMenu;
                PlaySE(SE_PC_OFF);
                break;
            }
        }

        //Exit menu when Start or B is pressed
        if (JOY_NEW(START_BUTTON | B_BUTTON))
        {
            sPokedexView->menuIsOpen = FALSE;
            gTasks[taskId].func = Task_HandleSearchResultsInput;
            PlaySE(SE_SELECT);
        }
        else if (JOY_REPEAT(DPAD_UP) && sPokedexView->menuCursorPos)
        {
            sPokedexView->menuCursorPos--;
            PlaySE(SE_SELECT);
        }
        else if (JOY_REPEAT(DPAD_DOWN) && sPokedexView->menuCursorPos < 4)
        {
            sPokedexView->menuCursorPos++;
            PlaySE(SE_SELECT);
        }
    }
}

static void Task_OpenSearchResultsInfoScreenAfterMonMovement(u8 taskId)
{
    if (gSprites[sPokedexView->selectedMonSpriteId].x == MON_PAGE_X && gSprites[sPokedexView->selectedMonSpriteId].y == MON_PAGE_Y)
    {
        sPokedexView->currentPageBackup = sPokedexView->currentPage;
        gTasks[taskId].tLoadScreenTaskId = LoadInfoScreen(&sPokedexView->pokedexList[sPokedexView->selectedPokemon], sPokedexView->selectedMonSpriteId);
        sPokedexView->selectedMonSpriteId = -1;
        gTasks[taskId].func = Task_WaitForExitSearchResultsInfoScreen;
    }
}

static void Task_WaitForExitSearchResultsInfoScreen(u8 taskId)
{
    if (gTasks[gTasks[taskId].tLoadScreenTaskId].isActive)
    {
        // While active, handle scroll input
        if (sPokedexView->currentPage == PAGE_INFO && !IsInfoScreenScrolling(gTasks[taskId].tLoadScreenTaskId) && TryDoInfoScreenScroll())
            StartInfoScreenScroll(&sPokedexView->pokedexList[sPokedexView->selectedPokemon], gTasks[taskId].tLoadScreenTaskId);
    }
    else
    {
        // Exiting, back to search results
        gTasks[taskId].func = Task_OpenSearchResults;
    }
}

static void Task_ReturnToPokedexFromSearchResults(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        sPokedexView->pokeBallRotation = sPokedexView->pokeBallRotationBackup;
        sPokedexView->selectedPokemon = sPokedexView->selectedPokemonBackup;
        sPokedexView->dexMode = sPokedexView->dexModeBackup;
        if (!IsNationalPokedexEnabled())
            sPokedexView->dexMode = DEX_MODE_HOENN;
        sPokedexView->dexOrder = sPokedexView->dexOrderBackup;
        gTasks[taskId].func = Task_OpenPokedexMainPage;
        ClearMonSprites();
        FreeWindowAndBgBuffers();
    }
}

static void Task_ClosePokedexFromSearchResultsStartMenu(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        sPokedexView->pokeBallRotation = sPokedexView->pokeBallRotationBackup;
        sPokedexView->selectedPokemon = sPokedexView->selectedPokemonBackup;
        sPokedexView->dexMode = sPokedexView->dexModeBackup;
        if (!IsNationalPokedexEnabled())
            sPokedexView->dexMode = DEX_MODE_HOENN;
        sPokedexView->dexOrder = sPokedexView->dexOrderBackup;
        gTasks[taskId].func = Task_ClosePokedex;
    }
}

#undef tLoadScreenTaskId

// For loading main pokedex page or Pokédex search results
static bool8 LoadPokedexListPage(u8 page)
{
    switch (gMain.state)
    {
    case 0:
    default:
        if (gPaletteFade.active)
            return 0;
        SetVBlankCallback(NULL);
        sPokedexView->currentPage = page;
        ResetOtherVideoRegisters(0);
        SetGpuReg(REG_OFFSET_BG2VOFS, sPokedexView->initialVOffset);
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sPokedex_BgTemplate, ARRAY_COUNT(sPokedex_BgTemplate));
        SetBgTilemapBuffer(3, AllocZeroed(BG_SCREEN_SIZE));
        SetBgTilemapBuffer(2, AllocZeroed(BG_SCREEN_SIZE));
        SetBgTilemapBuffer(1, AllocZeroed(BG_SCREEN_SIZE));
        SetBgTilemapBuffer(0, AllocZeroed(BG_SCREEN_SIZE));
        DecompressAndLoadBgGfxUsingHeap(3, gPokedexMenu_Gfx, 0x2000, 0, 0);
        CopyToBgTilemapBuffer(1, gPokedexList_Tilemap, 0, 0);
        CopyToBgTilemapBuffer(3, gPokedexListUnderlay_Tilemap, 0, 0);
        if (page == PAGE_MAIN)
            CopyToBgTilemapBuffer(0, gPokedexStartMenuMain_Tilemap, 0, 0x280);
        else
            CopyToBgTilemapBuffer(0, gPokedexStartMenuSearchResults_Tilemap, 0, 0x280);
        ResetPaletteFade();
        if (page == PAGE_MAIN)
            sPokedexView->isSearchResults = FALSE;
        else
            sPokedexView->isSearchResults = TRUE;
        LoadPokedexBgPalette(sPokedexView->isSearchResults);
        InitWindows(sPokemonList_WindowTemplate);
        DeactivateAllTextPrinters();
        PutWindowTilemap(0);
        CopyWindowToVram(0, COPYWIN_FULL);
        gMain.state = 1;
        break;
    case 1:
        ResetSpriteData();
        FreeAllSpritePalettes();
        gReservedSpritePaletteCount = 8;
        LoadCompressedSpriteSheet(&sInterfaceSpriteSheet[0]);
        LoadSpritePalettes(sInterfaceSpritePalette);
        CreateInterfaceSprites(page);
        gMain.state++;
        break;
    case 2:
        gMain.state++;
        break;
    case 3:
        if (page == PAGE_MAIN)
            CreatePokedexList(sPokedexView->dexMode, sPokedexView->dexOrder);
        CreateMonSpritesAtPos(sPokedexView->selectedPokemon, 0xE);
        sPokedexView->menuIsOpen = FALSE;
        sPokedexView->menuY = 0;
        CopyBgTilemapBufferToVram(0);
        CopyBgTilemapBufferToVram(1);
        CopyBgTilemapBufferToVram(2);
        CopyBgTilemapBufferToVram(3);
        gMain.state++;
        break;
    case 4:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0x10, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB_Pokedex);
        gMain.state++;
        break;
    case 5:
        SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_ALL | WININ_WIN1_ALL);
        SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_ALL | WINOUT_WINOBJ_BG0 | WINOUT_WINOBJ_BG2 | WINOUT_WINOBJ_BG3 | WINOUT_WINOBJ_OBJ);
        SetGpuReg(REG_OFFSET_WIN0H, 0);
        SetGpuReg(REG_OFFSET_WIN0V, 0);
        SetGpuReg(REG_OFFSET_WIN1H, 0);
        SetGpuReg(REG_OFFSET_WIN1V, 0);
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_BLDALPHA, 0);
        SetGpuReg(REG_OFFSET_BLDY, 0);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON | DISPCNT_OBJWIN_ON);
        ShowBg(0);
        ShowBg(1);
        ShowBg(2);
        ShowBg(3);
        gMain.state++;
        break;
    case 6:
        if (!gPaletteFade.active)
        {
            gMain.state = 0;
            return TRUE;
        }
        break;
    }
    return FALSE;
}

static void LoadPokedexBgPalette(bool8 isSearchResults)
{
    if (isSearchResults == TRUE)
        LoadPalette(gPokedexSearchResults_Pal + 1, BG_PLTT_ID(0) + 1, PLTT_SIZEOF(6 * 16 - 1));
    else if (!IsNationalPokedexEnabled())
        LoadPalette(gPokedexBgHoenn_Pal + 1, BG_PLTT_ID(0) + 1, PLTT_SIZEOF(6 * 16 - 1));
    else
        LoadPalette(gPokedexBgNational_Pal + 1, BG_PLTT_ID(0) + 1, PLTT_SIZEOF(6 * 16 - 1));
    LoadPalette(GetOverworldTextboxPalettePtr(), BG_PLTT_ID(15), PLTT_SIZE_4BPP);
}

static void FreeWindowAndBgBuffers(void)
{
    void *tilemapBuffer;

    FreeAllWindowBuffers();
    tilemapBuffer = GetBgTilemapBuffer(0);
    if (tilemapBuffer)
        Free(tilemapBuffer);
    tilemapBuffer = GetBgTilemapBuffer(1);
    if (tilemapBuffer)
        Free(tilemapBuffer);
    tilemapBuffer = GetBgTilemapBuffer(2);
    if (tilemapBuffer)
        Free(tilemapBuffer);
    tilemapBuffer = GetBgTilemapBuffer(3);
    if (tilemapBuffer)
        Free(tilemapBuffer);
}

static void CreatePokedexList(u8 dexMode, u8 order)
{
    u16 vars[3]; //I have no idea why three regular variables are stored in an array, but whatever.
#define temp_dexCount   vars[0]
#define temp_isHoennDex vars[1]
#define temp_dexNum     vars[2]
    s16 i;

    sPokedexView->pokemonListCount = 0;

    switch (dexMode)
    {
    default:
    case DEX_MODE_HOENN:
        temp_dexCount = HOENN_DEX_COUNT;
        temp_isHoennDex = TRUE;
        break;
    case DEX_MODE_NATIONAL:
        if (IsNationalPokedexEnabled())
        {
            temp_dexCount = NATIONAL_DEX_COUNT;
            temp_isHoennDex = FALSE;
        }
        else
        {
            temp_dexCount = HOENN_DEX_COUNT;
            temp_isHoennDex = TRUE;
        }
        break;
    }

    switch (order)
    {
    case ORDER_NUMERICAL:
        if (temp_isHoennDex)
        {
            for (i = 0; i < temp_dexCount; i++)
            {
                temp_dexNum = HoennToNationalOrder(i + 1);
                sPokedexView->pokedexList[i].dexNum = temp_dexNum;
                sPokedexView->pokedexList[i].seen = GetSetPokedexFlag(temp_dexNum, FLAG_GET_SEEN);
                sPokedexView->pokedexList[i].owned = GetSetPokedexFlag(temp_dexNum, FLAG_GET_CAUGHT);
                if (sPokedexView->pokedexList[i].seen)
                    sPokedexView->pokemonListCount = i + 1;
            }
        }
        else
        {
            s16 r5, r10;
            for (i = 0, r5 = 0, r10 = 0; i < temp_dexCount; i++)
            {
                temp_dexNum = i + 1;
                if (GetSetPokedexFlag(temp_dexNum, FLAG_GET_SEEN))
                    r10 = 1;
                if (r10)
                {
                    sPokedexView->pokedexList[r5].dexNum = temp_dexNum;
                    sPokedexView->pokedexList[r5].seen = GetSetPokedexFlag(temp_dexNum, FLAG_GET_SEEN);
                    sPokedexView->pokedexList[r5].owned = GetSetPokedexFlag(temp_dexNum, FLAG_GET_CAUGHT);
                    if (sPokedexView->pokedexList[r5].seen)
                        sPokedexView->pokemonListCount = r5 + 1;
                    r5++;
                }
            }
        }
        break;
    case ORDER_ALPHABETICAL:
        for (i = 0; i < NUM_SPECIES - 1; i++)
        {
            temp_dexNum = gPokedexOrder_Alphabetical[i];

            if (NationalToHoennOrder(temp_dexNum) <= temp_dexCount && GetSetPokedexFlag(temp_dexNum, FLAG_GET_SEEN))
            {
                sPokedexView->pokedexList[sPokedexView->pokemonListCount].dexNum = temp_dexNum;
                sPokedexView->pokedexList[sPokedexView->pokemonListCount].seen = TRUE;
                sPokedexView->pokedexList[sPokedexView->pokemonListCount].owned = GetSetPokedexFlag(temp_dexNum, FLAG_GET_CAUGHT);
                sPokedexView->pokemonListCount++;
            }
        }
        break;
    case ORDER_HEAVIEST:
        for (i = NATIONAL_DEX_COUNT - 1; i >= 0; i--)
        {
            temp_dexNum = gPokedexOrder_Weight[i];

            if (NationalToHoennOrder(temp_dexNum) <= temp_dexCount && GetSetPokedexFlag(temp_dexNum, FLAG_GET_CAUGHT))
            {
                sPokedexView->pokedexList[sPokedexView->pokemonListCount].dexNum = temp_dexNum;
                sPokedexView->pokedexList[sPokedexView->pokemonListCount].seen = TRUE;
                sPokedexView->pokedexList[sPokedexView->pokemonListCount].owned = TRUE;
                sPokedexView->pokemonListCount++;
            }
        }
        break;
    case ORDER_LIGHTEST:
        for (i = 0; i < NATIONAL_DEX_COUNT; i++)
        {
            temp_dexNum = gPokedexOrder_Weight[i];

            if (NationalToHoennOrder(temp_dexNum) <= temp_dexCount && GetSetPokedexFlag(temp_dexNum, FLAG_GET_CAUGHT))
            {
                sPokedexView->pokedexList[sPokedexView->pokemonListCount].dexNum = temp_dexNum;
                sPokedexView->pokedexList[sPokedexView->pokemonListCount].seen = TRUE;
                sPokedexView->pokedexList[sPokedexView->pokemonListCount].owned = TRUE;
                sPokedexView->pokemonListCount++;
            }
        }
        break;
    case ORDER_TALLEST:
        for (i = NATIONAL_DEX_COUNT - 1; i >= 0; i--)
        {
            temp_dexNum = gPokedexOrder_Height[i];

            if (NationalToHoennOrder(temp_dexNum) <= temp_dexCount && GetSetPokedexFlag(temp_dexNum, FLAG_GET_CAUGHT))
            {
                sPokedexView->pokedexList[sPokedexView->pokemonListCount].dexNum = temp_dexNum;
                sPokedexView->pokedexList[sPokedexView->pokemonListCount].seen = TRUE;
                sPokedexView->pokedexList[sPokedexView->pokemonListCount].owned = TRUE;
                sPokedexView->pokemonListCount++;
            }
        }
        break;
    case ORDER_SMALLEST:
        for (i = 0; i < NATIONAL_DEX_COUNT; i++)
        {
            temp_dexNum = gPokedexOrder_Height[i];

            if (NationalToHoennOrder(temp_dexNum) <= temp_dexCount && GetSetPokedexFlag(temp_dexNum, FLAG_GET_CAUGHT))
            {
                sPokedexView->pokedexList[sPokedexView->pokemonListCount].dexNum = temp_dexNum;
                sPokedexView->pokedexList[sPokedexView->pokemonListCount].seen = TRUE;
                sPokedexView->pokedexList[sPokedexView->pokemonListCount].owned = TRUE;
                sPokedexView->pokemonListCount++;
            }
        }
        break;
    }

    for (i = sPokedexView->pokemonListCount; i < NATIONAL_DEX_COUNT; i++)
    {
        sPokedexView->pokedexList[i].dexNum = 0xFFFF;
        sPokedexView->pokedexList[i].seen = FALSE;
        sPokedexView->pokedexList[i].owned = FALSE;
    }
}

static void PrintMonDexNumAndName(u8 windowId, u8 fontId, const u8 *str, u8 left, u8 top)
{
    u8 color[3];

    color[0] = TEXT_COLOR_TRANSPARENT;
    color[1] = TEXT_DYNAMIC_COLOR_6;
    color[2] = TEXT_COLOR_LIGHT_GRAY;
    AddTextPrinterParameterized4(windowId, fontId, left * 8, (top * 8) + 2, 0, 0, color, TEXT_SKIP_DRAW, str);
}

// u16 ignored is passed but never used
static void CreateMonListEntry(u8 position, u16 b, u16 ignored)
{
    s16 entryNum;
    u16 i;
    u16 vOffset;

    switch (position)
    {
    case 0: // Initial
    default:
        entryNum = b - 5;
        for (i = 0; i <= 10; i++)
        {
            if (entryNum < 0 || entryNum >= NATIONAL_DEX_COUNT || sPokedexView->pokedexList[entryNum].dexNum == 0xFFFF)
            {
                ClearMonListEntry(17, i * 2, ignored);
            }
            else
            {
                ClearMonListEntry(17, i * 2, ignored);
                if (sPokedexView->pokedexList[entryNum].seen)
                {
                    CreateMonDexNum(entryNum, 0x12, i * 2, ignored);
                    CreateCaughtBall(sPokedexView->pokedexList[entryNum].owned, 0x11, i * 2, ignored);
                    CreateMonName(sPokedexView->pokedexList[entryNum].dexNum, 0x17, i * 2);
                }
                else
                {
                    CreateMonDexNum(entryNum, 0x12, i * 2, ignored);
                    CreateCaughtBall(FALSE, 0x11, i * 2, ignored);
                    CreateMonName(0, 0x17, i * 2);
                }
            }
            entryNum++;
        }
        break;
    case 1: // Up
        entryNum = b - 5;
        if (entryNum < 0 || entryNum >= NATIONAL_DEX_COUNT || sPokedexView->pokedexList[entryNum].dexNum == 0xFFFF)
        {
            ClearMonListEntry(17, sPokedexView->listVOffset * 2, ignored);
        }
        else
        {
            ClearMonListEntry(17, sPokedexView->listVOffset * 2, ignored);
            if (sPokedexView->pokedexList[entryNum].seen)
            {
                CreateMonDexNum(entryNum, 18, sPokedexView->listVOffset * 2, ignored);
                CreateCaughtBall(sPokedexView->pokedexList[entryNum].owned, 0x11, sPokedexView->listVOffset * 2, ignored);
                CreateMonName(sPokedexView->pokedexList[entryNum].dexNum, 0x17, sPokedexView->listVOffset * 2);
            }
            else
            {
                CreateMonDexNum(entryNum, 18, sPokedexView->listVOffset * 2, ignored);
                CreateCaughtBall(FALSE, 17, sPokedexView->listVOffset * 2, ignored);
                CreateMonName(0, 0x17, sPokedexView->listVOffset * 2);
            }
        }
        break;
    case 2: // Down
        entryNum = b + 5;
        vOffset = sPokedexView->listVOffset + 10;
        if (vOffset >= LIST_SCROLL_STEP)
            vOffset -= LIST_SCROLL_STEP;
        if (entryNum < 0 || entryNum >= NATIONAL_DEX_COUNT || sPokedexView->pokedexList[entryNum].dexNum == 0xFFFF)
        {
            ClearMonListEntry(17, vOffset * 2, ignored);
        }
        else
        {
            ClearMonListEntry(17, vOffset * 2, ignored);
            if (sPokedexView->pokedexList[entryNum].seen)
            {
                CreateMonDexNum(entryNum, 18, vOffset * 2, ignored);
                CreateCaughtBall(sPokedexView->pokedexList[entryNum].owned, 0x11, vOffset * 2, ignored);
                CreateMonName(sPokedexView->pokedexList[entryNum].dexNum, 0x17, vOffset * 2);
            }
            else
            {
                CreateMonDexNum(entryNum, 18, vOffset * 2, ignored);
                CreateCaughtBall(FALSE, 0x11, vOffset * 2, ignored);
                CreateMonName(0, 0x17, vOffset * 2);
            }
        }
        break;
    }
    CopyWindowToVram(0, COPYWIN_GFX);
}

static void CreateMonDexNum(u16 entryNum, u8 left, u8 top, u16 unused)
{
    u8 text[6];
    u16 dexNum;

    memcpy(text, sText_No000, ARRAY_COUNT(text));
    dexNum = sPokedexView->pokedexList[entryNum].dexNum;
    if (sPokedexView->dexMode == DEX_MODE_HOENN)
        dexNum = NationalToHoennOrder(dexNum);
    text[2] = CHAR_0 + dexNum / 100;
    text[3] = CHAR_0 + (dexNum % 100) / 10;
    text[4] = CHAR_0 + (dexNum % 100) % 10;
    PrintMonDexNumAndName(0, FONT_NORMAL, text, left, top);
}

static void CreateCaughtBall(bool16 owned, u8 x, u8 y, u16 unused)
{
    if (owned)
        BlitBitmapToWindow(0, sCaughtBall_Gfx, x * 8, y * 8, 8, 16);
    else
        FillWindowPixelRect(0, PIXEL_FILL(0), x * 8, y * 8, 8, 16);
}

__attribute__((naked)) static u8 CreateMonName(u16 num, u8 left, u8 top)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, r8\n\t"
        "	push {r7}\n\t"
        "	sub sp, #0x10\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r5, r0, #0x10\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	lsrs r1, r1, #0x18\n\t"
        "	mov r8, r1\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	lsrs r7, r2, #0x18\n\t"
        "	movs r4, #0\n\t"
        "	movs r1, #0\n\t"
        "_080BC992:\n\t"
        "	mov r0, sp\n\t"
        "	adds r0, r0, r4\n\t"
        "	adds r0, #4\n\t"
        "	strb r1, [r0]\n\t"
        "	adds r0, r4, #1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r4, r0, #0x18\n\t"
        "	cmp r4, #4\n\t"
        "	bls _080BC992\n\t"
        "	add r0, sp, #4\n\t"
        "	movs r1, #0xff\n\t"
        "	strb r1, [r0, #5]\n\t"
        "	adds r0, r5, #0\n\t"
        "	bl NationalPokedexNumToSpecies\n\t"
        "	adds r5, r0, #0\n\t"
        "	cmp r5, #0\n\t"
        "	beq _080BC9F8\n\t"
        "	movs r4, #0\n\t"
        "	ldr r1, _080BC9F4\n\t"
        "	lsls r3, r5, #1\n\t"
        "	adds r0, r3, r5\n\t"
        "	lsls r0, r0, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, #0xff\n\t"
        "	beq _080BCA0E\n\t"
        "	adds r6, r1, #0\n\t"
        "_080BC9CA:\n\t"
        "	mov r2, sp\n\t"
        "	adds r2, r2, r4\n\t"
        "	adds r2, #4\n\t"
        "	adds r1, r3, r5\n\t"
        "	lsls r1, r1, #1\n\t"
        "	adds r0, r4, r1\n\t"
        "	adds r0, r0, r6\n\t"
        "	ldrb r0, [r0]\n\t"
        "	strb r0, [r2]\n\t"
        "	adds r0, r4, #1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r4, r0, #0x18\n\t"
        "	adds r1, r4, r1\n\t"
        "	adds r1, r1, r6\n\t"
        "	ldrb r0, [r1]\n\t"
        "	cmp r0, #0xff\n\t"
        "	beq _080BCA0E\n\t"
        "	cmp r4, #9\n\t"
        "	bls _080BC9CA\n\t"
        "	b _080BCA0E\n\t"
        "	.align 2, 0\n\t"
        "_080BC9F4: .4byte gSpeciesNames\n\t"
        "_080BC9F8:\n\t"
        "	movs r4, #0\n\t"
        "	movs r1, #0xae\n\t"
        "_080BC9FC:\n\t"
        "	mov r0, sp\n\t"
        "	adds r0, r0, r4\n\t"
        "	adds r0, #4\n\t"
        "	strb r1, [r0]\n\t"
        "	adds r0, r4, #1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r4, r0, #0x18\n\t"
        "	cmp r4, #4\n\t"
        "	bls _080BC9FC\n\t"
        "_080BCA0E:\n\t"
        "	str r7, [sp]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	add r2, sp, #4\n\t"
        "	mov r3, r8\n\t"
        "	bl PrintMonDexNumAndName\n\t"
        "	adds r0, r4, #0\n\t"
        "	add sp, #0x10\n\t"
        "	pop {r3}\n\t"
        "	mov r8, r3\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

static void ClearMonListEntry(u8 x, u8 y, u16 unused)
{
    FillWindowPixelRect(0, PIXEL_FILL(0), x * 8, y * 8, 0x60, 16);
}

// u16 ignored is passed but never used
static void CreateMonSpritesAtPos(u16 selectedMon, u16 ignored)
{
    u8 i;
    u16 dexNum;
    u8 spriteId;

    gPaletteFade.bufferTransferDisabled = TRUE;

    for (i = 0; i < MAX_MONS_ON_SCREEN; i++)
        sPokedexView->monSpriteIds[i] = 0xFFFF;
    sPokedexView->selectedMonSpriteId = 0xFFFF;

    // Create top mon sprite
    dexNum = GetPokemonSpriteToDisplay(selectedMon - 1);
    if (dexNum != 0xFFFF)
    {
        spriteId = CreatePokedexMonSprite(dexNum, 0x60, 0x50);
        gSprites[spriteId].callback = SpriteCB_PokedexListMonSprite;
        gSprites[spriteId].data[5] = -32;
    }

    // Create mid mon sprite
    dexNum = GetPokemonSpriteToDisplay(selectedMon);
    if (dexNum != 0xFFFF)
    {
        spriteId = CreatePokedexMonSprite(dexNum, 0x60, 0x50);
        gSprites[spriteId].callback = SpriteCB_PokedexListMonSprite;
        gSprites[spriteId].data[5] = 0;
    }

    // Create bottom mon sprite
    dexNum = GetPokemonSpriteToDisplay(selectedMon + 1);
    if (dexNum != 0xFFFF)
    {
        spriteId = CreatePokedexMonSprite(dexNum, 0x60, 0x50);
        gSprites[spriteId].callback = SpriteCB_PokedexListMonSprite;
        gSprites[spriteId].data[5] = 32;
    }

    CreateMonListEntry(0, selectedMon, ignored);
    SetGpuReg(REG_OFFSET_BG2VOFS, sPokedexView->initialVOffset);

    sPokedexView->listVOffset = 0;
    sPokedexView->listMovingVOffset = 0;

    gPaletteFade.bufferTransferDisabled = FALSE;
}

static bool8 UpdateDexListScroll(u8 direction, u8 monMoveIncrement, u8 scrollTimerMax)
{
    u16 i;
    u8 step;

    if (sPokedexView->scrollTimer)
    {
        sPokedexView->scrollTimer--;
        switch (direction)
        {
        case 1: // Up
            for (i = 0; i < MAX_MONS_ON_SCREEN; i++)
            {
                if (sPokedexView->monSpriteIds[i] != 0xFFFF)
                    gSprites[sPokedexView->monSpriteIds[i]].data[5] += monMoveIncrement;
            }
            step = LIST_SCROLL_STEP * (scrollTimerMax - sPokedexView->scrollTimer) / scrollTimerMax;
            SetGpuReg(REG_OFFSET_BG2VOFS, sPokedexView->initialVOffset + sPokedexView->listMovingVOffset * LIST_SCROLL_STEP - step);
            sPokedexView->pokeBallRotation -= sPokedexView->pokeBallRotationStep;
            break;
        case 2: // Down
            for (i = 0; i < MAX_MONS_ON_SCREEN; i++)
            {
                if (sPokedexView->monSpriteIds[i] != 0xFFFF)
                    gSprites[sPokedexView->monSpriteIds[i]].data[5] -= monMoveIncrement;
            }
            step = LIST_SCROLL_STEP * (scrollTimerMax - sPokedexView->scrollTimer) / scrollTimerMax;
            SetGpuReg(REG_OFFSET_BG2VOFS, sPokedexView->initialVOffset + sPokedexView->listMovingVOffset * LIST_SCROLL_STEP + step);
            sPokedexView->pokeBallRotation += sPokedexView->pokeBallRotationStep;
            break;
        }
        return FALSE;
    }
    else
    {
        SetGpuReg(REG_OFFSET_BG2VOFS, sPokedexView->initialVOffset + sPokedexView->listVOffset * LIST_SCROLL_STEP);
        return TRUE;
    }
}

static void CreateScrollingPokemonSprite(u8 direction, u16 selectedMon)
{
    u16 dexNum;
    u8 spriteId;

    sPokedexView->listMovingVOffset = sPokedexView->listVOffset;
    switch (direction)
    {
    case 1: // up
        dexNum = GetPokemonSpriteToDisplay(selectedMon - 1);
        if (dexNum != 0xFFFF)
        {
            spriteId = CreatePokedexMonSprite(dexNum, 0x60, 0x50);
            gSprites[spriteId].callback = SpriteCB_PokedexListMonSprite;
            gSprites[spriteId].data[5] = -64;
        }
        if (sPokedexView->listVOffset > 0)
            sPokedexView->listVOffset--;
        else
            sPokedexView->listVOffset = LIST_SCROLL_STEP - 1;
        break;
    case 2: // down
        dexNum = GetPokemonSpriteToDisplay(selectedMon + 1);
        if (dexNum != 0xFFFF)
        {
            spriteId = CreatePokedexMonSprite(dexNum, 0x60, 0x50);
            gSprites[spriteId].callback = SpriteCB_PokedexListMonSprite;
            gSprites[spriteId].data[5] = 64;
        }
        if (sPokedexView->listVOffset < LIST_SCROLL_STEP - 1)
            sPokedexView->listVOffset++;
        else
            sPokedexView->listVOffset = 0;
        break;
    }
}

// u16 ignored is passed but never used
static u16 TryDoPokedexScroll(u16 selectedMon, u16 ignored)
{
    u8 scrollTimer;
    u8 scrollMonIncrement;
    u8 i;
    u16 startingPos;
    u8 scrollDir = 0;

    if (JOY_HELD(DPAD_UP) && (selectedMon > 0))
    {
        scrollDir = 1;
        selectedMon = GetNextPosition(1, selectedMon, 0, sPokedexView->pokemonListCount - 1);
        CreateScrollingPokemonSprite(1, selectedMon);
        CreateMonListEntry(1, selectedMon, ignored);
        PlaySE(SE_DEX_SCROLL);
    }
    else if (JOY_HELD(DPAD_DOWN) && (selectedMon < sPokedexView->pokemonListCount - 1))
    {
        scrollDir = 2;
        selectedMon = GetNextPosition(0, selectedMon, 0, sPokedexView->pokemonListCount - 1);
        CreateScrollingPokemonSprite(2, selectedMon);
        CreateMonListEntry(2, selectedMon, ignored);
        PlaySE(SE_DEX_SCROLL);
    }
    else if (JOY_NEW(DPAD_LEFT) && (selectedMon > 0))
    {
        startingPos = selectedMon;

        for (i = 0; i < 7; i++)
            selectedMon = GetNextPosition(1, selectedMon, 0, sPokedexView->pokemonListCount - 1);
        sPokedexView->pokeBallRotation += 16 * (selectedMon - startingPos);
        ClearMonSprites();
        CreateMonSpritesAtPos(selectedMon, 0xE);
        PlaySE(SE_DEX_PAGE);
    }
    else if (JOY_NEW(DPAD_RIGHT) && (selectedMon < sPokedexView->pokemonListCount - 1))
    {
        startingPos = selectedMon;
        for (i = 0; i < 7; i++)
            selectedMon = GetNextPosition(0, selectedMon, 0, sPokedexView->pokemonListCount - 1);
        sPokedexView->pokeBallRotation += 16 * (selectedMon - startingPos);
        ClearMonSprites();
        CreateMonSpritesAtPos(selectedMon, 0xE);
        PlaySE(SE_DEX_PAGE);
    }

    if (scrollDir == 0)
    {
        // Left/right input just snaps up/down, no scrolling
        sPokedexView->scrollSpeed = 0;
        return selectedMon;
    }

    scrollMonIncrement = sScrollMonIncrements[sPokedexView->scrollSpeed / 4];
    scrollTimer = sScrollTimers[sPokedexView->scrollSpeed / 4];
    sPokedexView->scrollTimer = scrollTimer;
    sPokedexView->maxScrollTimer = scrollTimer;
    sPokedexView->scrollMonIncrement = scrollMonIncrement;
    sPokedexView->scrollDirection = scrollDir;
    sPokedexView->pokeBallRotationStep = scrollMonIncrement / 2;
    UpdateDexListScroll(sPokedexView->scrollDirection, sPokedexView->scrollMonIncrement, sPokedexView->maxScrollTimer);
    if (sPokedexView->scrollSpeed < 12)
        sPokedexView->scrollSpeed++;
    return selectedMon;
}

static void UpdateSelectedMonSpriteId(void)
{
    u16 i;

    for (i = 0; i < MAX_MONS_ON_SCREEN; i++)
    {
        u16 spriteId = sPokedexView->monSpriteIds[i];

        if (gSprites[spriteId].x2 == 0 && gSprites[spriteId].y2 == 0 && spriteId != 0xFFFF)
            sPokedexView->selectedMonSpriteId = spriteId;
    }
}

static bool8 TryDoInfoScreenScroll(void)
{
    u16 nextPokemon;
    u16 selectedPokemon = sPokedexView->selectedPokemon;

    if (JOY_NEW(DPAD_UP) && selectedPokemon)
    {
        nextPokemon = selectedPokemon;
        while (nextPokemon != 0)
        {
            nextPokemon = GetNextPosition(1, nextPokemon, 0, sPokedexView->pokemonListCount - 1);

            if (sPokedexView->pokedexList[nextPokemon].seen)
            {
                selectedPokemon = nextPokemon;
                break;
            }
        }

        if (sPokedexView->selectedPokemon == selectedPokemon)
        {
            return FALSE;
        }
        else
        {
            sPokedexView->selectedPokemon = selectedPokemon;
            sPokedexView->pokeBallRotation -= 16;
            return TRUE;
        }
    }
    else if (JOY_NEW(DPAD_DOWN) && selectedPokemon < sPokedexView->pokemonListCount - 1)
    {
        nextPokemon = selectedPokemon;
        while (nextPokemon < sPokedexView->pokemonListCount - 1)
        {
            nextPokemon = GetNextPosition(0, nextPokemon, 0, sPokedexView->pokemonListCount - 1);

            if (sPokedexView->pokedexList[nextPokemon].seen)
            {
                selectedPokemon = nextPokemon;
                break;
            }
        }

        if (sPokedexView->selectedPokemon == selectedPokemon)
        {
            return FALSE;
        }
        else
        {
            sPokedexView->selectedPokemon = selectedPokemon;
            sPokedexView->pokeBallRotation += 16;
            return TRUE;
        }
    }
    return FALSE;
}

static u8 ClearMonSprites(void)
{
    u16 i;

    for (i = 0; i < MAX_MONS_ON_SCREEN; i++)
    {
        if (sPokedexView->monSpriteIds[i] != 0xFFFF)
        {
            FreeAndDestroyMonPicSprite(sPokedexView->monSpriteIds[i]);
            sPokedexView->monSpriteIds[i] = 0xFFFF;
        }
    }
    return FALSE;
}

static u16 GetPokemonSpriteToDisplay(u16 species)
{
    if (species >= NATIONAL_DEX_COUNT || sPokedexView->pokedexList[species].dexNum == 0xFFFF)
        return 0xFFFF;
    else if (sPokedexView->pokedexList[species].seen)
        return sPokedexView->pokedexList[species].dexNum;
    else
        return 0;
}

static u32 CreatePokedexMonSprite(u16 num, s16 x, s16 y)
{
    u8 i;

    for (i = 0; i < MAX_MONS_ON_SCREEN; i++)
    {
        if (sPokedexView->monSpriteIds[i] == 0xFFFF)
        {
            u8 spriteId = CreateMonSpriteFromNationalDexNumber(num, x, y, i);

            gSprites[spriteId].oam.affineMode = ST_OAM_AFFINE_NORMAL;
            gSprites[spriteId].oam.priority = 3;
            gSprites[spriteId].data[0] = 0;
            gSprites[spriteId].data[1] = i;
            gSprites[spriteId].data[2] = NationalPokedexNumToSpecies(num);
            sPokedexView->monSpriteIds[i] = spriteId;
            return spriteId;
        }
    }
    return 0xFFFF;
}

#define sIsDownArrow data[1]

static void CreateInterfaceSprites(u8 page)
{
    u8 spriteId;
    u16 digitNum;

    // Scroll arrows
    spriteId = CreateSprite(&sScrollArrowSpriteTemplate, 184, 4, 0);
    gSprites[spriteId].sIsDownArrow = FALSE;
    spriteId = CreateSprite(&sScrollArrowSpriteTemplate, 184, DISPLAY_HEIGHT - 4, 0);
    gSprites[spriteId].sIsDownArrow = TRUE;
    gSprites[spriteId].vFlip = TRUE;

    CreateSprite(&sScrollBarSpriteTemplate, 228, 20, 0);
    // Start button
    CreateSprite(&sInterfaceTextSpriteTemplate, 16, 120, 0);
    // Menu text
    spriteId = CreateSprite(&sInterfaceTextSpriteTemplate, 48, 120, 0);
    StartSpriteAnim(&gSprites[spriteId], 3);
    // Select button
    spriteId = CreateSprite(&sInterfaceTextSpriteTemplate, 16, DISPLAY_HEIGHT - 16, 0);
    StartSpriteAnim(&gSprites[spriteId], 2);
    gSprites[spriteId].data[2] = 0x80;
    // Search text
    spriteId = CreateSprite(&sInterfaceTextSpriteTemplate, 48, DISPLAY_HEIGHT - 16, 0);
    StartSpriteAnim(&gSprites[spriteId], 1);

    spriteId = CreateSprite(&sRotatingPokeBallSpriteTemplate, 0, DISPLAY_HEIGHT / 2, 2);
    gSprites[spriteId].oam.affineMode = ST_OAM_AFFINE_NORMAL;
    gSprites[spriteId].oam.matrixNum = 30;
    gSprites[spriteId].data[0] = 30;
    gSprites[spriteId].data[1] = 0;

    spriteId = CreateSprite(&sRotatingPokeBallSpriteTemplate, 0, DISPLAY_HEIGHT / 2, 2);
    gSprites[spriteId].oam.affineMode = ST_OAM_AFFINE_NORMAL;
    gSprites[spriteId].oam.matrixNum = 31;
    gSprites[spriteId].data[0] = 31;
    gSprites[spriteId].data[1] = 128;

    if (page == PAGE_MAIN)
    {
        bool32 drawNextDigit;

        if (!IsNationalPokedexEnabled())
        {
            // Seen text
            CreateSprite(&sSeenOwnTextSpriteTemplate, 32, 40, 1);
            // Own text
            spriteId = CreateSprite(&sSeenOwnTextSpriteTemplate, 32, 72, 1);
            StartSpriteAnim(&gSprites[spriteId], 1);

            // Seen value - 100s
            drawNextDigit = FALSE;
            spriteId = CreateSprite(&sHoennDexSeenOwnNumberSpriteTemplate, 24, 48, 1);
            digitNum = sPokedexView->seenCount / 100;
            StartSpriteAnim(&gSprites[spriteId], digitNum);
            if (digitNum != 0)
                drawNextDigit = TRUE;
            else
                gSprites[spriteId].invisible = TRUE;

            // Seen value - 10s
            spriteId = CreateSprite(&sHoennDexSeenOwnNumberSpriteTemplate, 32, 48, 1);
            digitNum = (sPokedexView->seenCount % 100) / 10;
            if (digitNum != 0 || drawNextDigit)
                StartSpriteAnim(&gSprites[spriteId], digitNum);
            else
                gSprites[spriteId].invisible = TRUE;

            // Seen value - 1s
            spriteId = CreateSprite(&sHoennDexSeenOwnNumberSpriteTemplate, 40, 48, 1);
            digitNum = (sPokedexView->seenCount % 100) % 10;
            StartSpriteAnim(&gSprites[spriteId], digitNum);

            // Owned value - 100s
            drawNextDigit = FALSE;
            spriteId = CreateSprite(&sHoennDexSeenOwnNumberSpriteTemplate, 24, 80, 1);
            digitNum = sPokedexView->ownCount / 100;
            StartSpriteAnim(&gSprites[spriteId], digitNum);
            if (digitNum != 0)
                drawNextDigit = TRUE;
            else
                gSprites[spriteId].invisible = TRUE;

            // Owned value - 10s
            spriteId = CreateSprite(&sHoennDexSeenOwnNumberSpriteTemplate, 32, 80, 1);
            digitNum = (sPokedexView->ownCount % 100) / 10;
            if (digitNum != 0 || drawNextDigit)
                StartSpriteAnim(&gSprites[spriteId], digitNum);
            else
                gSprites[spriteId].invisible = TRUE;

            // Owned value - 1s
            spriteId = CreateSprite(&sHoennDexSeenOwnNumberSpriteTemplate, 40, 80, 1);
            digitNum = (sPokedexView->ownCount % 100) % 10;
            StartSpriteAnim(&gSprites[spriteId], digitNum);
        }
        else
        {
            u16 seenOwnedCount;

            // Seen text
            CreateSprite(&sSeenOwnTextSpriteTemplate, 32, 40, 1);
            // Own text
            spriteId = CreateSprite(&sSeenOwnTextSpriteTemplate, 32, 76, 1);
            StartSpriteAnim(&gSprites[spriteId], 1);

            // Hoenn text (seen)
            CreateSprite(&sHoennNationalTextSpriteTemplate, 17, 45, 1);

            // National text (seen)
            spriteId = CreateSprite(&sHoennNationalTextSpriteTemplate, 17, 55, 1);
            StartSpriteAnim(&gSprites[spriteId], 1);

            // Hoenn text (own)
            CreateSprite(&sHoennNationalTextSpriteTemplate, 17, 81, 1);

            // National text (own)
            spriteId = CreateSprite(&sHoennNationalTextSpriteTemplate, 17, 91, 1);
            StartSpriteAnim(&gSprites[spriteId], 1);

            // Hoenn seen value - 100s
            seenOwnedCount = GetHoennPokedexCount(FLAG_GET_SEEN);
            drawNextDigit = FALSE;
            spriteId = CreateSprite(&sNationalDexSeenOwnNumberSpriteTemplate, 40, 45, 1);
            digitNum = seenOwnedCount / 100;
            StartSpriteAnim(&gSprites[spriteId], digitNum);
            if (digitNum != 0)
                drawNextDigit = TRUE;
            else
                gSprites[spriteId].invisible = TRUE;

            // Hoenn seen value - 10s
            spriteId = CreateSprite(&sNationalDexSeenOwnNumberSpriteTemplate, 48, 45, 1);
            digitNum = (seenOwnedCount % 100) / 10;
            if (digitNum != 0 || drawNextDigit)
                StartSpriteAnim(&gSprites[spriteId], digitNum);
            else
                gSprites[spriteId].invisible = TRUE;

            // Hoenn seen value - 1s
            spriteId = CreateSprite(&sNationalDexSeenOwnNumberSpriteTemplate, 56, 45, 1);
            digitNum = (seenOwnedCount % 100) % 10;
            StartSpriteAnim(&gSprites[spriteId], digitNum);

            // National seen value - 100s
            drawNextDigit = FALSE;
            spriteId = CreateSprite(&sNationalDexSeenOwnNumberSpriteTemplate, 40, 55, 1);
            digitNum = sPokedexView->seenCount / 100;
            StartSpriteAnim(&gSprites[spriteId], digitNum);
            if (digitNum != 0)
                drawNextDigit = TRUE;
            else
                gSprites[spriteId].invisible = TRUE;

            // National seen value - 10s
            spriteId = CreateSprite(&sNationalDexSeenOwnNumberSpriteTemplate, 48, 55, 1);
            digitNum = (sPokedexView->seenCount % 100) / 10;
            if (digitNum != 0 || drawNextDigit)
                StartSpriteAnim(&gSprites[spriteId], digitNum);
            else
                gSprites[spriteId].invisible = TRUE;

            // National seen value - 1s
            spriteId = CreateSprite(&sNationalDexSeenOwnNumberSpriteTemplate, 56, 55, 1);
            digitNum = (sPokedexView->seenCount % 100) % 10;
            StartSpriteAnim(&gSprites[spriteId], digitNum);

            seenOwnedCount = GetHoennPokedexCount(FLAG_GET_CAUGHT);

            // Hoenn owned value - 100s
            drawNextDigit = FALSE;
            spriteId = CreateSprite(&sNationalDexSeenOwnNumberSpriteTemplate, 40, 81, 1);
            digitNum = seenOwnedCount / 100;
            StartSpriteAnim(&gSprites[spriteId], digitNum);
            if (digitNum != 0)
                drawNextDigit = TRUE;
            else
                gSprites[spriteId].invisible = TRUE;

            // Hoenn owned value - 10s
            spriteId = CreateSprite(&sNationalDexSeenOwnNumberSpriteTemplate, 48, 81, 1);
            digitNum = (seenOwnedCount % 100) / 10;
            if (digitNum != 0 || drawNextDigit)
                StartSpriteAnim(&gSprites[spriteId], digitNum);
            else
                gSprites[spriteId].invisible = TRUE;

            // Hoenn owned value - 1s
            spriteId = CreateSprite(&sNationalDexSeenOwnNumberSpriteTemplate, 56, 81, 1);
            digitNum = (seenOwnedCount % 100) % 10;
            StartSpriteAnim(&gSprites[spriteId], digitNum);

            // National owned value - 100s
            drawNextDigit = FALSE;
            spriteId = CreateSprite(&sNationalDexSeenOwnNumberSpriteTemplate, 40, 91, 1);
            digitNum = sPokedexView->ownCount / 100;
            StartSpriteAnim(&gSprites[spriteId], digitNum);
            if (digitNum != 0)
                drawNextDigit = TRUE;
            else
                gSprites[spriteId].invisible = TRUE;

            // National owned value  - 10s
            spriteId = CreateSprite(&sNationalDexSeenOwnNumberSpriteTemplate, 48, 91, 1);
            digitNum = (sPokedexView->ownCount % 100) / 10;
            if (digitNum != 0 || drawNextDigit)
                StartSpriteAnim(&gSprites[spriteId], digitNum);
            else
                gSprites[spriteId].invisible = TRUE;

            // National owned value - 1s
            spriteId = CreateSprite(&sNationalDexSeenOwnNumberSpriteTemplate, 56, 91, 1);
            digitNum = (sPokedexView->ownCount % 100) % 10;
            StartSpriteAnim(&gSprites[spriteId], digitNum);
        }
        spriteId = CreateSprite(&sDexListStartMenuCursorSpriteTemplate, 144, 96, 1);
        gSprites[spriteId].invisible = TRUE;
    }
    else // PAGE_SEARCH_RESULTS
    {
        spriteId = CreateSprite(&sDexListStartMenuCursorSpriteTemplate, 144, 80, 1);
        gSprites[spriteId].invisible = TRUE;
    }
}

static void SpriteCB_EndMoveMonForInfoScreen(struct Sprite *sprite)
{
    // Once mon is done moving there's nothing left to do
}

static void SpriteCB_SeenOwnInfo(struct Sprite *sprite)
{
    if (sPokedexView->currentPage != PAGE_MAIN)
        DestroySprite(sprite);
}

void SpriteCB_MoveMonForInfoScreen(struct Sprite *sprite)
{
    sprite->oam.priority = 0;
    sprite->oam.affineMode = ST_OAM_AFFINE_OFF;
    sprite->x2 = 0;
    sprite->y2 = 0;
    if (sprite->x != MON_PAGE_X || sprite->y != MON_PAGE_Y)
    {
        if (sprite->x > MON_PAGE_X)
            sprite->x--;
        if (sprite->x < MON_PAGE_X)
            sprite->x++;

        if (sprite->y > MON_PAGE_Y)
            sprite->y--;
        if (sprite->y < MON_PAGE_Y)
            sprite->y++;
    }
    else
    {
        sprite->callback = SpriteCB_EndMoveMonForInfoScreen;
    }
}

static void SpriteCB_PokedexListMonSprite(struct Sprite *sprite)
{
    u8 monId = sprite->data[1];

    if (sPokedexView->currentPage != PAGE_MAIN && sPokedexView->currentPage != PAGE_SEARCH_RESULTS)
    {
        FreeAndDestroyMonPicSprite(sPokedexView->monSpriteIds[monId]);
        sPokedexView->monSpriteIds[monId] = 0xFFFF;
    }
    else
    {
        u32 var;
        sprite->y2 = gSineTable[(u8)sprite->data[5]] * 76 / 256;
        var = SAFE_DIV(0x10000, gSineTable[sprite->data[5] + 64]);
        if (var > 0xFFFF)
            var = 0xFFFF;
        SetOamMatrix(sprite->data[1] + 1, 0x100, 0, 0, var);
        sprite->oam.matrixNum = monId + 1;

        if (sprite->data[5] > -64 && sprite->data[5] < 64)
        {
            sprite->invisible = FALSE;
            sprite->data[0] = 1;
        }
        else
        {
            sprite->invisible = TRUE;
        }

        if ((sprite->data[5] <= -64 || sprite->data[5] >= 64) && sprite->data[0] != 0)
        {
            FreeAndDestroyMonPicSprite(sPokedexView->monSpriteIds[monId]);
            sPokedexView->monSpriteIds[monId] = 0xFFFF;
        }
    }
}

static void SpriteCB_Scrollbar(struct Sprite *sprite)
{
    if (sPokedexView->currentPage != PAGE_MAIN && sPokedexView->currentPage != PAGE_SEARCH_RESULTS)
        DestroySprite(sprite);
    else
        sprite->y2 = sPokedexView->selectedPokemon * 120 / (sPokedexView->pokemonListCount - 1);
}

static void SpriteCB_ScrollArrow(struct Sprite *sprite)
{
    if (sPokedexView->currentPage != PAGE_MAIN && sPokedexView->currentPage != PAGE_SEARCH_RESULTS)
    {
        DestroySprite(sprite);
    }
    else
    {
        u8 r0;

        if (sprite->sIsDownArrow)
        {
            if (sPokedexView->selectedPokemon == sPokedexView->pokemonListCount - 1)
                sprite->invisible = TRUE;
            else
                sprite->invisible = FALSE;
            r0 = sprite->data[2];
        }
        else
        {
            if (sPokedexView->selectedPokemon == 0)
                sprite->invisible = TRUE;
            else
                sprite->invisible = FALSE;
            r0 = sprite->data[2] - 128;
        }
        sprite->y2 = gSineTable[r0] / 64;
        sprite->data[2] = sprite->data[2] + 8;
        if (sPokedexView->menuIsOpen == FALSE && sPokedexView->menuY == 0 && sprite->invisible == FALSE)
            sprite->invisible = FALSE;
        else
            sprite->invisible = TRUE;
    }
}

static void SpriteCB_DexListInterfaceText(struct Sprite *sprite)
{
    if (sPokedexView->currentPage != PAGE_MAIN && sPokedexView->currentPage != PAGE_SEARCH_RESULTS)
        DestroySprite(sprite);
}

static void SpriteCB_RotatingPokeBall(struct Sprite *sprite)
{
    if (sPokedexView->currentPage != PAGE_MAIN && sPokedexView->currentPage != PAGE_SEARCH_RESULTS)
    {
        DestroySprite(sprite);
    }
    else
    {
        u8 val;
        s16 r3;
        s16 r0;

        val = sPokedexView->pokeBallRotation + sprite->data[1];
        r3 = gSineTable[val];
        r0 = gSineTable[val + 64];
        SetOamMatrix(sprite->data[0], r0, r3, -r3, r0);

        val = sPokedexView->pokeBallRotation + (sprite->data[1] + 64);
        r3 = gSineTable[val];
        r0 = gSineTable[val + 64];
        sprite->x2 = r0 * 40 / 256;
        sprite->y2 = r3 * 40 / 256;
    }
}

static void SpriteCB_DexListStartMenuCursor(struct Sprite *sprite)
{
    if (sPokedexView->currentPage != PAGE_MAIN && sPokedexView->currentPage != PAGE_SEARCH_RESULTS)
    {
        DestroySprite(sprite);
    }
    else
    {
        u16 r1 = sPokedexView->currentPage == PAGE_MAIN ? 80 : 96;

        if (sPokedexView->menuIsOpen && sPokedexView->menuY == r1)
        {
            sprite->invisible = FALSE;
            sprite->y2 = sPokedexView->menuCursorPos * 16;
            sprite->x2 = gSineTable[(u8)sprite->data[2]] / 64;
            sprite->data[2] += 8;
        }
        else
        {
            sprite->invisible = TRUE;
        }
    }
}

__attribute__((naked)) static void PrintInfoScreenText(const u8 *str, u8 left, u8 top)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	sub sp, #0x18\n\t"
        "	adds r5, r1, #0\n\t"
        "	adds r3, r2, #0\n\t"
        "	lsls r3, r3, #0x18\n\t"
        "	add r1, sp, #0x14\n\t"
        "	movs r4, #0\n\t"
        "	strb r4, [r1]\n\t"
        "	adds r2, r1, #0\n\t"
        "	movs r1, #0xf\n\t"
        "	strb r1, [r2, #1]\n\t"
        "	movs r1, #3\n\t"
        "	strb r1, [r2, #2]\n\t"
        "	lsls r5, r5, #0x1b\n\t"
        "	lsrs r5, r5, #0x18\n\t"
        "	lsrs r3, r3, #0x15\n\t"
        "	adds r3, #2\n\t"
        "	lsls r3, r3, #0x18\n\t"
        "	lsrs r3, r3, #0x18\n\t"
        "	str r4, [sp]\n\t"
        "	str r4, [sp, #4]\n\t"
        "	str r2, [sp, #8]\n\t"
        "	subs r1, #4\n\t"
        "	str r1, [sp, #0xc]\n\t"
        "	str r0, [sp, #0x10]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	adds r2, r5, #0\n\t"
        "	bl AddTextPrinterParameterized4\n\t"
        "	add sp, #0x18\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        ".syntax divided\n\t"
    );
}

#define tScrolling       data[0]
#define tMonSpriteDone   data[1]
#define tBgLoaded        data[2]
#define tSkipCry         data[3]
#define tMonSpriteId     data[4]
#define tTrainerSpriteId data[5]

static u8 LoadInfoScreen(struct PokedexListItem *item, u8 monSpriteId)
{
    u8 taskId;

    sPokedexListItem = item;
    taskId = CreateTask(Task_LoadInfoScreen, 0);
    gTasks[taskId].tScrolling = FALSE;
    gTasks[taskId].tMonSpriteDone = TRUE; // Already has sprite from list view
    gTasks[taskId].tBgLoaded = FALSE;
    gTasks[taskId].tSkipCry = FALSE;
    gTasks[taskId].tMonSpriteId = monSpriteId;
    gTasks[taskId].tTrainerSpriteId = SPRITE_NONE;
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sInfoScreen_BgTemplate, ARRAY_COUNT(sInfoScreen_BgTemplate));
    SetBgTilemapBuffer(3, AllocZeroed(BG_SCREEN_SIZE));
    SetBgTilemapBuffer(2, AllocZeroed(BG_SCREEN_SIZE));
    SetBgTilemapBuffer(1, AllocZeroed(BG_SCREEN_SIZE));
    SetBgTilemapBuffer(0, AllocZeroed(BG_SCREEN_SIZE));
    InitWindows(sInfoScreen_WindowTemplates);
    DeactivateAllTextPrinters();

    return taskId;
}

static bool8 IsInfoScreenScrolling(u8 taskId)
{
    if (!gTasks[taskId].tScrolling && gTasks[taskId].func == Task_HandleInfoScreenInput)
        return FALSE;
    else
        return TRUE;
}

static u8 StartInfoScreenScroll(struct PokedexListItem *item, u8 taskId)
{
    sPokedexListItem = item;
    gTasks[taskId].tScrolling = TRUE;
    gTasks[taskId].tMonSpriteDone = FALSE;
    gTasks[taskId].tBgLoaded = FALSE;
    gTasks[taskId].tSkipCry = FALSE;
    return taskId;
}

__attribute__((naked)) static void Task_LoadInfoScreen(u8 taskId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	sub sp, #4\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r4, r0, #0x18\n\t"
        "	ldr r1, _080BE1EC\n\t"
        "	movs r2, #0x87\n\t"
        "	lsls r2, r2, #3\n\t"
        "	adds r0, r1, r2\n\t"
        "	ldrb r0, [r0]\n\t"
        "	adds r5, r1, #0\n\t"
        "	cmp r0, #0xa\n\t"
        "	bhi _080BE220\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _080BE1F0\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	mov pc, r0\n\t"
        "	.align 2, 0\n\t"
        "_080BE1EC: .4byte gMain\n\t"
        "_080BE1F0: .4byte _080BE1F4\n\t"
        "_080BE1F4:\n\t"
        "	.4byte _080BE220\n\t"
        "	.4byte _080BE294\n\t"
        "	.4byte _080BE2F4\n\t"
        "	.4byte _080BE334\n\t"
        "	.4byte _080BE33C\n\t"
        "	.4byte _080BE498\n\t"
        "	.4byte _080BE4E4\n\t"
        "	.4byte _080BE540\n\t"
        "	.4byte _080BE588\n\t"
        "	.4byte _080BE5E2\n\t"
        "	.4byte _080BE600\n\t"
        "_080BE220:\n\t"
        "	ldr r0, _080BE280\n\t"
        "	ldrb r1, [r0, #7]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080BE22E\n\t"
        "	b _080BE624\n\t"
        "_080BE22E:\n\t"
        "	ldr r0, _080BE284\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r3, _080BE288\n\t"
        "	adds r0, r0, r3\n\t"
        "	movs r6, #1\n\t"
        "	strb r6, [r0]\n\t"
        "	ldr r1, _080BE28C\n\t"
        "	ldr r0, [r5, #0xc]\n\t"
        "	str r0, [r1]\n\t"
        "	movs r0, #0\n\t"
        "	bl SetVBlankCallback\n\t"
        "	movs r2, #0\n\t"
        "	ldr r1, _080BE290\n\t"
        "	lsls r0, r4, #2\n\t"
        "	adds r0, r0, r4\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r1, r0, r1\n\t"
        "	movs r3, #0xa\n\t"
        "	ldrsh r0, [r1, r3]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080BE25E\n\t"
        "	movs r2, #0x80\n\t"
        "	lsls r2, r2, #5\n\t"
        "_080BE25E:\n\t"
        "	movs r3, #0xc\n\t"
        "	ldrsh r0, [r1, r3]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080BE26E\n\t"
        "	movs r1, #0x80\n\t"
        "	lsls r1, r1, #2\n\t"
        "	adds r0, r1, #0\n\t"
        "	orrs r2, r0\n\t"
        "_080BE26E:\n\t"
        "	adds r0, r2, #0\n\t"
        "	bl ResetOtherVideoRegisters\n\t"
        "	movs r2, #0x87\n\t"
        "	lsls r2, r2, #3\n\t"
        "	adds r0, r5, r2\n\t"
        "	strb r6, [r0]\n\t"
        "	b _080BE624\n\t"
        "	.align 2, 0\n\t"
        "_080BE280: .4byte gPaletteFade\n\t"
        "_080BE284: .4byte sPokedexView\n\t"
        "_080BE288: .4byte 0x0000064A\n\t"
        "_080BE28C: .4byte gPokedexVBlankCB\n\t"
        "_080BE290: .4byte gTasks\n\t"
        "_080BE294:\n\t"
        "	ldr r1, _080BE2E4\n\t"
        "	movs r2, #0x80\n\t"
        "	lsls r2, r2, #6\n\t"
        "	movs r0, #0\n\t"
        "	str r0, [sp]\n\t"
        "	movs r0, #3\n\t"
        "	movs r3, #0\n\t"
        "	bl DecompressAndLoadBgGfxUsingHeap\n\t"
        "	ldr r1, _080BE2E8\n\t"
        "	movs r0, #3\n\t"
        "	movs r2, #0\n\t"
        "	movs r3, #0\n\t"
        "	bl CopyToBgTilemapBuffer\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #0\n\t"
        "	bl FillWindowPixelBuffer\n\t"
        "	movs r0, #0\n\t"
        "	bl PutWindowTilemap\n\t"
        "	movs r0, #1\n\t"
        "	bl PutWindowTilemap\n\t"
        "	ldr r0, _080BE2EC\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrh r1, [r0]\n\t"
        "	movs r0, #1\n\t"
        "	bl DrawFootprint\n\t"
        "	movs r0, #1\n\t"
        "	movs r1, #2\n\t"
        "	bl CopyWindowToVram\n\t"
        "	ldr r1, _080BE2F0\n\t"
        "	movs r3, #0x87\n\t"
        "	lsls r3, r3, #3\n\t"
        "	adds r1, r1, r3\n\t"
        "	b _080BE5F4\n\t"
        "	.align 2, 0\n\t"
        "_080BE2E4: .4byte gPokedexMenu_Gfx\n\t"
        "_080BE2E8: .4byte gPokedexInfoScreen_Tilemap\n\t"
        "_080BE2EC: .4byte sPokedexListItem\n\t"
        "_080BE2F0: .4byte gMain\n\t"
        "_080BE2F4:\n\t"
        "	movs r0, #0xd\n\t"
        "	bl LoadScreenSelectBarMain\n\t"
        "	ldr r4, _080BE324\n\t"
        "	ldr r0, [r4]\n\t"
        "	ldr r1, _080BE328\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	movs r1, #0xd\n\t"
        "	bl HighlightScreenSelectBarItem\n\t"
        "	ldr r0, [r4]\n\t"
        "	ldr r2, _080BE32C\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1f\n\t"
        "	lsrs r0, r0, #0x1f\n\t"
        "	bl LoadPokedexBgPalette\n\t"
        "	ldr r1, _080BE330\n\t"
        "	movs r3, #0x87\n\t"
        "	lsls r3, r3, #3\n\t"
        "	adds r1, r1, r3\n\t"
        "	b _080BE5F4\n\t"
        "	.align 2, 0\n\t"
        "_080BE324: .4byte sPokedexView\n\t"
        "_080BE328: .4byte 0x0000064D\n\t"
        "_080BE32C: .4byte 0x0000064C\n\t"
        "_080BE330: .4byte gMain\n\t"
        "_080BE334:\n\t"
        "	movs r0, #0x87\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r1, r5, r0\n\t"
        "	b _080BE5F4\n\t"
        "_080BE33C:\n\t"
        "	ldr r0, _080BE368\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _080BE36C\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080BE374\n\t"
        "	ldr r0, _080BE370\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrh r0, [r0]\n\t"
        "	bl NationalToHoennOrder\n\t"
        "	adds r1, r0, #0\n\t"
        "	lsls r1, r1, #0x10\n\t"
        "	lsrs r1, r1, #0x10\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #0xd\n\t"
        "	movs r3, #3\n\t"
        "	bl UnusedPrintNum\n\t"
        "	b _080BE384\n\t"
        "	.align 2, 0\n\t"
        "_080BE368: .4byte sPokedexView\n\t"
        "_080BE36C: .4byte 0x00000612\n\t"
        "_080BE370: .4byte sPokedexListItem\n\t"
        "_080BE374:\n\t"
        "	ldr r0, _080BE420\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrh r1, [r0]\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #0xd\n\t"
        "	movs r3, #3\n\t"
        "	bl UnusedPrintNum\n\t"
        "_080BE384:\n\t"
        "	ldr r5, _080BE420\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldrh r1, [r0]\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #0x11\n\t"
        "	movs r3, #3\n\t"
        "	bl PrintCryScreenSpeciesName\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldrb r1, [r0, #2]\n\t"
        "	movs r0, #2\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080BE434\n\t"
        "	ldr r0, _080BE424\n\t"
        "	movs r1, #0xd\n\t"
        "	movs r2, #5\n\t"
        "	bl PrintInfoScreenText\n\t"
        "	ldr r0, _080BE428\n\t"
        "	movs r1, #0x10\n\t"
        "	movs r2, #7\n\t"
        "	bl PrintInfoScreenText\n\t"
        "	ldr r0, _080BE42C\n\t"
        "	movs r1, #0x10\n\t"
        "	movs r2, #9\n\t"
        "	bl PrintInfoScreenText\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldrh r0, [r0]\n\t"
        "	lsls r1, r0, #3\n\t"
        "	subs r1, r1, r0\n\t"
        "	lsls r1, r1, #2\n\t"
        "	ldr r4, _080BE430\n\t"
        "	adds r1, r1, r4\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #0xd\n\t"
        "	movs r3, #5\n\t"
        "	bl UnusedPrintMonName\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldrh r1, [r0]\n\t"
        "	lsls r0, r1, #3\n\t"
        "	subs r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r4\n\t"
        "	ldrh r1, [r0, #6]\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #0x10\n\t"
        "	movs r3, #7\n\t"
        "	bl PrintDecimalNum\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldrh r1, [r0]\n\t"
        "	lsls r0, r1, #3\n\t"
        "	subs r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r4\n\t"
        "	ldrh r1, [r0, #8]\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #0x10\n\t"
        "	movs r3, #9\n\t"
        "	bl PrintDecimalNum\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldrh r1, [r0]\n\t"
        "	lsls r0, r1, #3\n\t"
        "	subs r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r4, #0xc\n\t"
        "	adds r0, r0, r4\n\t"
        "	ldr r0, [r0]\n\t"
        "	movs r1, #3\n\t"
        "	movs r2, #0xd\n\t"
        "	bl PrintInfoScreenText\n\t"
        "	b _080BE466\n\t"
        "	.align 2, 0\n\t"
        "_080BE420: .4byte sPokedexListItem\n\t"
        "_080BE424: .4byte gText_EmptyPkmnCategory\n\t"
        "_080BE428: .4byte gText_EmptyHeight\n\t"
        "_080BE42C: .4byte gText_EmptyWeight\n\t"
        "_080BE430: .4byte gPokedexEntries\n\t"
        "_080BE434:\n\t"
        "	ldr r0, _080BE484\n\t"
        "	movs r1, #0xd\n\t"
        "	movs r2, #5\n\t"
        "	bl PrintInfoScreenText\n\t"
        "	ldr r0, _080BE488\n\t"
        "	movs r1, #0x10\n\t"
        "	movs r2, #7\n\t"
        "	bl PrintInfoScreenText\n\t"
        "	ldr r0, _080BE48C\n\t"
        "	movs r1, #0x10\n\t"
        "	movs r2, #9\n\t"
        "	bl PrintInfoScreenText\n\t"
        "	ldr r0, _080BE490\n\t"
        "	movs r1, #3\n\t"
        "	movs r2, #0xd\n\t"
        "	bl PrintInfoScreenText\n\t"
        "	ldr r0, _080BE494\n\t"
        "	movs r1, #0x31\n\t"
        "	movs r2, #0x1e\n\t"
        "	bl LoadPalette\n\t"
        "_080BE466:\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #3\n\t"
        "	bl CopyWindowToVram\n\t"
        "	movs r0, #1\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "	movs r0, #2\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "	movs r0, #3\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "	b _080BE5EC\n\t"
        "	.align 2, 0\n\t"
        "_080BE484: .4byte gText_5MarksPokemon\n\t"
        "_080BE488: .4byte gText_UnkHeight\n\t"
        "_080BE48C: .4byte gText_UnkWeight\n\t"
        "_080BE490: .4byte sExpandedPlaceholder_PokedexDescription\n\t"
        "_080BE494: .4byte gPlttBufferUnfaded + 0x2\n\t"
        "_080BE498:\n\t"
        "	ldr r0, _080BE4D8\n\t"
        "	lsls r1, r4, #2\n\t"
        "	adds r1, r1, r4\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r4, r1, r0\n\t"
        "	movs r3, #0xa\n\t"
        "	ldrsh r0, [r4, r3]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080BE4AC\n\t"
        "	b _080BE5EC\n\t"
        "_080BE4AC:\n\t"
        "	ldr r0, _080BE4DC\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrh r0, [r0]\n\t"
        "	movs r1, #0x30\n\t"
        "	movs r2, #0x38\n\t"
        "	movs r3, #0\n\t"
        "	bl CreateMonSpriteFromNationalDexNumber\n\t"
        "	strh r0, [r4, #0x10]\n\t"
        "	ldr r2, _080BE4E0\n\t"
        "	movs r1, #0x10\n\t"
        "	ldrsh r0, [r4, r1]\n\t"
        "	lsls r1, r0, #4\n\t"
        "	adds r1, r1, r0\n\t"
        "	lsls r1, r1, #2\n\t"
        "	adds r1, r1, r2\n\t"
        "	ldrb r2, [r1, #5]\n\t"
        "	movs r0, #0xd\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	ands r0, r2\n\t"
        "	strb r0, [r1, #5]\n\t"
        "	b _080BE5EC\n\t"
        "	.align 2, 0\n\t"
        "_080BE4D8: .4byte gTasks\n\t"
        "_080BE4DC: .4byte sPokedexListItem\n\t"
        "_080BE4E0: .4byte gSprites\n\t"
        "_080BE4E4:\n\t"
        "	movs r3, #0\n\t"
        "	ldr r0, _080BE534\n\t"
        "	lsls r1, r4, #2\n\t"
        "	adds r1, r1, r4\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	movs r2, #0xc\n\t"
        "	ldrsh r0, [r1, r2]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080BE4FA\n\t"
        "	movs r3, #0x14\n\t"
        "_080BE4FA:\n\t"
        "	movs r2, #0xa\n\t"
        "	ldrsh r0, [r1, r2]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080BE51C\n\t"
        "	ldr r2, _080BE538\n\t"
        "	movs r0, #0x10\n\t"
        "	ldrsh r1, [r1, r0]\n\t"
        "	lsls r0, r1, #4\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrb r1, [r0, #5]\n\t"
        "	lsrs r1, r1, #4\n\t"
        "	adds r1, #0x10\n\t"
        "	movs r0, #1\n\t"
        "	lsls r0, r1\n\t"
        "	orrs r3, r0\n\t"
        "_080BE51C:\n\t"
        "	mvns r0, r3\n\t"
        "	movs r1, #0\n\t"
        "	str r1, [sp]\n\t"
        "	movs r2, #0x10\n\t"
        "	movs r3, #0\n\t"
        "	bl BeginNormalPaletteFade\n\t"
        "	ldr r0, _080BE53C\n\t"
        "	ldr r0, [r0]\n\t"
        "	bl SetVBlankCallback\n\t"
        "	b _080BE5EC\n\t"
        "	.align 2, 0\n\t"
        "_080BE534: .4byte gTasks\n\t"
        "_080BE538: .4byte gSprites\n\t"
        "_080BE53C: .4byte gPokedexVBlankCB\n\t"
        "_080BE540:\n\t"
        "	movs r0, #0x50\n\t"
        "	movs r1, #0\n\t"
        "	bl SetGpuReg\n\t"
        "	movs r0, #0x52\n\t"
        "	movs r1, #0\n\t"
        "	bl SetGpuReg\n\t"
        "	movs r0, #0x54\n\t"
        "	movs r1, #0\n\t"
        "	bl SetGpuReg\n\t"
        "	movs r1, #0x82\n\t"
        "	lsls r1, r1, #5\n\t"
        "	movs r0, #0\n\t"
        "	bl SetGpuReg\n\t"
        "	movs r0, #0\n\t"
        "	bl HideBg\n\t"
        "	movs r0, #1\n\t"
        "	bl ShowBg\n\t"
        "	movs r0, #2\n\t"
        "	bl ShowBg\n\t"
        "	movs r0, #3\n\t"
        "	bl ShowBg\n\t"
        "	ldr r1, _080BE584\n\t"
        "	movs r3, #0x87\n\t"
        "	lsls r3, r3, #3\n\t"
        "	adds r1, r1, r3\n\t"
        "	b _080BE5F4\n\t"
        "	.align 2, 0\n\t"
        "_080BE584: .4byte gMain\n\t"
        "_080BE588:\n\t"
        "	ldr r0, _080BE5D0\n\t"
        "	ldrb r1, [r0, #7]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080BE624\n\t"
        "	movs r0, #0x87\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r2, r5, r0\n\t"
        "	ldrb r0, [r2]\n\t"
        "	adds r3, r0, #1\n\t"
        "	strb r3, [r2]\n\t"
        "	ldr r1, _080BE5D4\n\t"
        "	lsls r0, r4, #2\n\t"
        "	adds r0, r0, r4\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #0xe\n\t"
        "	ldrsh r0, [r0, r1]\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080BE5DC\n\t"
        "	bl StopCryAndClearCrySongs\n\t"
        "	ldr r0, _080BE5D8\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrh r0, [r0]\n\t"
        "	bl NationalPokedexNumToSpecies\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	movs r1, #0\n\t"
        "	movs r2, #0x7d\n\t"
        "	movs r3, #0xa\n\t"
        "	bl PlayCry_NormalNoDucking\n\t"
        "	b _080BE624\n\t"
        "	.align 2, 0\n\t"
        "_080BE5D0: .4byte gPaletteFade\n\t"
        "_080BE5D4: .4byte gTasks\n\t"
        "_080BE5D8: .4byte sPokedexListItem\n\t"
        "_080BE5DC:\n\t"
        "	adds r0, r3, #1\n\t"
        "	strb r0, [r2]\n\t"
        "	b _080BE624\n\t"
        "_080BE5E2:\n\t"
        "	bl IsCryPlayingOrClearCrySongs\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080BE624\n\t"
        "_080BE5EC:\n\t"
        "	ldr r1, _080BE5FC\n\t"
        "	movs r2, #0x87\n\t"
        "	lsls r2, r2, #3\n\t"
        "	adds r1, r1, r2\n\t"
        "_080BE5F4:\n\t"
        "	ldrb r0, [r1]\n\t"
        "	adds r0, #1\n\t"
        "	strb r0, [r1]\n\t"
        "	b _080BE624\n\t"
        "	.align 2, 0\n\t"
        "_080BE5FC: .4byte gMain\n\t"
        "_080BE600:\n\t"
        "	ldr r1, _080BE62C\n\t"
        "	lsls r0, r4, #2\n\t"
        "	adds r0, r0, r4\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r2, #0\n\t"
        "	movs r1, #0\n\t"
        "	strh r1, [r0, #8]\n\t"
        "	strh r1, [r0, #0xa]\n\t"
        "	movs r1, #1\n\t"
        "	strh r1, [r0, #0xc]\n\t"
        "	strh r1, [r0, #0xe]\n\t"
        "	ldr r1, _080BE630\n\t"
        "	str r1, [r0]\n\t"
        "	movs r3, #0x87\n\t"
        "	lsls r3, r3, #3\n\t"
        "	adds r0, r5, r3\n\t"
        "	strb r2, [r0]\n\t"
        "_080BE624:\n\t"
        "	add sp, #4\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080BE62C: .4byte gTasks\n\t"
        "_080BE630: .4byte Task_HandleInfoScreenInput + 1\n\t"
        ".syntax divided\n\t"
    );
}

static void FreeInfoScreenWindowAndBgBuffers(void)
{
    void *tilemapBuffer;

    FreeAllWindowBuffers();
    tilemapBuffer = GetBgTilemapBuffer(0);
    if (tilemapBuffer)
        Free(tilemapBuffer);
    tilemapBuffer = GetBgTilemapBuffer(1);
    if (tilemapBuffer)
        Free(tilemapBuffer);
    tilemapBuffer = GetBgTilemapBuffer(2);
    if (tilemapBuffer)
        Free(tilemapBuffer);
    tilemapBuffer = GetBgTilemapBuffer(3);
    if (tilemapBuffer)
        Free(tilemapBuffer);
}

static void Task_HandleInfoScreenInput(u8 taskId)
{
    if (gTasks[taskId].tScrolling)
    {
        // Scroll up/down
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_LoadInfoScreenWaitForFade;
        PlaySE(SE_DEX_SCROLL);
        return;
    }
    if (JOY_NEW(B_BUTTON))
    {
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_ExitInfoScreen;
        PlaySE(SE_PC_OFF);
        return;
    }
    if (JOY_NEW(A_BUTTON))
    {
        switch (sPokedexView->selectedScreen)
        {
        case AREA_SCREEN:
            BeginNormalPaletteFade(PALETTES_ALL & ~(0x14), 0, 0, 16, RGB_BLACK);
            sPokedexView->screenSwitchState = 1;
            gTasks[taskId].func = Task_SwitchScreensFromInfoScreen;
            PlaySE(SE_PIN);
            break;
        case CRY_SCREEN:
            BeginNormalPaletteFade(PALETTES_ALL & ~(0x14), 0, 0, 0x10, RGB_BLACK);
            sPokedexView->screenSwitchState = 2;
            gTasks[taskId].func = Task_SwitchScreensFromInfoScreen;
            PlaySE(SE_PIN);
            break;
        case SIZE_SCREEN:
            if (!sPokedexListItem->owned)
            {
                PlaySE(SE_FAILURE);
            }
            else
            {
                BeginNormalPaletteFade(PALETTES_ALL & ~(0x14), 0, 0, 0x10, RGB_BLACK);
                sPokedexView->screenSwitchState = 3;
                gTasks[taskId].func = Task_SwitchScreensFromInfoScreen;
                PlaySE(SE_PIN);
            }
            break;
        case CANCEL_SCREEN:
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
            gTasks[taskId].func = Task_ExitInfoScreen;
            PlaySE(SE_PC_OFF);
            break;
        }
        return;
    }
    if ((JOY_NEW(DPAD_LEFT)
     || (JOY_NEW(L_BUTTON) && gSaveBlock2Ptr->optionsButtonMode == OPTIONS_BUTTON_MODE_LR))
     && sPokedexView->selectedScreen > 0)
    {
        sPokedexView->selectedScreen--;
        HighlightScreenSelectBarItem(sPokedexView->selectedScreen, 0xD);
        PlaySE(SE_DEX_PAGE);
        return;
    }
    if ((JOY_NEW(DPAD_RIGHT)
     || (JOY_NEW(R_BUTTON) && gSaveBlock2Ptr->optionsButtonMode == OPTIONS_BUTTON_MODE_LR))
     && sPokedexView->selectedScreen < CANCEL_SCREEN)
    {
        sPokedexView->selectedScreen++;
        HighlightScreenSelectBarItem(sPokedexView->selectedScreen, 0xD);
        PlaySE(SE_DEX_PAGE);
        return;
    }
}

static void Task_SwitchScreensFromInfoScreen(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        FreeAndDestroyMonPicSprite(gTasks[taskId].tMonSpriteId);
        switch (sPokedexView->screenSwitchState)
        {
        case 1:
        default:
            gTasks[taskId].func = Task_LoadAreaScreen;
            break;
        case 2:
            gTasks[taskId].func = Task_LoadCryScreen;
            break;
        case 3:
            gTasks[taskId].func = Task_LoadSizeScreen;
            break;
        }
    }
}

static void Task_LoadInfoScreenWaitForFade(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        FreeAndDestroyMonPicSprite(gTasks[taskId].tMonSpriteId);
        gTasks[taskId].func = Task_LoadInfoScreen;
    }
}

static void Task_ExitInfoScreen(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        FreeAndDestroyMonPicSprite(gTasks[taskId].tMonSpriteId);
        FreeInfoScreenWindowAndBgBuffers();
        DestroyTask(taskId);
    }
}

static void Task_LoadAreaScreen(u8 taskId)
{
    switch (gMain.state)
    {
    case 0:
    default:
        if (!gPaletteFade.active)
        {
            sPokedexView->currentPage = PAGE_AREA;
            gPokedexVBlankCB = gMain.vblankCallback;
            SetVBlankCallback(NULL);
            ResetOtherVideoRegisters(DISPCNT_BG1_ON);
            sPokedexView->selectedScreen = AREA_SCREEN;
            gMain.state = 1;
        }
        break;
    case 1:
        LoadScreenSelectBarSubmenu(0xD);
        HighlightSubmenuScreenSelectBarItem(0, 0xD);
        LoadPokedexBgPalette(sPokedexView->isSearchResults);
        SetGpuReg(REG_OFFSET_BG1CNT, BGCNT_PRIORITY(0) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(13) | BGCNT_16COLOR | BGCNT_TXT256x256);
        gMain.state++;
        break;
    case 2:
        ShowPokedexAreaScreen(NationalPokedexNumToSpecies(sPokedexListItem->dexNum), &sPokedexView->screenSwitchState);
        SetVBlankCallback(gPokedexVBlankCB);
        sPokedexView->screenSwitchState = 0;
        gMain.state = 0;
        gTasks[taskId].func = Task_WaitForAreaScreenInput;
        break;
    }
}

static void Task_WaitForAreaScreenInput(u8 taskId)
{
// See Task_HandlePokedexAreaScreenInput() in pokedex_area_screen.c
    if (sPokedexView->screenSwitchState != 0)
        gTasks[taskId].func = Task_SwitchScreensFromAreaScreen;
}

static void Task_SwitchScreensFromAreaScreen(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        switch (sPokedexView->screenSwitchState)
        {
        case 1:
        default:
            gTasks[taskId].func = Task_LoadInfoScreen;
            break;
        case 2:
            gTasks[taskId].func = Task_LoadCryScreen;
            break;
        }
    }
}

__attribute__((naked)) static void Task_LoadCryScreen(u8 taskId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	sub sp, #0x14\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r4, r0, #0x18\n\t"
        "	ldr r1, _080BEAF8\n\t"
        "	movs r2, #0x87\n\t"
        "	lsls r2, r2, #3\n\t"
        "	adds r0, r1, r2\n\t"
        "	ldrb r0, [r0]\n\t"
        "	adds r2, r1, #0\n\t"
        "	cmp r0, #0xa\n\t"
        "	bhi _080BEB2C\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _080BEAFC\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	mov pc, r0\n\t"
        "	.align 2, 0\n\t"
        "_080BEAF8: .4byte gMain\n\t"
        "_080BEAFC: .4byte _080BEB00\n\t"
        "_080BEB00:\n\t"
        "	.4byte _080BEB2C\n\t"
        "	.4byte _080BEB94\n\t"
        "	.4byte _080BEBE4\n\t"
        "	.4byte _080BEC10\n\t"
        "	.4byte _080BEC24\n\t"
        "	.4byte _080BEC6C\n\t"
        "	.4byte _080BECB8\n\t"
        "	.4byte _080BED34\n\t"
        "	.4byte _080BEDB0\n\t"
        "	.4byte _080BEDDC\n\t"
        "	.4byte _080BEE2C\n\t"
        "_080BEB2C:\n\t"
        "	ldr r0, _080BEB78\n\t"
        "	ldrb r1, [r0, #7]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080BEB3A\n\t"
        "	b _080BEE4E\n\t"
        "_080BEB3A:\n\t"
        "	ldr r0, _080BEB7C\n\t"
        "	bl m4aMPlayStop\n\t"
        "	ldr r5, _080BEB80\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldr r3, _080BEB84\n\t"
        "	adds r0, r0, r3\n\t"
        "	movs r1, #6\n\t"
        "	strb r1, [r0]\n\t"
        "	ldr r1, _080BEB88\n\t"
        "	ldr r4, _080BEB8C\n\t"
        "	ldr r0, [r4, #0xc]\n\t"
        "	str r0, [r1]\n\t"
        "	movs r0, #0\n\t"
        "	bl SetVBlankCallback\n\t"
        "	movs r0, #0x80\n\t"
        "	lsls r0, r0, #2\n\t"
        "	bl ResetOtherVideoRegisters\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldr r1, _080BEB90\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #1\n\t"
        "	strb r1, [r0]\n\t"
        "	movs r2, #0x87\n\t"
        "	lsls r2, r2, #3\n\t"
        "	adds r4, r4, r2\n\t"
        "	strb r1, [r4]\n\t"
        "	b _080BEE4E\n\t"
        "	.align 2, 0\n\t"
        "_080BEB78: .4byte gPaletteFade\n\t"
        "_080BEB7C: .4byte gMPlayInfo_BGM\n\t"
        "_080BEB80: .4byte sPokedexView\n\t"
        "_080BEB84: .4byte 0x0000064A\n\t"
        "_080BEB88: .4byte gPokedexVBlankCB\n\t"
        "_080BEB8C: .4byte gMain\n\t"
        "_080BEB90: .4byte 0x0000064D\n\t"
        "_080BEB94:\n\t"
        "	ldr r1, _080BEBD8\n\t"
        "	movs r2, #0x80\n\t"
        "	lsls r2, r2, #6\n\t"
        "	movs r0, #0\n\t"
        "	str r0, [sp]\n\t"
        "	movs r0, #3\n\t"
        "	movs r3, #0\n\t"
        "	bl DecompressAndLoadBgGfxUsingHeap\n\t"
        "	ldr r1, _080BEBDC\n\t"
        "	movs r0, #3\n\t"
        "	movs r2, #0\n\t"
        "	movs r3, #0\n\t"
        "	bl CopyToBgTilemapBuffer\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #0\n\t"
        "	bl FillWindowPixelBuffer\n\t"
        "	movs r0, #0\n\t"
        "	bl PutWindowTilemap\n\t"
        "	movs r0, #3\n\t"
        "	bl PutWindowTilemap\n\t"
        "	movs r0, #2\n\t"
        "	bl PutWindowTilemap\n\t"
        "	ldr r1, _080BEBE0\n\t"
        "	movs r3, #0x87\n\t"
        "	lsls r3, r3, #3\n\t"
        "	adds r1, r1, r3\n\t"
        "	b _080BEE1E\n\t"
        "	.align 2, 0\n\t"
        "_080BEBD8: .4byte gPokedexMenu_Gfx\n\t"
        "_080BEBDC: .4byte gPokedexCryScreen_Tilemap\n\t"
        "_080BEBE0: .4byte gMain\n\t"
        "_080BEBE4:\n\t"
        "	movs r0, #0xd\n\t"
        "	bl LoadScreenSelectBarSubmenu\n\t"
        "	movs r0, #1\n\t"
        "	movs r1, #0xd\n\t"
        "	bl HighlightSubmenuScreenSelectBarItem\n\t"
        "	ldr r0, _080BEC08\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r4, _080BEC0C\n\t"
        "	adds r0, r0, r4\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1f\n\t"
        "	lsrs r0, r0, #0x1f\n\t"
        "	bl LoadPokedexBgPalette\n\t"
        "	b _080BEE16\n\t"
        "	.align 2, 0\n\t"
        "_080BEC08: .4byte sPokedexView\n\t"
        "_080BEC0C: .4byte 0x0000064C\n\t"
        "_080BEC10:\n\t"
        "	bl ResetPaletteFade\n\t"
        "	ldr r1, _080BEC20\n\t"
        "	movs r2, #0x87\n\t"
        "	lsls r2, r2, #3\n\t"
        "	adds r1, r1, r2\n\t"
        "	b _080BEE1E\n\t"
        "	.align 2, 0\n\t"
        "_080BEC20: .4byte gMain\n\t"
        "_080BEC24:\n\t"
        "	ldr r0, _080BEC5C\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrh r1, [r0]\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #0xb\n\t"
        "	movs r3, #4\n\t"
        "	bl PrintCryScreenSpeciesName\n\t"
        "	adds r1, r0, #0\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	ldr r0, _080BEC60\n\t"
        "	movs r3, #0xb0\n\t"
        "	lsls r3, r3, #0x14\n\t"
        "	adds r1, r1, r3\n\t"
        "	lsrs r1, r1, #0x18\n\t"
        "	movs r2, #4\n\t"
        "	bl PrintInfoScreenText\n\t"
        "	ldr r0, _080BEC64\n\t"
        "	movs r1, #0xb\n\t"
        "	movs r2, #6\n\t"
        "	bl PrintInfoScreenText\n\t"
        "	ldr r1, _080BEC68\n\t"
        "	movs r4, #0x87\n\t"
        "	lsls r4, r4, #3\n\t"
        "	adds r1, r1, r4\n\t"
        "	b _080BEE1E\n\t"
        "	.align 2, 0\n\t"
        "_080BEC5C: .4byte sPokedexListItem\n\t"
        "_080BEC60: .4byte gText_EmptyPokedexInfo1\n\t"
        "_080BEC64: .4byte gText_CryOf\n\t"
        "_080BEC68: .4byte gMain\n\t"
        "_080BEC6C:\n\t"
        "	ldr r0, _080BECA8\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrh r0, [r0]\n\t"
        "	movs r1, #0x30\n\t"
        "	movs r2, #0x38\n\t"
        "	movs r3, #0\n\t"
        "	bl CreateMonSpriteFromNationalDexNumber\n\t"
        "	ldr r2, _080BECAC\n\t"
        "	lsls r1, r4, #2\n\t"
        "	adds r1, r1, r4\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r2\n\t"
        "	movs r3, #0\n\t"
        "	strh r0, [r1, #0x10]\n\t"
        "	ldr r2, _080BECB0\n\t"
        "	movs r4, #0x10\n\t"
        "	ldrsh r0, [r1, r4]\n\t"
        "	lsls r1, r0, #4\n\t"
        "	adds r1, r1, r0\n\t"
        "	lsls r1, r1, #2\n\t"
        "	adds r1, r1, r2\n\t"
        "	ldrb r2, [r1, #5]\n\t"
        "	movs r0, #0xd\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	ands r0, r2\n\t"
        "	strb r0, [r1, #5]\n\t"
        "	ldr r0, _080BECB4\n\t"
        "	strb r3, [r0]\n\t"
        "	b _080BEE16\n\t"
        "	.align 2, 0\n\t"
        "_080BECA8: .4byte sPokedexListItem\n\t"
        "_080BECAC: .4byte gTasks\n\t"
        "_080BECB0: .4byte gSprites\n\t"
        "_080BECB4: .4byte gDexCryScreenState\n\t"
        "_080BECB8:\n\t"
        "	ldr r1, _080BED14\n\t"
        "	ldr r0, [sp, #4]\n\t"
        "	ands r0, r1\n\t"
        "	ldr r1, _080BED18\n\t"
        "	orrs r0, r1\n\t"
        "	ldr r1, _080BED1C\n\t"
        "	ands r0, r1\n\t"
        "	movs r1, #0xf8\n\t"
        "	lsls r1, r1, #0xd\n\t"
        "	orrs r0, r1\n\t"
        "	ldr r1, _080BED20\n\t"
        "	ands r0, r1\n\t"
        "	movs r1, #0x80\n\t"
        "	lsls r1, r1, #0x14\n\t"
        "	orrs r0, r1\n\t"
        "	str r0, [sp, #4]\n\t"
        "	ldr r1, _080BED24\n\t"
        "	ldr r0, [sp, #8]\n\t"
        "	ands r0, r1\n\t"
        "	movs r1, #0xf0\n\t"
        "	lsls r1, r1, #5\n\t"
        "	orrs r0, r1\n\t"
        "	ldr r1, _080BED28\n\t"
        "	ands r0, r1\n\t"
        "	movs r1, #0xc\n\t"
        "	orrs r0, r1\n\t"
        "	str r0, [sp, #8]\n\t"
        "	add r0, sp, #4\n\t"
        "	movs r1, #2\n\t"
        "	bl LoadCryWaveformWindow\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080BECFE\n\t"
        "	b _080BEE4E\n\t"
        "_080BECFE:\n\t"
        "	ldr r1, _080BED2C\n\t"
        "	movs r2, #0x87\n\t"
        "	lsls r2, r2, #3\n\t"
        "	adds r1, r1, r2\n\t"
        "	ldrb r0, [r1]\n\t"
        "	adds r0, #1\n\t"
        "	movs r2, #0\n\t"
        "	strb r0, [r1]\n\t"
        "	ldr r0, _080BED30\n\t"
        "	strb r2, [r0]\n\t"
        "	b _080BEE4E\n\t"
        "	.align 2, 0\n\t"
        "_080BED14: .4byte 0xFFFF0000\n\t"
        "_080BED18: .4byte 0x00004020\n\t"
        "_080BED1C: .4byte 0xFF00FFFF\n\t"
        "_080BED20: .4byte 0x00FFFFFF\n\t"
        "_080BED24: .4byte 0xFFFF00FF\n\t"
        "_080BED28: .4byte 0xFFFFFF00\n\t"
        "_080BED2C: .4byte gMain\n\t"
        "_080BED30: .4byte gDexCryScreenState\n\t"
        "_080BED34:\n\t"
        "	ldr r1, _080BEDA0\n\t"
        "	ldr r0, [sp, #0xc]\n\t"
        "	ands r0, r1\n\t"
        "	movs r1, #0x90\n\t"
        "	lsls r1, r1, #0x14\n\t"
        "	orrs r0, r1\n\t"
        "	str r0, [sp, #0xc]\n\t"
        "	ldr r2, _080BEDA4\n\t"
        "	add r0, sp, #0xc\n\t"
        "	ldr r1, [r0, #4]\n\t"
        "	ands r1, r2\n\t"
        "	movs r2, #0x12\n\t"
        "	orrs r1, r2\n\t"
        "	ldr r2, _080BEDA8\n\t"
        "	ands r1, r2\n\t"
        "	movs r2, #0xc0\n\t"
        "	lsls r2, r2, #2\n\t"
        "	orrs r1, r2\n\t"
        "	str r1, [r0, #4]\n\t"
        "	movs r1, #3\n\t"
        "	bl LoadCryMeter\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080BED74\n\t"
        "	ldr r1, _080BEDAC\n\t"
        "	movs r3, #0x87\n\t"
        "	lsls r3, r3, #3\n\t"
        "	adds r1, r1, r3\n\t"
        "	ldrb r0, [r1]\n\t"
        "	adds r0, #1\n\t"
        "	strb r0, [r1]\n\t"
        "_080BED74:\n\t"
        "	movs r0, #3\n\t"
        "	movs r1, #2\n\t"
        "	bl CopyWindowToVram\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #3\n\t"
        "	bl CopyWindowToVram\n\t"
        "	movs r0, #0\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "	movs r0, #1\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "	movs r0, #2\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "	movs r0, #3\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "	b _080BEE4E\n\t"
        "	.align 2, 0\n\t"
        "_080BEDA0: .4byte 0x00FFFFFF\n\t"
        "_080BEDA4: .4byte 0xFFFFFF00\n\t"
        "_080BEDA8: .4byte 0xFFFF00FF\n\t"
        "_080BEDAC: .4byte gMain\n\t"
        "_080BEDB0:\n\t"
        "	movs r0, #0x15\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	movs r1, #0\n\t"
        "	str r1, [sp]\n\t"
        "	movs r2, #0x10\n\t"
        "	movs r3, #0\n\t"
        "	bl BeginNormalPaletteFade\n\t"
        "	ldr r0, _080BEDD4\n\t"
        "	ldr r0, [r0]\n\t"
        "	bl SetVBlankCallback\n\t"
        "	ldr r1, _080BEDD8\n\t"
        "	movs r4, #0x87\n\t"
        "	lsls r4, r4, #3\n\t"
        "	adds r1, r1, r4\n\t"
        "	b _080BEE1E\n\t"
        "	.align 2, 0\n\t"
        "_080BEDD4: .4byte gPokedexVBlankCB\n\t"
        "_080BEDD8: .4byte gMain\n\t"
        "_080BEDDC:\n\t"
        "	movs r0, #0x50\n\t"
        "	movs r1, #0\n\t"
        "	bl SetGpuReg\n\t"
        "	movs r0, #0x52\n\t"
        "	movs r1, #0\n\t"
        "	bl SetGpuReg\n\t"
        "	movs r0, #0x54\n\t"
        "	movs r1, #0\n\t"
        "	bl SetGpuReg\n\t"
        "	movs r1, #0x82\n\t"
        "	lsls r1, r1, #5\n\t"
        "	movs r0, #0\n\t"
        "	bl SetGpuReg\n\t"
        "	movs r0, #0\n\t"
        "	bl ShowBg\n\t"
        "	movs r0, #1\n\t"
        "	bl ShowBg\n\t"
        "	movs r0, #2\n\t"
        "	bl ShowBg\n\t"
        "	movs r0, #3\n\t"
        "	bl ShowBg\n\t"
        "_080BEE16:\n\t"
        "	ldr r1, _080BEE28\n\t"
        "	movs r0, #0x87\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "_080BEE1E:\n\t"
        "	ldrb r0, [r1]\n\t"
        "	adds r0, #1\n\t"
        "	strb r0, [r1]\n\t"
        "	b _080BEE4E\n\t"
        "	.align 2, 0\n\t"
        "_080BEE28: .4byte gMain\n\t"
        "_080BEE2C:\n\t"
        "	ldr r0, _080BEE58\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _080BEE5C\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #0\n\t"
        "	strb r1, [r0]\n\t"
        "	movs r3, #0x87\n\t"
        "	lsls r3, r3, #3\n\t"
        "	adds r0, r2, r3\n\t"
        "	strb r1, [r0]\n\t"
        "	ldr r1, _080BEE60\n\t"
        "	lsls r0, r4, #2\n\t"
        "	adds r0, r0, r4\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r1, _080BEE64\n\t"
        "	str r1, [r0]\n\t"
        "_080BEE4E:\n\t"
        "	add sp, #0x14\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080BEE58: .4byte sPokedexView\n\t"
        "_080BEE5C: .4byte 0x0000064E\n\t"
        "_080BEE60: .4byte gTasks\n\t"
        "_080BEE64: .4byte Task_HandleCryScreenInput + 1\n\t"
        ".syntax divided\n\t"
    );
}

static void Task_HandleCryScreenInput(u8 taskId)
{
    UpdateCryWaveformWindow(2);

    if (IsCryPlaying())
        LoadPlayArrowPalette(TRUE);
    else
        LoadPlayArrowPalette(FALSE);

    if (JOY_NEW(A_BUTTON))
    {
        LoadPlayArrowPalette(TRUE);
        CryScreenPlayButton(NationalPokedexNumToSpecies(sPokedexListItem->dexNum));
        return;
    }
    else if (!gPaletteFade.active)
    {
        if (JOY_NEW(B_BUTTON))
        {
            BeginNormalPaletteFade(PALETTES_ALL & ~(0x14), 0, 0, 0x10, RGB_BLACK);
            m4aMPlayContinue(&gMPlayInfo_BGM);
            sPokedexView->screenSwitchState = 1;
            gTasks[taskId].func = Task_SwitchScreensFromCryScreen;
            PlaySE(SE_PC_OFF);
            return;
        }
        if (JOY_NEW(DPAD_LEFT)
         || (JOY_NEW(L_BUTTON) && gSaveBlock2Ptr->optionsButtonMode == OPTIONS_BUTTON_MODE_LR))
        {
            BeginNormalPaletteFade(PALETTES_ALL & ~(0x14), 0, 0, 0x10, RGB_BLACK);
            m4aMPlayContinue(&gMPlayInfo_BGM);
            sPokedexView->screenSwitchState = 2;
            gTasks[taskId].func = Task_SwitchScreensFromCryScreen;
            PlaySE(SE_DEX_PAGE);
            return;
        }
        if (JOY_NEW(DPAD_RIGHT)
         || (JOY_NEW(R_BUTTON) && gSaveBlock2Ptr->optionsButtonMode == OPTIONS_BUTTON_MODE_LR))
        {
            if (!sPokedexListItem->owned)
            {
                PlaySE(SE_FAILURE);
            }
            else
            {
                BeginNormalPaletteFade(PALETTES_ALL & ~(0x14), 0, 0, 0x10, RGB_BLACK);
                m4aMPlayContinue(&gMPlayInfo_BGM);
                sPokedexView->screenSwitchState = 3;
                gTasks[taskId].func = Task_SwitchScreensFromCryScreen;
                PlaySE(SE_DEX_PAGE);
            }
            return;
        }
    }
}

static void Task_SwitchScreensFromCryScreen(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        FreeCryScreen();
        FreeAndDestroyMonPicSprite(gTasks[taskId].tMonSpriteId);
        switch (sPokedexView->screenSwitchState)
        {
        default:
        case 1:
            gTasks[taskId].func = Task_LoadInfoScreen;
            break;
        case 2:
            gTasks[taskId].func = Task_LoadAreaScreen;
            break;
        case 3:
            gTasks[taskId].func = Task_LoadSizeScreen;
            break;
        }
    }
}

static void LoadPlayArrowPalette(bool8 cryPlaying)
{
    u16 color;

    if (cryPlaying)
        color = RGB(18, 28, 0);
    else
        color = RGB(15, 21, 0);
    LoadPalette(&color, BG_PLTT_ID(5) + 13, PLTT_SIZEOF(1));
}

__attribute__((naked)) static void Task_LoadSizeScreen(u8 taskId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	sub sp, #4\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r7, r0, #0x18\n\t"
        "	ldr r1, _080BF0EC\n\t"
        "	movs r2, #0x87\n\t"
        "	lsls r2, r2, #3\n\t"
        "	adds r0, r1, r2\n\t"
        "	ldrb r0, [r0]\n\t"
        "	adds r5, r1, #0\n\t"
        "	cmp r0, #9\n\t"
        "	bhi _080BF11C\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _080BF0F0\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	mov pc, r0\n\t"
        "	.align 2, 0\n\t"
        "_080BF0EC: .4byte gMain\n\t"
        "_080BF0F0: .4byte _080BF0F4\n\t"
        "_080BF0F4:\n\t"
        "	.4byte _080BF11C\n\t"
        "	.4byte _080BF174\n\t"
        "	.4byte _080BF1AC\n\t"
        "	.4byte _080BF1D8\n\t"
        "	.4byte _080BF228\n\t"
        "	.4byte _080BF22E\n\t"
        "	.4byte _080BF2E8\n\t"
        "	.4byte _080BF3A4\n\t"
        "	.4byte _080BF3D0\n\t"
        "	.4byte _080BF420\n\t"
        "_080BF11C:\n\t"
        "	ldr r0, _080BF160\n\t"
        "	ldrb r1, [r0, #7]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080BF12A\n\t"
        "	b _080BF450\n\t"
        "_080BF12A:\n\t"
        "	ldr r4, _080BF164\n\t"
        "	ldr r0, [r4]\n\t"
        "	ldr r1, _080BF168\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #7\n\t"
        "	strb r1, [r0]\n\t"
        "	ldr r1, _080BF16C\n\t"
        "	ldr r0, [r5, #0xc]\n\t"
        "	str r0, [r1]\n\t"
        "	movs r0, #0\n\t"
        "	bl SetVBlankCallback\n\t"
        "	movs r0, #0x80\n\t"
        "	lsls r0, r0, #2\n\t"
        "	bl ResetOtherVideoRegisters\n\t"
        "	ldr r0, [r4]\n\t"
        "	ldr r2, _080BF170\n\t"
        "	adds r0, r0, r2\n\t"
        "	movs r1, #2\n\t"
        "	strb r1, [r0]\n\t"
        "	movs r0, #0x87\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r1, r5, r0\n\t"
        "	movs r0, #1\n\t"
        "	strb r0, [r1]\n\t"
        "	b _080BF450\n\t"
        "	.align 2, 0\n\t"
        "_080BF160: .4byte gPaletteFade\n\t"
        "_080BF164: .4byte sPokedexView\n\t"
        "_080BF168: .4byte 0x0000064A\n\t"
        "_080BF16C: .4byte gPokedexVBlankCB\n\t"
        "_080BF170: .4byte 0x0000064D\n\t"
        "_080BF174:\n\t"
        "	ldr r1, _080BF1A4\n\t"
        "	movs r2, #0x80\n\t"
        "	lsls r2, r2, #6\n\t"
        "	movs r0, #0\n\t"
        "	str r0, [sp]\n\t"
        "	movs r0, #3\n\t"
        "	movs r3, #0\n\t"
        "	bl DecompressAndLoadBgGfxUsingHeap\n\t"
        "	ldr r1, _080BF1A8\n\t"
        "	movs r0, #3\n\t"
        "	movs r2, #0\n\t"
        "	movs r3, #0\n\t"
        "	bl CopyToBgTilemapBuffer\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #0\n\t"
        "	bl FillWindowPixelBuffer\n\t"
        "	movs r0, #0\n\t"
        "	bl PutWindowTilemap\n\t"
        "	b _080BF40A\n\t"
        "	.align 2, 0\n\t"
        "_080BF1A4: .4byte gPokedexMenu_Gfx\n\t"
        "_080BF1A8: .4byte gPokedexSizeScreen_Tilemap\n\t"
        "_080BF1AC:\n\t"
        "	movs r0, #0xd\n\t"
        "	bl LoadScreenSelectBarSubmenu\n\t"
        "	movs r0, #2\n\t"
        "	movs r1, #0xd\n\t"
        "	bl HighlightSubmenuScreenSelectBarItem\n\t"
        "	ldr r0, _080BF1D0\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _080BF1D4\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1f\n\t"
        "	lsrs r0, r0, #0x1f\n\t"
        "	bl LoadPokedexBgPalette\n\t"
        "	b _080BF40A\n\t"
        "	.align 2, 0\n\t"
        "_080BF1D0: .4byte sPokedexView\n\t"
        "_080BF1D4: .4byte 0x0000064C\n\t"
        "_080BF1D8:\n\t"
        "	ldr r0, _080BF214\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrh r1, [r0]\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #4\n\t"
        "	movs r3, #0xf\n\t"
        "	bl PrintCryScreenSpeciesName\n\t"
        "	ldr r0, _080BF218\n\t"
        "	movs r1, #9\n\t"
        "	movs r2, #0xf\n\t"
        "	bl PrintInfoScreenText\n\t"
        "	ldr r0, _080BF21C\n\t"
        "	ldr r0, [r0]\n\t"
        "	movs r1, #0xb\n\t"
        "	movs r2, #0xf\n\t"
        "	bl PrintInfoScreenText\n\t"
        "	ldr r0, _080BF220\n\t"
        "	movs r1, #0x10\n\t"
        "	movs r2, #0xf\n\t"
        "	bl PrintInfoScreenText\n\t"
        "	ldr r1, _080BF224\n\t"
        "	movs r0, #0x87\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	b _080BF412\n\t"
        "	.align 2, 0\n\t"
        "_080BF214: .4byte sPokedexListItem\n\t"
        "_080BF218: .4byte gText_EmptyPokedexInfo2\n\t"
        "_080BF21C: .4byte gSaveBlock2Ptr\n\t"
        "_080BF220: .4byte gText_SizeComparedTo\n\t"
        "_080BF224: .4byte gMain\n\t"
        "_080BF228:\n\t"
        "	bl ResetPaletteFade\n\t"
        "	b _080BF40A\n\t"
        "_080BF22E:\n\t"
        "	ldr r0, _080BF2CC\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrb r0, [r0, #8]\n\t"
        "	bl PlayerGenderToFrontTrainerPicId\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	movs r1, #0x98\n\t"
        "	movs r2, #0x38\n\t"
        "	movs r3, #0\n\t"
        "	bl CreateSizeScreenTrainerPic\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r6, r0, #0x18\n\t"
        "	ldr r0, _080BF2D0\n\t"
        "	lsls r4, r6, #4\n\t"
        "	adds r4, r4, r6\n\t"
        "	lsls r4, r4, #2\n\t"
        "	adds r4, r4, r0\n\t"
        "	ldrb r1, [r4, #1]\n\t"
        "	movs r0, #4\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	ands r0, r1\n\t"
        "	movs r1, #1\n\t"
        "	orrs r0, r1\n\t"
        "	strb r0, [r4, #1]\n\t"
        "	ldrb r1, [r4, #3]\n\t"
        "	movs r0, #0x3f\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	ands r0, r1\n\t"
        "	movs r1, #2\n\t"
        "	orrs r0, r1\n\t"
        "	strb r0, [r4, #3]\n\t"
        "	ldrb r1, [r4, #5]\n\t"
        "	movs r0, #0xd\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	ands r0, r1\n\t"
        "	strb r0, [r4, #5]\n\t"
        "	ldr r3, _080BF2D4\n\t"
        "	ldr r0, _080BF2D8\n\t"
        "	ldr r2, [r0]\n\t"
        "	ldrh r1, [r2]\n\t"
        "	lsls r0, r1, #3\n\t"
        "	subs r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r3\n\t"
        "	ldrh r0, [r0, #0x18]\n\t"
        "	strh r0, [r4, #0x26]\n\t"
        "	ldrh r1, [r2]\n\t"
        "	lsls r0, r1, #3\n\t"
        "	subs r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r3\n\t"
        "	ldrh r1, [r0, #0x16]\n\t"
        "	str r1, [sp]\n\t"
        "	movs r0, #1\n\t"
        "	movs r2, #0\n\t"
        "	movs r3, #0\n\t"
        "	bl SetOamMatrix\n\t"
        "	ldr r0, _080BF2DC\n\t"
        "	ldrb r1, [r4, #5]\n\t"
        "	lsrs r1, r1, #4\n\t"
        "	adds r1, #0x10\n\t"
        "	lsls r1, r1, #4\n\t"
        "	movs r2, #0x20\n\t"
        "	bl LoadPalette\n\t"
        "	ldr r1, _080BF2E0\n\t"
        "	lsls r0, r7, #2\n\t"
        "	adds r0, r0, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	strh r6, [r0, #0x12]\n\t"
        "	ldr r1, _080BF2E4\n\t"
        "	movs r0, #0x87\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	b _080BF412\n\t"
        "	.align 2, 0\n\t"
        "_080BF2CC: .4byte gSaveBlock2Ptr\n\t"
        "_080BF2D0: .4byte gSprites\n\t"
        "_080BF2D4: .4byte gPokedexEntries\n\t"
        "_080BF2D8: .4byte sPokedexListItem\n\t"
        "_080BF2DC: .4byte sSizeScreenSilhouette_Pal\n\t"
        "_080BF2E0: .4byte gTasks\n\t"
        "_080BF2E4: .4byte gMain\n\t"
        "_080BF2E8:\n\t"
        "	ldr r5, _080BF390\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldrh r0, [r0]\n\t"
        "	movs r1, #0x58\n\t"
        "	movs r2, #0x38\n\t"
        "	movs r3, #1\n\t"
        "	bl CreateMonSpriteFromNationalDexNumber\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r6, r0, #0x18\n\t"
        "	ldr r0, _080BF394\n\t"
        "	lsls r4, r6, #4\n\t"
        "	adds r4, r4, r6\n\t"
        "	lsls r4, r4, #2\n\t"
        "	adds r4, r4, r0\n\t"
        "	ldrb r1, [r4, #1]\n\t"
        "	movs r0, #4\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	ands r0, r1\n\t"
        "	movs r1, #1\n\t"
        "	orrs r0, r1\n\t"
        "	strb r0, [r4, #1]\n\t"
        "	ldrb r1, [r4, #3]\n\t"
        "	movs r0, #0x3f\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	ands r0, r1\n\t"
        "	movs r1, #4\n\t"
        "	orrs r0, r1\n\t"
        "	strb r0, [r4, #3]\n\t"
        "	ldrb r1, [r4, #5]\n\t"
        "	movs r0, #0xd\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	ands r0, r1\n\t"
        "	strb r0, [r4, #5]\n\t"
        "	ldr r3, _080BF398\n\t"
        "	ldr r2, [r5]\n\t"
        "	ldrh r1, [r2]\n\t"
        "	lsls r0, r1, #3\n\t"
        "	subs r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r3\n\t"
        "	ldrh r0, [r0, #0x14]\n\t"
        "	strh r0, [r4, #0x26]\n\t"
        "	ldrh r1, [r2]\n\t"
        "	lsls r0, r1, #3\n\t"
        "	subs r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r3\n\t"
        "	ldrh r1, [r0, #0x12]\n\t"
        "	str r1, [sp]\n\t"
        "	movs r0, #2\n\t"
        "	movs r2, #0\n\t"
        "	movs r3, #0\n\t"
        "	bl SetOamMatrix\n\t"
        "	ldr r0, _080BF39C\n\t"
        "	ldrb r1, [r4, #5]\n\t"
        "	lsrs r1, r1, #4\n\t"
        "	adds r1, #0x10\n\t"
        "	lsls r1, r1, #4\n\t"
        "	movs r2, #0x20\n\t"
        "	bl LoadPalette\n\t"
        "	ldr r1, _080BF3A0\n\t"
        "	lsls r0, r7, #2\n\t"
        "	adds r0, r0, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	strh r6, [r0, #0x10]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #3\n\t"
        "	bl CopyWindowToVram\n\t"
        "	movs r0, #1\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "	movs r0, #2\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "	movs r0, #3\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "	b _080BF40A\n\t"
        "	.align 2, 0\n\t"
        "_080BF390: .4byte sPokedexListItem\n\t"
        "_080BF394: .4byte gSprites\n\t"
        "_080BF398: .4byte gPokedexEntries\n\t"
        "_080BF39C: .4byte sSizeScreenSilhouette_Pal\n\t"
        "_080BF3A0: .4byte gTasks\n\t"
        "_080BF3A4:\n\t"
        "	movs r0, #0x15\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	movs r1, #0\n\t"
        "	str r1, [sp]\n\t"
        "	movs r2, #0x10\n\t"
        "	movs r3, #0\n\t"
        "	bl BeginNormalPaletteFade\n\t"
        "	ldr r0, _080BF3C8\n\t"
        "	ldr r0, [r0]\n\t"
        "	bl SetVBlankCallback\n\t"
        "	ldr r1, _080BF3CC\n\t"
        "	movs r0, #0x87\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	b _080BF412\n\t"
        "	.align 2, 0\n\t"
        "_080BF3C8: .4byte gPokedexVBlankCB\n\t"
        "_080BF3CC: .4byte gMain\n\t"
        "_080BF3D0:\n\t"
        "	movs r0, #0x50\n\t"
        "	movs r1, #0\n\t"
        "	bl SetGpuReg\n\t"
        "	movs r0, #0x52\n\t"
        "	movs r1, #0\n\t"
        "	bl SetGpuReg\n\t"
        "	movs r0, #0x54\n\t"
        "	movs r1, #0\n\t"
        "	bl SetGpuReg\n\t"
        "	movs r1, #0x82\n\t"
        "	lsls r1, r1, #5\n\t"
        "	movs r0, #0\n\t"
        "	bl SetGpuReg\n\t"
        "	movs r0, #0\n\t"
        "	bl HideBg\n\t"
        "	movs r0, #1\n\t"
        "	bl ShowBg\n\t"
        "	movs r0, #2\n\t"
        "	bl ShowBg\n\t"
        "	movs r0, #3\n\t"
        "	bl ShowBg\n\t"
        "_080BF40A:\n\t"
        "	ldr r1, _080BF41C\n\t"
        "	movs r2, #0x87\n\t"
        "	lsls r2, r2, #3\n\t"
        "	adds r1, r1, r2\n\t"
        "_080BF412:\n\t"
        "	ldrb r0, [r1]\n\t"
        "	adds r0, #1\n\t"
        "	strb r0, [r1]\n\t"
        "	b _080BF450\n\t"
        "	.align 2, 0\n\t"
        "_080BF41C: .4byte gMain\n\t"
        "_080BF420:\n\t"
        "	ldr r0, _080BF458\n\t"
        "	ldrb r1, [r0, #7]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r2, r0, #0x18\n\t"
        "	cmp r2, #0\n\t"
        "	bne _080BF450\n\t"
        "	ldr r0, _080BF45C\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _080BF460\n\t"
        "	adds r0, r0, r1\n\t"
        "	strb r2, [r0]\n\t"
        "	movs r1, #0x87\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r0, r5, r1\n\t"
        "	strb r2, [r0]\n\t"
        "	ldr r1, _080BF464\n\t"
        "	lsls r0, r7, #2\n\t"
        "	adds r0, r0, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r1, _080BF468\n\t"
        "	str r1, [r0]\n\t"
        "_080BF450:\n\t"
        "	add sp, #4\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080BF458: .4byte gPaletteFade\n\t"
        "_080BF45C: .4byte sPokedexView\n\t"
        "_080BF460: .4byte 0x0000064E\n\t"
        "_080BF464: .4byte gTasks\n\t"
        "_080BF468: .4byte Task_HandleSizeScreenInput + 1\n\t"
        ".syntax divided\n\t"
    );
}

static void Task_HandleSizeScreenInput(u8 taskId)
{
    if (JOY_NEW(B_BUTTON))
    {
        BeginNormalPaletteFade(PALETTES_ALL & ~(0x14), 0, 0, 0x10, RGB_BLACK);
        sPokedexView->screenSwitchState = 1;
        gTasks[taskId].func = Task_SwitchScreensFromSizeScreen;
        PlaySE(SE_PC_OFF);
    }
    else if (JOY_NEW(DPAD_LEFT)
     || (JOY_NEW(L_BUTTON) && gSaveBlock2Ptr->optionsButtonMode == OPTIONS_BUTTON_MODE_LR))
    {
        BeginNormalPaletteFade(PALETTES_ALL & ~(0x14), 0, 0, 0x10, RGB_BLACK);
        sPokedexView->screenSwitchState = 2;
        gTasks[taskId].func = Task_SwitchScreensFromSizeScreen;
        PlaySE(SE_DEX_PAGE);
    }
}

static void Task_SwitchScreensFromSizeScreen(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        FreeAndDestroyMonPicSprite(gTasks[taskId].tMonSpriteId);
        FreeAndDestroyTrainerPicSprite(gTasks[taskId].tTrainerSpriteId);
        switch (sPokedexView->screenSwitchState)
        {
        default:
        case 1:
            gTasks[taskId].func = Task_LoadInfoScreen;
            break;
        case 2:
            gTasks[taskId].func = Task_LoadCryScreen;
            break;
        }
    }
}

#undef tScrolling
#undef tMonSpriteDone
#undef tBgLoaded
#undef tSkipCry
#undef tMonSpriteId
#undef tTrainerSpriteId

static void LoadScreenSelectBarMain(u16 unused)
{
    CopyToBgTilemapBuffer(1, gPokedexScreenSelectBarMain_Tilemap, 0, 0);
}

static void LoadScreenSelectBarSubmenu(u16 unused)
{
    CopyToBgTilemapBuffer(1, gPokedexScreenSelectBarSubmenu_Tilemap, 0, 0);
}

static void HighlightScreenSelectBarItem(u8 selectedScreen, u16 unused)
{
    u8 i;
    u8 j;
    u16 *ptr = GetBgTilemapBuffer(1);

    for (i = 0; i < SCREEN_COUNT; i++)
    {
        u8 row = (i * 7) + 1;
        u16 newPalette;

        do
        {
            newPalette = 0x4000;
            if (i == selectedScreen)
                newPalette = 0x2000;
        } while (0);

        for (j = 0; j < 7; j++)
        {
            ptr[row + j] = (ptr[row + j] % 0x1000) | newPalette;
            ptr[row + j + 0x20] = (ptr[row + j + 0x20] % 0x1000) | newPalette;
        }
    }
    CopyBgTilemapBufferToVram(1);
}

static void HighlightSubmenuScreenSelectBarItem(u8 a, u16 b)
{
    u8 i;
    u8 j;
    u16 *ptr = GetBgTilemapBuffer(1);

    for (i = 0; i < 4; i++)
    {
        u8 row = i * 7 + 1;
        u32 newPalette;

        do
        {
            if (i == a || i == 3)
                newPalette = 0x2000;
            else
                newPalette = 0x4000;
        } while (0);

        for (j = 0; j < 7; j++)
        {
            ptr[row + j] = (ptr[row + j] % 0x1000) | newPalette;
            ptr[row + j + 0x20] = (ptr[row + j + 0x20] % 0x1000) | newPalette;
        }
    }
    CopyBgTilemapBufferToVram(1);
}

#define tState         data[0]
#define tDexNum        data[1]
#define tPalTimer      data[2]
#define tMonSpriteId   data[3]
#define tOtIdLo        data[12]
#define tOtIdHi        data[13]
#define tPersonalityLo data[14]
#define tPersonalityHi data[15]

u8 DisplayCaughtMonDexPage(u16 dexNum, u32 otId, u32 personality)
{
    u8 taskId = CreateTask(Task_DisplayCaughtMonDexPage, 0);

    gTasks[taskId].tState = 0;
    gTasks[taskId].tDexNum = dexNum;
    gTasks[taskId].tOtIdLo = otId;
    gTasks[taskId].tOtIdHi = otId >> 16;
    gTasks[taskId].tPersonalityLo = personality;
    gTasks[taskId].tPersonalityHi = personality >> 16;
    return taskId;
}

__attribute__((naked)) static void Task_DisplayCaughtMonDexPage(u8 taskId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	sub sp, #4\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r7, r0, #0x18\n\t"
        "	ldr r1, _080BF71C\n\t"
        "	lsls r0, r7, #2\n\t"
        "	adds r0, r0, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r5, [r0, #0xa]\n\t"
        "	movs r2, #8\n\t"
        "	ldrsh r0, [r0, r2]\n\t"
        "	adds r4, r1, #0\n\t"
        "	cmp r0, #6\n\t"
        "	bhi _080BF740\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _080BF720\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	mov pc, r0\n\t"
        "	.align 2, 0\n\t"
        "_080BF71C: .4byte gTasks\n\t"
        "_080BF720: .4byte _080BF724\n\t"
        "_080BF724:\n\t"
        "	.4byte _080BF740\n\t"
        "	.4byte _080BF7C8\n\t"
        "	.4byte _080BF834\n\t"
        "	.4byte _080BF83E\n\t"
        "	.4byte _080BF904\n\t"
        "	.4byte _080BF95C\n\t"
        "	.4byte _080BF9A0\n\t"
        "_080BF740:\n\t"
        "	ldr r0, _080BF7B0\n\t"
        "	ldrb r1, [r0, #7]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080BF74E\n\t"
        "	b _080BF9D0\n\t"
        "_080BF74E:\n\t"
        "	ldr r1, _080BF7B4\n\t"
        "	ldr r0, _080BF7B8\n\t"
        "	ldr r0, [r0, #0xc]\n\t"
        "	str r0, [r1]\n\t"
        "	movs r0, #0\n\t"
        "	bl SetVBlankCallback\n\t"
        "	movs r0, #0x80\n\t"
        "	lsls r0, r0, #1\n\t"
        "	bl ResetOtherVideoRegisters\n\t"
        "	movs r0, #0\n\t"
        "	bl ResetBgsAndClearDma3BusyFlags\n\t"
        "	ldr r1, _080BF7BC\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #2\n\t"
        "	bl InitBgsFromTemplates\n\t"
        "	movs r4, #0x80\n\t"
        "	lsls r4, r4, #4\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl AllocZeroed\n\t"
        "	adds r1, r0, #0\n\t"
        "	movs r0, #3\n\t"
        "	bl SetBgTilemapBuffer\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl AllocZeroed\n\t"
        "	adds r1, r0, #0\n\t"
        "	movs r0, #2\n\t"
        "	bl SetBgTilemapBuffer\n\t"
        "	ldr r0, _080BF7C0\n\t"
        "	bl InitWindows\n\t"
        "	bl DeactivateAllTextPrinters\n\t"
        "	ldr r1, _080BF7C4\n\t"
        "	lsls r0, r7, #2\n\t"
        "	adds r0, r0, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #1\n\t"
        "	strh r1, [r0, #8]\n\t"
        "	b _080BF9D0\n\t"
        "	.align 2, 0\n\t"
        "_080BF7B0: .4byte gPaletteFade\n\t"
        "_080BF7B4: .4byte gPokedexVBlankCB\n\t"
        "_080BF7B8: .4byte gMain\n\t"
        "_080BF7BC: .4byte sNewEntryInfoScreen_BgTemplate\n\t"
        "_080BF7C0: .4byte sNewEntryInfoScreen_WindowTemplates\n\t"
        "_080BF7C4: .4byte gTasks\n\t"
        "_080BF7C8:\n\t"
        "	ldr r1, _080BF828\n\t"
        "	movs r2, #0x80\n\t"
        "	lsls r2, r2, #6\n\t"
        "	movs r0, #0\n\t"
        "	str r0, [sp]\n\t"
        "	movs r0, #3\n\t"
        "	movs r3, #0\n\t"
        "	bl DecompressAndLoadBgGfxUsingHeap\n\t"
        "	ldr r1, _080BF82C\n\t"
        "	movs r0, #3\n\t"
        "	movs r2, #0\n\t"
        "	movs r3, #0\n\t"
        "	bl CopyToBgTilemapBuffer\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #0\n\t"
        "	bl FillWindowPixelBuffer\n\t"
        "	movs r0, #0\n\t"
        "	bl PutWindowTilemap\n\t"
        "	movs r0, #1\n\t"
        "	bl PutWindowTilemap\n\t"
        "	ldr r0, _080BF830\n\t"
        "	lsls r4, r7, #2\n\t"
        "	adds r4, r4, r7\n\t"
        "	lsls r4, r4, #3\n\t"
        "	adds r4, r4, r0\n\t"
        "	ldrh r1, [r4, #0xa]\n\t"
        "	movs r0, #1\n\t"
        "	bl DrawFootprint\n\t"
        "	movs r0, #1\n\t"
        "	movs r1, #2\n\t"
        "	bl CopyWindowToVram\n\t"
        "	bl ResetPaletteFade\n\t"
        "	movs r0, #0\n\t"
        "	bl LoadPokedexBgPalette\n\t"
        "	ldrh r0, [r4, #8]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r4, #8]\n\t"
        "	b _080BF9D0\n\t"
        "	.align 2, 0\n\t"
        "_080BF828: .4byte gPokedexMenu_Gfx\n\t"
        "_080BF82C: .4byte gPokedexInfoScreen_Tilemap\n\t"
        "_080BF830: .4byte gTasks\n\t"
        "_080BF834:\n\t"
        "	lsls r0, r7, #2\n\t"
        "	adds r0, r0, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r4\n\t"
        "	b _080BF994\n\t"
        "_080BF83E:\n\t"
        "	ldr r0, _080BF868\n\t"
        "	movs r1, #3\n\t"
        "	movs r2, #0\n\t"
        "	bl PrintInfoScreenText\n\t"
        "	bl IsNationalPokedexEnabled\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080BF86C\n\t"
        "	adds r0, r5, #0\n\t"
        "	bl NationalToHoennOrder\n\t"
        "	adds r1, r0, #0\n\t"
        "	lsls r1, r1, #0x10\n\t"
        "	lsrs r1, r1, #0x10\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #0xd\n\t"
        "	movs r3, #3\n\t"
        "	bl UnusedPrintNum\n\t"
        "	b _080BF878\n\t"
        "	.align 2, 0\n\t"
        "_080BF868: .4byte gText_PokedexRegistration\n\t"
        "_080BF86C:\n\t"
        "	movs r0, #0\n\t"
        "	adds r1, r5, #0\n\t"
        "	movs r2, #0xd\n\t"
        "	movs r3, #3\n\t"
        "	bl UnusedPrintNum\n\t"
        "_080BF878:\n\t"
        "	movs r0, #0\n\t"
        "	adds r1, r5, #0\n\t"
        "	movs r2, #0x11\n\t"
        "	movs r3, #3\n\t"
        "	bl PrintCryScreenSpeciesName\n\t"
        "	ldr r0, _080BF8F4\n\t"
        "	movs r1, #0xd\n\t"
        "	movs r2, #5\n\t"
        "	bl PrintInfoScreenText\n\t"
        "	ldr r0, _080BF8F8\n\t"
        "	movs r1, #0x10\n\t"
        "	movs r2, #7\n\t"
        "	bl PrintInfoScreenText\n\t"
        "	ldr r0, _080BF8FC\n\t"
        "	movs r1, #0x10\n\t"
        "	movs r2, #9\n\t"
        "	bl PrintInfoScreenText\n\t"
        "	lsls r4, r5, #3\n\t"
        "	subs r4, r4, r5\n\t"
        "	lsls r4, r4, #2\n\t"
        "	ldr r6, _080BF900\n\t"
        "	adds r5, r4, r6\n\t"
        "	movs r0, #0\n\t"
        "	adds r1, r5, #0\n\t"
        "	movs r2, #0xd\n\t"
        "	movs r3, #5\n\t"
        "	bl UnusedPrintMonName\n\t"
        "	ldrh r1, [r5, #6]\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #0x10\n\t"
        "	movs r3, #7\n\t"
        "	bl PrintDecimalNum\n\t"
        "	ldrh r1, [r5, #8]\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #0x10\n\t"
        "	movs r3, #9\n\t"
        "	bl PrintDecimalNum\n\t"
        "	adds r6, #0xc\n\t"
        "	adds r4, r4, r6\n\t"
        "	ldr r0, [r4]\n\t"
        "	movs r1, #3\n\t"
        "	movs r2, #0xd\n\t"
        "	bl PrintInfoScreenText\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #3\n\t"
        "	bl CopyWindowToVram\n\t"
        "	movs r0, #2\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "	movs r0, #3\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "	b _080BF98A\n\t"
        "	.align 2, 0\n\t"
        "_080BF8F4: .4byte gText_EmptyPkmnCategory\n\t"
        "_080BF8F8: .4byte gText_EmptyHeight\n\t"
        "_080BF8FC: .4byte gText_EmptyWeight\n\t"
        "_080BF900: .4byte gPokedexEntries\n\t"
        "_080BF904:\n\t"
        "	adds r0, r5, #0\n\t"
        "	movs r1, #0x30\n\t"
        "	movs r2, #0x38\n\t"
        "	movs r3, #0\n\t"
        "	bl CreateMonSpriteFromNationalDexNumber\n\t"
        "	adds r4, r0, #0\n\t"
        "	lsls r4, r4, #0x18\n\t"
        "	lsrs r4, r4, #0x18\n\t"
        "	ldr r0, _080BF950\n\t"
        "	lsls r1, r4, #4\n\t"
        "	adds r1, r1, r4\n\t"
        "	lsls r1, r1, #2\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrb r2, [r1, #5]\n\t"
        "	movs r0, #0xd\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	ands r0, r2\n\t"
        "	strb r0, [r1, #5]\n\t"
        "	movs r0, #1\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	movs r1, #0\n\t"
        "	str r1, [sp]\n\t"
        "	movs r2, #0x10\n\t"
        "	movs r3, #0\n\t"
        "	bl BeginNormalPaletteFade\n\t"
        "	ldr r0, _080BF954\n\t"
        "	ldr r0, [r0]\n\t"
        "	bl SetVBlankCallback\n\t"
        "	ldr r1, _080BF958\n\t"
        "	lsls r0, r7, #2\n\t"
        "	adds r0, r0, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	strh r4, [r0, #0xe]\n\t"
        "	b _080BF994\n\t"
        "	.align 2, 0\n\t"
        "_080BF950: .4byte gSprites\n\t"
        "_080BF954: .4byte gPokedexVBlankCB\n\t"
        "_080BF958: .4byte gTasks\n\t"
        "_080BF95C:\n\t"
        "	movs r0, #0x50\n\t"
        "	movs r1, #0\n\t"
        "	bl SetGpuReg\n\t"
        "	movs r0, #0x52\n\t"
        "	movs r1, #0\n\t"
        "	bl SetGpuReg\n\t"
        "	movs r0, #0x54\n\t"
        "	movs r1, #0\n\t"
        "	bl SetGpuReg\n\t"
        "	movs r1, #0x82\n\t"
        "	lsls r1, r1, #5\n\t"
        "	movs r0, #0\n\t"
        "	bl SetGpuReg\n\t"
        "	movs r0, #2\n\t"
        "	bl ShowBg\n\t"
        "	movs r0, #3\n\t"
        "	bl ShowBg\n\t"
        "_080BF98A:\n\t"
        "	ldr r1, _080BF99C\n\t"
        "	lsls r0, r7, #2\n\t"
        "	adds r0, r0, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "_080BF994:\n\t"
        "	ldrh r1, [r0, #8]\n\t"
        "	adds r1, #1\n\t"
        "	strh r1, [r0, #8]\n\t"
        "	b _080BF9D0\n\t"
        "	.align 2, 0\n\t"
        "_080BF99C: .4byte gTasks\n\t"
        "_080BF9A0:\n\t"
        "	ldr r0, _080BF9D8\n\t"
        "	ldrb r1, [r0, #7]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r4, r0, #0x18\n\t"
        "	cmp r4, #0\n\t"
        "	bne _080BF9D0\n\t"
        "	adds r0, r5, #0\n\t"
        "	bl NationalPokedexNumToSpecies\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	movs r1, #0\n\t"
        "	bl PlayCry_Normal\n\t"
        "	ldr r1, _080BF9DC\n\t"
        "	lsls r0, r7, #2\n\t"
        "	adds r0, r0, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	strh r4, [r0, #0xc]\n\t"
        "	ldr r1, _080BF9E0\n\t"
        "	str r1, [r0]\n\t"
        "_080BF9D0:\n\t"
        "	add sp, #4\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080BF9D8: .4byte gPaletteFade\n\t"
        "_080BF9DC: .4byte gTasks\n\t"
        "_080BF9E0: .4byte Task_HandleCaughtMonPageInput + 1\n\t"
        ".syntax divided\n\t"
    );
}

static void Task_HandleCaughtMonPageInput(u8 taskId)
{
    if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        BeginNormalPaletteFade(PALETTES_BG, 0, 0, 16, RGB_BLACK);
        gSprites[gTasks[taskId].tMonSpriteId].callback = SpriteCB_SlideCaughtMonToCenter;
        gTasks[taskId].func = Task_ExitCaughtMonPage;
    }
    // Flicker caught screen color
    else if (++gTasks[taskId].tPalTimer & 16)
    {
        LoadPalette(gPokedexBgHoenn_Pal + 1, BG_PLTT_ID(3) + 1, PLTT_SIZEOF(7));
    }
    else
    {
        LoadPalette(gPokedexBgHoenn_Pal + 49, BG_PLTT_ID(3) + 1, PLTT_SIZEOF(7));
    }
}

static void Task_ExitCaughtMonPage(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        u16 species;
        u32 otId;
        u32 personality;
        u8 paletteNum;
        const u32 *lzPaletteData;
        void *buffer;

        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
        FreeAllWindowBuffers();
        buffer = GetBgTilemapBuffer(2);
        if (buffer)
            Free(buffer);
        buffer = GetBgTilemapBuffer(3);
        if (buffer)
            Free(buffer);

        species = NationalPokedexNumToSpecies(gTasks[taskId].tDexNum);
        otId = ((u16)gTasks[taskId].tOtIdHi << 16) | (u16)gTasks[taskId].tOtIdLo;
        personality = ((u16)gTasks[taskId].tPersonalityHi << 16) | (u16)gTasks[taskId].tPersonalityLo;
        paletteNum = gSprites[gTasks[taskId].tMonSpriteId].oam.paletteNum;
        lzPaletteData = GetMonSpritePalFromSpeciesAndPersonality(species, otId, personality);
        LoadCompressedPalette(lzPaletteData, OBJ_PLTT_ID(paletteNum), PLTT_SIZE_4BPP);
        DestroyTask(taskId);
    }
}

static void SpriteCB_SlideCaughtMonToCenter(struct Sprite *sprite)
{
    if (sprite->x < DISPLAY_WIDTH / 2)
        sprite->x += 2;
    if (sprite->x > DISPLAY_WIDTH / 2)
        sprite->x -= 2;

    if (sprite->y < DISPLAY_HEIGHT / 2)
        sprite->y += 1;
    if (sprite->y > DISPLAY_HEIGHT / 2)
        sprite->y -= 1;
}

#undef tState
#undef tDexNum
#undef tPalTimer
#undef tMonSpriteId
#undef tOtIdLo
#undef tOtIdHi
#undef tPersonalityLo
#undef tPersonalityHi

const u8 *GetPokedexCategoryName(u16 dexNum)
{
    return gPokedexEntries[dexNum].categoryName;
}

u16 GetPokedexHeightWeight(u16 dexNum, u8 data)
{
    switch (data)
    {
    case 0:  // height
        return gPokedexEntries[dexNum].height;
    case 1:  // weight
        return gPokedexEntries[dexNum].weight;
    default:
        return 1;
    }
}

s8 GetSetPokedexFlag(u16 nationalDexNo, u8 caseID)
{
    u8 index;
    u8 bit;
    u8 mask;
    s8 retVal;

    nationalDexNo--;
    index = nationalDexNo / 8;
    bit = nationalDexNo % 8;
    mask = 1 << bit;
    retVal = 0;
    switch (caseID)
    {
    case FLAG_GET_SEEN:
        if (gSaveBlock2Ptr->pokedex.seen[index] & mask)
        {
            if ((gSaveBlock2Ptr->pokedex.seen[index] & mask) == (gSaveBlock1Ptr->seen1[index] & mask)
             && (gSaveBlock2Ptr->pokedex.seen[index] & mask) == (gSaveBlock1Ptr->seen2[index] & mask))
                retVal = 1;
            else
            {
                gSaveBlock2Ptr->pokedex.seen[index] &= ~mask;
                gSaveBlock1Ptr->seen1[index] &= ~mask;
                gSaveBlock1Ptr->seen2[index] &= ~mask;
                retVal = 0;
            }
        }
        break;
    case FLAG_GET_CAUGHT:
        if (gSaveBlock2Ptr->pokedex.owned[index] & mask)
        {
            if ((gSaveBlock2Ptr->pokedex.owned[index] & mask) == (gSaveBlock2Ptr->pokedex.seen[index] & mask)
             && (gSaveBlock2Ptr->pokedex.owned[index] & mask) == (gSaveBlock1Ptr->seen1[index] & mask)
             && (gSaveBlock2Ptr->pokedex.owned[index] & mask) == (gSaveBlock1Ptr->seen2[index] & mask))
                retVal = 1;
            else
            {
                gSaveBlock2Ptr->pokedex.owned[index] &= ~mask;
                gSaveBlock2Ptr->pokedex.seen[index] &= ~mask;
                gSaveBlock1Ptr->seen1[index] &= ~mask;
                gSaveBlock1Ptr->seen2[index] &= ~mask;
                retVal = 0;
            }
        }
        break;
    case FLAG_SET_SEEN:
        gSaveBlock2Ptr->pokedex.seen[index] |= mask;
        gSaveBlock1Ptr->seen1[index] |= mask;
        gSaveBlock1Ptr->seen2[index] |= mask;
        break;
    case FLAG_SET_CAUGHT:
        gSaveBlock2Ptr->pokedex.owned[index] |= mask;
        break;
    }
    return retVal;
}

u16 GetNationalPokedexCount(u8 caseID)
{
    u16 count = 0;
    u16 i;

    for (i = 0; i < NATIONAL_DEX_COUNT; i++)
    {
        switch (caseID)
        {
        case FLAG_GET_SEEN:
            if (GetSetPokedexFlag(i + 1, FLAG_GET_SEEN))
                count++;
            break;
        case FLAG_GET_CAUGHT:
            if (GetSetPokedexFlag(i + 1, FLAG_GET_CAUGHT))
                count++;
            break;
        }
    }
    return count;
}

u16 GetHoennPokedexCount(u8 caseID)
{
    u16 count = 0;
    u16 i;

    for (i = 0; i < HOENN_DEX_COUNT; i++)
    {
        switch (caseID)
        {
        case FLAG_GET_SEEN:
            if (GetSetPokedexFlag(HoennToNationalOrder(i + 1), FLAG_GET_SEEN))
                count++;
            break;
        case FLAG_GET_CAUGHT:
            if (GetSetPokedexFlag(HoennToNationalOrder(i + 1), FLAG_GET_CAUGHT))
                count++;
            break;
        }
    }
    return count;
}

u16 GetKantoPokedexCount(u8 caseID)
{
    u16 count = 0;
    u16 i;

    for (i = 0; i < KANTO_DEX_COUNT; i++)
    {
        switch (caseID)
        {
        case FLAG_GET_SEEN:
            if (GetSetPokedexFlag(i + 1, FLAG_GET_SEEN))
                count++;
            break;
        case FLAG_GET_CAUGHT:
            if (GetSetPokedexFlag(i + 1, FLAG_GET_CAUGHT))
                count++;
            break;
        }
    }
    return count;
}

bool16 HasAllHoennMons(void)
{
    u16 i;

    // -2 excludes Jirachi and Deoxys
    for (i = 0; i < HOENN_DEX_COUNT - 2; i++)
    {
        if (!GetSetPokedexFlag(HoennToNationalOrder(i + 1), FLAG_GET_CAUGHT))
            return FALSE;
    }
    return TRUE;
}

bool8 HasAllKantoMons(void)
{
    u16 i;

    // -1 excludes Mew
    for (i = 0; i < KANTO_DEX_COUNT - 1; i++)
    {
        if (!GetSetPokedexFlag(i + 1, FLAG_GET_CAUGHT))
            return FALSE;
    }
    return TRUE;
}

bool16 HasAllMons(void)
{
    u16 i;

    // -1 excludes Mew
    for (i = 0; i < KANTO_DEX_COUNT - 1; i++)
    {
        if (!GetSetPokedexFlag(i + 1, FLAG_GET_CAUGHT))
            return FALSE;
    }

    // -3 excludes Lugia, Ho-Oh, and Celebi
    for (i = KANTO_DEX_COUNT; i < JOHTO_DEX_COUNT - 3; i++)
    {
        if (!GetSetPokedexFlag(i + 1, FLAG_GET_CAUGHT))
            return FALSE;
    }

    // -2 excludes Jirachi and Deoxys
    for (i = JOHTO_DEX_COUNT; i < NATIONAL_DEX_COUNT - 2; i++)
    {
        if (!GetSetPokedexFlag(i + 1, FLAG_GET_CAUGHT))
            return FALSE;
    }
    return TRUE;
}

static void ResetOtherVideoRegisters(u16 regBits)
{
    if (!(regBits & DISPCNT_BG0_ON))
    {
        ClearGpuRegBits(0, DISPCNT_BG0_ON);
        SetGpuReg(REG_OFFSET_BG0CNT, 0);
        SetGpuReg(REG_OFFSET_BG0HOFS, 0);
        SetGpuReg(REG_OFFSET_BG0VOFS, 0);
    }
    if (!(regBits & DISPCNT_BG1_ON))
    {
        ClearGpuRegBits(0, DISPCNT_BG1_ON);
        SetGpuReg(REG_OFFSET_BG1CNT, 0);
        SetGpuReg(REG_OFFSET_BG1HOFS, 0);
        SetGpuReg(REG_OFFSET_BG1VOFS, 0);
    }
    if (!(regBits & DISPCNT_BG2_ON))
    {
        ClearGpuRegBits(0, DISPCNT_BG2_ON);
        SetGpuReg(REG_OFFSET_BG2CNT, 0);
        SetGpuReg(REG_OFFSET_BG2HOFS, 0);
        SetGpuReg(REG_OFFSET_BG2VOFS, 0);
    }
    if (!(regBits & DISPCNT_BG3_ON))
    {
        ClearGpuRegBits(0, DISPCNT_BG3_ON);
        SetGpuReg(REG_OFFSET_BG3CNT, 0);
        SetGpuReg(REG_OFFSET_BG3HOFS, 0);
        SetGpuReg(REG_OFFSET_BG3VOFS, 0);
    }
    if (!(regBits & DISPCNT_OBJ_ON))
    {
        ClearGpuRegBits(0, DISPCNT_OBJ_ON);
        ResetSpriteData();
        FreeAllSpritePalettes();
        gReservedSpritePaletteCount = 8;
    }
}

__attribute__((naked)) static void PrintInfoSubMenuText(u8 windowId, const u8 *str, u8 left, u8 top)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	sub sp, #0x18\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	lsls r3, r3, #0x18\n\t"
        "	add r4, sp, #0x14\n\t"
        "	movs r6, #0\n\t"
        "	strb r6, [r4]\n\t"
        "	adds r5, r4, #0\n\t"
        "	movs r4, #0xf\n\t"
        "	strb r4, [r5, #1]\n\t"
        "	movs r4, #3\n\t"
        "	strb r4, [r5, #2]\n\t"
        "	lsls r2, r2, #0x1b\n\t"
        "	lsrs r2, r2, #0x18\n\t"
        "	lsrs r3, r3, #0x15\n\t"
        "	adds r3, #2\n\t"
        "	lsls r3, r3, #0x18\n\t"
        "	lsrs r3, r3, #0x18\n\t"
        "	str r6, [sp]\n\t"
        "	str r6, [sp, #4]\n\t"
        "	str r5, [sp, #8]\n\t"
        "	subs r4, #4\n\t"
        "	str r4, [sp, #0xc]\n\t"
        "	str r1, [sp, #0x10]\n\t"
        "	movs r1, #1\n\t"
        "	bl AddTextPrinterParameterized4\n\t"
        "	add sp, #0x18\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        ".syntax divided\n\t"
    );
}

static void UNUSED UnusedPrintNum(u8 windowId, u16 num, u8 left, u8 top)
{
    u8 str[4];

    str[0] = CHAR_0 + num / 100;
    str[1] = CHAR_0 + (num % 100) / 10;
    str[2] = CHAR_0 + (num % 100) % 10;
    str[3] = EOS;
    PrintInfoSubMenuText(windowId, str, left, top);
}

static u8 PrintCryScreenSpeciesName(u8 windowId, u16 num, u8 left, u8 top)
{
    u8 str[POKEMON_NAME_STORAGE_LENGTH + 1];
    u8 i;

    for (i = 0; i < ARRAY_COUNT(str); i++)
        str[i] = EOS;
    num = NationalPokedexNumToSpecies(num);
    switch (num)
    {
    default:
        for (i = 0; gSpeciesNames[num][i] != EOS && i < POKEMON_NAME_STORAGE_LENGTH; i++)
            str[i] = gSpeciesNames[num][i];
        break;
    case 0:
        for (i = 0; i < 5; i++)
            str[i] = CHAR_HYPHEN;
        break;
    }
    PrintInfoSubMenuText(windowId, str, left, top);
    return i;
}

static void UNUSED UnusedPrintMonName(u8 windowId, const u8 *name, u8 left, u8 top)
{
    u8 str[POKEMON_NAME_LENGTH];
    u8 i;
    u8 nameLength;

    for (i = 0; i < ARRAY_COUNT(str); i++)
        str[i] = CHAR_SPACE;
    for (nameLength = 0; name[nameLength] != CHAR_SPACE && nameLength < ARRAY_COUNT(str); nameLength++)
        ;
    for (i = 0; i < nameLength; i++)
        str[ARRAY_COUNT(str) - nameLength + i] = name[i];
#ifdef UBFIX
    str[ARRAY_COUNT(str) - 1] = EOS;
#else
    str[ARRAY_COUNT(str)] = EOS;
#endif
    PrintInfoSubMenuText(windowId, str, left, top);
}

// Unused in the English version, used to print height/weight in versions which use metric system.
__attribute__((naked)) static void PrintDecimalNum(u8 windowId, u16 num, u8 left, u8 top)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, r8\n\t"
        "	push {r7}\n\t"
        "	sub sp, #8\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	mov r8, r0\n\t"
        "	lsls r1, r1, #0x10\n\t"
        "	lsrs r4, r1, #0x10\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	lsrs r7, r2, #0x18\n\t"
        "	lsls r3, r3, #0x18\n\t"
        "	lsrs r6, r3, #0x18\n\t"
        "	movs r5, #0\n\t"
        "	movs r1, #0xfa\n\t"
        "	lsls r1, r1, #2\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl __udivsi3\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080C01FC\n\t"
        "	mov r0, sp\n\t"
        "	strb r5, [r0]\n\t"
        "	b _080C0204\n\t"
        "_080C01FC:\n\t"
        "	mov r1, sp\n\t"
        "	adds r0, #0xa1\n\t"
        "	strb r0, [r1]\n\t"
        "	movs r5, #1\n\t"
        "_080C0204:\n\t"
        "	movs r1, #0xfa\n\t"
        "	lsls r1, r1, #2\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl __umodsi3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	movs r1, #0x64\n\t"
        "	bl __udivsi3\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080C022A\n\t"
        "	cmp r5, #0\n\t"
        "	bne _080C022A\n\t"
        "	mov r0, sp\n\t"
        "	strb r5, [r0, #1]\n\t"
        "	b _080C0230\n\t"
        "_080C022A:\n\t"
        "	mov r1, sp\n\t"
        "	adds r0, #0xa1\n\t"
        "	strb r0, [r1, #1]\n\t"
        "_080C0230:\n\t"
        "	mov r5, sp\n\t"
        "	movs r1, #0xfa\n\t"
        "	lsls r1, r1, #2\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl __umodsi3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	movs r1, #0x64\n\t"
        "	bl __umodsi3\n\t"
        "	adds r4, r0, #0\n\t"
        "	lsls r4, r4, #0x10\n\t"
        "	lsrs r4, r4, #0x10\n\t"
        "	adds r0, r4, #0\n\t"
        "	movs r1, #0xa\n\t"
        "	bl __udivsi3\n\t"
        "	adds r0, #0xa1\n\t"
        "	strb r0, [r5, #2]\n\t"
        "	mov r1, sp\n\t"
        "	movs r0, #0xb8\n\t"
        "	strb r0, [r1, #3]\n\t"
        "	mov r5, sp\n\t"
        "	adds r0, r4, #0\n\t"
        "	movs r1, #0xa\n\t"
        "	bl __umodsi3\n\t"
        "	adds r0, #0xa1\n\t"
        "	strb r0, [r5, #4]\n\t"
        "	mov r1, sp\n\t"
        "	movs r0, #0xff\n\t"
        "	strb r0, [r1, #5]\n\t"
        "	mov r0, r8\n\t"
        "	adds r2, r7, #0\n\t"
        "	adds r3, r6, #0\n\t"
        "	bl PrintInfoSubMenuText\n\t"
        "	add sp, #8\n\t"
        "	pop {r3}\n\t"
        "	mov r8, r3\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        ".syntax divided\n\t"
    );
}

// The footprints are drawn on WIN_FOOTPRINT, which uses BG palette 15 (loaded with graphics/text_window/message_box.gbapal)
// The footprint pixels are stored as 1BPP, and set to the below color index in this palette when converted to 4BPP.
#define FOOTPRINT_COLOR_IDX  2

#define NUM_FOOTPRINT_TILES  4

static void DrawFootprint(u8 windowId, u16 dexNum)
{
    u8 footprint4bpp[TILE_SIZE_4BPP * NUM_FOOTPRINT_TILES];
    const u8 *footprintGfx = gMonFootprintTable[NationalPokedexNumToSpecies(dexNum)];
    u16 tileIdx = 0;
    u16 i, j;

    for (i = 0; i < TILE_SIZE_1BPP * NUM_FOOTPRINT_TILES; i++)
    {
        u8 footprint1bpp = footprintGfx[i];

        // Convert the 8 pixels in the above 1BPP byte to 4BPP.
        // Each iteration creates one 4BPP byte (2 pixels),
        // so we need 4 iterations to do all 8 pixels.
        for (j = 0; j < 4; j++)
        {
            u8 tile = 0;
            if (footprint1bpp & (1 << (2 * j)))
                tile |= FOOTPRINT_COLOR_IDX; // Set pixel
            if (footprint1bpp & (2 << (2 * j)))
                tile |= FOOTPRINT_COLOR_IDX << 4; // Set pixel
            footprint4bpp[tileIdx] = tile;
            tileIdx++;
        }
    }
    CopyToWindowPixelBuffer(windowId, footprint4bpp, sizeof(footprint4bpp), 0);
}

// Ruby/Sapphire function.
static void UNUSED RS_DrawFootprint(u16 offset, u16 tileNum)
{
    *(u16 *)(VRAM + offset * 0x800 + 0x232) = 0xF000 + tileNum + 0;
    *(u16 *)(VRAM + offset * 0x800 + 0x234) = 0xF000 + tileNum + 1;
    *(u16 *)(VRAM + offset * 0x800 + 0x272) = 0xF000 + tileNum + 2;
    *(u16 *)(VRAM + offset * 0x800 + 0x274) = 0xF000 + tileNum + 3;
}

static u16 GetNextPosition(u8 direction, u16 position, u16 min, u16 max)
{
    switch (direction)
    {
    case 1: // Up/Left
        if (position > min)
            position--;
        break;
    case 0: // Down/Right
        if (position < max)
            position++;
        break;
    case 3: // Up/Left with loop (unused)
        if (position > min)
            position--;
        else
            position = max;
        break;
    case 2: // Down/Right with loop (unused)
        if (position < max)
            position++;
        else
            position = min;
        break;
    }
    return position;
}

// Unown and Spinda use the personality of the first seen individual of that species
// All others use personality 0
static u32 GetPokedexMonPersonality(u16 species)
{
    if (species == SPECIES_UNOWN || species == SPECIES_SPINDA)
    {
        if (species == SPECIES_UNOWN)
            return gSaveBlock2Ptr->pokedex.unownPersonality;
        else
            return gSaveBlock2Ptr->pokedex.spindaPersonality;
    }
    else
    {
        return 0;
    }
}

u16 CreateMonSpriteFromNationalDexNumber(u16 nationalNum, s16 x, s16 y, u16 paletteSlot)
{
    nationalNum = NationalPokedexNumToSpecies(nationalNum);
    return CreateMonPicSprite_HandleDeoxys(nationalNum, SHINY_ODDS, GetPokedexMonPersonality(nationalNum), TRUE, x, y, paletteSlot, TAG_NONE);
}

static u16 CreateSizeScreenTrainerPic(u16 species, s16 x, s16 y, s8 paletteSlot)
{
    return CreateTrainerPicSprite(species, TRUE, x, y, paletteSlot, TAG_NONE);
}

__attribute__((naked)) static int DoPokedexSearch(u8 dexMode, u8 order, u8 abcGroup, u8 bodyColor, u8 type1, u8 type2)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sl\n\t"
        "	mov r6, sb\n\t"
        "	mov r5, r8\n\t"
        "	push {r5, r6, r7}\n\t"
        "	sub sp, #0x14\n\t"
        "	ldr r4, [sp, #0x34]\n\t"
        "	ldr r5, [sp, #0x38]\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	lsrs r1, r1, #0x18\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	lsrs r7, r2, #0x18\n\t"
        "	lsls r3, r3, #0x18\n\t"
        "	lsrs r3, r3, #0x18\n\t"
        "	str r3, [sp, #4]\n\t"
        "	lsls r4, r4, #0x18\n\t"
        "	lsrs r4, r4, #0x18\n\t"
        "	str r4, [sp, #8]\n\t"
        "	lsls r5, r5, #0x18\n\t"
        "	lsrs r5, r5, #0x18\n\t"
        "	mov sl, r5\n\t"
        "	bl CreatePokedexList\n\t"
        "	movs r5, #0\n\t"
        "	movs r6, #0\n\t"
        "	ldr r4, _080C069C\n\t"
        "	ldr r3, _080C06A0\n\t"
        "_080C04C2:\n\t"
        "	ldr r2, [r3]\n\t"
        "	lsls r0, r5, #2\n\t"
        "	adds r1, r2, r0\n\t"
        "	ldrb r0, [r1, #2]\n\t"
        "	lsls r0, r0, #0x1f\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080C04DE\n\t"
        "	lsls r0, r6, #2\n\t"
        "	adds r0, r2, r0\n\t"
        "	ldr r1, [r1]\n\t"
        "	str r1, [r0]\n\t"
        "	adds r0, r6, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r6, r0, #0x10\n\t"
        "_080C04DE:\n\t"
        "	adds r0, r5, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r5, r0, #0x10\n\t"
        "	cmp r5, r4\n\t"
        "	bls _080C04C2\n\t"
        "	ldr r1, _080C06A0\n\t"
        "	ldr r0, [r1]\n\t"
        "	ldr r2, _080C06A4\n\t"
        "	adds r0, r0, r2\n\t"
        "	adds r1, r6, #0\n\t"
        "	strh r6, [r0]\n\t"
        "	cmp r7, #0xff\n\t"
        "	beq _080C0596\n\t"
        "	movs r5, #0\n\t"
        "	lsls r0, r1, #0x10\n\t"
        "	movs r6, #0\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080C058C\n\t"
        "	lsls r7, r7, #2\n\t"
        "	ldr r0, _080C06A8\n\t"
        "	adds r0, #3\n\t"
        "	adds r0, r7, r0\n\t"
        "	str r0, [sp, #0xc]\n\t"
        "	ldr r0, _080C06A8\n\t"
        "	adds r0, r0, r7\n\t"
        "	mov sb, r0\n\t"
        "_080C0512:\n\t"
        "	ldr r1, _080C06A0\n\t"
        "	ldr r0, [r1]\n\t"
        "	lsls r4, r5, #2\n\t"
        "	adds r0, r0, r4\n\t"
        "	ldrh r0, [r0]\n\t"
        "	bl NationalPokedexNumToSpecies\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r2, r0, #0x10\n\t"
        "	ldr r1, _080C06AC\n\t"
        "	lsls r0, r2, #1\n\t"
        "	adds r0, r0, r2\n\t"
        "	lsls r0, r0, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r2, [r0]\n\t"
        "	adds r3, r2, #0\n\t"
        "	mov r0, sb\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r2, r0\n\t"
        "	blo _080C054C\n\t"
        "	mov r1, sb\n\t"
        "	ldrb r0, [r1]\n\t"
        "	ldr r1, _080C06A8\n\t"
        "	adds r1, #1\n\t"
        "	adds r1, r7, r1\n\t"
        "	ldrb r1, [r1]\n\t"
        "	adds r0, r0, r1\n\t"
        "	cmp r2, r0\n\t"
        "	blt _080C0564\n\t"
        "_080C054C:\n\t"
        "	ldr r0, _080C06A8\n\t"
        "	adds r0, #2\n\t"
        "	adds r0, r7, r0\n\t"
        "	ldrb r2, [r0]\n\t"
        "	cmp r3, r2\n\t"
        "	blo _080C0578\n\t"
        "	ldrb r1, [r0]\n\t"
        "	ldr r2, [sp, #0xc]\n\t"
        "	ldrb r0, [r2]\n\t"
        "	adds r1, r1, r0\n\t"
        "	cmp r3, r1\n\t"
        "	bge _080C0578\n\t"
        "_080C0564:\n\t"
        "	ldr r2, _080C06A0\n\t"
        "	ldr r0, [r2]\n\t"
        "	lsls r1, r6, #2\n\t"
        "	adds r1, r0, r1\n\t"
        "	adds r0, r0, r4\n\t"
        "	ldr r0, [r0]\n\t"
        "	str r0, [r1]\n\t"
        "	adds r0, r6, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r6, r0, #0x10\n\t"
        "_080C0578:\n\t"
        "	adds r0, r5, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r5, r0, #0x10\n\t"
        "	ldr r1, _080C06A0\n\t"
        "	ldr r0, [r1]\n\t"
        "	ldr r2, _080C06A4\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r5, r0\n\t"
        "	blo _080C0512\n\t"
        "_080C058C:\n\t"
        "	ldr r1, _080C06A0\n\t"
        "	ldr r0, [r1]\n\t"
        "	ldr r2, _080C06A4\n\t"
        "	adds r0, r0, r2\n\t"
        "	strh r6, [r0]\n\t"
        "_080C0596:\n\t"
        "	ldr r0, [sp, #4]\n\t"
        "	cmp r0, #0xff\n\t"
        "	beq _080C0606\n\t"
        "	movs r5, #0\n\t"
        "	movs r6, #0\n\t"
        "	ldr r1, _080C06A0\n\t"
        "	ldr r0, [r1]\n\t"
        "	ldr r2, _080C06A4\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r6, r0\n\t"
        "	bhs _080C05FC\n\t"
        "	adds r7, r1, #0\n\t"
        "	ldr r0, _080C06B0\n\t"
        "	mov r8, r0\n\t"
        "_080C05B4:\n\t"
        "	ldr r0, [r7]\n\t"
        "	lsls r4, r5, #2\n\t"
        "	adds r0, r0, r4\n\t"
        "	ldrh r0, [r0]\n\t"
        "	bl NationalPokedexNumToSpecies\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r2, r0, #0x10\n\t"
        "	lsls r0, r2, #3\n\t"
        "	subs r0, r0, r2\n\t"
        "	lsls r0, r0, #2\n\t"
        "	add r0, r8\n\t"
        "	ldrb r0, [r0, #0x19]\n\t"
        "	lsls r0, r0, #0x19\n\t"
        "	lsrs r0, r0, #0x19\n\t"
        "	ldr r1, [sp, #4]\n\t"
        "	cmp r1, r0\n\t"
        "	bne _080C05EA\n\t"
        "	ldr r0, [r7]\n\t"
        "	lsls r1, r6, #2\n\t"
        "	adds r1, r0, r1\n\t"
        "	adds r0, r0, r4\n\t"
        "	ldr r0, [r0]\n\t"
        "	str r0, [r1]\n\t"
        "	adds r0, r6, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r6, r0, #0x10\n\t"
        "_080C05EA:\n\t"
        "	adds r0, r5, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r5, r0, #0x10\n\t"
        "	ldr r0, [r7]\n\t"
        "	ldr r2, _080C06A4\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r5, r0\n\t"
        "	blo _080C05B4\n\t"
        "_080C05FC:\n\t"
        "	ldr r1, _080C06A0\n\t"
        "	ldr r0, [r1]\n\t"
        "	ldr r2, _080C06A4\n\t"
        "	adds r0, r0, r2\n\t"
        "	strh r6, [r0]\n\t"
        "_080C0606:\n\t"
        "	ldr r0, [sp, #8]\n\t"
        "	cmp r0, #0xff\n\t"
        "	bne _080C061C\n\t"
        "	mov r1, sl\n\t"
        "	cmp r1, #0xff\n\t"
        "	bne _080C0614\n\t"
        "	b _080C073A\n\t"
        "_080C0614:\n\t"
        "	mov r2, sl\n\t"
        "	str r2, [sp, #8]\n\t"
        "	movs r0, #0xff\n\t"
        "	mov sl, r0\n\t"
        "_080C061C:\n\t"
        "	mov r1, sl\n\t"
        "	cmp r1, #0xff\n\t"
        "	bne _080C06B4\n\t"
        "	movs r5, #0\n\t"
        "	movs r6, #0\n\t"
        "	ldr r2, _080C06A0\n\t"
        "	ldr r0, [r2]\n\t"
        "	ldr r1, _080C06A4\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r6, r0\n\t"
        "	bhs _080C0730\n\t"
        "	adds r3, r2, #0\n\t"
        "	mov r7, sp\n\t"
        "	mov r8, r2\n\t"
        "_080C063A:\n\t"
        "	ldr r0, [r3]\n\t"
        "	lsls r4, r5, #2\n\t"
        "	adds r1, r0, r4\n\t"
        "	ldrb r0, [r1, #2]\n\t"
        "	lsls r0, r0, #0x1e\n\t"
        "	cmp r0, #0\n\t"
        "	bge _080C0684\n\t"
        "	ldrh r0, [r1]\n\t"
        "	str r3, [sp, #0x10]\n\t"
        "	bl NationalPokedexNumToSpecies\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r2, r0, #0x10\n\t"
        "	ldr r1, _080C06B0\n\t"
        "	lsls r0, r2, #3\n\t"
        "	subs r0, r0, r2\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r1, [r0, #6]\n\t"
        "	strb r1, [r7]\n\t"
        "	ldrb r0, [r0, #7]\n\t"
        "	strb r0, [r7, #1]\n\t"
        "	ldr r3, [sp, #0x10]\n\t"
        "	ldr r2, [sp, #8]\n\t"
        "	cmp r1, r2\n\t"
        "	beq _080C0672\n\t"
        "	cmp r0, r2\n\t"
        "	bne _080C0684\n\t"
        "_080C0672:\n\t"
        "	ldr r0, [r3]\n\t"
        "	lsls r1, r6, #2\n\t"
        "	adds r1, r0, r1\n\t"
        "	adds r0, r0, r4\n\t"
        "	ldr r0, [r0]\n\t"
        "	str r0, [r1]\n\t"
        "	adds r0, r6, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r6, r0, #0x10\n\t"
        "_080C0684:\n\t"
        "	adds r0, r5, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r5, r0, #0x10\n\t"
        "	mov r1, r8\n\t"
        "	ldr r0, [r1]\n\t"
        "	ldr r2, _080C06A4\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r5, r0\n\t"
        "	blo _080C063A\n\t"
        "	b _080C0730\n\t"
        "	.align 2, 0\n\t"
        "_080C069C: .4byte 0x181\n\t"
        "_080C06A0: .4byte sPokedexView\n\t"
        "_080C06A4: .4byte 0x0000060C\n\t"
        "_080C06A8: .4byte sLetterSearchRanges\n\t"
        "_080C06AC: .4byte gSpeciesNames\n\t"
        "_080C06B0: .4byte gSpeciesInfo\n\t"
        "_080C06B4:\n\t"
        "	movs r5, #0\n\t"
        "	movs r6, #0\n\t"
        "	ldr r1, _080C07A0\n\t"
        "	ldr r0, [r1]\n\t"
        "	ldr r2, _080C07A4\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r6, r0\n\t"
        "	bhs _080C0730\n\t"
        "	mov r7, sp\n\t"
        "_080C06C8:\n\t"
        "	ldr r0, [r1]\n\t"
        "	lsls r1, r5, #2\n\t"
        "	adds r2, r0, r1\n\t"
        "	ldrb r0, [r2, #2]\n\t"
        "	lsls r0, r0, #0x1e\n\t"
        "	adds r4, r1, #0\n\t"
        "	cmp r0, #0\n\t"
        "	bge _080C071C\n\t"
        "	ldrh r0, [r2]\n\t"
        "	bl NationalPokedexNumToSpecies\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r2, r0, #0x10\n\t"
        "	ldr r1, _080C07A8\n\t"
        "	lsls r0, r2, #3\n\t"
        "	subs r0, r0, r2\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r1, [r0, #6]\n\t"
        "	strb r1, [r7]\n\t"
        "	ldrb r0, [r0, #7]\n\t"
        "	strb r0, [r7, #1]\n\t"
        "	ldr r2, [sp, #8]\n\t"
        "	cmp r1, r2\n\t"
        "	bne _080C06FE\n\t"
        "	cmp r0, sl\n\t"
        "	beq _080C0708\n\t"
        "_080C06FE:\n\t"
        "	cmp r1, sl\n\t"
        "	bne _080C071C\n\t"
        "	ldr r1, [sp, #8]\n\t"
        "	cmp r0, r1\n\t"
        "	bne _080C071C\n\t"
        "_080C0708:\n\t"
        "	ldr r2, _080C07A0\n\t"
        "	ldr r0, [r2]\n\t"
        "	lsls r1, r6, #2\n\t"
        "	adds r1, r0, r1\n\t"
        "	adds r0, r0, r4\n\t"
        "	ldr r0, [r0]\n\t"
        "	str r0, [r1]\n\t"
        "	adds r0, r6, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r6, r0, #0x10\n\t"
        "_080C071C:\n\t"
        "	adds r0, r5, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r5, r0, #0x10\n\t"
        "	ldr r1, _080C07A0\n\t"
        "	ldr r0, [r1]\n\t"
        "	ldr r2, _080C07A4\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r5, r0\n\t"
        "	blo _080C06C8\n\t"
        "_080C0730:\n\t"
        "	ldr r1, _080C07A0\n\t"
        "	ldr r0, [r1]\n\t"
        "	ldr r2, _080C07A4\n\t"
        "	adds r0, r0, r2\n\t"
        "	strh r6, [r0]\n\t"
        "_080C073A:\n\t"
        "	ldr r1, _080C07A0\n\t"
        "	ldr r0, [r1]\n\t"
        "	ldr r2, _080C07A4\n\t"
        "	adds r1, r0, r2\n\t"
        "	ldrh r0, [r1]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080C078E\n\t"
        "	adds r5, r0, #0\n\t"
        "	ldr r0, _080C07AC\n\t"
        "	cmp r5, r0\n\t"
        "	bhi _080C078E\n\t"
        "	ldr r4, _080C07A0\n\t"
        "	movs r1, #2\n\t"
        "	rsbs r1, r1, #0\n\t"
        "	mov sl, r1\n\t"
        "	movs r2, #3\n\t"
        "	rsbs r2, r2, #0\n\t"
        "	mov sb, r2\n\t"
        "	mov r8, r0\n\t"
        "	ldr r0, _080C07B0\n\t"
        "	adds r7, r0, #0\n\t"
        "_080C0764:\n\t"
        "	ldr r1, [r4]\n\t"
        "	lsls r3, r5, #2\n\t"
        "	adds r1, r1, r3\n\t"
        "	ldrh r0, [r1]\n\t"
        "	orrs r0, r7\n\t"
        "	strh r0, [r1]\n\t"
        "	ldrb r2, [r1, #2]\n\t"
        "	mov r0, sl\n\t"
        "	ands r0, r2\n\t"
        "	strb r0, [r1, #2]\n\t"
        "	ldr r1, [r4]\n\t"
        "	adds r1, r1, r3\n\t"
        "	ldrb r2, [r1, #2]\n\t"
        "	mov r0, sb\n\t"
        "	ands r0, r2\n\t"
        "	strb r0, [r1, #2]\n\t"
        "	adds r0, r5, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r5, r0, #0x10\n\t"
        "	cmp r5, r8\n\t"
        "	bls _080C0764\n\t"
        "_080C078E:\n\t"
        "	adds r0, r6, #0\n\t"
        "	add sp, #0x14\n\t"
        "	pop {r3, r4, r5}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	mov sl, r5\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        "	.align 2, 0\n\t"
        "_080C07A0: .4byte sPokedexView\n\t"
        "_080C07A4: .4byte 0x0000060C\n\t"
        "_080C07A8: .4byte gSpeciesInfo\n\t"
        "_080C07AC: .4byte 0x181\n\t"
        "_080C07B0: .4byte 0x0000FFFF\n\t"
        ".syntax divided\n\t"
    );
}

static u8 LoadSearchMenu(void)
{
    return CreateTask(Task_LoadSearchMenu, 0);
}

__attribute__((naked)) static void PrintSearchText(const u8 *str, u32 x, u32 y)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	sub sp, #0x18\n\t"
        "	adds r5, r1, #0\n\t"
        "	adds r3, r2, #0\n\t"
        "	lsls r3, r3, #0x18\n\t"
        "	add r1, sp, #0x14\n\t"
        "	movs r4, #0\n\t"
        "	strb r4, [r1]\n\t"
        "	adds r2, r1, #0\n\t"
        "	movs r1, #0xf\n\t"
        "	strb r1, [r2, #1]\n\t"
        "	movs r1, #2\n\t"
        "	strb r1, [r2, #2]\n\t"
        "	lsls r5, r5, #0x1b\n\t"
        "	lsrs r5, r5, #0x18\n\t"
        "	lsrs r3, r3, #0x15\n\t"
        "	adds r3, #2\n\t"
        "	lsls r3, r3, #0x18\n\t"
        "	lsrs r3, r3, #0x18\n\t"
        "	str r4, [sp]\n\t"
        "	str r4, [sp, #4]\n\t"
        "	str r2, [sp, #8]\n\t"
        "	subs r1, #3\n\t"
        "	str r1, [sp, #0xc]\n\t"
        "	str r0, [sp, #0x10]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	adds r2, r5, #0\n\t"
        "	bl AddTextPrinterParameterized4\n\t"
        "	add sp, #0x18\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) static void ClearSearchMenuRect(u32 x, u32 y, u32 width, u32 height)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	sub sp, #8\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	lsrs r1, r1, #0x18\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	lsrs r2, r2, #0x18\n\t"
        "	lsls r3, r3, #0x18\n\t"
        "	lsrs r3, r3, #0x18\n\t"
        "	lsls r4, r0, #3\n\t"
        "	lsls r5, r1, #3\n\t"
        "	subs r0, #1\n\t"
        "	subs r2, r2, r0\n\t"
        "	lsls r2, r2, #0x13\n\t"
        "	lsrs r2, r2, #0x10\n\t"
        "	str r2, [sp]\n\t"
        "	subs r1, #1\n\t"
        "	subs r3, r3, r1\n\t"
        "	lsls r3, r3, #0x13\n\t"
        "	lsrs r3, r3, #0x10\n\t"
        "	str r3, [sp, #4]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #0\n\t"
        "	adds r2, r4, #0\n\t"
        "	adds r3, r5, #0\n\t"
        "	bl FillWindowPixelRect\n\t"
        "	add sp, #8\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        ".syntax divided\n\t"
    );
}

// Search task data
#define tTopBarItem             data[0]
#define tMenuItem               data[1]
#define tCursorPos_Mode         data[2]
#define tScrollOffset_Mode      data[3]
#define tCursorPos_Order        data[4]
#define tScrollOffset_Order     data[5]
#define tCursorPos_Name         data[6]
#define tScrollOffset_Name      data[7]
#define tCursorPos_Color        data[8]
#define tScrollOffset_Color     data[9]
#define tCursorPos_TypeLeft     data[10]
#define tScrollOffset_TypeLeft  data[11]
#define tCursorPos_TypeRight    data[12]
#define tScrollOffset_TypeRight data[13]
#define tCursorPos              data[14]
#define tScrollOffset           data[15]

static void Task_LoadSearchMenu(u8 taskId)
{
    u16 i;

    switch (gMain.state)
    {
    default:
    case 0:
        if (!gPaletteFade.active)
        {
            sPokedexView->currentPage = PAGE_SEARCH;
            ResetOtherVideoRegisters(0);
            ResetBgsAndClearDma3BusyFlags(0);
            InitBgsFromTemplates(0, sSearchMenu_BgTemplate, ARRAY_COUNT(sSearchMenu_BgTemplate));
            SetBgTilemapBuffer(3, AllocZeroed(BG_SCREEN_SIZE));
            SetBgTilemapBuffer(2, AllocZeroed(BG_SCREEN_SIZE));
            SetBgTilemapBuffer(1, AllocZeroed(BG_SCREEN_SIZE));
            SetBgTilemapBuffer(0, AllocZeroed(BG_SCREEN_SIZE));
            InitWindows(sSearchMenu_WindowTemplate);
            DeactivateAllTextPrinters();
            PutWindowTilemap(0);
            DecompressAndLoadBgGfxUsingHeap(3, gPokedexSearchMenu_Gfx, 0x2000, 0, 0);

            if (!IsNationalPokedexEnabled())
                CopyToBgTilemapBuffer(3, gPokedexSearchMenuHoenn_Tilemap, 0, 0);
            else
                CopyToBgTilemapBuffer(3, gPokedexSearchMenuNational_Tilemap, 0, 0);
            LoadPalette(gPokedexSearchMenu_Pal + 1, BG_PLTT_ID(0) + 1, PLTT_SIZEOF(4 * 16 - 1));
            gMain.state = 1;
        }
        break;
    case 1:
        LoadCompressedSpriteSheet(sInterfaceSpriteSheet);
        LoadSpritePalettes(sInterfaceSpritePalette);
        CreateSearchParameterScrollArrows(taskId);
        for (i = 0; i < NUM_TASK_DATA; i++)
            gTasks[taskId].data[i] = 0;
        SetDefaultSearchModeAndOrder(taskId);
        HighlightSelectedSearchTopBarItem(SEARCH_TOPBAR_SEARCH);
        PrintSelectedSearchParameters(taskId);
        CopyWindowToVram(0, COPYWIN_FULL);
        CopyBgTilemapBufferToVram(1);
        CopyBgTilemapBufferToVram(2);
        CopyBgTilemapBufferToVram(3);
        gMain.state++;
        break;
    case 2:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        gMain.state++;
        break;
    case 3:
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_BLDALPHA, 0);
        SetGpuReg(REG_OFFSET_BLDY, 0);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
        HideBg(0);
        ShowBg(1);
        ShowBg(2);
        ShowBg(3);
        gMain.state++;
        break;
    case 4:
        if (!gPaletteFade.active)
        {
            gTasks[taskId].func = Task_SwitchToSearchMenuTopBar;
            gMain.state = 0;
        }
        break;
    }
}

static void FreeSearchWindowAndBgBuffers(void)
{
    void *tilemapBuffer;

    FreeAllWindowBuffers();
    tilemapBuffer = GetBgTilemapBuffer(0);
    if (tilemapBuffer)
        Free(tilemapBuffer);
    tilemapBuffer = GetBgTilemapBuffer(1);
    if (tilemapBuffer)
        Free(tilemapBuffer);
    tilemapBuffer = GetBgTilemapBuffer(2);
    if (tilemapBuffer)
        Free(tilemapBuffer);
    tilemapBuffer = GetBgTilemapBuffer(3);
    if (tilemapBuffer)
        Free(tilemapBuffer);
}

static void Task_SwitchToSearchMenuTopBar(u8 taskId)
{
    HighlightSelectedSearchTopBarItem(gTasks[taskId].tTopBarItem);
    PrintSelectedSearchParameters(taskId);
    CopyWindowToVram(0, COPYWIN_GFX);
    CopyBgTilemapBufferToVram(3);
    gTasks[taskId].func = Task_HandleSearchTopBarInput;
}

static void Task_HandleSearchTopBarInput(u8 taskId)
{
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_PC_OFF);
        gTasks[taskId].func = Task_ExitSearch;
        return;
    }
    if (JOY_NEW(A_BUTTON))
    {
        switch (gTasks[taskId].tTopBarItem)
        {
        case SEARCH_TOPBAR_SEARCH:
            PlaySE(SE_PIN);
            gTasks[taskId].tMenuItem = SEARCH_NAME;
            gTasks[taskId].func = Task_SwitchToSearchMenu;
            break;
        case SEARCH_TOPBAR_SHIFT:
            PlaySE(SE_PIN);
            gTasks[taskId].tMenuItem = SEARCH_ORDER;
            gTasks[taskId].func = Task_SwitchToSearchMenu;
            break;
        case SEARCH_TOPBAR_CANCEL:
            PlaySE(SE_PC_OFF);
            gTasks[taskId].func = Task_ExitSearch;
            break;
        }
        return;
    }
    if (JOY_NEW(DPAD_LEFT) && gTasks[taskId].tTopBarItem > SEARCH_TOPBAR_SEARCH)
    {
        PlaySE(SE_DEX_PAGE);
        gTasks[taskId].tTopBarItem--;
        HighlightSelectedSearchTopBarItem(gTasks[taskId].tTopBarItem);
        CopyWindowToVram(0, COPYWIN_GFX);
        CopyBgTilemapBufferToVram(3);
    }
    if (JOY_NEW(DPAD_RIGHT) && gTasks[taskId].tTopBarItem < SEARCH_TOPBAR_CANCEL)
    {
        PlaySE(SE_DEX_PAGE);
        gTasks[taskId].tTopBarItem++;
        HighlightSelectedSearchTopBarItem(gTasks[taskId].tTopBarItem);
        CopyWindowToVram(0, COPYWIN_GFX);
        CopyBgTilemapBufferToVram(3);
    }
}

static void Task_SwitchToSearchMenu(u8 taskId)
{
    HighlightSelectedSearchMenuItem(gTasks[taskId].tTopBarItem, gTasks[taskId].tMenuItem);
    PrintSelectedSearchParameters(taskId);
    CopyWindowToVram(0, COPYWIN_GFX);
    CopyBgTilemapBufferToVram(3);
    gTasks[taskId].func = Task_HandleSearchMenuInput;
}

// Input for main search menu
__attribute__((naked)) static void Task_HandleSearchMenuInput(u8 taskId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r5, r0, #0x18\n\t"
        "	ldr r1, _080C0CA4\n\t"
        "	lsls r0, r5, #2\n\t"
        "	adds r0, r0, r5\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #8\n\t"
        "	ldrsh r0, [r0, r1]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080C0CB0\n\t"
        "	bl IsNationalPokedexEnabled\n\t"
        "	ldr r6, _080C0CA8\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080C0CBC\n\t"
        "	ldr r6, _080C0CAC\n\t"
        "	b _080C0CBC\n\t"
        "	.align 2, 0\n\t"
        "_080C0CA4: .4byte gTasks\n\t"
        "_080C0CA8: .4byte sSearchMovementMap_ShiftNatDex\n\t"
        "_080C0CAC: .4byte sSearchMovementMap_ShiftHoennDex\n\t"
        "_080C0CB0:\n\t"
        "	bl IsNationalPokedexEnabled\n\t"
        "	ldr r6, _080C0CE8\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080C0CBC\n\t"
        "	ldr r6, _080C0CEC\n\t"
        "_080C0CBC:\n\t"
        "	ldr r0, _080C0CF0\n\t"
        "	ldrh r1, [r0, #0x2e]\n\t"
        "	movs r0, #2\n\t"
        "	ands r0, r1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r3, r0, #0x10\n\t"
        "	cmp r3, #0\n\t"
        "	beq _080C0CFC\n\t"
        "	movs r0, #0x17\n\t"
        "	bl PlaySE\n\t"
        "	adds r0, r5, #0\n\t"
        "	bl SetDefaultSearchModeAndOrder\n\t"
        "	ldr r0, _080C0CF4\n\t"
        "	lsls r1, r5, #2\n\t"
        "	adds r1, r1, r5\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldr r0, _080C0CF8\n\t"
        "	str r0, [r1]\n\t"
        "	b _080C0F14\n\t"
        "	.align 2, 0\n\t"
        "_080C0CE8: .4byte sSearchMovementMap_SearchNatDex\n\t"
        "_080C0CEC: .4byte sSearchMovementMap_SearchHoennDex\n\t"
        "_080C0CF0: .4byte gMain\n\t"
        "_080C0CF4: .4byte gTasks\n\t"
        "_080C0CF8: .4byte Task_SwitchToSearchMenuTopBar + 1\n\t"
        "_080C0CFC:\n\t"
        "	movs r0, #1\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080C0DF0\n\t"
        "	ldr r0, _080C0D8C\n\t"
        "	lsls r1, r5, #2\n\t"
        "	adds r1, r1, r5\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r6, r1, r0\n\t"
        "	movs r2, #0xa\n\t"
        "	ldrsh r0, [r6, r2]\n\t"
        "	cmp r0, #6\n\t"
        "	bne _080C0DE0\n\t"
        "	movs r1, #8\n\t"
        "	ldrsh r0, [r6, r1]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080C0DAC\n\t"
        "	ldr r1, _080C0D90\n\t"
        "	movs r0, #0x40\n\t"
        "	strb r0, [r1]\n\t"
        "	ldr r7, _080C0D94\n\t"
        "	ldr r1, [r7]\n\t"
        "	ldr r0, _080C0D98\n\t"
        "	adds r2, r1, r0\n\t"
        "	movs r0, #0x40\n\t"
        "	strh r0, [r2]\n\t"
        "	ldr r0, _080C0D9C\n\t"
        "	strh r3, [r0]\n\t"
        "	movs r2, #0xc2\n\t"
        "	lsls r2, r2, #3\n\t"
        "	adds r1, r1, r2\n\t"
        "	strh r3, [r1]\n\t"
        "	adds r0, r5, #0\n\t"
        "	movs r1, #5\n\t"
        "	bl GetSearchModeSelection\n\t"
        "	ldr r4, _080C0DA0\n\t"
        "	ldr r1, [r4]\n\t"
        "	strb r0, [r1, #0x19]\n\t"
        "	bl IsNationalPokedexEnabled\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080C0D58\n\t"
        "	ldr r1, [r4]\n\t"
        "	movs r0, #0\n\t"
        "	strb r0, [r1, #0x19]\n\t"
        "_080C0D58:\n\t"
        "	ldr r0, [r7]\n\t"
        "	ldr r1, [r4]\n\t"
        "	ldrb r1, [r1, #0x19]\n\t"
        "	ldr r2, _080C0DA4\n\t"
        "	adds r0, r0, r2\n\t"
        "	strh r1, [r0]\n\t"
        "	adds r0, r5, #0\n\t"
        "	movs r1, #4\n\t"
        "	bl GetSearchModeSelection\n\t"
        "	ldr r1, [r4]\n\t"
        "	strb r0, [r1, #0x18]\n\t"
        "	ldr r0, [r7]\n\t"
        "	ldr r1, [r4]\n\t"
        "	ldrb r1, [r1, #0x18]\n\t"
        "	movs r2, #0xc3\n\t"
        "	lsls r2, r2, #3\n\t"
        "	adds r0, r0, r2\n\t"
        "	strh r1, [r0]\n\t"
        "	movs r0, #3\n\t"
        "	bl PlaySE\n\t"
        "	ldr r0, _080C0DA8\n\t"
        "	str r0, [r6]\n\t"
        "	b _080C0F14\n\t"
        "	.align 2, 0\n\t"
        "_080C0D8C: .4byte gTasks\n\t"
        "_080C0D90: .4byte sPokeBallRotation\n\t"
        "_080C0D94: .4byte sPokedexView\n\t"
        "_080C0D98: .4byte 0x0000062A\n\t"
        "_080C0D9C: .4byte sLastSelectedPokemon\n\t"
        "_080C0DA0: .4byte gSaveBlock2Ptr\n\t"
        "_080C0DA4: .4byte 0x00000614\n\t"
        "_080C0DA8: .4byte Task_ExitSearch + 1\n\t"
        "_080C0DAC:\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #0xe\n\t"
        "	movs r2, #0x1d\n\t"
        "	movs r3, #0x13\n\t"
        "	bl ClearSearchMenuRect\n\t"
        "	ldr r0, _080C0DD8\n\t"
        "	movs r1, #2\n\t"
        "	movs r2, #0xf\n\t"
        "	bl PrintSearchText\n\t"
        "	ldr r0, _080C0DDC\n\t"
        "	str r0, [r6]\n\t"
        "	movs r0, #0x70\n\t"
        "	bl PlaySE\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #2\n\t"
        "	bl CopyWindowToVram\n\t"
        "	b _080C0F14\n\t"
        "	.align 2, 0\n\t"
        "_080C0DD8: .4byte gText_SearchingPleaseWait\n\t"
        "_080C0DDC: .4byte Task_StartPokedexSearch + 1\n\t"
        "_080C0DE0:\n\t"
        "	movs r0, #0x15\n\t"
        "	bl PlaySE\n\t"
        "	ldr r0, _080C0DEC\n\t"
        "	str r0, [r6]\n\t"
        "	b _080C0F14\n\t"
        "	.align 2, 0\n\t"
        "_080C0DEC: .4byte Task_SelectSearchMenuItem + 1\n\t"
        "_080C0DF0:\n\t"
        "	movs r0, #0x20\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080C0E36\n\t"
        "	ldr r1, _080C0F1C\n\t"
        "	lsls r0, r5, #2\n\t"
        "	adds r0, r0, r5\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r4, r0, r1\n\t"
        "	movs r1, #0xa\n\t"
        "	ldrsh r0, [r4, r1]\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r6\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, #0xff\n\t"
        "	beq _080C0E36\n\t"
        "	movs r0, #5\n\t"
        "	bl PlaySE\n\t"
        "	movs r2, #0xa\n\t"
        "	ldrsh r0, [r4, r2]\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r6\n\t"
        "	ldrb r1, [r0]\n\t"
        "	strh r1, [r4, #0xa]\n\t"
        "	ldrb r0, [r4, #8]\n\t"
        "	bl HighlightSelectedSearchMenuItem\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #2\n\t"
        "	bl CopyWindowToVram\n\t"
        "	movs r0, #3\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "_080C0E36:\n\t"
        "	ldr r0, _080C0F20\n\t"
        "	ldrh r1, [r0, #0x2e]\n\t"
        "	movs r0, #0x10\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080C0E80\n\t"
        "	ldr r1, _080C0F1C\n\t"
        "	lsls r0, r5, #2\n\t"
        "	adds r0, r0, r5\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r4, r0, r1\n\t"
        "	movs r1, #0xa\n\t"
        "	ldrsh r0, [r4, r1]\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r6\n\t"
        "	ldrb r0, [r0, #1]\n\t"
        "	cmp r0, #0xff\n\t"
        "	beq _080C0E80\n\t"
        "	movs r0, #5\n\t"
        "	bl PlaySE\n\t"
        "	movs r2, #0xa\n\t"
        "	ldrsh r0, [r4, r2]\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r6\n\t"
        "	ldrb r1, [r0, #1]\n\t"
        "	strh r1, [r4, #0xa]\n\t"
        "	ldrb r0, [r4, #8]\n\t"
        "	bl HighlightSelectedSearchMenuItem\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #2\n\t"
        "	bl CopyWindowToVram\n\t"
        "	movs r0, #3\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "_080C0E80:\n\t"
        "	ldr r0, _080C0F20\n\t"
        "	ldrh r1, [r0, #0x2e]\n\t"
        "	movs r0, #0x40\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080C0ECA\n\t"
        "	ldr r1, _080C0F1C\n\t"
        "	lsls r0, r5, #2\n\t"
        "	adds r0, r0, r5\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r4, r0, r1\n\t"
        "	movs r1, #0xa\n\t"
        "	ldrsh r0, [r4, r1]\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r6\n\t"
        "	ldrb r0, [r0, #2]\n\t"
        "	cmp r0, #0xff\n\t"
        "	beq _080C0ECA\n\t"
        "	movs r0, #5\n\t"
        "	bl PlaySE\n\t"
        "	movs r2, #0xa\n\t"
        "	ldrsh r0, [r4, r2]\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r6\n\t"
        "	ldrb r1, [r0, #2]\n\t"
        "	strh r1, [r4, #0xa]\n\t"
        "	ldrb r0, [r4, #8]\n\t"
        "	bl HighlightSelectedSearchMenuItem\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #2\n\t"
        "	bl CopyWindowToVram\n\t"
        "	movs r0, #3\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "_080C0ECA:\n\t"
        "	ldr r0, _080C0F20\n\t"
        "	ldrh r1, [r0, #0x2e]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080C0F14\n\t"
        "	ldr r1, _080C0F1C\n\t"
        "	lsls r0, r5, #2\n\t"
        "	adds r0, r0, r5\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r4, r0, r1\n\t"
        "	movs r1, #0xa\n\t"
        "	ldrsh r0, [r4, r1]\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r6\n\t"
        "	ldrb r0, [r0, #3]\n\t"
        "	cmp r0, #0xff\n\t"
        "	beq _080C0F14\n\t"
        "	movs r0, #5\n\t"
        "	bl PlaySE\n\t"
        "	movs r2, #0xa\n\t"
        "	ldrsh r0, [r4, r2]\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r6\n\t"
        "	ldrb r1, [r0, #3]\n\t"
        "	strh r1, [r4, #0xa]\n\t"
        "	ldrb r0, [r4, #8]\n\t"
        "	bl HighlightSelectedSearchMenuItem\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #2\n\t"
        "	bl CopyWindowToVram\n\t"
        "	movs r0, #3\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "_080C0F14:\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080C0F1C: .4byte gTasks\n\t"
        "_080C0F20: .4byte gMain\n\t"
        ".syntax divided\n\t"
    );
}

static void Task_StartPokedexSearch(u8 taskId)
{
    u8 dexMode = GetSearchModeSelection(taskId, SEARCH_MODE);
    u8 order = GetSearchModeSelection(taskId, SEARCH_ORDER);
    u8 abcGroup = GetSearchModeSelection(taskId, SEARCH_NAME);
    u8 bodyColor = GetSearchModeSelection(taskId, SEARCH_COLOR);
    u8 type1 = GetSearchModeSelection(taskId, SEARCH_TYPE_LEFT);
    u8 type2 = GetSearchModeSelection(taskId, SEARCH_TYPE_RIGHT);

    DoPokedexSearch(dexMode, order, abcGroup, bodyColor, type1, type2);
    gTasks[taskId].func = Task_WaitAndCompleteSearch;
}

__attribute__((naked)) static void Task_WaitAndCompleteSearch(u8 taskId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, lr}\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r4, r0, #0x18\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080C1046\n\t"
        "	ldr r0, _080C1008\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _080C100C\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080C1014\n\t"
        "	movs r0, #0x1f\n\t"
        "	bl PlaySE\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #0xe\n\t"
        "	movs r2, #0x1d\n\t"
        "	movs r3, #0x13\n\t"
        "	bl ClearSearchMenuRect\n\t"
        "	ldr r0, _080C1010\n\t"
        "	movs r1, #2\n\t"
        "	movs r2, #0xf\n\t"
        "	bl PrintSearchText\n\t"
        "	b _080C1030\n\t"
        "	.align 2, 0\n\t"
        "_080C1008: .4byte sPokedexView\n\t"
        "_080C100C: .4byte 0x0000060C\n\t"
        "_080C1010: .4byte gText_SearchCompleted\n\t"
        "_080C1014:\n\t"
        "	movs r0, #0x20\n\t"
        "	bl PlaySE\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #0xe\n\t"
        "	movs r2, #0x1d\n\t"
        "	movs r3, #0x13\n\t"
        "	bl ClearSearchMenuRect\n\t"
        "	ldr r0, _080C104C\n\t"
        "	movs r1, #2\n\t"
        "	movs r2, #0xf\n\t"
        "	bl PrintSearchText\n\t"
        "_080C1030:\n\t"
        "	ldr r0, _080C1050\n\t"
        "	lsls r1, r4, #2\n\t"
        "	adds r1, r1, r4\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldr r0, _080C1054\n\t"
        "	str r0, [r1]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #2\n\t"
        "	bl CopyWindowToVram\n\t"
        "_080C1046:\n\t"
        "	pop {r4}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080C104C: .4byte gText_NoMatchingPkmnWereFound\n\t"
        "_080C1050: .4byte gTasks\n\t"
        "_080C1054: .4byte Task_SearchCompleteWaitForInput + 1\n\t"
        ".syntax divided\n\t"
    );
}

static void Task_SearchCompleteWaitForInput(u8 taskId)
{
    if (JOY_NEW(A_BUTTON))
    {
        if (sPokedexView->pokemonListCount != 0)
        {
            // Return to dex list and show search results
            sPokedexView->screenSwitchState = 1;
            sPokedexView->dexMode = GetSearchModeSelection(taskId, SEARCH_MODE);
            sPokedexView->dexOrder = GetSearchModeSelection(taskId, SEARCH_ORDER);
            gTasks[taskId].func = Task_ExitSearch;
            PlaySE(SE_PC_OFF);
        }
        else
        {
            gTasks[taskId].func = Task_SwitchToSearchMenu;
            PlaySE(SE_BALL);
        }
    }
}

__attribute__((naked)) static void Task_SelectSearchMenuItem(u8 taskId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	adds r5, r0, #0\n\t"
        "	lsls r5, r5, #0x18\n\t"
        "	lsrs r5, r5, #0x18\n\t"
        "	movs r0, #0\n\t"
        "	bl DrawOrEraseSearchParameterBox\n\t"
        "	ldr r2, _080C116C\n\t"
        "	lsls r1, r5, #2\n\t"
        "	adds r1, r1, r5\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r6, r1, r2\n\t"
        "	ldrb r0, [r6, #0xa]\n\t"
        "	adds r2, #8\n\t"
        "	adds r1, r1, r2\n\t"
        "	ldr r2, _080C1170\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrb r4, [r0, #4]\n\t"
        "	lsls r4, r4, #1\n\t"
        "	adds r4, r1, r4\n\t"
        "	ldrb r0, [r0, #5]\n\t"
        "	lsls r0, r0, #1\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r4]\n\t"
        "	strh r0, [r6, #0x24]\n\t"
        "	ldrh r0, [r1]\n\t"
        "	strh r0, [r6, #0x26]\n\t"
        "	adds r0, r5, #0\n\t"
        "	bl PrintSearchParameterText\n\t"
        "	ldr r0, _080C1174\n\t"
        "	ldrh r2, [r4]\n\t"
        "	lsls r2, r2, #1\n\t"
        "	adds r2, #1\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	lsrs r2, r2, #0x18\n\t"
        "	movs r1, #0x12\n\t"
        "	bl PrintSearchText\n\t"
        "	ldr r0, _080C1178\n\t"
        "	str r0, [r6]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #2\n\t"
        "	bl CopyWindowToVram\n\t"
        "	movs r0, #3\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080C116C: .4byte gTasks\n\t"
        "_080C1170: .4byte sSearchOptions\n\t"
        "_080C1174: .4byte gText_SelectorArrow\n\t"
        "_080C1178: .4byte Task_HandleSearchParameterInput + 1\n\t"
        ".syntax divided\n\t"
    );
}

// Input for scrolling parameter box in right column
__attribute__((naked)) static void Task_HandleSearchParameterInput(u8 taskId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, r8\n\t"
        "	push {r7}\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r7, r0, #0x18\n\t"
        "	ldr r3, _080C11DC\n\t"
        "	lsls r2, r7, #2\n\t"
        "	adds r2, r2, r7\n\t"
        "	lsls r2, r2, #3\n\t"
        "	adds r5, r2, r3\n\t"
        "	ldrb r1, [r5, #0xa]\n\t"
        "	ldr r0, _080C11E0\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldr r0, [r1]\n\t"
        "	mov r8, r0\n\t"
        "	adds r3, #8\n\t"
        "	adds r2, r2, r3\n\t"
        "	ldrb r0, [r1, #4]\n\t"
        "	lsls r0, r0, #1\n\t"
        "	adds r4, r2, r0\n\t"
        "	ldrb r0, [r1, #5]\n\t"
        "	lsls r0, r0, #1\n\t"
        "	adds r6, r2, r0\n\t"
        "	ldrh r0, [r1, #6]\n\t"
        "	subs r0, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r2, r0, #0x10\n\t"
        "	ldr r0, _080C11E4\n\t"
        "	mov ip, r0\n\t"
        "	ldrh r1, [r0, #0x2e]\n\t"
        "	movs r0, #1\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080C11E8\n\t"
        "	movs r0, #0x15\n\t"
        "	bl PlaySE\n\t"
        "	movs r0, #0x12\n\t"
        "	movs r1, #1\n\t"
        "	movs r2, #0x1c\n\t"
        "	movs r3, #0xc\n\t"
        "	bl ClearSearchMenuRect\n\t"
        "	movs r0, #1\n\t"
        "	bl DrawOrEraseSearchParameterBox\n\t"
        "	b _080C1210\n\t"
        "	.align 2, 0\n\t"
        "_080C11DC: .4byte gTasks\n\t"
        "_080C11E0: .4byte sSearchOptions\n\t"
        "_080C11E4: .4byte gMain\n\t"
        "_080C11E8:\n\t"
        "	movs r0, #2\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080C1228\n\t"
        "	movs r0, #0x17\n\t"
        "	bl PlaySE\n\t"
        "	movs r0, #0x12\n\t"
        "	movs r1, #1\n\t"
        "	movs r2, #0x1c\n\t"
        "	movs r3, #0xc\n\t"
        "	bl ClearSearchMenuRect\n\t"
        "	movs r0, #1\n\t"
        "	bl DrawOrEraseSearchParameterBox\n\t"
        "	ldrh r0, [r5, #0x24]\n\t"
        "	strh r0, [r4]\n\t"
        "	ldrh r0, [r5, #0x26]\n\t"
        "	strh r0, [r6]\n\t"
        "_080C1210:\n\t"
        "	ldr r0, _080C1224\n\t"
        "	str r0, [r5]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #2\n\t"
        "	bl CopyWindowToVram\n\t"
        "	movs r0, #3\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "	b _080C136C\n\t"
        "	.align 2, 0\n\t"
        "_080C1224: .4byte Task_SwitchToSearchMenu + 1\n\t"
        "_080C1228:\n\t"
        "	movs r3, #0\n\t"
        "	mov r0, ip\n\t"
        "	ldrh r1, [r0, #0x30]\n\t"
        "	movs r0, #0x40\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080C12D0\n\t"
        "	ldrh r0, [r4]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080C1274\n\t"
        "	adds r3, r0, #0\n\t"
        "	lsls r3, r3, #1\n\t"
        "	adds r1, r3, #1\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	lsrs r1, r1, #0x18\n\t"
        "	adds r3, #2\n\t"
        "	lsls r3, r3, #0x18\n\t"
        "	lsrs r3, r3, #0x18\n\t"
        "	movs r0, #0x12\n\t"
        "	movs r2, #0x12\n\t"
        "	bl ClearSearchMenuRect\n\t"
        "	ldrh r0, [r4]\n\t"
        "	subs r0, #1\n\t"
        "	strh r0, [r4]\n\t"
        "	ldr r0, _080C1270\n\t"
        "	ldrh r2, [r4]\n\t"
        "	lsls r2, r2, #1\n\t"
        "	adds r2, #1\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	lsrs r2, r2, #0x18\n\t"
        "	movs r1, #0x12\n\t"
        "	bl PrintSearchText\n\t"
        "	b _080C129C\n\t"
        "	.align 2, 0\n\t"
        "_080C1270: .4byte gText_SelectorArrow\n\t"
        "_080C1274:\n\t"
        "	ldrh r0, [r6]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080C1298\n\t"
        "	subs r0, #1\n\t"
        "	strh r0, [r6]\n\t"
        "	adds r0, r7, #0\n\t"
        "	bl PrintSearchParameterText\n\t"
        "	ldr r0, _080C12CC\n\t"
        "	ldrh r2, [r4]\n\t"
        "	lsls r2, r2, #1\n\t"
        "	adds r2, #1\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	lsrs r2, r2, #0x18\n\t"
        "	movs r1, #0x12\n\t"
        "	bl PrintSearchText\n\t"
        "	movs r3, #1\n\t"
        "_080C1298:\n\t"
        "	cmp r3, #0\n\t"
        "	beq _080C136C\n\t"
        "_080C129C:\n\t"
        "	movs r0, #5\n\t"
        "	bl PlaySE\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #0xe\n\t"
        "	movs r2, #0x1d\n\t"
        "	movs r3, #0x13\n\t"
        "	bl ClearSearchMenuRect\n\t"
        "	ldrh r0, [r4]\n\t"
        "	ldrh r1, [r6]\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #3\n\t"
        "	add r0, r8\n\t"
        "	ldr r0, [r0]\n\t"
        "	movs r1, #2\n\t"
        "	movs r2, #0xf\n\t"
        "	bl PrintSearchText\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #2\n\t"
        "	bl CopyWindowToVram\n\t"
        "	b _080C136C\n\t"
        "	.align 2, 0\n\t"
        "_080C12CC: .4byte gText_SelectorArrow\n\t"
        "_080C12D0:\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080C136C\n\t"
        "	ldrh r0, [r4]\n\t"
        "	cmp r0, #4\n\t"
        "	bhi _080C1318\n\t"
        "	cmp r0, r2\n\t"
        "	bhs _080C1318\n\t"
        "	adds r3, r0, #0\n\t"
        "	lsls r3, r3, #1\n\t"
        "	adds r1, r3, #1\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	lsrs r1, r1, #0x18\n\t"
        "	adds r3, #2\n\t"
        "	lsls r3, r3, #0x18\n\t"
        "	lsrs r3, r3, #0x18\n\t"
        "	movs r0, #0x12\n\t"
        "	movs r2, #0x12\n\t"
        "	bl ClearSearchMenuRect\n\t"
        "	ldrh r0, [r4]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r4]\n\t"
        "	ldr r0, _080C1314\n\t"
        "	ldrh r2, [r4]\n\t"
        "	lsls r2, r2, #1\n\t"
        "	adds r2, #1\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	lsrs r2, r2, #0x18\n\t"
        "	movs r1, #0x12\n\t"
        "	bl PrintSearchText\n\t"
        "	b _080C133E\n\t"
        "	.align 2, 0\n\t"
        "_080C1314: .4byte gText_SelectorArrow\n\t"
        "_080C1318:\n\t"
        "	cmp r2, #5\n\t"
        "	bls _080C133A\n\t"
        "	ldrh r1, [r6]\n\t"
        "	subs r0, r2, #5\n\t"
        "	cmp r1, r0\n\t"
        "	bge _080C133A\n\t"
        "	adds r0, r1, #1\n\t"
        "	strh r0, [r6]\n\t"
        "	adds r0, r7, #0\n\t"
        "	bl PrintSearchParameterText\n\t"
        "	ldr r0, _080C1378\n\t"
        "	movs r1, #0x12\n\t"
        "	movs r2, #0xb\n\t"
        "	bl PrintSearchText\n\t"
        "	movs r3, #1\n\t"
        "_080C133A:\n\t"
        "	cmp r3, #0\n\t"
        "	beq _080C136C\n\t"
        "_080C133E:\n\t"
        "	movs r0, #5\n\t"
        "	bl PlaySE\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #0xe\n\t"
        "	movs r2, #0x1d\n\t"
        "	movs r3, #0x13\n\t"
        "	bl ClearSearchMenuRect\n\t"
        "	ldrh r0, [r4]\n\t"
        "	ldrh r1, [r6]\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #3\n\t"
        "	add r0, r8\n\t"
        "	ldr r0, [r0]\n\t"
        "	movs r1, #2\n\t"
        "	movs r2, #0xf\n\t"
        "	bl PrintSearchText\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #2\n\t"
        "	bl CopyWindowToVram\n\t"
        "_080C136C:\n\t"
        "	pop {r3}\n\t"
        "	mov r8, r3\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080C1378: .4byte gText_SelectorArrow\n\t"
        ".syntax divided\n\t"
    );
}

static void Task_ExitSearch(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_ExitSearchWaitForFade;
}

static void Task_ExitSearchWaitForFade(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        FreeSearchWindowAndBgBuffers();
        DestroyTask(taskId);
    }
}

void SetSearchRectHighlight(u8 flags, u8 x, u8 y, u8 width)
{
    u16 i;
    u16 temp; //should be a pointer, but does not match as one
    u32 ptr = (u32)GetBgTilemapBuffer(3); //same as above

    for (i = 0; i < width; i++)
    {
        temp = *(u16 *)(ptr + (y + 0) * 64 + (x + i) * 2);
        temp &= 0x0fff;
        temp |= (flags << 12);
        *(u16 *)(ptr + (y + 0) * 64 + (x + i) * 2) = temp;

        temp = *(u16 *)(ptr + (y + 1) * 64 + (x + i) * 2);
        temp &= 0x0fff;
        temp |= (flags << 12);
        *(u16 *)(ptr + (y + 1) * 64 + (x + i) * 2) = temp;
    }
}

#define SEARCH_BG_SEARCH                SEARCH_TOPBAR_SEARCH
#define SEARCH_BG_SHIFT                 SEARCH_TOPBAR_SHIFT
#define SEARCH_BG_CANCEL                SEARCH_TOPBAR_CANCEL
#define SEARCH_BG_NAME                  (SEARCH_NAME + SEARCH_TOPBAR_COUNT)
#define SEARCH_BG_COLOR                 (SEARCH_COLOR + SEARCH_TOPBAR_COUNT)
#define SEARCH_BG_TYPE_SELECTION_LEFT   (SEARCH_TYPE_LEFT + SEARCH_TOPBAR_COUNT)
#define SEARCH_BG_TYPE_SELECTION_RIGHT  (SEARCH_TYPE_RIGHT + SEARCH_TOPBAR_COUNT)
#define SEARCH_BG_ORDER                 (SEARCH_ORDER + SEARCH_TOPBAR_COUNT)
#define SEARCH_BG_MODE                  (SEARCH_MODE + SEARCH_TOPBAR_COUNT)
#define SEARCH_BG_OK                    (SEARCH_OK + SEARCH_TOPBAR_COUNT)
#define SEARCH_BG_TYPE_TITLE            (SEARCH_COUNT + SEARCH_TOPBAR_COUNT)

static void DrawSearchMenuItemBgHighlight(u8 searchBg, bool8 unselected, bool8 disabled)
{
    u8 highlightFlags = (unselected & 1) | ((disabled & 1) << 1);

    switch (searchBg)
    {
    case SEARCH_BG_SEARCH:
    case SEARCH_BG_SHIFT:
    case SEARCH_BG_CANCEL:
        SetSearchRectHighlight(highlightFlags, sSearchMenuTopBarItems[searchBg].highlightX, sSearchMenuTopBarItems[searchBg].highlightY, sSearchMenuTopBarItems[searchBg].highlightWidth);
        break;
    case SEARCH_BG_NAME:
    case SEARCH_BG_COLOR:
    case SEARCH_BG_ORDER:
    case SEARCH_BG_MODE:
        SetSearchRectHighlight(highlightFlags, sSearchMenuItems[searchBg - SEARCH_TOPBAR_COUNT].titleBgX, sSearchMenuItems[searchBg - SEARCH_TOPBAR_COUNT].titleBgY, sSearchMenuItems[searchBg - SEARCH_TOPBAR_COUNT].titleBgWidth);
        // fall through, draw selectionBg for above
    case SEARCH_BG_TYPE_SELECTION_LEFT:
    case SEARCH_BG_TYPE_SELECTION_RIGHT:
        SetSearchRectHighlight(highlightFlags, sSearchMenuItems[searchBg - SEARCH_TOPBAR_COUNT].selectionBgX, sSearchMenuItems[searchBg - SEARCH_TOPBAR_COUNT].selectionBgY, sSearchMenuItems[searchBg - SEARCH_TOPBAR_COUNT].selectionBgWidth);
        break;
    case SEARCH_BG_TYPE_TITLE:
        SetSearchRectHighlight(highlightFlags, sSearchMenuItems[SEARCH_TYPE_LEFT].titleBgX, sSearchMenuItems[SEARCH_TYPE_LEFT].titleBgY, sSearchMenuItems[SEARCH_TYPE_LEFT].titleBgWidth);
        break;
    case SEARCH_BG_OK:
        if (!IsNationalPokedexEnabled())
            SetSearchRectHighlight(highlightFlags, sSearchMenuItems[searchBg - SEARCH_TOPBAR_COUNT].titleBgX, sSearchMenuItems[searchBg - SEARCH_TOPBAR_COUNT].titleBgY - 2, sSearchMenuItems[searchBg - SEARCH_TOPBAR_COUNT].titleBgWidth);
        else
            SetSearchRectHighlight(highlightFlags, sSearchMenuItems[searchBg - SEARCH_TOPBAR_COUNT].titleBgX, sSearchMenuItems[searchBg - SEARCH_TOPBAR_COUNT].titleBgY, sSearchMenuItems[searchBg - SEARCH_TOPBAR_COUNT].titleBgWidth);
        break;
    }
}

static void SetInitialSearchMenuBgHighlights(u8 topBarItem)
{
    switch (topBarItem)
    {
    case SEARCH_TOPBAR_SEARCH:
        DrawSearchMenuItemBgHighlight(SEARCH_BG_SEARCH, FALSE, FALSE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_SHIFT, TRUE, FALSE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_CANCEL, TRUE, FALSE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_NAME, TRUE, FALSE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_COLOR, TRUE, FALSE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_TYPE_TITLE, TRUE, FALSE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_TYPE_SELECTION_LEFT, TRUE, FALSE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_TYPE_SELECTION_RIGHT, TRUE, FALSE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_ORDER, TRUE, FALSE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_MODE, TRUE, FALSE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_OK, TRUE, FALSE);
        break;
    case SEARCH_TOPBAR_SHIFT:
        DrawSearchMenuItemBgHighlight(SEARCH_BG_SEARCH, TRUE, FALSE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_SHIFT, FALSE, FALSE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_CANCEL, TRUE, FALSE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_NAME, TRUE, TRUE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_COLOR, TRUE, TRUE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_TYPE_TITLE, TRUE, TRUE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_TYPE_SELECTION_LEFT, TRUE, TRUE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_TYPE_SELECTION_RIGHT, TRUE, TRUE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_ORDER, TRUE, FALSE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_MODE, TRUE, FALSE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_OK, TRUE, FALSE);
        break;
    case SEARCH_TOPBAR_CANCEL:
        DrawSearchMenuItemBgHighlight(SEARCH_BG_SEARCH, TRUE, FALSE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_SHIFT, TRUE, FALSE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_CANCEL, FALSE, FALSE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_NAME, TRUE, TRUE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_COLOR, TRUE, TRUE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_TYPE_TITLE, TRUE, TRUE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_TYPE_SELECTION_LEFT, TRUE, TRUE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_TYPE_SELECTION_RIGHT, TRUE, TRUE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_ORDER, TRUE, TRUE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_MODE, TRUE, TRUE);
        DrawSearchMenuItemBgHighlight(SEARCH_BG_OK, TRUE, TRUE);
        break;
    }
}

__attribute__((naked)) static void HighlightSelectedSearchTopBarItem(u8 topBarItem)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, lr}\n\t"
        "	adds r4, r0, #0\n\t"
        "	lsls r4, r4, #0x18\n\t"
        "	lsrs r4, r4, #0x18\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl SetInitialSearchMenuBgHighlights\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #0xe\n\t"
        "	movs r2, #0x1d\n\t"
        "	movs r3, #0x13\n\t"
        "	bl ClearSearchMenuRect\n\t"
        "	ldr r0, _080C16B4\n\t"
        "	lsls r4, r4, #3\n\t"
        "	adds r4, r4, r0\n\t"
        "	ldr r0, [r4]\n\t"
        "	movs r1, #2\n\t"
        "	movs r2, #0xf\n\t"
        "	bl PrintSearchText\n\t"
        "	pop {r4}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080C16B4: .4byte sSearchMenuTopBarItems\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) static void HighlightSelectedSearchMenuItem(u8 topBarItem, u8 menuItem)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, lr}\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	lsrs r4, r1, #0x18\n\t"
        "	bl SetInitialSearchMenuBgHighlights\n\t"
        "	cmp r4, #6\n\t"
        "	bhi _080C1732\n\t"
        "	lsls r0, r4, #2\n\t"
        "	ldr r1, _080C16D4\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	mov pc, r0\n\t"
        "	.align 2, 0\n\t"
        "_080C16D4: .4byte _080C16D8\n\t"
        "_080C16D8:\n\t"
        "	.4byte _080C16F4\n\t"
        "	.4byte _080C16F8\n\t"
        "	.4byte _080C16FC\n\t"
        "	.4byte _080C170A\n\t"
        "	.4byte _080C1718\n\t"
        "	.4byte _080C171C\n\t"
        "	.4byte _080C1728\n\t"
        "_080C16F4:\n\t"
        "	movs r0, #3\n\t"
        "	b _080C171E\n\t"
        "_080C16F8:\n\t"
        "	movs r0, #4\n\t"
        "	b _080C171E\n\t"
        "_080C16FC:\n\t"
        "	movs r0, #0xa\n\t"
        "	movs r1, #0\n\t"
        "	movs r2, #0\n\t"
        "	bl DrawSearchMenuItemBgHighlight\n\t"
        "	movs r0, #5\n\t"
        "	b _080C171E\n\t"
        "_080C170A:\n\t"
        "	movs r0, #0xa\n\t"
        "	movs r1, #0\n\t"
        "	movs r2, #0\n\t"
        "	bl DrawSearchMenuItemBgHighlight\n\t"
        "	movs r0, #6\n\t"
        "	b _080C171E\n\t"
        "_080C1718:\n\t"
        "	movs r0, #7\n\t"
        "	b _080C171E\n\t"
        "_080C171C:\n\t"
        "	movs r0, #8\n\t"
        "_080C171E:\n\t"
        "	movs r1, #0\n\t"
        "	movs r2, #0\n\t"
        "	bl DrawSearchMenuItemBgHighlight\n\t"
        "	b _080C1732\n\t"
        "_080C1728:\n\t"
        "	movs r0, #9\n\t"
        "	movs r1, #0\n\t"
        "	movs r2, #0\n\t"
        "	bl DrawSearchMenuItemBgHighlight\n\t"
        "_080C1732:\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #0xe\n\t"
        "	movs r2, #0x1d\n\t"
        "	movs r3, #0x13\n\t"
        "	bl ClearSearchMenuRect\n\t"
        "	ldr r0, _080C1758\n\t"
        "	lsls r1, r4, #1\n\t"
        "	adds r1, r1, r4\n\t"
        "	lsls r1, r1, #2\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldr r0, [r1]\n\t"
        "	movs r1, #2\n\t"
        "	movs r2, #0xf\n\t"
        "	bl PrintSearchText\n\t"
        "	pop {r4}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080C1758: .4byte sSearchMenuItems\n\t"
        ".syntax divided\n\t"
    );
}

// Prints the currently selected search parameters in the search menu selection boxes
static void PrintSelectedSearchParameters(u8 taskId)
{
    u16 searchParamId;

    ClearSearchMenuRect(6, 2, 15, 11);

    searchParamId = gTasks[taskId].tCursorPos_Name + gTasks[taskId].tScrollOffset_Name;
    PrintSearchText(sDexSearchNameOptions[searchParamId].title, 6, 2);

    searchParamId = gTasks[taskId].tCursorPos_Color + gTasks[taskId].tScrollOffset_Color;
    PrintSearchText(sDexSearchColorOptions[searchParamId].title, 6, 4);

    searchParamId = gTasks[taskId].tCursorPos_TypeLeft + gTasks[taskId].tScrollOffset_TypeLeft;
    PrintSearchText(sDexSearchTypeOptions[searchParamId].title, 6, 6);

    searchParamId = gTasks[taskId].tCursorPos_TypeRight + gTasks[taskId].tScrollOffset_TypeRight;
    PrintSearchText(sDexSearchTypeOptions[searchParamId].title, 12, 6);

    searchParamId = gTasks[taskId].tCursorPos_Order + gTasks[taskId].tScrollOffset_Order;
    PrintSearchText(sDexOrderOptions[searchParamId].title, 6, 8);

    if (IsNationalPokedexEnabled())
    {
        searchParamId = gTasks[taskId].tCursorPos_Mode + gTasks[taskId].tScrollOffset_Mode;
        PrintSearchText(sDexModeOptions[searchParamId].title, 6, 10);
    }
}

__attribute__((naked)) static void DrawOrEraseSearchParameterBox(bool8 erase)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	adds r4, r0, #0\n\t"
        "	lsls r4, r4, #0x18\n\t"
        "	lsrs r4, r4, #0x18\n\t"
        "	movs r0, #3\n\t"
        "	bl GetBgTilemapBuffer\n\t"
        "	adds r5, r0, #0\n\t"
        "	cmp r4, #0\n\t"
        "	bne _080C18EC\n\t"
        "	ldr r1, _080C18D0\n\t"
        "	adds r0, r1, #0\n\t"
        "	strh r0, [r5, #0x22]\n\t"
        "	movs r2, #0x12\n\t"
        "	ldr r0, _080C18D4\n\t"
        "	adds r1, r0, #0\n\t"
        "_080C1858:\n\t"
        "	lsls r0, r2, #1\n\t"
        "	adds r0, r0, r5\n\t"
        "	strh r1, [r0]\n\t"
        "	adds r0, r2, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r2, r0, #0x10\n\t"
        "	cmp r2, #0x1c\n\t"
        "	bls _080C1858\n\t"
        "	ldr r1, _080C18D8\n\t"
        "	adds r0, r1, #0\n\t"
        "	strh r0, [r5, #0x3a]\n\t"
        "	movs r3, #1\n\t"
        "	movs r6, #2\n\t"
        "	ldr r2, _080C18DC\n\t"
        "	adds r7, r2, #0\n\t"
        "_080C1876:\n\t"
        "	lsls r0, r3, #6\n\t"
        "	adds r1, r0, r5\n\t"
        "	strh r7, [r1, #0x22]\n\t"
        "	movs r2, #0x12\n\t"
        "	adds r4, r0, #0\n\t"
        "	adds r3, #1\n\t"
        "_080C1882:\n\t"
        "	lsls r0, r2, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	strh r6, [r0]\n\t"
        "	adds r0, r2, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r2, r0, #0x10\n\t"
        "	cmp r2, #0x1c\n\t"
        "	bls _080C1882\n\t"
        "	adds r0, r4, r5\n\t"
        "	movs r1, #0xa\n\t"
        "	strh r1, [r0, #0x3a]\n\t"
        "	lsls r0, r3, #0x10\n\t"
        "	lsrs r3, r0, #0x10\n\t"
        "	cmp r3, #0xc\n\t"
        "	bls _080C1876\n\t"
        "	ldr r0, _080C18E0\n\t"
        "	adds r1, r5, r0\n\t"
        "	ldr r2, _080C18E4\n\t"
        "	adds r0, r2, #0\n\t"
        "	strh r0, [r1]\n\t"
        "	movs r2, #0x12\n\t"
        "	movs r3, #0xd0\n\t"
        "	lsls r3, r3, #2\n\t"
        "	movs r1, #0xd\n\t"
        "_080C18B2:\n\t"
        "	lsls r0, r2, #1\n\t"
        "	adds r0, r0, r5\n\t"
        "	adds r0, r0, r3\n\t"
        "	strh r1, [r0]\n\t"
        "	adds r0, r2, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r2, r0, #0x10\n\t"
        "	cmp r2, #0x1c\n\t"
        "	bls _080C18B2\n\t"
        "	ldr r0, _080C18E8\n\t"
        "	adds r1, r5, r0\n\t"
        "	movs r0, #0xb\n\t"
        "	strh r0, [r1]\n\t"
        "	b _080C1910\n\t"
        "	.align 2, 0\n\t"
        "_080C18D0: .4byte 0x00000C0B\n\t"
        "_080C18D4: .4byte 0x0000080D\n\t"
        "_080C18D8: .4byte 0x0000080B\n\t"
        "_080C18DC: .4byte 0x0000040A\n\t"
        "_080C18E0: .4byte 0x00000362\n\t"
        "_080C18E4: .4byte 0x0000040B\n\t"
        "_080C18E8: .4byte 0x0000037A\n\t"
        "_080C18EC:\n\t"
        "	movs r3, #0\n\t"
        "	movs r6, #0x4f\n\t"
        "_080C18F0:\n\t"
        "	movs r2, #0x11\n\t"
        "	lsls r4, r3, #6\n\t"
        "	adds r3, #1\n\t"
        "	adds r1, r4, r5\n\t"
        "_080C18F8:\n\t"
        "	lsls r0, r2, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	strh r6, [r0]\n\t"
        "	adds r0, r2, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r2, r0, #0x10\n\t"
        "	cmp r2, #0x1d\n\t"
        "	bls _080C18F8\n\t"
        "	lsls r0, r3, #0x10\n\t"
        "	lsrs r3, r0, #0x10\n\t"
        "	cmp r3, #0xd\n\t"
        "	bls _080C18F0\n\t"
        "_080C1910:\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

// Prints the currently viewable search parameter titles in the right-hand text box
// and the currently selected search parameter description in the bottom text box
__attribute__((naked)) static void PrintSearchParameterText(u8 taskId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, r8\n\t"
        "	push {r7}\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	ldr r4, _080C195C\n\t"
        "	ldr r3, _080C1960\n\t"
        "	lsls r2, r0, #2\n\t"
        "	adds r2, r2, r0\n\t"
        "	lsls r2, r2, #3\n\t"
        "	adds r0, r2, r3\n\t"
        "	movs r5, #0xa\n\t"
        "	ldrsh r1, [r0, r5]\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r4\n\t"
        "	ldr r6, [r1]\n\t"
        "	adds r3, #8\n\t"
        "	adds r2, r2, r3\n\t"
        "	ldrb r0, [r1, #4]\n\t"
        "	lsls r0, r0, #1\n\t"
        "	adds r0, r0, r2\n\t"
        "	mov r8, r0\n\t"
        "	ldrb r0, [r1, #5]\n\t"
        "	lsls r0, r0, #1\n\t"
        "	adds r7, r2, r0\n\t"
        "	movs r0, #0x12\n\t"
        "	movs r1, #1\n\t"
        "	movs r2, #0x1c\n\t"
        "	movs r3, #0xc\n\t"
        "	bl ClearSearchMenuRect\n\t"
        "	movs r5, #0\n\t"
        "	ldrh r4, [r7]\n\t"
        "	b _080C1986\n\t"
        "	.align 2, 0\n\t"
        "_080C195C: .4byte sSearchOptions\n\t"
        "_080C1960: .4byte gTasks\n\t"
        "_080C1964:\n\t"
        "	adds r0, r1, r6\n\t"
        "	ldr r0, [r0, #4]\n\t"
        "	lsls r2, r5, #1\n\t"
        "	adds r2, #1\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	lsrs r2, r2, #0x18\n\t"
        "	movs r1, #0x13\n\t"
        "	bl PrintSearchText\n\t"
        "	adds r0, r5, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r5, r0, #0x10\n\t"
        "	adds r0, r4, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r4, r0, #0x10\n\t"
        "	cmp r5, #5\n\t"
        "	bhi _080C1990\n\t"
        "_080C1986:\n\t"
        "	lsls r1, r4, #3\n\t"
        "	adds r0, r1, r6\n\t"
        "	ldr r0, [r0, #4]\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080C1964\n\t"
        "_080C1990:\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #0xe\n\t"
        "	movs r2, #0x1d\n\t"
        "	movs r3, #0x13\n\t"
        "	bl ClearSearchMenuRect\n\t"
        "	mov r1, r8\n\t"
        "	ldrh r0, [r1]\n\t"
        "	ldrh r1, [r7]\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r6\n\t"
        "	ldr r0, [r0]\n\t"
        "	movs r1, #2\n\t"
        "	movs r2, #0xf\n\t"
        "	bl PrintSearchText\n\t"
        "	pop {r3}\n\t"
        "	mov r8, r3\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        ".syntax divided\n\t"
    );
}

static u8 GetSearchModeSelection(u8 taskId, u8 option)
{
    const u16 *cursorPos = &gTasks[taskId].data[sSearchOptions[option].taskDataCursorPos];
    const u16 *scrollOffset = &gTasks[taskId].data[sSearchOptions[option].taskDataScrollOffset];
    u16 id = *cursorPos + *scrollOffset;

    switch (option)
    {
    default:
        return 0;
    case SEARCH_MODE:
        return sPokedexModes[id];
    case SEARCH_ORDER:
        return sOrderOptions[id];
    case SEARCH_NAME:
        if (id == 0)
            return 0xFF;
        else
            return id;
    case SEARCH_COLOR:
        if (id == 0)
            return 0xFF;
        else
            return id - 1;
    case SEARCH_TYPE_LEFT:
    case SEARCH_TYPE_RIGHT:
        return sDexSearchTypeIds[id];
    }
}

static void SetDefaultSearchModeAndOrder(u8 taskId)
{
    u16 selected;

    switch (sPokedexView->dexModeBackup)
    {
    default:
    case DEX_MODE_HOENN:
        selected = DEX_MODE_HOENN;
        break;
    case DEX_MODE_NATIONAL:
        selected = DEX_MODE_NATIONAL;
        break;
    }
    gTasks[taskId].tCursorPos_Mode = selected;

    switch (sPokedexView->dexOrderBackup)
    {
    default:
    case ORDER_NUMERICAL:
        selected = ORDER_NUMERICAL;
        break;
    case ORDER_ALPHABETICAL:
        selected = ORDER_ALPHABETICAL;
        break;
    case ORDER_HEAVIEST:
        selected = ORDER_HEAVIEST;
        break;
    case ORDER_LIGHTEST:
        selected = ORDER_LIGHTEST;
        break;
    case ORDER_TALLEST:
        selected = ORDER_TALLEST;
        break;
    case ORDER_SMALLEST:
        selected = ORDER_SMALLEST;
        break;
    }
    gTasks[taskId].tCursorPos_Order = selected;
}

static bool8 SearchParamCantScrollUp(u8 taskId)
{
    u8 menuItem = gTasks[taskId].tMenuItem;
    const u16 *scrollOffset = &gTasks[taskId].data[sSearchOptions[menuItem].taskDataScrollOffset];
    u16 lastOption = sSearchOptions[menuItem].numOptions - 1;

    if (lastOption > MAX_SEARCH_PARAM_CURSOR_POS && *scrollOffset != 0)
        return FALSE;
    else
        return TRUE;
}

static bool8 SearchParamCantScrollDown(u8 taskId)
{
    u8 menuItem = gTasks[taskId].tMenuItem;
    const u16 *scrollOffset = &gTasks[taskId].data[sSearchOptions[menuItem].taskDataScrollOffset];
    u16 lastOption = sSearchOptions[menuItem].numOptions - 1;

    if (lastOption > MAX_SEARCH_PARAM_CURSOR_POS && *scrollOffset < lastOption - MAX_SEARCH_PARAM_CURSOR_POS)
        return FALSE;
    else
        return TRUE;
}

#define sTaskId      data[0]

static void SpriteCB_SearchParameterScrollArrow(struct Sprite *sprite)
{
    if (gTasks[sprite->sTaskId].func == Task_HandleSearchParameterInput)
    {
        u8 val;

        if (sprite->sIsDownArrow)
        {
            if (SearchParamCantScrollDown(sprite->sTaskId))
                sprite->invisible = TRUE;
            else
                sprite->invisible = FALSE;
        }
        else
        {
            if (SearchParamCantScrollUp(sprite->sTaskId))
                sprite->invisible = TRUE;
            else
                sprite->invisible = FALSE;
        }
        val = sprite->data[2] + sprite->sIsDownArrow * 128;
        sprite->y2 = gSineTable[val] / 128;
        sprite->data[2] += 8;
    }
    else
    {
        sprite->invisible = TRUE;
    }
}

static void CreateSearchParameterScrollArrows(u8 taskId)
{
    u8 spriteId;

    spriteId = CreateSprite(&sScrollArrowSpriteTemplate, 184, 4, 0);
    gSprites[spriteId].sTaskId = taskId;
    gSprites[spriteId].sIsDownArrow = FALSE;
    gSprites[spriteId].callback = SpriteCB_SearchParameterScrollArrow;

    spriteId = CreateSprite(&sScrollArrowSpriteTemplate, 184, 108, 0);
    gSprites[spriteId].sTaskId = taskId;
    gSprites[spriteId].sIsDownArrow = TRUE;
    gSprites[spriteId].vFlip = TRUE;
    gSprites[spriteId].callback = SpriteCB_SearchParameterScrollArrow;
}

#undef sTaskId
#undef sIsDownArrow
