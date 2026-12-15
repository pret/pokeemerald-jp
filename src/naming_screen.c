#include "global.h"
#include "naming_screen.h"
#include "malloc.h"
#include "palette.h"
#include "task.h"
#include "sprite.h"
#include "string_util.h"
#include "window.h"
#include "bg.h"
#include "gpu_regs.h"
#include "pokemon.h"
#include "field_specials.h"
#include "field_player_avatar.h"
#include "event_object_movement.h"
#include "event_data.h"
#include "constants/songs.h"
#include "pokemon_storage_system.h"
#include "graphics.h"
#include "sound.h"
#include "trig.h"
#include "field_effect.h"
#include "pokemon_icon.h"
#include "data.h"
#include "strings.h"
#include "menu.h"
#include "text_window.h"
#include "overworld.h"
#include "walda_phrase.h"
#include "main.h"
#include "constants/event_objects.h"
#include "constants/rgb.h"

enum {
    INPUT_NONE,
    INPUT_DPAD_UP,
    INPUT_DPAD_DOWN,
    INPUT_DPAD_LEFT,
    INPUT_DPAD_RIGHT,
    INPUT_A_BUTTON,
    INPUT_B_BUTTON,
    INPUT_LR_BUTTON,
    INPUT_SELECT,
    INPUT_START,
};

#define KBROW_COUNT 4
#define KBCOL_COUNT 19

enum {
    GFXTAG_BACK_BUTTON,
    GFXTAG_OK_BUTTON,
    GFXTAG_PAGE_SWAP_FRAME,
    GFXTAG_PAGE_SWAP_BUTTON,
    GFXTAG_PAGE_SWAP_HIRAGANA,
    GFXTAG_PAGE_SWAP_KATAKANA,
    GFXTAG_PAGE_SWAP_ALPHABET,
    GFXTAG_CURSOR,
    GFXTAG_CURSOR_SQUISHED,
    GFXTAG_CURSOR_FILLED,
    GFXTAG_INPUT_ARROW,
    GFXTAG_UNDERSCORE,
};

enum {
    PALTAG_MENU, // Also the PC icon
    PALTAG_PAGE_SWAP_HIRAGANA,
    PALTAG_PAGE_SWAP_KATAKANA,
    PALTAG_PAGE_SWAP_ALPHABET, // Also the input arrow/underscore
    PALTAG_PAGE_SWAP,
    PALTAG_CURSOR,
    PALTAG_BACK_BUTTON,
    PALTAG_OK_BUTTON,
};

enum {
    WIN_KB_PAGE_1, // Which of these two windows is in front is cycled as the player swaps
    WIN_KB_PAGE_2, // Initially WIN_KB_PAGE_1 is in front, with WIN_KB_PAGE_2 on deck
    WIN_TEXT_ENTRY,
    WIN_TEXT_ENTRY_BOX,
    WIN_BANNER,
    WIN_COUNT,
};

// The template determines which keyboard appears at each step of the cycle.
enum {
    KBPAGE_FIRST,
    KBPAGE_SECOND,
    KBPAGE_THIRD,
    KBPAGE_COUNT,
};

// This set is used for initializing a page's keyboard text
enum {
    KEYBOARD_KATAKANA,
    KEYBOARD_HIRAGANA,
    KEYBOARD_ALPHABET,
};

// This set is used for getting the gfx/pal tags of the page's swap button
enum {
    PAGE_SWAP_HIRAGANA,
    PAGE_SWAP_ALPHABET,
    PAGE_SWAP_KATAKANA,
};

enum {
    KEY_ROLE_CHAR,
    KEY_ROLE_PAGE,
    KEY_ROLE_BACKSPACE,
    KEY_ROLE_OK,
};

enum {
    BUTTON_PAGE,
    BUTTON_BACK,
    BUTTON_OK,
    BUTTON_COUNT,
};

// states for Task_NamingScreen
enum {
    STATE_FADE_IN,
    STATE_WAIT_FADE_IN,
    STATE_HANDLE_INPUT,
    STATE_MOVE_TO_OK_BUTTON,
    STATE_START_PAGE_SWAP,
    STATE_WAIT_PAGE_SWAP,
    STATE_PRESSED_OK,
    STATE_WAIT_SENT_TO_PC_MESSAGE,
    STATE_FADE_OUT,
    STATE_EXIT,
};

// sates for Task_HandleInput
enum
{
    INPUT_STATE_DISABLED,
    INPUT_STATE_ENABLED,
    INPUT_STATE_OVERRIDE,
};

struct NamingScreenTemplate
{
    u8 copyExistingString;
    u8 maxChars;
    u8 iconFunction;
    u8 addGenderIcon;
    u8 initialPage;
    u8 unused;
    const u8 *title;
};

struct NamingScreenData
{
    u8 tilemapBuffer1[0x800];
    u8 tilemapBuffer2[0x800];
    u8 tilemapBuffer3[0x800];
    u8 textBuffer[16];
    u8 tileBuffer[0x600];
    u8 state;
    u8 windows[WIN_COUNT];
    u16 inputCharBaseXPos;
    u16 bg1vOffset;
    u16 bg2vOffset;
    u16 bg1Priority;
    u16 bg2Priority;
    u8 bgToReveal;
    u8 bgToHide;
    u8 currentPage;
    u8 cursorSpriteId;
    u8 swapBtnFrameSpriteId;
    u8 keyRepeatStartDelayCopy;
    const struct NamingScreenTemplate *template;
    u8 templateNum;
    u8 *destBuffer;
    u16 monSpecies;
    u16 monGender;
    u32 monPersonality;
    MainCallback returnCallback;
};

EWRAM_DATA static struct NamingScreenData *sNamingScreen = NULL;

const u32 gNamingScreenBackButton_Gfx[]          = INCGFX_U32("graphics/naming_screen/back_button.png", ".4bpp");
const u32 gNamingScreenInputArrow_Gfx[]          = INCGFX_U32("graphics/naming_screen/input_arrow.png", ".4bpp");
const u32 gNamingScreenOKButton_Gfx[]            = INCGFX_U32("graphics/naming_screen/ok_button.png", ".4bpp");
const u32 gNamingScreenUnderscore_Gfx[]          = INCGFX_U32("graphics/naming_screen/underscore.png", ".4bpp");
const u32 gNamingScreenPageSwapFrame_Gfx[]       = INCGFX_U32("graphics/naming_screen/page_swap_frame.png", ".4bpp");
const u32 gNamingScreenPageSwapButton_Gfx[]      = INCGFX_U32("graphics/naming_screen/page_swap_button.png", ".4bpp");
const u32 gNamingScreenPageSwapHiragana_Gfx[]    = INCGFX_U32("graphics/naming_screen/page_swap_hiragana.png", ".4bpp");
const u32 gNamingScreenPageSwapKatakana_Gfx[]    = INCGFX_U32("graphics/naming_screen/page_swap_katakana.png", ".4bpp");
const u32 gNamingScreenPageSwapAlphabet_Gfx[]    = INCGFX_U32("graphics/naming_screen/page_swap_alphabet.png", ".4bpp");
// Each JP cursor occupies four tiles.
const u32 gNamingScreenCursor_Gfx[]              = INCGFX_U32("graphics/naming_screen/cursor.png", ".4bpp", "-num_tiles 4 -Wnum_tiles");
const u32 gNamingScreenCursorSquished_Gfx[]      = INCGFX_U32("graphics/naming_screen/cursor_squished.png", ".4bpp", "-num_tiles 4 -Wnum_tiles");
const u32 gNamingScreenCursorFilled_Gfx[]        = INCGFX_U32("graphics/naming_screen/cursor_filled.png", ".4bpp", "-num_tiles 4 -Wnum_tiles");

// JP: Existing unreferenced zero data; its original purpose is not established.
static const u8 sNamingScreenSpritePadding[0x20] = {0};
static const u8 sPCIconOff_Gfx[] = INCGFX_U8("graphics/naming_screen/pc_icon_off.png", ".4bpp");
static const u8 sPCIconOn_Gfx[] = INCGFX_U8("graphics/naming_screen/pc_icon_on.png", ".4bpp");
static const u16 sKeyboard_Pal[] = INCGFX_U16("graphics/naming_screen/keyboard.pal", ".gbapal");
static const u16 sRival_Pal[] = INCGFX_U16("graphics/naming_screen/rival.pal", ".gbapal"); // Unused, leftover from FRLG rival

const u16 gNamingScreenMenu_Pal[6][16] =
{
    INCGFX_U16("graphics/naming_screen/menu.pal", ".gbapal"),
    INCGFX_U16("graphics/naming_screen/page_swap_hiragana.pal", ".gbapal"),
    INCGFX_U16("graphics/naming_screen/page_swap_katakana.pal", ".gbapal"),
    INCGFX_U16("graphics/naming_screen/page_swap_alphabet.pal", ".gbapal"),
    INCGFX_U16("graphics/naming_screen/buttons.pal", ".gbapal"),
    INCGFX_U16("graphics/naming_screen/cursor.pal", ".gbapal"),
};
const u32 gNamingScreenMenu_Gfx[]                = INCGFX_U32("graphics/naming_screen/menu.png", ".4bpp.lz");

// JP: Existing unreferenced zero data; its original purpose is not established.
static const u8 sUnusedNamingScreenMenuData[52] = {0};
const u32 gNamingScreenBackground_Tilemap[]      = INCGFX_U32("graphics/naming_screen/background.bin", ".lz");
const u32 gNamingScreenKeyboardHiragana_Tilemap[]= INCGFX_U32("graphics/naming_screen/keyboard_hiragana.bin", ".lz");
const u32 gNamingScreenKeyboardKatakana_Tilemap[]= INCGFX_U32("graphics/naming_screen/keyboard_katakana.bin", ".lz");
const u32 gNamingScreenKeyboardAlphabet_Tilemap[]= INCGFX_U32("graphics/naming_screen/keyboard_alphabet.bin", ".lz");

static const u8 *const sTransferredToPCMessages[] =
{
    gText_PkmnTransferredSomeonesPC,
    gText_PkmnTransferredLanettesPC,
    gText_PkmnTransferredSomeonesPCBoxFull,
    gText_PkmnTransferredLanettesPCBoxFull
};

const u8 gText_YourName[] = _("あなた　の　なまえは？");
const u8 gText_BoxName[] = _("ボックス　の　なまえは？");
const u8 gText_PkmnsNickname[] = _("{STR_VAR_1}　の　ニックネームは？");
const u8 gText_TellHimTheWords[] = _("おじさんに　ことばを　おしえよう");
const u8 gText_NamingScreenInstructions[] = _("{DPAD_NONE}いどう　　{R_BUTTON}{JP_DAKUTEN}{JP_HANDAKUTEN}{JP_BIG}{JP_SMALL}　　{A_BUTTON}けってい　{B_BUTTON}もどる　");

static const u8 sText_AlphabetUpperLower[] = _("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz!");
const u8 gText_NamingScreenKeyboard_Katakana1[KBCOL_COUNT + 1] = _("アイウエオ　ナニヌネノ　ヤユヨ！？　　");
const u8 gText_NamingScreenKeyboard_Katakana2[KBCOL_COUNT + 1] = __("カキクケコ　ハヒフヘホ　ワヲン　$\n　$");
const u8 gText_NamingScreenKeyboard_Katakana3[KBCOL_COUNT + 1] = _("サシスセソ　マミムメモ　ャュョッー　　");
const u8 gText_NamingScreenKeyboard_Katakana4[KBCOL_COUNT + 1] = _("タチツテト　ラリルレロ　ァィゥェォ　　");
const u8 gText_NamingScreenKeyboard_Hiragana1[KBCOL_COUNT + 1] = _("あいうえお　なにぬねの　やゆよ！？　　");
const u8 gText_NamingScreenKeyboard_Hiragana2[KBCOL_COUNT + 1] = __("かきくけこ　はひふへほ　わをん　$\n　$");
const u8 gText_NamingScreenKeyboard_Hiragana3[KBCOL_COUNT + 1] = _("さしすせそ　まみむめも　ゃゅょっー　　");
const u8 gText_NamingScreenKeyboard_Hiragana4[KBCOL_COUNT + 1] = _("たちつてと　らりるれろ　ぁぃぅぇぉ　　");
const u8 gText_NamingScreenKeyboard_LatinUpper1[KBCOL_COUNT + 1] = _("ABCDEFGHIJKLMNOPQRS");
const u8 gText_NamingScreenKeyboard_LatinUpper2[KBCOL_COUNT + 1] = _("TUVWXYZ　0123456789　");
const u8 gText_NamingScreenKeyboard_LatinLower1[KBCOL_COUNT + 1] = _("abcdefghijklmnopqrs");
const u8 gText_NamingScreenKeyboard_LatinLower2[KBCOL_COUNT + 1] = _("tuvwxyz　.·…“”‘’/♂♀　");

static const u8 sText_TransferredToPC[] = _("{STR_VAR_1}は　パソコンへ　てんそうされた！");

static const struct BgTemplate sBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 30,
        .priority = 0
    },
    {
        .bg = 1,
        .charBaseIndex = 2,
        .mapBaseIndex = 29,
        .priority = 1
    },
    {
        .bg = 2,
        .charBaseIndex = 2,
        .mapBaseIndex = 28,
        .priority = 2
    },
    {
        .bg = 3,
        .charBaseIndex = 3,
        .mapBaseIndex = 31,
        .priority = 3
    }
};

static const struct WindowTemplate sWindowTemplates[WIN_COUNT + 1] =
{
    [WIN_KB_PAGE_1] = {
        .bg = 1,
        .tilemapLeft = 3,
        .tilemapTop = 10,
        .width = KBCOL_COUNT,
        .height = 8,
        .paletteNum = 10,
        .baseBlock = 0x030,
    },
    [WIN_KB_PAGE_2] = {
        .bg = 2,
        .tilemapLeft = 3,
        .tilemapTop = 10,
        .width = KBCOL_COUNT,
        .height = 8,
        .paletteNum = 10,
        .baseBlock = 0x0C8,
    },
    [WIN_TEXT_ENTRY] = {
        .bg = 3,
        .tilemapLeft = 8,
        .tilemapTop = 6,
        .width = 17,
        .height = 2,
        .paletteNum = 10,
        .baseBlock = 0x030,
    },
    [WIN_TEXT_ENTRY_BOX] = {
        .bg = 3,
        .tilemapLeft = 8,
        .tilemapTop = 4,
        .width = 17,
        .height = 2,
        .paletteNum = 10,
        .baseBlock = 0x052,
    },
    [WIN_BANNER] = {
        .bg = 0,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = DISPLAY_TILE_WIDTH,
        .height = 2,
        .paletteNum = 11,
        .baseBlock = 0x074,
    },
    DUMMY_WIN_TEMPLATE
};

static const struct NamingScreenTemplate *const sNamingScreenTemplates[];
static const struct SubspriteTable sSubspriteTable_PageSwapFrame[];
static const struct SubspriteTable sSubspriteTable_PageSwapText[];
static const struct SubspriteTable sSubspriteTable_Button[];
static const struct SubspriteTable sSubspriteTable_PCIcon[];
static const struct SpriteTemplate sSpriteTemplate_PageSwapFrame;
static const struct SpriteTemplate sSpriteTemplate_PageSwapButton;
static const struct SpriteTemplate sSpriteTemplate_PageSwapText;
static const struct SpriteTemplate sSpriteTemplate_BackButton;
static const struct SpriteTemplate sSpriteTemplate_OkButton;
static const struct SpriteTemplate sSpriteTemplate_Cursor;
static const struct SpriteTemplate sSpriteTemplate_InputArrow;
static const struct SpriteTemplate sSpriteTemplate_Underscore;
static const struct SpriteTemplate sSpriteTemplate_PCIcon;
static const u8 *const sNamingScreenKeyboardText[KBPAGE_COUNT][KBROW_COUNT];
static const struct SpriteSheet sSpriteSheets[];
static const struct SpritePalette sSpritePalettes[];

static void CB2_LoadNamingScreen(void);
static void NamingScreen_Init(void);
static void NamingScreen_InitBGs(void);
static void CreateNamingScreenTask(void);
static void Task_NamingScreen(u8 taskId);
static bool8 MainState_FadeIn(void);
static bool8 MainState_WaitFadeIn(void);
static bool8 MainState_HandleInput(void);
static bool8 MainState_MoveToOKButton(void);
static bool8 MainState_PressedOKButton(void);
static bool8 MainState_FadeOut(void);
static bool8 MainState_Exit(void);
static void DisplaySentToPCMessage(void);
static bool8 MainState_WaitSentToPCMessage(void);
static bool8 MainState_StartPageSwap(void);
static bool8 MainState_WaitPageSwap(void);
static void StartPageSwapAnim(void);
static void Task_HandlePageSwapAnim(u8);
static bool8 IsPageSwapAnimNotInProgress(void);
static void TryStartButtonFlash(u8, bool8, bool8);
static void Task_UpdateButtonFlash(u8);
static u16 GetButtonPalOffset(u8);
static void RestoreButtonColor(u8);
static void StartButtonFlash(struct Task *, u8, bool8);
static void CreateSprites(void);
static void CreateCursorSprite(void);
static void SetCursorPos(s16, s16);
static void GetCursorPos(s16 *x, s16 *y);
static void MoveCursorToOKButton(void);
static void SetCursorInvisibility(u8);
static void SetCursorFlashing(bool8);
static u8 IsCursorAnimFinished(void);
static void CreatePageSwapButtonSprites(void);
static void StartPageSwapButtonAnim(void);
static void SetPageSwapButtonGfx(u8, struct Sprite *, struct Sprite *);
static void CreateBackOkSprites(void);
static void CreateTextEntrySprites(void);
static void CreateInputTargetIcon(void);
static u8 HandleKeyboardEvent(void);
static u8 SwapKeyboardPage(void);
static u8 GetInputEvent(void);
static void SetInputState(u8);
static void DrawTextEntryBox(void);
static u8 GetTextEntryPosition(void);
static void DeleteTextCharacter(void);
static bool8 AddTextCharacter(void);
static void BufferCharacter(u8);
static void SaveInputText(void);
static void LoadGfx(void);
static void CreateHelperTasks(void);
static void LoadPalettes(void);
static void DrawBgTilemap(u8, const void *);
static void DrawTextEntry(void);
static void PrintKeyboardKeys(u8, u8);
static void DrawKeyboardPageOnDeck(void);
static void PrintControls(void);
static void CB2_NamingScreen(void);
static void ResetVHBlank(void);
static void SetVBlank(void);
static void VBlankCB_NamingScreen(void);
static void NamingScreen_ShowBgs(void);
static bool8 IsWideLetter(u8);

void DoNamingScreen(u8 templateNum, u8 *destBuffer, u16 monSpecies, u16 monGender, u32 monPersonality, MainCallback returnCallback)
{
    sNamingScreen = Alloc(sizeof(struct NamingScreenData));
    if (!sNamingScreen)
    {
        SetMainCallback2(returnCallback);
    }
    else
    {
        sNamingScreen->templateNum = templateNum;
        sNamingScreen->monSpecies = monSpecies;
        sNamingScreen->monGender = monGender;
        sNamingScreen->monPersonality = monPersonality;
        sNamingScreen->destBuffer = destBuffer;
        sNamingScreen->returnCallback = returnCallback;

        if (templateNum == NAMING_SCREEN_PLAYER)
            StartTimer1();

        SetMainCallback2(CB2_LoadNamingScreen);
    }
}

static void CB2_LoadNamingScreen(void)
{
    switch (gMain.state)
    {
    case 0:
        ResetVHBlank();
        NamingScreen_Init();
        gMain.state++;
        break;
    case 1:
        NamingScreen_InitBGs();
        gMain.state++;
        break;
    case 2:
        ResetPaletteFade();
        gMain.state++;
        break;
    case 3:
        ResetSpriteData();
        FreeAllSpritePalettes();
        gMain.state++;
        break;
    case 4:
        ResetTasks();
        gMain.state++;
        break;
    case 5:
        LoadPalettes();
        gMain.state++;
        break;
    case 6:
        LoadGfx();
        gMain.state++;
        break;
    case 7:
        CreateSprites();
        UpdatePaletteFade();
        NamingScreen_ShowBgs();
        gMain.state++;
        break;
    default:
        CreateHelperTasks();
        CreateNamingScreenTask();
        break;
    }
}

static __attribute__((naked)) void NamingScreen_Init(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	ldr r5, _080E2434\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldr r1, _080E2438\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r2, #0\n\t"
        "	strb r2, [r0]\n\t"
        "	ldr r1, [r5]\n\t"
        "	ldr r3, _080E243C\n\t"
        "	adds r0, r1, r3\n\t"
        "	movs r4, #0\n\t"
        "	strh r2, [r0]\n\t"
        "	adds r3, #2\n\t"
        "	adds r0, r1, r3\n\t"
        "	strh r2, [r0]\n\t"
        "	ldr r0, _080E2440\n\t"
        "	adds r2, r1, r0\n\t"
        "	movs r3, #1\n\t"
        "	movs r0, #1\n\t"
        "	strh r0, [r2]\n\t"
        "	ldr r0, _080E2444\n\t"
        "	adds r2, r1, r0\n\t"
        "	movs r0, #2\n\t"
        "	strh r0, [r2]\n\t"
        "	movs r2, #0xf1\n\t"
        "	lsls r2, r2, #5\n\t"
        "	adds r1, r1, r2\n\t"
        "	strb r4, [r1]\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldr r1, _080E2448\n\t"
        "	adds r0, r0, r1\n\t"
        "	strb r3, [r0]\n\t"
        "	ldr r1, [r5]\n\t"
        "	ldr r6, _080E244C\n\t"
        "	adds r3, r1, r6\n\t"
        "	ldr r2, _080E2450\n\t"
        "	ldr r4, _080E2454\n\t"
        "	adds r0, r1, r4\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldr r0, [r0]\n\t"
        "	str r0, [r3]\n\t"
        "	ldrb r0, [r0, #4]\n\t"
        "	ldr r2, _080E2458\n\t"
        "	adds r1, r1, r2\n\t"
        "	strb r0, [r1]\n\t"
        "	ldr r2, [r5]\n\t"
        "	adds r0, r2, r6\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrb r0, [r0, #1]\n\t"
        "	lsrs r0, r0, #1\n\t"
        "	movs r1, #0xe\n\t"
        "	subs r1, r1, r0\n\t"
        "	ldr r0, _080E245C\n\t"
        "	adds r3, r2, r0\n\t"
        "	strh r1, [r3]\n\t"
        "	adds r2, r2, r4\n\t"
        "	ldrb r0, [r2]\n\t"
        "	cmp r0, #4\n\t"
        "	bne _080E23F2\n\t"
        "	adds r0, r1, #1\n\t"
        "	strh r0, [r3]\n\t"
        "_080E23F2:\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldr r4, _080E2460\n\t"
        "	ldrh r1, [r4]\n\t"
        "	ldr r2, _080E2464\n\t"
        "	adds r0, r0, r2\n\t"
        "	strb r1, [r0]\n\t"
        "	ldr r0, [r5]\n\t"
        "	movs r3, #0xc0\n\t"
        "	lsls r3, r3, #5\n\t"
        "	adds r0, r0, r3\n\t"
        "	movs r1, #0xff\n\t"
        "	movs r2, #0x10\n\t"
        "	bl memset\n\t"
        "	ldr r1, [r5]\n\t"
        "	adds r0, r1, r6\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E242A\n\t"
        "	movs r2, #0xc0\n\t"
        "	lsls r2, r2, #5\n\t"
        "	adds r0, r1, r2\n\t"
        "	ldr r3, _080E2468\n\t"
        "	adds r1, r1, r3\n\t"
        "	ldr r1, [r1]\n\t"
        "	bl StringCopy\n\t"
        "_080E242A:\n\t"
        "	movs r0, #0x10\n\t"
        "	strh r0, [r4]\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080E2434: .4byte sNamingScreen\n\t"
        "_080E2438: .4byte 0x00001E10\n\t"
        "_080E243C: .4byte 0x00001E18\n\t"
        "_080E2440: .4byte 0x00001E1C\n\t"
        "_080E2444: .4byte 0x00001E1E\n\t"
        "_080E2448: .4byte 0x00001E21\n\t"
        "_080E244C: .4byte 0x00001E28\n\t"
        "_080E2450: .4byte sNamingScreenTemplates\n\t"
        "_080E2454: .4byte 0x00001E2C\n\t"
        "_080E2458: .4byte 0x00001E22\n\t"
        "_080E245C: .4byte 0x00001E16\n\t"
        "_080E2460: .4byte gKeyRepeatStartDelay\n\t"
        "_080E2464: .4byte 0x00001E25\n\t"
        "_080E2468: .4byte 0x00001E30\n\t"
        ".syntax divided\n\t"
    );
}

static void SetSpritesVisible(void)
{
    u8 i;
    for (i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse)
            gSprites[i].invisible = FALSE;
    }
    SetCursorInvisibility(FALSE);
}

static void NamingScreen_InitBGs(void)
{
    u8 i;

    DmaClearLarge16(3, (void *)VRAM, VRAM_SIZE, 0x1000);
    DmaClear32(3, (void *)OAM, OAM_SIZE);
    DmaClear16(3, (void *)PLTT, PLTT_SIZE);

    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0);
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));

    ChangeBgX(0, 0, BG_COORD_SET);
    ChangeBgY(0, 0, BG_COORD_SET);
    ChangeBgX(1, 0, BG_COORD_SET);
    ChangeBgY(1, 0, BG_COORD_SET);
    ChangeBgX(2, 0, BG_COORD_SET);
    ChangeBgY(2, 0, BG_COORD_SET);
    ChangeBgX(3, 0, BG_COORD_SET);
    ChangeBgY(3, 0, BG_COORD_SET);

    InitStandardTextBoxWindows();
    InitTextBoxGfxAndPrinters();

    for (i = 0; i < WIN_COUNT; i++)
        sNamingScreen->windows[i] = AddWindow(&sWindowTemplates[i]);

    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG2);
    SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(12, 8));

    SetBgTilemapBuffer(1, sNamingScreen->tilemapBuffer1);
    SetBgTilemapBuffer(2, sNamingScreen->tilemapBuffer2);
    SetBgTilemapBuffer(3, sNamingScreen->tilemapBuffer3);

    FillBgTilemapBufferRect_Palette0(1, 0, 0, 0, 0x20, 0x20);
    FillBgTilemapBufferRect_Palette0(2, 0, 0, 0, 0x20, 0x20);
    FillBgTilemapBufferRect_Palette0(3, 0, 0, 0, 0x20, 0x20);
}

static void CreateNamingScreenTask(void)
{
    CreateTask(Task_NamingScreen, 2);
    SetMainCallback2(CB2_NamingScreen);
}

static void Task_NamingScreen(u8 taskId)
{
    switch (sNamingScreen->state)
    {
    case STATE_FADE_IN:
        MainState_FadeIn();
        SetSpritesVisible();
        SetVBlank();
        break;
    case STATE_WAIT_FADE_IN:
        MainState_WaitFadeIn();
        break;
    case STATE_HANDLE_INPUT:
        MainState_HandleInput();
        break;
    case STATE_MOVE_TO_OK_BUTTON:
        MainState_MoveToOKButton();
        MainState_HandleInput();
        break;
    case STATE_START_PAGE_SWAP:
        MainState_StartPageSwap();
        break;
    case STATE_WAIT_PAGE_SWAP:
        MainState_WaitPageSwap();
        break;
    case STATE_PRESSED_OK:
        MainState_PressedOKButton();
        break;
    case STATE_WAIT_SENT_TO_PC_MESSAGE:
        MainState_WaitSentToPCMessage();
        break;
    case STATE_FADE_OUT:
        MainState_FadeOut();
        break;
    case STATE_EXIT:
        MainState_Exit();
        break;
    }
}

enum {
    PAGE_MAPPING_BOX_OR_MON,
    PAGE_MAPPING_PLAYER_OR_WALDA,
    PAGE_MAPPING_COUNT,
};

// Which gfx/pal to load for the swap page button
static const u8 sPageToNextGfxId[PAGE_MAPPING_COUNT][KBPAGE_COUNT] =
{
    [PAGE_MAPPING_BOX_OR_MON]      = { PAGE_SWAP_HIRAGANA, PAGE_SWAP_ALPHABET, PAGE_SWAP_KATAKANA },
    [PAGE_MAPPING_PLAYER_OR_WALDA] = { PAGE_SWAP_HIRAGANA, PAGE_SWAP_KATAKANA, PAGE_SWAP_ALPHABET },
};

static const u8 sPageToNextKeyboardId[PAGE_MAPPING_COUNT][KBPAGE_COUNT] =
{
    [PAGE_MAPPING_BOX_OR_MON]      = { KEYBOARD_HIRAGANA, KEYBOARD_ALPHABET, KEYBOARD_KATAKANA },
    [PAGE_MAPPING_PLAYER_OR_WALDA] = { KEYBOARD_HIRAGANA, KEYBOARD_KATAKANA, KEYBOARD_ALPHABET },
};

static const u8 sPageToKeyboardId[PAGE_MAPPING_COUNT][KBPAGE_COUNT] =
{
    [PAGE_MAPPING_BOX_OR_MON]      = { KEYBOARD_KATAKANA, KEYBOARD_HIRAGANA, KEYBOARD_ALPHABET },
    [PAGE_MAPPING_PLAYER_OR_WALDA] = { KEYBOARD_ALPHABET, KEYBOARD_HIRAGANA, KEYBOARD_KATAKANA },
};

static int GetKeyboardPageMapping(void)
{
    if (sNamingScreen->templateNum == NAMING_SCREEN_PLAYER || sNamingScreen->templateNum == NAMING_SCREEN_WALDA)
        return PAGE_MAPPING_PLAYER_OR_WALDA;
    else
        return PAGE_MAPPING_BOX_OR_MON;
}

static u8 PageToNextGfxId(u8 page)
{
    return sPageToNextGfxId[GetKeyboardPageMapping()][page];
}

static u8 CurrentPageToNextKeyboardId(void)
{
    return sPageToNextKeyboardId[GetKeyboardPageMapping()][sNamingScreen->currentPage];
}

static u8 CurrentPageToKeyboardId(void)
{
    return sPageToKeyboardId[GetKeyboardPageMapping()][sNamingScreen->currentPage];
}

static __attribute__((naked)) bool8 MainState_FadeIn(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, lr}\n\t"
        "	sub sp, #4\n\t"
        "	ldr r1, _080E2818\n\t"
        "	movs r0, #3\n\t"
        "	bl DrawBgTilemap\n\t"
        "	bl GetKeyboardPageMapping\n\t"
        "	adds r1, r0, #0\n\t"
        "	cmp r1, #0\n\t"
        "	beq _080E2834\n\t"
        "	ldr r4, _080E281C\n\t"
        "	ldr r0, [r4]\n\t"
        "	ldr r1, _080E2820\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #1\n\t"
        "	strb r1, [r0]\n\t"
        "	ldr r1, _080E2824\n\t"
        "	movs r0, #2\n\t"
        "	bl DrawBgTilemap\n\t"
        "	ldr r1, _080E2828\n\t"
        "	movs r0, #1\n\t"
        "	bl DrawBgTilemap\n\t"
        "	ldr r0, [r4]\n\t"
        "	ldr r2, _080E282C\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrb r0, [r0]\n\t"
        "	movs r1, #0\n\t"
        "	bl PrintKeyboardKeys\n\t"
        "	ldr r0, [r4]\n\t"
        "	ldr r1, _080E2830\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	movs r1, #1\n\t"
        "	bl PrintKeyboardKeys\n\t"
        "	movs r0, #2\n\t"
        "	movs r1, #0\n\t"
        "	bl DrawKanaModifierKeys\n\t"
        "	movs r0, #1\n\t"
        "	movs r1, #1\n\t"
        "	bl DrawKanaModifierKeys\n\t"
        "	b _080E287A\n\t"
        "	.align 2, 0\n\t"
        "_080E2818: .4byte gNamingScreenBackground_Tilemap\n\t"
        "_080E281C: .4byte sNamingScreen\n\t"
        "_080E2820: .4byte 0x00001E22\n\t"
        "_080E2824: .4byte gNamingScreenKeyboardKatakana_Tilemap\n\t"
        "_080E2828: .4byte gNamingScreenKeyboardHiragana_Tilemap\n\t"
        "_080E282C: .4byte 0x00001E12\n\t"
        "_080E2830: .4byte 0x00001E11\n\t"
        "_080E2834:\n\t"
        "	ldr r4, _080E28D4\n\t"
        "	ldr r0, [r4]\n\t"
        "	ldr r2, _080E28D8\n\t"
        "	adds r0, r0, r2\n\t"
        "	strb r1, [r0]\n\t"
        "	ldr r1, _080E28DC\n\t"
        "	movs r0, #1\n\t"
        "	bl DrawBgTilemap\n\t"
        "	ldr r1, _080E28E0\n\t"
        "	movs r0, #2\n\t"
        "	bl DrawBgTilemap\n\t"
        "	ldr r0, [r4]\n\t"
        "	ldr r1, _080E28E4\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	movs r1, #0\n\t"
        "	bl PrintKeyboardKeys\n\t"
        "	ldr r0, [r4]\n\t"
        "	ldr r2, _080E28E8\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrb r0, [r0]\n\t"
        "	movs r1, #1\n\t"
        "	bl PrintKeyboardKeys\n\t"
        "	movs r0, #1\n\t"
        "	movs r1, #0\n\t"
        "	bl DrawKanaModifierKeys\n\t"
        "	movs r0, #2\n\t"
        "	movs r1, #1\n\t"
        "	bl DrawKanaModifierKeys\n\t"
        "_080E287A:\n\t"
        "	bl DrawTextEntry\n\t"
        "	bl TryDrawGenderIcon\n\t"
        "	bl DrawTextEntryBox\n\t"
        "	bl PrintControls\n\t"
        "	movs r0, #1\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "	movs r0, #2\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "	movs r0, #3\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "	movs r4, #1\n\t"
        "	rsbs r4, r4, #0\n\t"
        "	adds r0, r4, #0\n\t"
        "	movs r1, #0x10\n\t"
        "	movs r2, #0\n\t"
        "	bl BlendPalettes\n\t"
        "	movs r0, #0\n\t"
        "	str r0, [sp]\n\t"
        "	adds r0, r4, #0\n\t"
        "	movs r1, #0\n\t"
        "	movs r2, #0x10\n\t"
        "	movs r3, #0\n\t"
        "	bl BeginNormalPaletteFade\n\t"
        "	ldr r0, _080E28D4\n\t"
        "	ldr r1, [r0]\n\t"
        "	ldr r0, _080E28EC\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrb r0, [r1]\n\t"
        "	adds r0, #1\n\t"
        "	strb r0, [r1]\n\t"
        "	movs r0, #0\n\t"
        "	add sp, #4\n\t"
        "	pop {r4}\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        "	.align 2, 0\n\t"
        "_080E28D4: .4byte sNamingScreen\n\t"
        "_080E28D8: .4byte 0x00001E22\n\t"
        "_080E28DC: .4byte gNamingScreenKeyboardKatakana_Tilemap\n\t"
        "_080E28E0: .4byte gNamingScreenKeyboardHiragana_Tilemap\n\t"
        "_080E28E4: .4byte 0x00001E11\n\t"
        "_080E28E8: .4byte 0x00001E12\n\t"
        "_080E28EC: .4byte 0x00001E10\n\t"
        ".syntax divided\n\t"
    );
}

static bool8 MainState_WaitFadeIn(void)
{
    if (!gPaletteFade.active)
    {
        SetInputState(INPUT_STATE_ENABLED);
        SetCursorFlashing(TRUE);
        sNamingScreen->state++;
    }
    return FALSE;
}

static bool8 MainState_HandleInput(void)
{
    return HandleKeyboardEvent();
}

static bool8 MainState_MoveToOKButton(void)
{
    if (IsCursorAnimFinished())
    {
        SetInputState(INPUT_STATE_ENABLED);
        MoveCursorToOKButton();
        sNamingScreen->state = STATE_HANDLE_INPUT;
    }
    return FALSE;
}

static bool8 MainState_PressedOKButton(void)
{
    SaveInputText();
    SetInputState(INPUT_STATE_DISABLED);
    SetCursorFlashing(FALSE);
    TryStartButtonFlash(BUTTON_COUNT, FALSE, TRUE);
    if (sNamingScreen->templateNum == NAMING_SCREEN_CAUGHT_MON
        && CalculatePlayerPartyCount() >= PARTY_SIZE)
    {
        DisplaySentToPCMessage();
        sNamingScreen->state = STATE_WAIT_SENT_TO_PC_MESSAGE;
        return FALSE;
    }
    else
    {
        sNamingScreen->state = STATE_FADE_OUT;
        return TRUE;
    }
}

static bool8 MainState_FadeOut(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    sNamingScreen->state++;
    return FALSE;
}

static bool8 MainState_Exit(void)
{
    if (!gPaletteFade.active)
    {
        if (sNamingScreen->templateNum == NAMING_SCREEN_PLAYER)
            SeedRngAndSetTrainerId();
        SetMainCallback2(sNamingScreen->returnCallback);
        DestroyTask(FindTaskIdByFunc(Task_NamingScreen));
        FreeAllWindowBuffers();
        FREE_AND_SET_NULL(sNamingScreen);
    }
    return FALSE;
}

static void DisplaySentToPCMessage(void)
{
    u8 stringToDisplay = 0;

    if (!IsDestinationBoxFull())
    {
        StringCopy(gStringVar1, GetBoxNamePtr(VarGet(VAR_PC_BOX_TO_SEND_MON)));
        StringCopy(gStringVar2, sNamingScreen->destBuffer);
    }
    else
    {
        StringCopy(gStringVar1, GetBoxNamePtr(VarGet(VAR_PC_BOX_TO_SEND_MON)));
        StringCopy(gStringVar2, sNamingScreen->destBuffer);
        StringCopy(gStringVar3, GetBoxNamePtr(GetPCBoxToSendMon()));
        stringToDisplay = 2;
    }

    if (FlagGet(FLAG_SYS_PC_LANETTE))
        stringToDisplay++;

    StringExpandPlaceholders(gStringVar4, sTransferredToPCMessages[stringToDisplay]);
    DrawDialogueFrame(0, FALSE);
    gTextFlags.canABSpeedUpPrint = TRUE;
    AddTextPrinterParameterized2(0, FONT_NORMAL, gStringVar4, GetPlayerTextSpeedDelay(), 0, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_WHITE, TEXT_COLOR_LIGHT_GRAY);
    CopyWindowToVram(0, COPYWIN_FULL);
}

static bool8 MainState_WaitSentToPCMessage(void)
{
    RunTextPrinters();
    if (!IsTextPrinterActive(0) && JOY_NEW(A_BUTTON))
        sNamingScreen->state = STATE_FADE_OUT;

    return FALSE;
}

static bool8 MainState_StartPageSwap(void)
{
    SetInputState(INPUT_STATE_DISABLED);
    StartPageSwapButtonAnim();
    StartPageSwapAnim();
    SetCursorInvisibility(TRUE);
    TryStartButtonFlash(BUTTON_PAGE, FALSE, TRUE);
    PlaySE(SE_WIN_OPEN);
    sNamingScreen->state = STATE_WAIT_PAGE_SWAP;
    return FALSE;
}

static __attribute__((naked)) bool8 MainState_WaitPageSwap(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, lr}\n\t"
        "	bl IsPageSwapAnimNotInProgress\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E2C56\n\t"
        "	ldr r2, _080E2C60\n\t"
        "	ldr r0, [r2]\n\t"
        "	ldr r1, _080E2C64\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #2\n\t"
        "	strb r1, [r0]\n\t"
        "	ldr r1, [r2]\n\t"
        "	ldr r3, _080E2C68\n\t"
        "	adds r1, r1, r3\n\t"
        "	ldrb r0, [r1]\n\t"
        "	adds r0, #1\n\t"
        "	strb r0, [r1]\n\t"
        "	ldr r4, [r2]\n\t"
        "	adds r4, r4, r3\n\t"
        "	ldrb r0, [r4]\n\t"
        "	movs r1, #3\n\t"
        "	bl __umodsi3\n\t"
        "	strb r0, [r4]\n\t"
        "	bl DrawKeyboardPageOnDeck\n\t"
        "	movs r0, #1\n\t"
        "	bl SetInputState\n\t"
        "	movs r0, #0\n\t"
        "	bl SetCursorInvisibility\n\t"
        "_080E2C56:\n\t"
        "	movs r0, #0\n\t"
        "	pop {r4}\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        "	.align 2, 0\n\t"
        "_080E2C60: .4byte sNamingScreen\n\t"
        "_080E2C64: .4byte 0x00001E10\n\t"
        "_080E2C68: .4byte 0x00001E22\n\t"
        ".syntax divided\n\t"
    );
}

//--------------------------------------------------
// Page Swap
//--------------------------------------------------

#define tState data[0]
#define tFrameCount data[1]

static bool8 PageSwapAnimState_Init(struct Task *);
static bool8 PageSwapAnimState_1(struct Task *);
static bool8 PageSwapAnimState_2(struct Task *);
static bool8 PageSwapAnimState_Done(struct Task *);

static bool8 (*const sPageSwapAnimStateFuncs[])(struct Task *) =
{
    PageSwapAnimState_Init,
    PageSwapAnimState_1,
    PageSwapAnimState_2,
    PageSwapAnimState_Done,
};

static void StartPageSwapAnim(void)
{
    u8 taskId;

    taskId = CreateTask(Task_HandlePageSwapAnim, 0);
    Task_HandlePageSwapAnim(taskId);
}

static void Task_HandlePageSwapAnim(u8 taskId)
{
    while (sPageSwapAnimStateFuncs[gTasks[taskId].tState](&gTasks[taskId]) != 0);
}

static bool8 IsPageSwapAnimNotInProgress(void)
{
    if (FindTaskIdByFunc(Task_HandlePageSwapAnim) == TASK_NONE)
        return TRUE;
    else
        return FALSE;
}

static bool8 PageSwapAnimState_Init(struct Task *task)
{
    sNamingScreen->bg1vOffset = 0;
    sNamingScreen->bg2vOffset = 0;
    task->tState++;
    return 0;
}

static bool8 PageSwapAnimState_1(struct Task *task)
{
    u16 *const vOffsets[] =
    {
        &sNamingScreen->bg2vOffset,
        &sNamingScreen->bg1vOffset
    };

    task->tFrameCount += 4;
    *vOffsets[sNamingScreen->bgToReveal] = Sin(task->tFrameCount, 40);
    *vOffsets[sNamingScreen->bgToHide] = Sin((task->tFrameCount + 128) & 0xFF, 40);
    if (task->tFrameCount >= 64)
    {
        u8 temp = sNamingScreen->bg1Priority;  //Why u8 and not u16?

        sNamingScreen->bg1Priority = sNamingScreen->bg2Priority;
        sNamingScreen->bg2Priority = temp;
        task->tState++;
    }
    return 0;
}

static bool8 PageSwapAnimState_2(struct Task *task)
{
    u16 *const vOffsets[] =
    {
        &sNamingScreen->bg2vOffset,
        &sNamingScreen->bg1vOffset
    };

    task->tFrameCount += 4;
    *vOffsets[sNamingScreen->bgToReveal] = Sin(task->tFrameCount, 40);
    *vOffsets[sNamingScreen->bgToHide] = Sin((task->tFrameCount + 128) & 0xFF, 40);
    if (task->tFrameCount >= 128)
    {
        u8 temp = sNamingScreen->bgToReveal;

        sNamingScreen->bgToReveal = sNamingScreen->bgToHide;
        sNamingScreen->bgToHide = temp;
        task->tState++;
    }
    return 0;
}

static bool8 PageSwapAnimState_Done(struct Task *task)
{
    DestroyTask(FindTaskIdByFunc(Task_HandlePageSwapAnim));
    return 0;
}

#undef tState
#undef tFrameCount
#define tButtonId     data[0]
#define tKeepFlashing data[1]
#define tAllowFlash   data[2]
#define tColor        data[3]
#define tColorIncr    data[4]
#define tColorDelay   data[5]
#define tColorDelta   data[6]

static void CreateButtonFlashTask(void)
{
    u8 taskId;

    taskId = CreateTask(Task_UpdateButtonFlash, 3);
    gTasks[taskId].tButtonId = BUTTON_COUNT;
}

static void TryStartButtonFlash(u8 button, bool8 keepFlashing, bool8 interruptCurFlash)
{
    struct Task *task = &gTasks[FindTaskIdByFunc(Task_UpdateButtonFlash)];

    if (button == task->tButtonId && !interruptCurFlash)
    {
        task->tKeepFlashing = keepFlashing;
        task->tAllowFlash = TRUE;
        return;
    }
    if (button == BUTTON_COUNT && !task->tKeepFlashing && !interruptCurFlash)
        return;

    if (task->tButtonId != BUTTON_COUNT)
        RestoreButtonColor(task->tButtonId);

    StartButtonFlash(task, button, keepFlashing);
}

static void Task_UpdateButtonFlash(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    if (task->tButtonId == BUTTON_COUNT || !task->tAllowFlash)
        return;

    MultiplyInvertedPaletteRGBComponents(GetButtonPalOffset(task->tButtonId), task->tColor, task->tColor, task->tColor);

    if (task->tColorDelay && --task->tColorDelay)
        return;

    task->tColorDelay = 2;
    if (task->tColorIncr >= 0)
    {
        if (task->tColor < 14)
        {
            task->tColor += task->tColorIncr;
            task->tColorDelta += task->tColorIncr;
        }
        else
        {
            task->tColor = 16;
            task->tColorDelta++;
        }
    }
    else
    {
        task->tColor += task->tColorIncr;
        task->tColorDelta += task->tColorIncr;
    }

    if (task->tColor == 16 && task->tColorDelta == 22)
    {
        task->tColorIncr = -4;
    }
    else if (task->tColor == 0)
    {
        task->tAllowFlash = task->tKeepFlashing;
        task->tColorIncr = 2;
        task->tColorDelta = 0;
    }
}

static u16 GetButtonPalOffset(u8 button)
{
    const u16 palOffsets[BUTTON_COUNT + 1] =
    {
        [BUTTON_PAGE]  = OBJ_PLTT_ID(IndexOfSpritePaletteTag(PALTAG_PAGE_SWAP)) + 14,
        [BUTTON_BACK]  = OBJ_PLTT_ID(IndexOfSpritePaletteTag(PALTAG_BACK_BUTTON)) + 14,
        [BUTTON_OK]    = OBJ_PLTT_ID(IndexOfSpritePaletteTag(PALTAG_OK_BUTTON)) + 14,
        [BUTTON_COUNT] = OBJ_PLTT_ID(IndexOfSpritePaletteTag(PALTAG_OK_BUTTON)) + 1,
    };

    return palOffsets[button];
}

static void RestoreButtonColor(u8 button)
{
    u16 index = GetButtonPalOffset(button);
    gPlttBufferFaded[index] = gPlttBufferUnfaded[index];
}

static void StartButtonFlash(struct Task *task, u8 button, bool8 keepFlashing)
{
    task->tButtonId = button;
    task->tKeepFlashing = keepFlashing;
    task->tAllowFlash = TRUE;
    task->tColor = 4;
    task->tColorIncr = 2;
    task->tColorDelay = 0;
    task->tColorDelta = 4;
}

#undef tButtonId
#undef tColor
#define sX          data[0]
#define sY          data[1]
#define sPrevX      data[2]
#define sPrevY      data[3]
#define sInvisible  data[4] & 0x00FF
#define sFlashing   data[4] & 0xFF00
#define sColor      data[5]
#define sColorIncr  data[6]
#define sColorDelay data[7]

static __attribute__((naked)) void SpriteCB_Cursor(struct Sprite *sprite)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	adds r4, r0, #0\n\t"
        "	adds r0, #0x3f\n\t"
        "	ldrb r1, [r0]\n\t"
        "	movs r0, #0x10\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E3078\n\t"
        "	adds r0, r4, #0\n\t"
        "	movs r1, #0\n\t"
        "	bl StartSpriteAnim\n\t"
        "_080E3078:\n\t"
        "	ldrh r1, [r4, #0x36]\n\t"
        "	movs r0, #0xff\n\t"
        "	ands r0, r1\n\t"
        "	adds r3, r4, #0\n\t"
        "	adds r3, #0x3e\n\t"
        "	movs r1, #1\n\t"
        "	ands r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldrb r1, [r3]\n\t"
        "	movs r2, #5\n\t"
        "	rsbs r2, r2, #0\n\t"
        "	ands r2, r1\n\t"
        "	orrs r2, r0\n\t"
        "	strb r2, [r3]\n\t"
        "	movs r1, #0x2e\n\t"
        "	ldrsh r0, [r4, r1]\n\t"
        "	cmp r0, #0x13\n\t"
        "	bne _080E30A2\n\t"
        "	movs r0, #4\n\t"
        "	orrs r2, r0\n\t"
        "	strb r2, [r3]\n\t"
        "_080E30A2:\n\t"
        "	ldrb r1, [r3]\n\t"
        "	movs r0, #4\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080E30D2\n\t"
        "	movs r2, #0x36\n\t"
        "	ldrsh r0, [r4, r2]\n\t"
        "	movs r1, #0xff\n\t"
        "	lsls r1, r1, #8\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E30D2\n\t"
        "	movs r0, #0x2e\n\t"
        "	ldrsh r1, [r4, r0]\n\t"
        "	movs r2, #0x32\n\t"
        "	ldrsh r0, [r4, r2]\n\t"
        "	cmp r1, r0\n\t"
        "	bne _080E30D2\n\t"
        "	movs r0, #0x30\n\t"
        "	ldrsh r1, [r4, r0]\n\t"
        "	movs r2, #0x34\n\t"
        "	ldrsh r0, [r4, r2]\n\t"
        "	cmp r1, r0\n\t"
        "	beq _080E30DC\n\t"
        "_080E30D2:\n\t"
        "	movs r0, #0\n\t"
        "	strh r0, [r4, #0x38]\n\t"
        "	movs r0, #2\n\t"
        "	strh r0, [r4, #0x3a]\n\t"
        "	strh r0, [r4, #0x3c]\n\t"
        "_080E30DC:\n\t"
        "	ldrh r0, [r4, #0x3c]\n\t"
        "	subs r0, #1\n\t"
        "	strh r0, [r4, #0x3c]\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080E3104\n\t"
        "	ldrh r1, [r4, #0x3a]\n\t"
        "	ldrh r2, [r4, #0x38]\n\t"
        "	adds r0, r1, r2\n\t"
        "	strh r0, [r4, #0x38]\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	asrs r0, r0, #0x10\n\t"
        "	cmp r0, #0x10\n\t"
        "	beq _080E30FC\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080E3100\n\t"
        "_080E30FC:\n\t"
        "	rsbs r0, r1, #0\n\t"
        "	strh r0, [r4, #0x3a]\n\t"
        "_080E3100:\n\t"
        "	movs r0, #2\n\t"
        "	strh r0, [r4, #0x3c]\n\t"
        "_080E3104:\n\t"
        "	movs r1, #0x36\n\t"
        "	ldrsh r0, [r4, r1]\n\t"
        "	movs r1, #0xff\n\t"
        "	lsls r1, r1, #8\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E313A\n\t"
        "	ldrh r4, [r4, #0x38]\n\t"
        "	lsls r5, r4, #0x18\n\t"
        "	lsrs r5, r5, #0x18\n\t"
        "	lsls r4, r4, #0x10\n\t"
        "	asrs r4, r4, #0x11\n\t"
        "	lsls r4, r4, #0x18\n\t"
        "	lsrs r4, r4, #0x18\n\t"
        "	movs r0, #5\n\t"
        "	bl IndexOfSpritePaletteTag\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #4\n\t"
        "	ldr r2, _080E3140\n\t"
        "	adds r0, r0, r2\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	adds r1, r4, #0\n\t"
        "	adds r2, r5, #0\n\t"
        "	adds r3, r5, #0\n\t"
        "	bl MultiplyInvertedPaletteRGBComponents\n\t"
        "_080E313A:\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080E3140: .4byte 0x01010000\n\t"
        ".syntax divided\n\t"
    );
}

#define sDelay  data[0]
#define sXPosId data[1]

static const s16 sInputArrowXOffsets[] =
{
    0,
    -4,
    -2,
    -1,
};

static void SpriteCB_InputArrow(struct Sprite *sprite)
{
    s16 x[4];

    memcpy(x, sInputArrowXOffsets, sizeof(x));
    if (sprite->sDelay == 0 || --sprite->sDelay == 0)
    {
        sprite->sDelay = 8;
        sprite->sXPosId = MOD(sprite->sXPosId + 1, ARRAY_COUNT(x));
    }
    sprite->x2 = x[sprite->sXPosId];
}

#undef sDelay
#undef sXPosId

#define sId     data[0] // set in CreateTextEntrySprites
#define sYPosId data[1]
#define sDelay  data[2]

static const s16 sUnderscoreYOffsets[] =
{
    2,
    3,
    2,
    1,
};

static void SpriteCB_Underscore(struct Sprite *sprite)
{
    s16 y[4];
    u8 pos;

    memcpy(y, sUnderscoreYOffsets, sizeof(y));
    pos = GetTextEntryPosition();
    if (pos != (u8)sprite->sId)
    {
        sprite->y2 = 0;
        sprite->sYPosId = 0;
        sprite->sDelay = 0;
    }
    else
    {
        sprite->y2 = y[sprite->sYPosId];
        sprite->sDelay++;
        if (sprite->sDelay > 8)
        {
            sprite->sYPosId = MOD(sprite->sYPosId + 1, ARRAY_COUNT(y));
            sprite->sDelay = 0;
        }
    }
}

#undef sId
#undef sYPosId
#undef sDelay

static void CreateSprites(void)
{
    CreateCursorSprite();
    CreatePageSwapButtonSprites();
    CreateBackOkSprites();
    CreateTextEntrySprites();
    CreateInputTargetIcon();
}

static void CreateCursorSprite(void)
{
    sNamingScreen->cursorSpriteId = CreateSprite(&sSpriteTemplate_Cursor, 27, 87, 1);
    SetCursorInvisibility(TRUE);
    gSprites[sNamingScreen->cursorSpriteId].oam.priority = 1;
    gSprites[sNamingScreen->cursorSpriteId].oam.objMode = ST_OAM_OBJ_BLEND;
    gSprites[sNamingScreen->cursorSpriteId].sColorIncr = 1; // ? immediately overwritten
    gSprites[sNamingScreen->cursorSpriteId].sColorIncr = 2;
    SetCursorPos(0, 0);
}

static void SetCursorPos(s16 x, s16 y)
{
    struct Sprite *cursor = &gSprites[sNamingScreen->cursorSpriteId];

    cursor->x = 27 + 8 * x;
    cursor->y = 87 + 16 * y;
    cursor->sPrevX = cursor->sX;
    cursor->sPrevY = cursor->sY;
    cursor->sX = x;
    cursor->sY = y;
}

static void GetCursorPos(s16 *x, s16 *y)
{
    struct Sprite *cursorSprite = &gSprites[sNamingScreen->cursorSpriteId];

    *x = cursorSprite->sX;
    *y = cursorSprite->sY;
}

static void MoveCursorToOKButton(void)
{
    SetCursorPos(KBCOL_COUNT, 2);
}

static void SetCursorInvisibility(bool8 invisible)
{
    gSprites[sNamingScreen->cursorSpriteId].data[4] &= 0xFF00;
    gSprites[sNamingScreen->cursorSpriteId].data[4] |= invisible; // sInvisible
    StartSpriteAnim(&gSprites[sNamingScreen->cursorSpriteId], 0);
}

static void SetCursorFlashing(bool8 flashing)
{
    gSprites[sNamingScreen->cursorSpriteId].data[4] &= 0xFF;
    gSprites[sNamingScreen->cursorSpriteId].data[4] |= flashing << 8; // sFlashing
}

static void SquishCursor(void)
{
    StartSpriteAnim(&gSprites[sNamingScreen->cursorSpriteId], 1);
}

static bool8 IsCursorAnimFinished(void)
{
    return gSprites[sNamingScreen->cursorSpriteId].animEnded;
}

static const u8 sButtonKeyRoles[] = {KEY_ROLE_PAGE, KEY_ROLE_BACKSPACE, KEY_ROLE_OK};

static u8 GetKeyRoleAtCursorPos(void)
{
    s16 cursorX;
    s16 cursorY;

    GetCursorPos(&cursorX, &cursorY);
    if (cursorX < KBCOL_COUNT)
        return KEY_ROLE_CHAR;
    else
        return sButtonKeyRoles[cursorY];
}

#undef sX
#undef sY
#undef sPrevX
#undef sPrevY
#undef sInvisible
#undef sFlashing
#undef sColor
#undef sColorIncr
#undef sColorDelay

static bool8 PageSwapSprite_Init(struct Sprite *);
static bool8 PageSwapSprite_Idle(struct Sprite *);
static bool8 PageSwapSprite_SlideOff(struct Sprite *);
static bool8 PageSwapSprite_SlideOn(struct Sprite *);

#define sState          data[0]
#define sPage           data[1]
#define sTextSpriteId   data[6]
#define sButtonSpriteId data[7]

static void CreatePageSwapButtonSprites(void)
{
    u8 frameSpriteId;
    u8 textSpriteId;
    u8 buttonSpriteId;

    frameSpriteId = CreateSprite(&sSpriteTemplate_PageSwapFrame, 204, 88, 0);
    sNamingScreen->swapBtnFrameSpriteId = frameSpriteId;
    SetSubspriteTables(&gSprites[frameSpriteId], sSubspriteTable_PageSwapFrame);
    gSprites[frameSpriteId].invisible = TRUE;

    textSpriteId = CreateSprite(&sSpriteTemplate_PageSwapText, 204, 84, 1);
    gSprites[frameSpriteId].sTextSpriteId = textSpriteId;
    SetSubspriteTables(&gSprites[textSpriteId], sSubspriteTable_PageSwapText);
    gSprites[textSpriteId].invisible = TRUE;

    buttonSpriteId = CreateSprite(&sSpriteTemplate_PageSwapButton, 204, 83, 2);
    gSprites[buttonSpriteId].oam.priority = 1;
    gSprites[frameSpriteId].sButtonSpriteId = buttonSpriteId;
    gSprites[buttonSpriteId].invisible = TRUE;
}

static void StartPageSwapButtonAnim(void)
{
    struct Sprite *sprite = &gSprites[sNamingScreen->swapBtnFrameSpriteId];

    sprite->sState = 2; // go to PageSwapSprite_SlideOff
    sprite->sPage = sNamingScreen->currentPage;
}

static u8 (*const sPageSwapSpriteFuncs[])(struct Sprite *) =
{
    PageSwapSprite_Init,
    PageSwapSprite_Idle,
    PageSwapSprite_SlideOff,
    PageSwapSprite_SlideOn,
};

static void SpriteCB_PageSwap(struct Sprite *sprite)
{
    while (sPageSwapSpriteFuncs[sprite->sState](sprite));
}

static bool8 PageSwapSprite_Init(struct Sprite *sprite)
{
    struct Sprite *text = &gSprites[sprite->sTextSpriteId];
    struct Sprite *button = &gSprites[sprite->sButtonSpriteId];

    SetPageSwapButtonGfx(PageToNextGfxId(sNamingScreen->currentPage), text, button);
    sprite->sState++;
    return FALSE;
}

static bool8 PageSwapSprite_Idle(struct Sprite *sprite)
{
    return FALSE;
}

static bool8 PageSwapSprite_SlideOff(struct Sprite *sprite)
{
    struct Sprite *text = &gSprites[sprite->sTextSpriteId];
    struct Sprite *button = &gSprites[sprite->sButtonSpriteId];

    text->y2++;
    if (text->y2 > 7)
    {
        sprite->sState++;
        text->y2 = -4;
        text->invisible = TRUE;
        SetPageSwapButtonGfx(PageToNextGfxId(((u8)sprite->sPage + 1) % KBPAGE_COUNT), text, button);
    }
    return FALSE;
}

static bool8 PageSwapSprite_SlideOn(struct Sprite *sprite)
{
    struct Sprite *text = &gSprites[sprite->sTextSpriteId];

    text->invisible = FALSE;
    text->y2++;
    if (text->y2 >= 0)
    {
        text->y2 = 0;
        sprite->sState = 1; // go to PageSwapSprite_Idle
    }
    return FALSE;
}

static const u16 sPageSwapPalTags[] = {
    [PAGE_SWAP_HIRAGANA] = PALTAG_PAGE_SWAP_HIRAGANA,
    [PAGE_SWAP_ALPHABET] = PALTAG_PAGE_SWAP_ALPHABET,
    [PAGE_SWAP_KATAKANA] = PALTAG_PAGE_SWAP_KATAKANA
};

static const u16 sPageSwapGfxTags[] = {
    [PAGE_SWAP_HIRAGANA] = GFXTAG_PAGE_SWAP_HIRAGANA,
    [PAGE_SWAP_ALPHABET] = GFXTAG_PAGE_SWAP_ALPHABET,
    [PAGE_SWAP_KATAKANA] = GFXTAG_PAGE_SWAP_KATAKANA
};

static void SetPageSwapButtonGfx(u8 page, struct Sprite *text, struct Sprite *button)
{
    button->oam.paletteNum = IndexOfSpritePaletteTag(sPageSwapPalTags[page]);
    text->sheetTileStart = GetSpriteTileStartByTag(sPageSwapGfxTags[page]);
    text->subspriteTableNum = page;
}

#undef sState
#undef sPage
#undef sTextSpriteId
#undef sButtonSpriteId

static void CreateBackOkSprites(void)
{
    u8 spriteId;

    spriteId = CreateSprite(&sSpriteTemplate_BackButton, 204, 116, 0);
    SetSubspriteTables(&gSprites[spriteId], sSubspriteTable_Button);
    gSprites[spriteId].invisible = TRUE;

    spriteId = CreateSprite(&sSpriteTemplate_OkButton, 204, 140, 0);
    SetSubspriteTables(&gSprites[spriteId], sSubspriteTable_Button);
    gSprites[spriteId].invisible = TRUE;
}

static __attribute__((naked)) void CreateTextEntrySprites(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	ldr r5, _080E3808\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldr r4, _080E380C\n\t"
        "	adds r0, r0, r4\n\t"
        "	ldrh r1, [r0]\n\t"
        "	subs r1, #1\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, #4\n\t"
        "	ldr r0, _080E3810\n\t"
        "	lsls r1, r1, #0x10\n\t"
        "	asrs r1, r1, #0x10\n\t"
        "	movs r2, #0x38\n\t"
        "	movs r3, #0\n\t"
        "	bl CreateSprite\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r1, r0, #0x18\n\t"
        "	ldr r3, _080E3814\n\t"
        "	lsls r0, r1, #4\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r3\n\t"
        "	ldrb r1, [r0, #5]\n\t"
        "	movs r2, #0xc\n\t"
        "	orrs r1, r2\n\t"
        "	strb r1, [r0, #5]\n\t"
        "	adds r0, #0x3e\n\t"
        "	ldrb r1, [r0]\n\t"
        "	movs r2, #4\n\t"
        "	orrs r1, r2\n\t"
        "	strb r1, [r0]\n\t"
        "	ldr r1, [r5]\n\t"
        "	adds r4, r1, r4\n\t"
        "	ldrh r0, [r4]\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, #4\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r4, r0, #0x10\n\t"
        "	movs r5, #0\n\t"
        "	ldr r0, _080E3818\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldr r0, [r1]\n\t"
        "	ldrb r0, [r0, #1]\n\t"
        "	cmp r5, r0\n\t"
        "	bhs _080E3800\n\t"
        "	adds r6, r3, #0\n\t"
        "_080E37AE:\n\t"
        "	lsls r1, r4, #0x10\n\t"
        "	asrs r4, r1, #0x10\n\t"
        "	movs r0, #0xc0\n\t"
        "	lsls r0, r0, #0xa\n\t"
        "	adds r1, r1, r0\n\t"
        "	asrs r1, r1, #0x10\n\t"
        "	ldr r0, _080E381C\n\t"
        "	movs r2, #0x3c\n\t"
        "	movs r3, #0\n\t"
        "	bl CreateSprite\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r1, r0, #0x18\n\t"
        "	lsls r0, r1, #4\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r6\n\t"
        "	ldrb r1, [r0, #5]\n\t"
        "	movs r2, #0xc\n\t"
        "	orrs r1, r2\n\t"
        "	strb r1, [r0, #5]\n\t"
        "	strh r5, [r0, #0x2e]\n\t"
        "	adds r0, #0x3e\n\t"
        "	ldrb r1, [r0]\n\t"
        "	movs r2, #4\n\t"
        "	orrs r1, r2\n\t"
        "	strb r1, [r0]\n\t"
        "	adds r0, r5, #1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r5, r0, #0x18\n\t"
        "	adds r4, #0xa\n\t"
        "	lsls r4, r4, #0x10\n\t"
        "	lsrs r4, r4, #0x10\n\t"
        "	ldr r0, _080E3808\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _080E3818\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrb r0, [r0, #1]\n\t"
        "	cmp r5, r0\n\t"
        "	blo _080E37AE\n\t"
        "_080E3800:\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080E3808: .4byte sNamingScreen\n\t"
        "_080E380C: .4byte 0x00001E16\n\t"
        "_080E3810: .4byte sSpriteTemplate_InputArrow\n\t"
        "_080E3814: .4byte gSprites\n\t"
        "_080E3818: .4byte 0x00001E28\n\t"
        "_080E381C: .4byte sSpriteTemplate_Underscore\n\t"
        ".syntax divided\n\t"
    );
}

//--------------------------------------------------
// Icon creation (the thing you're naming or giving input to)
//--------------------------------------------------

static void NamingScreen_NoIcon(void);
static void NamingScreen_CreatePlayerIcon(void);
static void NamingScreen_CreatePCIcon(void);
static void NamingScreen_CreateMonIcon(void);
static void NamingScreen_CreateWaldaDadIcon(void);

static void (*const sIconFunctions[])(void) =
{
    NamingScreen_NoIcon,
    NamingScreen_CreatePlayerIcon,
    NamingScreen_CreatePCIcon,
    NamingScreen_CreateMonIcon,
    NamingScreen_CreateWaldaDadIcon,
};

static void CreateInputTargetIcon(void)
{
    sIconFunctions[sNamingScreen->template->iconFunction]();
}

static void NamingScreen_NoIcon(void)
{

}

static void NamingScreen_CreatePlayerIcon(void)
{
    u8 rivalGfxId;
    u8 spriteId;

    rivalGfxId = GetRivalAvatarGraphicsIdByStateIdAndGender(PLAYER_AVATAR_STATE_NORMAL, sNamingScreen->monSpecies);
    spriteId = CreateObjectGraphicsSprite(rivalGfxId, SpriteCallbackDummy, 56, 37, 0);
    gSprites[spriteId].oam.priority = 3;
    StartSpriteAnim(&gSprites[spriteId], ANIM_STD_GO_SOUTH);
}

static void NamingScreen_CreatePCIcon(void)
{
    u8 spriteId;

    spriteId = CreateSprite(&sSpriteTemplate_PCIcon, 56, 41, 0);
    SetSubspriteTables(&gSprites[spriteId], sSubspriteTable_PCIcon);
    gSprites[spriteId].oam.priority = 3;
}

static void NamingScreen_CreateMonIcon(void)
{
    u8 spriteId;

    LoadMonIconPalettes();
    spriteId = CreateMonIcon(sNamingScreen->monSpecies, SpriteCallbackDummy, 56, 40, 0, sNamingScreen->monPersonality, 1);
    gSprites[spriteId].oam.priority = 3;
}

static void NamingScreen_CreateWaldaDadIcon(void)
{
    u8 spriteId;

    spriteId = CreateObjectGraphicsSprite(OBJ_EVENT_GFX_MAN_1, SpriteCallbackDummy, 56, 37, 0);
    gSprites[spriteId].oam.priority = 3;
    StartSpriteAnim(&gSprites[spriteId], ANIM_STD_GO_SOUTH);
}

//--------------------------------------------------
// Keyboard handling
//--------------------------------------------------

static bool8 KeyboardKeyHandler_Character(u8);
static bool8 KeyboardKeyHandler_Page(u8);
static bool8 KeyboardKeyHandler_Backspace(u8);
static bool8 KeyboardKeyHandler_OK(u8);

static bool8 (*const sKeyboardKeyHandlers[])(u8) =
{
    [KEY_ROLE_CHAR]      = KeyboardKeyHandler_Character,
    [KEY_ROLE_PAGE]      = KeyboardKeyHandler_Page,
    [KEY_ROLE_BACKSPACE] = KeyboardKeyHandler_Backspace,
    [KEY_ROLE_OK]        = KeyboardKeyHandler_OK,
};

static __attribute__((naked)) bool8 HandleKeyboardEvent(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	bl GetInputEvent\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r4, r0, #0x18\n\t"
        "	adds r5, r4, #0\n\t"
        "	bl GetKeyRoleAtCursorPos\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r4, #8\n\t"
        "	bne _080E39A6\n\t"
        "	bl SwapKeyboardPage\n\t"
        "	b _080E39CC\n\t"
        "_080E39A6:\n\t"
        "	cmp r4, #6\n\t"
        "	bne _080E39B0\n\t"
        "	bl DeleteTextCharacter\n\t"
        "	b _080E39DC\n\t"
        "_080E39B0:\n\t"
        "	cmp r4, #7\n\t"
        "	bne _080E39BA\n\t"
        "	bl TransformPreviousCharacter\n\t"
        "	b _080E39DC\n\t"
        "_080E39BA:\n\t"
        "	cmp r5, #9\n\t"
        "	beq _080E39D8\n\t"
        "	ldr r1, _080E39D4\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r1, [r0]\n\t"
        "	adds r0, r5, #0\n\t"
        "	bl _call_via_r1\n\t"
        "_080E39CC:\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	b _080E39DE\n\t"
        "	.align 2, 0\n\t"
        "_080E39D4: .4byte sKeyboardKeyHandlers\n\t"
        "_080E39D8:\n\t"
        "	bl MoveCursorToOKButton\n\t"
        "_080E39DC:\n\t"
        "	movs r0, #0\n\t"
        "_080E39DE:\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        ".syntax divided\n\t"
    );
}

static bool8 KeyboardKeyHandler_Character(u8 input)
{
    TryStartButtonFlash(BUTTON_COUNT, FALSE, FALSE);
    if (input == INPUT_A_BUTTON)
    {
        bool8 textFull = AddTextCharacter();

        SquishCursor();
        if (textFull)
        {
            SetInputState(INPUT_STATE_OVERRIDE);
            sNamingScreen->state = STATE_MOVE_TO_OK_BUTTON;
        }
    }
    return FALSE;
}

static bool8 KeyboardKeyHandler_Page(u8 input)
{
    TryStartButtonFlash(BUTTON_PAGE, TRUE, FALSE);
    if (input == INPUT_A_BUTTON)
        return SwapKeyboardPage();
    else
        return FALSE;
}

static bool8 KeyboardKeyHandler_Backspace(u8 input)
{
    TryStartButtonFlash(BUTTON_BACK, TRUE, FALSE);
    if (input == INPUT_A_BUTTON)
        DeleteTextCharacter();
    return FALSE;
}

static bool8 KeyboardKeyHandler_OK(u8 input)
{
    TryStartButtonFlash(BUTTON_OK, TRUE, FALSE);
    if (input == INPUT_A_BUTTON)
    {
        PlaySE(SE_SELECT);
        sNamingScreen->state = STATE_PRESSED_OK;
        return TRUE;
    }
    else
        return FALSE;
}

static bool8 SwapKeyboardPage(void)
{
    sNamingScreen->state = STATE_START_PAGE_SWAP;
    return TRUE;
}

//--------------------------------------------------
// Input handling
//--------------------------------------------------

#define tState data[0]
#define tKeyboardEvent data[1]
#define tButtonId data[2]


static void Input_Disabled(struct Task *);
static void Input_Enabled(struct Task *);
static void Input_Override(struct Task *);

static void (*const sInputFuncs[])(struct Task *) =
{
    [INPUT_STATE_DISABLED] = Input_Disabled,
    [INPUT_STATE_ENABLED]  = Input_Enabled,
    [INPUT_STATE_OVERRIDE] = Input_Override,
};

static void Task_HandleInput(u8);
static void HandleDpadMovement(struct Task *);

static void CreateInputHandlerTask(void)
{
    CreateTask(Task_HandleInput, 1);
}

static u8 GetInputEvent(void)
{
    u8 taskId = FindTaskIdByFunc(Task_HandleInput);

    return gTasks[taskId].tKeyboardEvent;
}

static void SetInputState(u8 state)
{
    u8 taskId = FindTaskIdByFunc(Task_HandleInput);

    gTasks[taskId].tState = state;
}

static void Task_HandleInput(u8 taskId)
{
    sInputFuncs[gTasks[taskId].tState](&gTasks[taskId]);
}

static void Input_Disabled(struct Task *task)
{
    task->tKeyboardEvent = INPUT_NONE;
}

static __attribute__((naked)) void Input_Enabled(struct Task *task)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	adds r1, r0, #0\n\t"
        "	movs r0, #0\n\t"
        "	strh r0, [r1, #0xa]\n\t"
        "	ldr r0, _080E3B88\n\t"
        "	ldrh r2, [r0, #0x2e]\n\t"
        "	movs r0, #1\n\t"
        "	ands r0, r2\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E3B8C\n\t"
        "	movs r0, #5\n\t"
        "	strh r0, [r1, #0xa]\n\t"
        "	b _080E3BCC\n\t"
        "	.align 2, 0\n\t"
        "_080E3B88: .4byte gMain\n\t"
        "_080E3B8C:\n\t"
        "	movs r0, #2\n\t"
        "	ands r0, r2\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E3B9A\n\t"
        "	movs r0, #6\n\t"
        "	strh r0, [r1, #0xa]\n\t"
        "	b _080E3BCC\n\t"
        "_080E3B9A:\n\t"
        "	movs r0, #4\n\t"
        "	ands r0, r2\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E3BA8\n\t"
        "	movs r0, #8\n\t"
        "	strh r0, [r1, #0xa]\n\t"
        "	b _080E3BCC\n\t"
        "_080E3BA8:\n\t"
        "	movs r0, #8\n\t"
        "	ands r0, r2\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E3BB6\n\t"
        "	movs r0, #9\n\t"
        "	strh r0, [r1, #0xa]\n\t"
        "	b _080E3BCC\n\t"
        "_080E3BB6:\n\t"
        "	movs r0, #0x80\n\t"
        "	lsls r0, r0, #1\n\t"
        "	ands r0, r2\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E3BC6\n\t"
        "	movs r0, #7\n\t"
        "	strh r0, [r1, #0xa]\n\t"
        "	b _080E3BCC\n\t"
        "_080E3BC6:\n\t"
        "	adds r0, r1, #0\n\t"
        "	bl HandleDpadMovement\n\t"
        "_080E3BCC:\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        ".syntax divided\n\t"
    );
}

static void Input_Override(struct Task *task)
{
    task->tKeyboardEvent = INPUT_NONE;
    if (JOY_NEW(R_BUTTON))
        task->tKeyboardEvent = INPUT_LR_BUTTON;
}

static const s16 sDpadDeltaX[] =
{
    0,
    0,
    0,
    -1,
    1,
};

static const s16 sDpadDeltaY[] =
{
    0,
    -1,
    1,
    0,
    0,
};

static const s16 sKeyRowToButtonRow[] =
{
    0,
    1,
    1,
    2,
};

static const s16 sButtonRowToKeyRow[] =
{
    0,
    0,
    3,
};

static __attribute__((naked)) void HandleDpadMovement(struct Task *task)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sb\n\t"
        "	mov r6, r8\n\t"
        "	push {r6, r7}\n\t"
        "	sub sp, #0x2c\n\t"
        "	adds r6, r0, #0\n\t"
        "	ldr r1, _080E3CB8\n\t"
        "	mov r0, sp\n\t"
        "	movs r2, #0xa\n\t"
        "	bl memcpy\n\t"
        "	add r7, sp, #0xc\n\t"
        "	ldr r1, _080E3CBC\n\t"
        "	adds r0, r7, #0\n\t"
        "	movs r2, #0xa\n\t"
        "	bl memcpy\n\t"
        "	add r0, sp, #0x18\n\t"
        "	mov r8, r0\n\t"
        "	ldr r1, _080E3CC0\n\t"
        "	movs r2, #8\n\t"
        "	bl memcpy\n\t"
        "	add r1, sp, #0x20\n\t"
        "	mov sb, r1\n\t"
        "	ldr r1, _080E3CC4\n\t"
        "	mov r0, sb\n\t"
        "	movs r2, #6\n\t"
        "	bl memcpy\n\t"
        "	add r4, sp, #0x28\n\t"
        "	mov r5, sp\n\t"
        "	adds r5, #0x2a\n\t"
        "	adds r0, r4, #0\n\t"
        "	adds r1, r5, #0\n\t"
        "	bl GetCursorPos\n\t"
        "	ldr r0, _080E3CC8\n\t"
        "	ldrh r2, [r0, #0x30]\n\t"
        "	movs r0, #0x40\n\t"
        "	ands r0, r2\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	lsrs r1, r0, #0x1f\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r2\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E3C58\n\t"
        "	movs r1, #2\n\t"
        "_080E3C58:\n\t"
        "	movs r0, #0x20\n\t"
        "	ands r0, r2\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E3C62\n\t"
        "	movs r1, #3\n\t"
        "_080E3C62:\n\t"
        "	movs r0, #0x10\n\t"
        "	ands r0, r2\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E3C6C\n\t"
        "	movs r1, #4\n\t"
        "_080E3C6C:\n\t"
        "	ldrh r3, [r4]\n\t"
        "	lsls r1, r1, #1\n\t"
        "	mov r2, sp\n\t"
        "	adds r0, r2, r1\n\t"
        "	ldrh r2, [r0]\n\t"
        "	adds r0, r3, r2\n\t"
        "	strh r0, [r4]\n\t"
        "	adds r1, r7, r1\n\t"
        "	ldrh r0, [r1]\n\t"
        "	ldrh r1, [r5]\n\t"
        "	adds r0, r0, r1\n\t"
        "	strh r0, [r5]\n\t"
        "	movs r1, #0\n\t"
        "	ldrsh r0, [r4, r1]\n\t"
        "	cmp r0, #0\n\t"
        "	bge _080E3C90\n\t"
        "	movs r0, #0x13\n\t"
        "	strh r0, [r4]\n\t"
        "_080E3C90:\n\t"
        "	movs r1, #0\n\t"
        "	ldrsh r0, [r4, r1]\n\t"
        "	cmp r0, #0x13\n\t"
        "	ble _080E3C9C\n\t"
        "	movs r0, #0\n\t"
        "	strh r0, [r4]\n\t"
        "_080E3C9C:\n\t"
        "	lsls r0, r2, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E3CE8\n\t"
        "	movs r2, #0\n\t"
        "	ldrsh r0, [r4, r2]\n\t"
        "	cmp r0, #0x13\n\t"
        "	bne _080E3CCC\n\t"
        "	ldrh r0, [r5]\n\t"
        "	strh r0, [r6, #0xc]\n\t"
        "	movs r1, #0\n\t"
        "	ldrsh r0, [r5, r1]\n\t"
        "	lsls r0, r0, #1\n\t"
        "	add r0, r8\n\t"
        "	b _080E3CE4\n\t"
        "	.align 2, 0\n\t"
        "_080E3CB8: .4byte sDpadDeltaX\n\t"
        "_080E3CBC: .4byte sDpadDeltaY\n\t"
        "_080E3CC0: .4byte sKeyRowToButtonRow\n\t"
        "_080E3CC4: .4byte sButtonRowToKeyRow\n\t"
        "_080E3CC8: .4byte gMain\n\t"
        "_080E3CCC:\n\t"
        "	cmp r3, #0x13\n\t"
        "	bne _080E3CE8\n\t"
        "	movs r2, #0\n\t"
        "	ldrsh r0, [r5, r2]\n\t"
        "	cmp r0, #1\n\t"
        "	bne _080E3CDC\n\t"
        "	ldrh r0, [r6, #0xc]\n\t"
        "	b _080E3CE6\n\t"
        "_080E3CDC:\n\t"
        "	movs r1, #0\n\t"
        "	ldrsh r0, [r5, r1]\n\t"
        "	lsls r0, r0, #1\n\t"
        "	add r0, sb\n\t"
        "_080E3CE4:\n\t"
        "	ldrh r0, [r0]\n\t"
        "_080E3CE6:\n\t"
        "	strh r0, [r5]\n\t"
        "_080E3CE8:\n\t"
        "	movs r2, #0\n\t"
        "	ldrsh r0, [r4, r2]\n\t"
        "	cmp r0, #0x13\n\t"
        "	bne _080E3D1E\n\t"
        "	movs r1, #0\n\t"
        "	ldrsh r0, [r5, r1]\n\t"
        "	cmp r0, #0\n\t"
        "	bge _080E3CFC\n\t"
        "	movs r0, #2\n\t"
        "	strh r0, [r5]\n\t"
        "_080E3CFC:\n\t"
        "	movs r2, #0\n\t"
        "	ldrsh r0, [r5, r2]\n\t"
        "	cmp r0, #2\n\t"
        "	ble _080E3D08\n\t"
        "	movs r0, #0\n\t"
        "	strh r0, [r5]\n\t"
        "_080E3D08:\n\t"
        "	movs r1, #0\n\t"
        "	ldrsh r0, [r5, r1]\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080E3D16\n\t"
        "	movs r0, #1\n\t"
        "	strh r0, [r6, #0xc]\n\t"
        "	b _080E3D36\n\t"
        "_080E3D16:\n\t"
        "	cmp r0, #2\n\t"
        "	bne _080E3D36\n\t"
        "	strh r0, [r6, #0xc]\n\t"
        "	b _080E3D36\n\t"
        "_080E3D1E:\n\t"
        "	movs r2, #0\n\t"
        "	ldrsh r0, [r5, r2]\n\t"
        "	cmp r0, #0\n\t"
        "	bge _080E3D2A\n\t"
        "	movs r0, #3\n\t"
        "	strh r0, [r5]\n\t"
        "_080E3D2A:\n\t"
        "	movs r1, #0\n\t"
        "	ldrsh r0, [r5, r1]\n\t"
        "	cmp r0, #3\n\t"
        "	ble _080E3D36\n\t"
        "	movs r0, #0\n\t"
        "	strh r0, [r5]\n\t"
        "_080E3D36:\n\t"
        "	movs r2, #0\n\t"
        "	ldrsh r0, [r4, r2]\n\t"
        "	movs r2, #0\n\t"
        "	ldrsh r1, [r5, r2]\n\t"
        "	bl SetCursorPos\n\t"
        "	add sp, #0x2c\n\t"
        "	pop {r3, r4}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        ".syntax divided\n\t"
    );
}

#undef tState
#undef tKeyboardEvent
#undef tButtonId

static void DrawNormalTextEntryBox(void)
{
    FillWindowPixelBuffer(sNamingScreen->windows[WIN_TEXT_ENTRY_BOX], PIXEL_FILL(1));
    AddTextPrinterParameterized(sNamingScreen->windows[WIN_TEXT_ENTRY_BOX], FONT_NORMAL, sNamingScreen->template->title, 5, 1, 0, 0);
    PutWindowTilemap(sNamingScreen->windows[WIN_TEXT_ENTRY_BOX]);
}

static void DrawMonTextEntryBox(void)
{
    u8 buffer[32];

    StringCopy(buffer, gSpeciesNames[sNamingScreen->monSpecies]);
    StringAppendN(buffer, sNamingScreen->template->title, 15);
    FillWindowPixelBuffer(sNamingScreen->windows[WIN_TEXT_ENTRY_BOX], PIXEL_FILL(1));
    AddTextPrinterParameterized(sNamingScreen->windows[WIN_TEXT_ENTRY_BOX], FONT_NORMAL, buffer, 9, 1, 0, 0);
    PutWindowTilemap(sNamingScreen->windows[WIN_TEXT_ENTRY_BOX]);
}

static void (*const sDrawTextEntryBoxFuncs[])(void) =
{
    [NAMING_SCREEN_PLAYER]     = DrawNormalTextEntryBox,
    [NAMING_SCREEN_BOX]        = DrawNormalTextEntryBox,
    [NAMING_SCREEN_CAUGHT_MON] = DrawMonTextEntryBox,
    [NAMING_SCREEN_NICKNAME]   = DrawMonTextEntryBox,
    [NAMING_SCREEN_WALDA]      = DrawNormalTextEntryBox,
};

static void DrawTextEntryBox(void)
{
    sDrawTextEntryBoxFuncs[sNamingScreen->templateNum]();
}

static void DummyGenderIcon(void);
static void DrawGenderIcon(void);

static void (*const sDrawGenderIconFuncs[])(void) =
{
    [FALSE] = DummyGenderIcon,
    [TRUE]  = DrawGenderIcon,
};

static void TryDrawGenderIcon(void)
{
    sDrawGenderIconFuncs[sNamingScreen->template->addGenderIcon]();
}

static void DummyGenderIcon(void)
{

}

static const u8 sGenderColors[2][3] =
{
    { TEXT_COLOR_TRANSPARENT, TEXT_COLOR_LIGHT_BLUE, TEXT_COLOR_BLUE },
    {TEXT_COLOR_TRANSPARENT, TEXT_COLOR_LIGHT_RED, TEXT_COLOR_RED}
};

static void DrawGenderIcon(void)
{
    u8 text[2];
    bool8 isFemale = FALSE;

    StringCopy(text, gText_MaleSymbol);
    if (sNamingScreen->monGender != MON_GENDERLESS)
    {
        if (sNamingScreen->monGender == MON_FEMALE)
        {
            StringCopy(text, gText_FemaleSymbol);
            isFemale = TRUE;
        }
        AddTextPrinterParameterized3(sNamingScreen->windows[WIN_TEXT_ENTRY], FONT_NORMAL, 91, 1, sGenderColors[isFemale], 0, text);
    }
}

static u8 GetCharAtKeyboardPos(s16 x, s16 y)
{
    return sNamingScreenKeyboardText[CurrentPageToKeyboardId()][y][x];
}


static u8 GetTextEntryPosition(void)
{
    u8 i;

    for (i = 0; i < sNamingScreen->template->maxChars; i++)
    {
        if (sNamingScreen->textBuffer[i] == EOS)
            return i;
    }
    return sNamingScreen->template->maxChars - 1;
}

static u8 GetPreviousTextCaretPosition(void)
{
    s8 i;

    for (i = sNamingScreen->template->maxChars - 1; i > 0; i--)
    {
        if (sNamingScreen->textBuffer[i] != EOS)
            return i;
    }
    return 0;
}

static __attribute__((naked)) void DeleteTextCharacter(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	bl GetPreviousTextCaretPosition\n\t"
        "	adds r4, r0, #0\n\t"
        "	lsls r4, r4, #0x18\n\t"
        "	lsrs r4, r4, #0x18\n\t"
        "	ldr r6, _080E4014\n\t"
        "	ldr r0, [r6]\n\t"
        "	movs r5, #0xc0\n\t"
        "	lsls r5, r5, #5\n\t"
        "	adds r0, r0, r5\n\t"
        "	adds r0, r0, r4\n\t"
        "	movs r1, #0\n\t"
        "	strb r1, [r0]\n\t"
        "	bl DrawTextEntry\n\t"
        "	bl TryDrawGenderIcon\n\t"
        "	movs r0, #3\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "	ldr r0, [r6]\n\t"
        "	adds r0, r0, r5\n\t"
        "	adds r0, r0, r4\n\t"
        "	movs r1, #0xff\n\t"
        "	strb r1, [r0]\n\t"
        "	bl GetKeyRoleAtCursorPos\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E3FFC\n\t"
        "	cmp r0, #2\n\t"
        "	bne _080E4006\n\t"
        "_080E3FFC:\n\t"
        "	movs r0, #1\n\t"
        "	movs r1, #0\n\t"
        "	movs r2, #1\n\t"
        "	bl TryStartButtonFlash\n\t"
        "_080E4006:\n\t"
        "	movs r0, #0x17\n\t"
        "	bl PlaySE\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080E4014: .4byte sNamingScreen\n\t"
        ".syntax divided\n\t"
    );
}

static __attribute__((naked)) bool8 AddTextCharacter(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, lr}\n\t"
        "	sub sp, #4\n\t"
        "	mov r4, sp\n\t"
        "	adds r4, #2\n\t"
        "	mov r0, sp\n\t"
        "	adds r1, r4, #0\n\t"
        "	bl GetCursorPos\n\t"
        "	mov r0, sp\n\t"
        "	movs r1, #0\n\t"
        "	ldrsh r0, [r0, r1]\n\t"
        "	movs r2, #0\n\t"
        "	ldrsh r1, [r4, r2]\n\t"
        "	bl GetCharAtKeyboardPos\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	adds r1, r0, #0\n\t"
        "	movs r4, #1\n\t"
        "	cmp r0, #0xff\n\t"
        "	bne _080E4048\n\t"
        "	bl TryApplyDakuten\n\t"
        "	b _080E4050\n\t"
        "_080E4048:\n\t"
        "	cmp r0, #0xfe\n\t"
        "	bne _080E4056\n\t"
        "	bl TryApplyHandakuten\n\t"
        "_080E4050:\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r4, r0, #0x18\n\t"
        "	b _080E405C\n\t"
        "_080E4056:\n\t"
        "	adds r0, r1, #0\n\t"
        "	bl BufferCharacter\n\t"
        "_080E405C:\n\t"
        "	bl DrawTextEntry\n\t"
        "	bl TryDrawGenderIcon\n\t"
        "	movs r0, #3\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "	movs r0, #5\n\t"
        "	bl PlaySE\n\t"
        "	cmp r4, #0\n\t"
        "	beq _080E409C\n\t"
        "	bl GetPreviousTextCaretPosition\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	ldr r1, _080E4094\n\t"
        "	ldr r1, [r1]\n\t"
        "	ldr r2, _080E4098\n\t"
        "	adds r1, r1, r2\n\t"
        "	ldr r1, [r1]\n\t"
        "	ldrb r1, [r1, #1]\n\t"
        "	subs r1, #1\n\t"
        "	cmp r0, r1\n\t"
        "	bne _080E409C\n\t"
        "	movs r0, #1\n\t"
        "	b _080E409E\n\t"
        "	.align 2, 0\n\t"
        "_080E4094: .4byte sNamingScreen\n\t"
        "_080E4098: .4byte 0x00001E28\n\t"
        "_080E409C:\n\t"
        "	movs r0, #0\n\t"
        "_080E409E:\n\t"
        "	add sp, #4\n\t"
        "	pop {r4}\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

static const u8 sCharacterTransformSourceChars[] = _(
    "あいうえおかきくけこさしすせそたちつてとはひふへほやゆよゃゅょぁぃぅぇぉがぎぐげござじずぜぞだぢづでどっばびぶべぼぱぴぷぺぽ"
    "アイウエオカキクケコサシスセソタチツテトハヒフヘホヤユヨャュョァィゥェォガギグゲゴザジズゼゾダヂヅデドッバビブベボパピプペポ"
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789"
);

static const u8 sCharacterTransformTargetChars[] = __(
    "ぁぃぅぇぉがぎぐげござじずぜぞだぢづでどばびぶべぼゃゅょやゆよあいうえおかきくけこさしすせそたちってとつぱぴぷぺぽはひふへほ"
    "ァィゥェォガギグゲゴザジズゼゾダヂヅデドバビブベボャュョヤユヨアイウエオカキクケコサシスセソタチッテトツパピプペポハヒフヘホ"
    "abcdefghijklmnopqrstuvwxyz"
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "1234567890"
);

static __attribute__((naked)) void TransformPreviousCharacter(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	movs r4, #0\n\t"
        "	bl GetPreviousTextCaretPosition\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r3, r0, #0x18\n\t"
        "	ldr r6, _080E40E0\n\t"
        "	ldr r0, [r6]\n\t"
        "	movs r5, #0xc0\n\t"
        "	lsls r5, r5, #5\n\t"
        "	adds r0, r0, r5\n\t"
        "	adds r0, r0, r3\n\t"
        "	ldrb r1, [r0]\n\t"
        "	ldr r2, _080E40E4\n\t"
        "	ldrb r0, [r2]\n\t"
        "	cmp r0, #0xff\n\t"
        "	beq _080E40F6\n\t"
        "	ldr r7, _080E40E8\n\t"
        "_080E40CC:\n\t"
        "	ldrb r0, [r2]\n\t"
        "	cmp r1, r0\n\t"
        "	bne _080E40EC\n\t"
        "	ldr r0, [r6]\n\t"
        "	adds r0, r0, r5\n\t"
        "	adds r0, r0, r3\n\t"
        "	adds r1, r4, r7\n\t"
        "	ldrb r1, [r1]\n\t"
        "	strb r1, [r0]\n\t"
        "	b _080E40F6\n\t"
        "	.align 2, 0\n\t"
        "_080E40E0: .4byte sNamingScreen\n\t"
        "_080E40E4: .4byte sCharacterTransformSourceChars\n\t"
        "_080E40E8: .4byte sCharacterTransformTargetChars\n\t"
        "_080E40EC:\n\t"
        "	adds r2, #1\n\t"
        "	adds r4, #1\n\t"
        "	ldrb r0, [r2]\n\t"
        "	cmp r0, #0xff\n\t"
        "	bne _080E40CC\n\t"
        "_080E40F6:\n\t"
        "	bl DrawTextEntry\n\t"
        "	bl TryDrawGenderIcon\n\t"
        "	movs r0, #3\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "	movs r0, #5\n\t"
        "	bl PlaySE\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        ".syntax divided\n\t"
    );
}

static bool8 CanApplyDakuten(u8);
static bool8 CanApplyHandakuten(u8);
static void ApplyDakuten(u8, u8);
static void ApplyHandakuten(u8, u8);

static bool8 TryApplyDakuten(void)
{
    u8 pos = GetPreviousTextCaretPosition();
    u8 ch = sNamingScreen->textBuffer[pos];

    if (CanApplyDakuten(ch))
    {
        ApplyDakuten(ch, pos);
        return TRUE;
    }
    return FALSE;
}

static bool8 TryApplyHandakuten(void)
{
    u8 pos = GetPreviousTextCaretPosition();
    u8 ch = sNamingScreen->textBuffer[pos];

    if (CanApplyHandakuten(ch))
    {
        ApplyHandakuten(ch, pos);
        return TRUE;
    }
    return FALSE;
}

static void BufferCharacter(u8 ch)
{
    u8 index = GetTextEntryPosition();
    sNamingScreen->textBuffer[index] = ch;
}

static __attribute__((naked)) bool8 CanApplyDakuten(u8 ch)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r1, r0, #0x18\n\t"
        "	movs r2, #0xfa\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	adds r0, r0, r2\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #0xe\n\t"
        "	bls _080E41FE\n\t"
        "	adds r0, r1, #0\n\t"
        "	subs r0, #0x1a\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bls _080E41FE\n\t"
        "	adds r0, r1, #0\n\t"
        "	subs r0, #0x4b\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bls _080E41FE\n\t"
        "	adds r0, r1, #0\n\t"
        "	subs r0, #0x56\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #0xe\n\t"
        "	bls _080E41FE\n\t"
        "	adds r0, r1, #0\n\t"
        "	subs r0, #0x6a\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bls _080E41FE\n\t"
        "	adds r0, r1, #0\n\t"
        "	adds r0, #0x65\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bhi _080E4202\n\t"
        "_080E41FE:\n\t"
        "	movs r0, #1\n\t"
        "	b _080E4204\n\t"
        "_080E4202:\n\t"
        "	movs r0, #0\n\t"
        "_080E4204:\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        ".syntax divided\n\t"
    );
}

static __attribute__((naked)) bool8 CanApplyHandakuten(u8 ch)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r1, r0, #0x18\n\t"
        "	movs r2, #0xe6\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	adds r0, r0, r2\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bls _080E423E\n\t"
        "	adds r0, r1, #0\n\t"
        "	subs r0, #0x46\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bls _080E423E\n\t"
        "	adds r0, r1, #0\n\t"
        "	subs r0, #0x6a\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bls _080E423E\n\t"
        "	adds r0, r1, #0\n\t"
        "	adds r0, #0x6a\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bhi _080E4242\n\t"
        "_080E423E:\n\t"
        "	movs r0, #1\n\t"
        "	b _080E4244\n\t"
        "_080E4242:\n\t"
        "	movs r0, #0\n\t"
        "_080E4244:\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        ".syntax divided\n\t"
    );
}

static __attribute__((naked)) void ApplyDakuten(u8 ch, u8 pos)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	lsrs r1, r1, #0x18\n\t"
        "	lsrs r2, r0, #0x18\n\t"
        "	movs r3, #0xfa\n\t"
        "	lsls r3, r3, #0x18\n\t"
        "	adds r0, r0, r3\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bhi _080E4264\n\t"
        "	adds r0, r2, #0\n\t"
        "	adds r0, #0x31\n\t"
        "	b _080E42FE\n\t"
        "_080E4264:\n\t"
        "	adds r0, r2, #0\n\t"
        "	subs r0, #0xb\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bhi _080E4276\n\t"
        "	adds r0, r2, #0\n\t"
        "	adds r0, #0x31\n\t"
        "	b _080E42FE\n\t"
        "_080E4276:\n\t"
        "	adds r0, r2, #0\n\t"
        "	subs r0, #0x10\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bhi _080E4288\n\t"
        "	adds r0, r2, #0\n\t"
        "	adds r0, #0x31\n\t"
        "	b _080E42FE\n\t"
        "_080E4288:\n\t"
        "	adds r0, r2, #0\n\t"
        "	subs r0, #0x1a\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bhi _080E429A\n\t"
        "	adds r0, r2, #0\n\t"
        "	adds r0, #0x2c\n\t"
        "	b _080E42FE\n\t"
        "_080E429A:\n\t"
        "	adds r0, r2, #0\n\t"
        "	subs r0, #0x4b\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bls _080E42FA\n\t"
        "	adds r0, r2, #0\n\t"
        "	subs r0, #0x56\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bhi _080E42B8\n\t"
        "	adds r0, r2, #0\n\t"
        "	adds r0, #0x31\n\t"
        "	b _080E42FE\n\t"
        "_080E42B8:\n\t"
        "	adds r0, r2, #0\n\t"
        "	subs r0, #0x5b\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bhi _080E42CA\n\t"
        "	adds r0, r2, #0\n\t"
        "	adds r0, #0x31\n\t"
        "	b _080E42FE\n\t"
        "_080E42CA:\n\t"
        "	adds r0, r2, #0\n\t"
        "	subs r0, #0x60\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bhi _080E42DC\n\t"
        "	adds r0, r2, #0\n\t"
        "	adds r0, #0x31\n\t"
        "	b _080E42FE\n\t"
        "_080E42DC:\n\t"
        "	adds r0, r2, #0\n\t"
        "	subs r0, #0x6a\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bhi _080E42EE\n\t"
        "	adds r0, r2, #0\n\t"
        "	adds r0, #0x2c\n\t"
        "	b _080E42FE\n\t"
        "_080E42EE:\n\t"
        "	adds r0, r2, #0\n\t"
        "	adds r0, #0x65\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bhi _080E4302\n\t"
        "_080E42FA:\n\t"
        "	adds r0, r2, #0\n\t"
        "	adds r0, #0xfb\n\t"
        "_080E42FE:\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r2, r0, #0x18\n\t"
        "_080E4302:\n\t"
        "	ldr r0, _080E4314\n\t"
        "	ldr r0, [r0]\n\t"
        "	movs r3, #0xc0\n\t"
        "	lsls r3, r3, #5\n\t"
        "	adds r0, r0, r3\n\t"
        "	adds r0, r0, r1\n\t"
        "	strb r2, [r0]\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080E4314: .4byte sNamingScreen\n\t"
        ".syntax divided\n\t"
    );
}

static __attribute__((naked)) void ApplyHandakuten(u8 ch, u8 pos)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	lsrs r1, r1, #0x18\n\t"
        "	lsrs r2, r0, #0x18\n\t"
        "	movs r3, #0xe6\n\t"
        "	lsls r3, r3, #0x18\n\t"
        "	adds r0, r0, r3\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bhi _080E4334\n\t"
        "	adds r0, r2, #0\n\t"
        "	adds r0, #0x31\n\t"
        "	b _080E4360\n\t"
        "_080E4334:\n\t"
        "	adds r0, r2, #0\n\t"
        "	subs r0, #0x46\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bls _080E435E\n\t"
        "	adds r0, r2, #0\n\t"
        "	subs r0, #0x6a\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bhi _080E4352\n\t"
        "	adds r0, r2, #0\n\t"
        "	adds r0, #0x31\n\t"
        "	b _080E4360\n\t"
        "_080E4352:\n\t"
        "	adds r0, r2, #0\n\t"
        "	adds r0, #0x6a\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bhi _080E4364\n\t"
        "_080E435E:\n\t"
        "	adds r0, r2, #5\n\t"
        "_080E4360:\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r2, r0, #0x18\n\t"
        "_080E4364:\n\t"
        "	ldr r0, _080E4378\n\t"
        "	ldr r0, [r0]\n\t"
        "	movs r3, #0xc0\n\t"
        "	lsls r3, r3, #5\n\t"
        "	adds r0, r0, r3\n\t"
        "	adds r0, r0, r1\n\t"
        "	strb r2, [r0]\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080E4378: .4byte sNamingScreen\n\t"
        ".syntax divided\n\t"
    );
}

static void SaveInputText(void)
{
    u8 i;

    for (i = 0; i < sNamingScreen->template->maxChars; i++)
    {
        if (sNamingScreen->textBuffer[i] != CHAR_SPACE && sNamingScreen->textBuffer[i] != EOS)
        {
            StringCopyN(sNamingScreen->destBuffer, sNamingScreen->textBuffer, sNamingScreen->template->maxChars + 1);
            break;
        }
    }
}

static void LoadGfx(void)
{
    LZ77UnCompWram(gNamingScreenMenu_Gfx, sNamingScreen->tileBuffer);
    LoadBgTiles(1, sNamingScreen->tileBuffer, sizeof(sNamingScreen->tileBuffer), 0);
    LoadBgTiles(2, sNamingScreen->tileBuffer, sizeof(sNamingScreen->tileBuffer), 0);
    LoadBgTiles(3, sNamingScreen->tileBuffer, sizeof(sNamingScreen->tileBuffer), 0);
    LoadSpriteSheets(sSpriteSheets);
    LoadSpritePalettes(sSpritePalettes);
}

static void CreateHelperTasks(void)
{
    CreateInputHandlerTask();
    CreateButtonFlashTask();
}

static void LoadPalettes(void)
{
    LoadPalette(gNamingScreenMenu_Pal, BG_PLTT_ID(0), sizeof(gNamingScreenMenu_Pal));
    LoadPalette(sKeyboard_Pal, BG_PLTT_ID(10), sizeof(sKeyboard_Pal));
    LoadPalette(GetTextWindowPalette(2), BG_PLTT_ID(11), PLTT_SIZE_4BPP);
}

static void DrawBgTilemap(u8 bg, const void *src)
{
    CopyToBgTilemapBuffer(bg, src, 0, 0);
}

static const u8 sKeyboardPagePaletteIds[] =
{
    2,
    1,
    3,
    0,
    0,
};

static __attribute__((naked)) void DrawKanaModifierKeys(u8 windowId, u8 page)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	sub sp, #0xc\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r6, r0, #0x18\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	lsrs r1, r1, #0x18\n\t"
        "	cmp r1, #2\n\t"
        "	beq _080E4504\n\t"
        "	movs r4, #1\n\t"
        "	str r4, [sp]\n\t"
        "	str r4, [sp, #4]\n\t"
        "	ldr r0, _080E450C\n\t"
        "	adds r0, r1, r0\n\t"
        "	ldrb r5, [r0]\n\t"
        "	str r5, [sp, #8]\n\t"
        "	adds r0, r6, #0\n\t"
        "	movs r1, #0x20\n\t"
        "	movs r2, #0x13\n\t"
        "	movs r3, #0xc\n\t"
        "	bl FillBgTilemapBufferRect\n\t"
        "	str r4, [sp]\n\t"
        "	str r4, [sp, #4]\n\t"
        "	str r5, [sp, #8]\n\t"
        "	adds r0, r6, #0\n\t"
        "	movs r1, #0x21\n\t"
        "	movs r2, #0x14\n\t"
        "	movs r3, #0xc\n\t"
        "	bl FillBgTilemapBufferRect\n\t"
        "	str r4, [sp]\n\t"
        "	str r4, [sp, #4]\n\t"
        "	str r5, [sp, #8]\n\t"
        "	adds r0, r6, #0\n\t"
        "	movs r1, #0x1e\n\t"
        "	movs r2, #0x14\n\t"
        "	movs r3, #0xa\n\t"
        "	bl FillBgTilemapBufferRect\n\t"
        "	str r4, [sp]\n\t"
        "	str r4, [sp, #4]\n\t"
        "	str r5, [sp, #8]\n\t"
        "	adds r0, r6, #0\n\t"
        "	movs r1, #0x1f\n\t"
        "	movs r2, #0x14\n\t"
        "	movs r3, #0xb\n\t"
        "	bl FillBgTilemapBufferRect\n\t"
        "_080E4504:\n\t"
        "	add sp, #0xc\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080E450C: .4byte sKeyboardPagePaletteIds\n\t"
        ".syntax divided\n\t"
    );
}

static __attribute__((naked)) void DrawTextEntry(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sl\n\t"
        "	mov r6, sb\n\t"
        "	mov r5, r8\n\t"
        "	push {r5, r6, r7}\n\t"
        "	sub sp, #0x10\n\t"
        "	ldr r7, _080E45C0\n\t"
        "	ldr r1, [r7]\n\t"
        "	ldr r2, _080E45C4\n\t"
        "	adds r0, r1, r2\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrb r6, [r0, #1]\n\t"
        "	ldrb r0, [r0, #5]\n\t"
        "	mov sl, r0\n\t"
        "	ldr r0, _080E45C8\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrb r0, [r1]\n\t"
        "	movs r1, #0x11\n\t"
        "	bl FillWindowPixelBuffer\n\t"
        "	movs r4, #0\n\t"
        "	cmp r4, r6\n\t"
        "	bhs _080E45A0\n\t"
        "	add r5, sp, #0xc\n\t"
        "	mov r8, r7\n\t"
        "	movs r7, #0\n\t"
        "	ldr r0, _080E45CC\n\t"
        "	ldrb r0, [r0]\n\t"
        "	mov sb, r0\n\t"
        "_080E454A:\n\t"
        "	mov r1, r8\n\t"
        "	ldr r0, [r1]\n\t"
        "	movs r2, #0xc0\n\t"
        "	lsls r2, r2, #5\n\t"
        "	adds r0, r0, r2\n\t"
        "	adds r0, r0, r4\n\t"
        "	ldrb r0, [r0]\n\t"
        "	strb r0, [r5]\n\t"
        "	mov r0, sb\n\t"
        "	strb r0, [r5, #1]\n\t"
        "	ldrb r0, [r5]\n\t"
        "	bl IsWideLetter\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	movs r1, #0\n\t"
        "	cmp r0, #1\n\t"
        "	bne _080E4570\n\t"
        "	movs r1, #2\n\t"
        "_080E4570:\n\t"
        "	mov r2, r8\n\t"
        "	ldr r0, [r2]\n\t"
        "	ldr r2, _080E45C8\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r3, r4, #2\n\t"
        "	adds r3, r3, r4\n\t"
        "	lsls r3, r3, #1\n\t"
        "	add r3, sl\n\t"
        "	adds r3, r3, r1\n\t"
        "	lsls r3, r3, #0x18\n\t"
        "	lsrs r3, r3, #0x18\n\t"
        "	movs r1, #1\n\t"
        "	str r1, [sp]\n\t"
        "	str r7, [sp, #4]\n\t"
        "	str r7, [sp, #8]\n\t"
        "	add r2, sp, #0xc\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	adds r0, r4, #1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r4, r0, #0x18\n\t"
        "	cmp r4, r6\n\t"
        "	blo _080E454A\n\t"
        "_080E45A0:\n\t"
        "	ldr r0, _080E45C0\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _080E45C8\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	bl PutWindowTilemap\n\t"
        "	add sp, #0x10\n\t"
        "	pop {r3, r4, r5}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	mov sl, r5\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080E45C0: .4byte sNamingScreen\n\t"
        "_080E45C4: .4byte 0x00001E28\n\t"
        "_080E45C8: .4byte 0x00001E13\n\t"
        "_080E45CC: .4byte gText_ExpandedPlaceholder_Empty\n\t"
        ".syntax divided\n\t"
    );
}

struct TextColor   // Needed because of alignment
{
    u8 colors[3][4];
};

static const struct TextColor sTextColorStruct =
{
    {
        {TEXT_DYNAMIC_COLOR_4, TEXT_COLOR_WHITE, TEXT_COLOR_DARK_GRAY},
        {TEXT_DYNAMIC_COLOR_5, TEXT_COLOR_WHITE, TEXT_COLOR_DARK_GRAY},
        {TEXT_DYNAMIC_COLOR_6, TEXT_COLOR_WHITE, TEXT_COLOR_DARK_GRAY}
    }
};

static const u8 sFillValues[KBPAGE_COUNT] =
{
    [KEYBOARD_KATAKANA] = PIXEL_FILL(14),
    [KEYBOARD_HIRAGANA] = PIXEL_FILL(13),
    [KEYBOARD_ALPHABET] = PIXEL_FILL(15)
};

static const u8 *const sKeyboardTextColors[KBPAGE_COUNT] =
{
    [KEYBOARD_KATAKANA] = sTextColorStruct.colors[1],
    [KEYBOARD_HIRAGANA] = sTextColorStruct.colors[0],
    [KEYBOARD_ALPHABET] = sTextColorStruct.colors[2]
};

static void PrintKeyboardKeys(u8 window, u8 page)
{
    u8 i;

    FillWindowPixelBuffer(window, sFillValues[page]);

    for (i = 0; i < KBROW_COUNT; i++)
        AddTextPrinterParameterized3(window, FONT_NORMAL, 0, i * 16 + 1, sKeyboardTextColors[page], 0, sNamingScreenKeyboardText[page][i]);

    PutWindowTilemap(window);
}

static const u32 *const sNextKeyboardPageTilemaps[PAGE_MAPPING_COUNT][KBPAGE_COUNT] =
{
    [PAGE_MAPPING_BOX_OR_MON] =
    {
        [KBPAGE_FIRST] = gNamingScreenKeyboardHiragana_Tilemap,
        [KBPAGE_SECOND] = gNamingScreenKeyboardAlphabet_Tilemap,
        [KBPAGE_THIRD] = gNamingScreenKeyboardKatakana_Tilemap,
    },
    [PAGE_MAPPING_PLAYER_OR_WALDA] =
    {
        [KBPAGE_FIRST] = gNamingScreenKeyboardHiragana_Tilemap,
        [KBPAGE_SECOND] = gNamingScreenKeyboardKatakana_Tilemap,
        [KBPAGE_THIRD] = gNamingScreenKeyboardAlphabet_Tilemap,
    },
};

// There are always 2 keyboard pages drawn, the current page and the one that will shown next if the player swaps
// When the page swap is complete this function invisibly replaces the old page with the new next one
static __attribute__((naked)) void DrawKeyboardPageOnDeck(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	movs r0, #0xa\n\t"
        "	bl GetGpuReg\n\t"
        "	adds r4, r0, #0\n\t"
        "	movs r5, #3\n\t"
        "	ands r4, r5\n\t"
        "	movs r0, #0xc\n\t"
        "	bl GetGpuReg\n\t"
        "	ands r0, r5\n\t"
        "	cmp r4, r0\n\t"
        "	bls _080E4678\n\t"
        "	movs r6, #1\n\t"
        "	movs r7, #1\n\t"
        "	ldr r0, _080E4670\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _080E4674\n\t"
        "	b _080E4682\n\t"
        "	.align 2, 0\n\t"
        "_080E4670: .4byte sNamingScreen\n\t"
        "_080E4674: .4byte 0x00001E11\n\t"
        "_080E4678:\n\t"
        "	movs r6, #2\n\t"
        "	movs r7, #2\n\t"
        "	ldr r0, _080E46D4\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _080E46D8\n\t"
        "_080E4682:\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r5, [r0]\n\t"
        "	ldr r4, _080E46DC\n\t"
        "	bl GetKeyboardPageMapping\n\t"
        "	ldr r1, _080E46D4\n\t"
        "	ldr r2, [r1]\n\t"
        "	ldr r1, _080E46E0\n\t"
        "	adds r2, r2, r1\n\t"
        "	lsls r1, r0, #1\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrb r2, [r2]\n\t"
        "	adds r1, r1, r2\n\t"
        "	lsls r1, r1, #2\n\t"
        "	adds r1, r1, r4\n\t"
        "	ldr r1, [r1]\n\t"
        "	adds r0, r6, #0\n\t"
        "	bl DrawBgTilemap\n\t"
        "	bl CurrentPageToNextKeyboardId\n\t"
        "	adds r1, r0, #0\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	lsrs r1, r1, #0x18\n\t"
        "	adds r0, r5, #0\n\t"
        "	bl PrintKeyboardKeys\n\t"
        "	bl CurrentPageToNextKeyboardId\n\t"
        "	adds r1, r0, #0\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	lsrs r1, r1, #0x18\n\t"
        "	adds r0, r6, #0\n\t"
        "	bl DrawKanaModifierKeys\n\t"
        "	adds r0, r7, #0\n\t"
        "	bl CopyBgTilemapBufferToVram\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080E46D4: .4byte sNamingScreen\n\t"
        "_080E46D8: .4byte 0x00001E12\n\t"
        "_080E46DC: .4byte sNextKeyboardPageTilemaps\n\t"
        "_080E46E0: .4byte 0x00001E22\n\t"
        ".syntax divided\n\t"
    );
}

static const u8 sTextColor_Title[] =
{
    0x0F,
    1,
    2,
};

static void PrintControls(void)
{
    u8 color[3];

    memcpy(color, sTextColor_Title, sizeof(color));

    FillWindowPixelBuffer(sNamingScreen->windows[WIN_BANNER], PIXEL_FILL(15));
    AddTextPrinterParameterized3(sNamingScreen->windows[WIN_BANNER], FONT_SMALL, 24, 0, color, 0, gText_NamingScreenInstructions);
    PutWindowTilemap(sNamingScreen->windows[WIN_BANNER]);
    CopyWindowToVram(sNamingScreen->windows[WIN_BANNER], COPYWIN_FULL);
}

static void CB2_NamingScreen(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void ResetVHBlank(void)
{
    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
}

static void SetVBlank(void)
{
    SetVBlankCallback(VBlankCB_NamingScreen);
}

static void VBlankCB_NamingScreen(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    SetGpuReg(REG_OFFSET_BG1VOFS, sNamingScreen->bg1vOffset);
    SetGpuReg(REG_OFFSET_BG2VOFS, sNamingScreen->bg2vOffset);
    SetGpuReg(REG_OFFSET_BG1CNT, GetGpuReg(REG_OFFSET_BG1CNT) & 0xFFFC);
    SetGpuRegBits(REG_OFFSET_BG1CNT, sNamingScreen->bg1Priority);
    SetGpuReg(REG_OFFSET_BG2CNT, GetGpuReg(REG_OFFSET_BG2CNT) & 0xFFFC);
    SetGpuRegBits(REG_OFFSET_BG2CNT, sNamingScreen->bg2Priority);
}

static void NamingScreen_ShowBgs(void)
{
    ShowBg(0);
    ShowBg(1);
    ShowBg(2);
    ShowBg(3);
}

static bool8 IsWideLetter(u8 character)
{
    u8 i;

    for (i = 0; sText_AlphabetUpperLower[i] != EOS; i++)
    {
        if (character == sText_AlphabetUpperLower[i])
            return FALSE;
    }
    return FALSE;
}

// Debug? Arguments aren't sensible for non-player screens.
static void UNUSED Debug_NamingScreenPlayer(void)
{
    DoNamingScreen(NAMING_SCREEN_PLAYER, gSaveBlock2Ptr->playerName, gSaveBlock2Ptr->playerGender, 0, 0, CB2_ReturnToFieldWithOpenMenu);
}

static void UNUSED Debug_NamingScreenBox(void)
{
    DoNamingScreen(NAMING_SCREEN_BOX, gSaveBlock2Ptr->playerName, gSaveBlock2Ptr->playerGender, 0, 0, CB2_ReturnToFieldWithOpenMenu);
}

static void UNUSED Debug_NamingScreenCaughtMon(void)
{
    DoNamingScreen(NAMING_SCREEN_CAUGHT_MON, gSaveBlock2Ptr->playerName, gSaveBlock2Ptr->playerGender, 0, 0, CB2_ReturnToFieldWithOpenMenu);
}

static void UNUSED Debug_NamingScreenNickname(void)
{
    DoNamingScreen(NAMING_SCREEN_NICKNAME, gSaveBlock2Ptr->playerName, gSaveBlock2Ptr->playerGender, 0, 0, CB2_ReturnToFieldWithOpenMenu);
}

//--------------------------------------------------
// Forward-declared variables
//--------------------------------------------------

static const struct NamingScreenTemplate sPlayerNamingScreenTemplate =
{
    .copyExistingString = FALSE,
    .maxChars = PLAYER_NAME_INPUT_LENGTH,
    .iconFunction = 1,
    .addGenderIcon = FALSE,
    .initialPage = KBPAGE_SECOND,
    .unused = 35,
    .title = gText_YourName,
};

static const struct NamingScreenTemplate sPCBoxNamingTemplate =
{
    .copyExistingString = FALSE,
    .maxChars = BOX_NAME_LENGTH,
    .iconFunction = 2,
    .addGenderIcon = FALSE,
    .initialPage = KBPAGE_FIRST,
    .unused = 19,
    .title = gText_BoxName,
};

static const struct NamingScreenTemplate sMonNamingScreenTemplate =
{
    .copyExistingString = FALSE,
    .maxChars = POKEMON_NAME_LENGTH,
    .iconFunction = 3,
    .addGenderIcon = TRUE,
    .initialPage = KBPAGE_FIRST,
    .unused = 35,
    .title = gText_PkmnsNickname,
};

static const struct NamingScreenTemplate sWaldaWordsScreenTemplate =
{
    .copyExistingString = TRUE,
    .maxChars = WALDA_PHRASE_LENGTH,
    .iconFunction = 4,
    .addGenderIcon = FALSE,
    .initialPage = KBPAGE_SECOND,
    .unused = 11,
    .title = gText_TellHimTheWords,
};

static const struct NamingScreenTemplate *const sNamingScreenTemplates[] =
{
    [NAMING_SCREEN_PLAYER]     = &sPlayerNamingScreenTemplate,
    [NAMING_SCREEN_BOX]        = &sPCBoxNamingTemplate,
    [NAMING_SCREEN_CAUGHT_MON] = &sMonNamingScreenTemplate,
    [NAMING_SCREEN_NICKNAME]   = &sMonNamingScreenTemplate,
    [NAMING_SCREEN_WALDA]      = &sWaldaWordsScreenTemplate,
};

static const struct OamData sOam_8x8 =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x8),
    .x = 0,
    .size = SPRITE_SIZE(8x8),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
};

static const struct OamData sOam_16x16 =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x16),
    .x = 0,
    .size = SPRITE_SIZE(16x16),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
};

static const struct OamData sOam_32x16 =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x16),
    .x = 0,
    .size = SPRITE_SIZE(32x16),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
};

/*
[0_____][] <-1   40x32
[2_____][] <-3
[4___+_][] <-5/Origin
[6     ][] <-7
*/
static const struct Subsprite sSubsprites_PageSwapFrame[] =
{
    {
        .x = -20,
        .y = -16,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 0,
        .priority = 1
    },
    {
        .x =  12,
        .y = -16,
        .shape = SPRITE_SHAPE(8x8),
        .size = SPRITE_SIZE(8x8),
        .tileOffset = 4,
        .priority = 1
    },
    {
        .x = -20,
        .y = -8,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 5,
        .priority = 1
    },
    {
        .x =  12,
        .y = -8,
        .shape = SPRITE_SHAPE(8x8),
        .size = SPRITE_SIZE(8x8),
        .tileOffset = 9,
        .priority = 1
    },
    {
        .x = -20,
        .y =  0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 10,
        .priority = 1
    },
    {
        .x =  12,
        .y =  0,
        .shape = SPRITE_SHAPE(8x8),
        .size = SPRITE_SIZE(8x8),
        .tileOffset = 14,
        .priority = 1
    },
    {
        .x = -20,
        .y =  8,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 15,
        .priority = 1
    },
    {
        .x =  12,
        .y =  8,
        .shape = SPRITE_SHAPE(8x8),
        .size = SPRITE_SIZE(8x8),
        .tileOffset = 19,
        .priority = 1
    }
};

static const struct Subsprite sSubsprites_PageSwapText16x8[] =
{
    {
        .x = -12,
        .y = -4,
        .shape = SPRITE_SHAPE(8x8),
        .size = SPRITE_SIZE(8x8),
        .tileOffset = 0,
        .priority = 1
    },
    {
        .x =   4,
        .y = -4,
        .shape = SPRITE_SHAPE(8x8),
        .size = SPRITE_SIZE(8x8),
        .tileOffset = 1,
        .priority = 1
    }
};

/*
[0_][] <-1    24x8
   ^-- Origin
*/
static const struct Subsprite sSubsprites_PageSwapText24x8[] =
{
    {
        .x = -12,
        .y = -4,
        .shape = SPRITE_SHAPE(16x8),
        .size = SPRITE_SIZE(16x8),
        .tileOffset = 0,
        .priority = 1
    },
    {
        .x =   4,
        .y = -4,
        .shape = SPRITE_SHAPE(8x8),
        .size = SPRITE_SIZE(8x8),
        .tileOffset = 2,
        .priority = 1
    }
};

/*
[0_____][] <-1   40x24
[2_____][] <-3
[4___+_][] <-5/Origin
*/
static const struct Subsprite sSubsprites_Button[] =
{
    {
        .x = -20,
        .y = -12,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 0,
        .priority = 1
    },
    {
        .x =  12,
        .y = -12,
        .shape = SPRITE_SHAPE(8x8),
        .size = SPRITE_SIZE(8x8),
        .tileOffset = 4,
        .priority = 1
    },
    {
        .x = -20,
        .y = -4,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 5,
        .priority = 1
    },
    {
        .x =  12,
        .y = -4,
        .shape = SPRITE_SHAPE(8x8),
        .size = SPRITE_SIZE(8x8),
        .tileOffset = 9,
        .priority = 1
    },
    {
        .x = -20,
        .y =  4,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 10,
        .priority = 1
    },
    {
        .x =  12,
        .y =  4,
        .shape = SPRITE_SHAPE(8x8),
        .size = SPRITE_SIZE(8x8),
        .tileOffset = 14,
        .priority = 1
    }
};

/*
[0_]    16x24
[1+] <--Origin
[2_]
*/
static const struct Subsprite sSubsprites_PCIcon[] =
{
    {
        .x = -8,
        .y = -12,
        .shape = SPRITE_SHAPE(16x8),
        .size = SPRITE_SIZE(16x8),
        .tileOffset = 0,
        .priority = 3
    },
    {
        .x = -8,
        .y = -4,
        .shape = SPRITE_SHAPE(16x8),
        .size = SPRITE_SIZE(16x8),
        .tileOffset = 2,
        .priority = 3
    },
    {
        .x = -8,
        .y =  4,
        .shape = SPRITE_SHAPE(16x8),
        .size = SPRITE_SIZE(16x8),
        .tileOffset = 4,
        .priority = 3
    }
};

static const struct SubspriteTable sSubspriteTable_PageSwapFrame[] =
{
    {ARRAY_COUNT(sSubsprites_PageSwapFrame), sSubsprites_PageSwapFrame}
};

static const struct SubspriteTable sSubspriteTable_PageSwapText[] =
{
    {ARRAY_COUNT(sSubsprites_PageSwapText16x8), sSubsprites_PageSwapText16x8},
    {ARRAY_COUNT(sSubsprites_PageSwapText24x8), sSubsprites_PageSwapText24x8},
    {ARRAY_COUNT(sSubsprites_PageSwapText16x8), sSubsprites_PageSwapText16x8}
};

static const struct SubspriteTable sSubspriteTable_Button[] =
{
    {ARRAY_COUNT(sSubsprites_Button), sSubsprites_Button}
};

static const struct SubspriteTable sSubspriteTable_PCIcon[] =
{
    {ARRAY_COUNT(sSubsprites_PCIcon), sSubsprites_PCIcon}
};

static const struct SpriteFrameImage sImageTable_PCIcon[] =
{
    {sPCIconOff_Gfx, sizeof(sPCIconOff_Gfx)},
    {sPCIconOn_Gfx, sizeof(sPCIconOn_Gfx)},
};

static const union AnimCmd sAnim_Loop[] =
{
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd sAnim_CursorSquish[] =
{
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_FRAME(8, 8),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PCIcon[] =
{
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd *const sAnims_Loop[] =
{
    sAnim_Loop
};

static const union AnimCmd *const sAnims_Cursor[] =
{
    sAnim_Loop,
    sAnim_CursorSquish
};

static const union AnimCmd *const sAnims_PCIcon[] =
{
    sAnim_PCIcon
};

static const struct SpriteTemplate sSpriteTemplate_PageSwapFrame =
{
    .tileTag = GFXTAG_PAGE_SWAP_FRAME,
    .paletteTag = PALTAG_PAGE_SWAP,
    .oam = &sOam_8x8,
    .anims = sAnims_Loop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_PageSwap
};

static const struct SpriteTemplate sSpriteTemplate_PageSwapButton =
{
    .tileTag = GFXTAG_PAGE_SWAP_BUTTON,
    .paletteTag = PALTAG_PAGE_SWAP_HIRAGANA,
    .oam = &sOam_32x16,
    .anims = sAnims_Loop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_PageSwapText =
{
    .tileTag = GFXTAG_PAGE_SWAP_HIRAGANA,
    .paletteTag = PALTAG_PAGE_SWAP,
    .oam = &sOam_8x8,
    .anims = sAnims_Loop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_BackButton =
{
    .tileTag = GFXTAG_BACK_BUTTON,
    .paletteTag = PALTAG_BACK_BUTTON,
    .oam = &sOam_8x8,
    .anims = sAnims_Loop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_OkButton =
{
    .tileTag = GFXTAG_OK_BUTTON,
    .paletteTag = PALTAG_OK_BUTTON,
    .oam = &sOam_8x8,
    .anims = sAnims_Loop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_Cursor =
{
    .tileTag = GFXTAG_CURSOR,
    .paletteTag = PALTAG_CURSOR,
    .oam = &sOam_16x16,
    .anims = sAnims_Cursor,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Cursor
};

static const struct SpriteTemplate sSpriteTemplate_InputArrow =
{
    .tileTag = GFXTAG_INPUT_ARROW,
    .paletteTag = PALTAG_PAGE_SWAP_ALPHABET,
    .oam = &sOam_8x8,
    .anims = sAnims_Loop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_InputArrow
};

static const struct SpriteTemplate sSpriteTemplate_Underscore =
{
    .tileTag = GFXTAG_UNDERSCORE,
    .paletteTag = PALTAG_PAGE_SWAP_ALPHABET,
    .oam = &sOam_8x8,
    .anims = sAnims_Loop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Underscore
};

static const struct SpriteTemplate sSpriteTemplate_PCIcon =
{
    .tileTag = TAG_NONE,
    .paletteTag = PALTAG_MENU,
    .oam = &sOam_8x8,
    .anims = sAnims_PCIcon,
    .images = sImageTable_PCIcon,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const u8 *const sNamingScreenKeyboardText[KBPAGE_COUNT][KBROW_COUNT] =
{
    [KEYBOARD_KATAKANA] =
    {
        gText_NamingScreenKeyboard_Katakana1,
        gText_NamingScreenKeyboard_Katakana2,
        gText_NamingScreenKeyboard_Katakana3,
        gText_NamingScreenKeyboard_Katakana4
    },
    [KEYBOARD_HIRAGANA] =
    {
        gText_NamingScreenKeyboard_Hiragana1,
        gText_NamingScreenKeyboard_Hiragana2,
        gText_NamingScreenKeyboard_Hiragana3,
        gText_NamingScreenKeyboard_Hiragana4
    },
    [KEYBOARD_ALPHABET] =
    {
        gText_NamingScreenKeyboard_LatinUpper1,
        gText_NamingScreenKeyboard_LatinUpper2,
        gText_NamingScreenKeyboard_LatinLower1,
        gText_NamingScreenKeyboard_LatinLower2
    },
};

static const struct SpriteSheet sSpriteSheets[] =
{
    {gNamingScreenBackButton_Gfx,     0x1E0,  GFXTAG_BACK_BUTTON},
    {gNamingScreenOKButton_Gfx,       0x1E0,  GFXTAG_OK_BUTTON},
    {gNamingScreenPageSwapFrame_Gfx,  0x280,  GFXTAG_PAGE_SWAP_FRAME},
    {gNamingScreenPageSwapButton_Gfx, 0x100,  GFXTAG_PAGE_SWAP_BUTTON},
    {gNamingScreenPageSwapHiragana_Gfx, 0x040,  GFXTAG_PAGE_SWAP_HIRAGANA},
    {gNamingScreenPageSwapKatakana_Gfx, 0x040,  GFXTAG_PAGE_SWAP_KATAKANA},
    {gNamingScreenPageSwapAlphabet_Gfx, 0x060,  GFXTAG_PAGE_SWAP_ALPHABET},
    {gNamingScreenCursor_Gfx,         0x080,  GFXTAG_CURSOR},
    {gNamingScreenCursorSquished_Gfx, 0x080,  GFXTAG_CURSOR_SQUISHED},
    {gNamingScreenCursorFilled_Gfx,   0x080,  GFXTAG_CURSOR_FILLED},
    {gNamingScreenInputArrow_Gfx,     0x020,  GFXTAG_INPUT_ARROW},
    {gNamingScreenUnderscore_Gfx,     0x020,  GFXTAG_UNDERSCORE},
    {}
};

static const struct SpritePalette sSpritePalettes[] =
{
    {gNamingScreenMenu_Pal[0], PALTAG_MENU},
    {gNamingScreenMenu_Pal[1], PALTAG_PAGE_SWAP_HIRAGANA},
    {gNamingScreenMenu_Pal[2], PALTAG_PAGE_SWAP_KATAKANA},
    {gNamingScreenMenu_Pal[3], PALTAG_PAGE_SWAP_ALPHABET},
    {gNamingScreenMenu_Pal[4], PALTAG_PAGE_SWAP},
    {gNamingScreenMenu_Pal[5], PALTAG_CURSOR},
    {gNamingScreenMenu_Pal[4], PALTAG_BACK_BUTTON},
    {gNamingScreenMenu_Pal[4], PALTAG_OK_BUTTON},
    {}
};
