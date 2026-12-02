const u32 gNamingScreenBackButton_Gfx[] = INCGFX_U32("graphics/naming_screen/back_button.png", ".4bpp");

const u32 gNamingScreenInputArrow_Gfx[] = INCGFX_U32("graphics/naming_screen/input_arrow.png", ".4bpp");

const u32 gNamingScreenOKButton_Gfx[] = INCGFX_U32("graphics/naming_screen/ok_button.png", ".4bpp");

const u32 gNamingScreenUnderscore_Gfx[] = INCGFX_U32("graphics/naming_screen/underscore.png", ".4bpp");

const u32 gNamingScreenPageSwapFrame_Gfx[] = INCGFX_U32("graphics/naming_screen/page_swap_frame.png", ".4bpp");

const u32 gNamingScreenPageSwapButton_Gfx[] = INCGFX_U32("graphics/naming_screen/page_swap_button.png", ".4bpp");

const u32 gNamingScreenPageSwapHiragana_Gfx[] = INCGFX_U32("graphics/naming_screen/page_swap_hiragana.png", ".4bpp");

const u32 gNamingScreenPageSwapKatakana_Gfx[] = INCGFX_U32("graphics/naming_screen/page_swap_katakana.png", ".4bpp");

const u32 gNamingScreenPageSwapAlphabet_Gfx[] = INCGFX_U32("graphics/naming_screen/page_swap_alphabet.png", ".4bpp");

const u32 gNamingScreenCursor_Gfx[] = INCGFX_U32("graphics/naming_screen/cursor.png", ".4bpp", "-num_tiles 4 -Wnum_tiles");

const u32 gNamingScreenCursorSquished_Gfx[] = INCGFX_U32("graphics/naming_screen/cursor_squished.png", ".4bpp", "-num_tiles 4 -Wnum_tiles");

const u32 gNamingScreenCursorFilled_Gfx[] = INCGFX_U32("graphics/naming_screen/cursor_filled.png", ".4bpp", "-num_tiles 4 -Wnum_tiles");

// JP: Existing unreferenced zero data; its original purpose is not established.
static const u8 sNamingScreenSpritePadding[0x20] = {0};

static const u8 sPCIconOff_Gfx[] = INCGFX_U8("graphics/naming_screen/pc_icon_off.png", ".4bpp");

static const u8 sPCIconOn_Gfx[] = INCGFX_U8("graphics/naming_screen/pc_icon_on.png", ".4bpp");

static const u16 sKeyboard_Pal[] = INCGFX_U16("graphics/naming_screen/keyboard.pal", ".gbapal");

static const u16 sRival_Pal[] = INCGFX_U16("graphics/naming_screen/rival.pal", ".gbapal");

const u16 gNamingScreenMenu_Pal[6][16] = {
    INCGFX_U16("graphics/naming_screen/menu.pal", ".gbapal"),
    INCGFX_U16("graphics/naming_screen/page_swap_hiragana.pal", ".gbapal"),
    INCGFX_U16("graphics/naming_screen/page_swap_katakana.pal", ".gbapal"),
    INCGFX_U16("graphics/naming_screen/page_swap_alphabet.pal", ".gbapal"),
    INCGFX_U16("graphics/naming_screen/buttons.pal", ".gbapal"),
    INCGFX_U16("graphics/naming_screen/cursor.pal", ".gbapal"),
};

const u32 gNamingScreenMenu_Gfx[] = INCGFX_U32("graphics/naming_screen/menu.png", ".4bpp.lz");

// JP: Existing unreferenced zero data; its original purpose is not established.
static const u8 sUnusedNamingScreenMenuData[52] = {0};

const u32 gNamingScreenBackground_Tilemap[] = INCGFX_U32("graphics/naming_screen/background.bin", ".lz");

const u32 gNamingScreenKeyboardHiragana_Tilemap[] = INCGFX_U32("graphics/naming_screen/keyboard_hiragana.bin", ".lz");

const u32 gNamingScreenKeyboardKatakana_Tilemap[] = INCGFX_U32("graphics/naming_screen/keyboard_katakana.bin", ".lz");

const u32 gNamingScreenKeyboardAlphabet_Tilemap[] = INCGFX_U32("graphics/naming_screen/keyboard_alphabet.bin", ".lz");

static const u8 *const sTransferredToPCMessages[] =
{
    gText_PkmnTransferredSomeonesPC,
    gText_PkmnTransferredLanettesPC,
    gText_PkmnTransferredSomeonesPCBoxFull,
    gText_PkmnTransferredLanettesPCBoxFull,
};

const u8 gText_YourName[] = _("あなた　の　なまえは？");

const u8 gText_BoxName[] = _("ボックス　の　なまえは？");

const u8 gText_PkmnsNickname[] = _("{STR_VAR_1}　の　ニックネームは？");

const u8 gText_TellHimTheWords[] = _("おじさんに　ことばを　おしえよう");

const u8 gText_NamingScreenInstructions[] = _("{DPAD_NONE}いどう　　{R_BUTTON}{JP_DAKUTEN}{JP_HANDAKUTEN}{JP_BIG}{JP_SMALL}　　{A_BUTTON}けってい　{B_BUTTON}もどる　");

static const u8 sText_AlphabetUpperLower[] = _("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz!");

const u8 gText_NamingScreenKeyboard_Katakana1[20] = _("アイウエオ　ナニヌネノ　ヤユヨ！？　　");

const u8 gText_NamingScreenKeyboard_Katakana2[20] = __(
    "カキクケコ　ハヒフヘホ　ワヲン　$\n"
    "　$");

const u8 gText_NamingScreenKeyboard_Katakana3[20] = _("サシスセソ　マミムメモ　ャュョッー　　");

const u8 gText_NamingScreenKeyboard_Katakana4[20] = _("タチツテト　ラリルレロ　ァィゥェォ　　");

const u8 gText_NamingScreenKeyboard_Hiragana1[20] = _("あいうえお　なにぬねの　やゆよ！？　　");

const u8 gText_NamingScreenKeyboard_Hiragana2[20] = __(
    "かきくけこ　はひふへほ　わをん　$\n"
    "　$");

const u8 gText_NamingScreenKeyboard_Hiragana3[20] = _("さしすせそ　まみむめも　ゃゅょっー　　");

const u8 gText_NamingScreenKeyboard_Hiragana4[20] = _("たちつてと　らりるれろ　ぁぃぅぇぉ　　");

const u8 gText_NamingScreenKeyboard_LatinUpper1[20] = _("ABCDEFGHIJKLMNOPQRS");

const u8 gText_NamingScreenKeyboard_LatinUpper2[20] = _("TUVWXYZ　0123456789　");

const u8 gText_NamingScreenKeyboard_LatinLower1[20] = _("abcdefghijklmnopqrs");

const u8 gText_NamingScreenKeyboard_LatinLower2[20] = _("tuvwxyz　.·…“”‘’/♂♀　");

const u8 gJPText_NamingScreenTransferredToPC[] = _("{STR_VAR_1}は　パソコンへ　てんそうされた！");

static const struct BgTemplate sBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 30,
        .priority = 0,
    },
    {
        .bg = 1,
        .charBaseIndex = 2,
        .mapBaseIndex = 29,
        .priority = 1,
    },
    {
        .bg = 2,
        .charBaseIndex = 2,
        .mapBaseIndex = 28,
        .priority = 2,
    },
    {
        .bg = 3,
        .charBaseIndex = 3,
        .mapBaseIndex = 31,
        .priority = 3,
    },
};

static const struct WindowTemplate sWindowTemplates[WIN_COUNT + 1] =
{
    [WIN_KB_PAGE_1] = {
        .bg = 1,
        .tilemapLeft = 3,
        .tilemapTop = 10,
        .width = 19,
        .height = 8,
        .paletteNum = 10,
        .baseBlock = 0x030,
    },
    [WIN_KB_PAGE_2] = {
        .bg = 2,
        .tilemapLeft = 3,
        .tilemapTop = 10,
        .width = 19,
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
    DUMMY_WIN_TEMPLATE,
};

static const u8 sPageToNextGfxId[PAGE_MAPPING_COUNT][KBPAGE_COUNT] =
{
    [PAGE_MAPPING_BOX_OR_MON] = { PAGE_SWAP_UPPER, PAGE_SWAP_OTHERS, PAGE_SWAP_LOWER },
    [PAGE_MAPPING_PLAYER_OR_WALDA] = { PAGE_SWAP_UPPER, PAGE_SWAP_LOWER, PAGE_SWAP_OTHERS },
};

static const u8 sPageToNextKeyboardId[PAGE_MAPPING_COUNT][KBPAGE_COUNT] =
{
    [PAGE_MAPPING_BOX_OR_MON] = { KEYBOARD_LETTERS_UPPER, KEYBOARD_SYMBOLS, KEYBOARD_LETTERS_LOWER },
    [PAGE_MAPPING_PLAYER_OR_WALDA] = { KEYBOARD_LETTERS_UPPER, KEYBOARD_LETTERS_LOWER, KEYBOARD_SYMBOLS },
};

static const u8 sPageToKeyboardId[PAGE_MAPPING_COUNT][KBPAGE_COUNT] =
{
    [PAGE_MAPPING_BOX_OR_MON] = { KEYBOARD_LETTERS_LOWER, KEYBOARD_LETTERS_UPPER, KEYBOARD_SYMBOLS },
    [PAGE_MAPPING_PLAYER_OR_WALDA] = { KEYBOARD_SYMBOLS, KEYBOARD_LETTERS_UPPER, KEYBOARD_LETTERS_LOWER },
};

static void (*const sPageSwapAnimStateFuncs[])(void) =
{
    PageSwapAnimState_Init,
    PageSwapAnimState_1,
    PageSwapAnimState_2,
    PageSwapAnimState_Done,
};

static const s16 sInputArrowXOffsets[] =
{
    0,
    -4,
    -2,
    -1,
};

static const s16 sUnderscoreYOffsets[] =
{
    2,
    3,
    2,
    1,
};

static const u8 sButtonKeyRoles[] =
{
    1,
    2,
    3,
};

static void (*const sPageSwapSpriteFuncs[])(void) =
{
    sub_080E356C,
    sub_080E35C0,
    sub_080E35C4,
    sub_080E3638,
};

static const u16 sPageSwapPalTags[] =
{
    1,
    3,
    2,
};

static const u16 sPageSwapGfxTags[] =
{
    4,
    6,
    5,
};

static void (*const sIconFunctions[])(void) =
{
    TaskDummy2,
    NamingScreen_CreatePlayerIcon,
    NamingScreen_CreatePCIcon,
    NamingScreen_CreateMonIcon,
    NamingScreen_CreateWandaDadIcon,
};

static void (*const sKeyboardKeyHandlers[])(void) =
{
    KeyboardKeyHandler_Character,
    KeyboardKeyHandler_Page,
    KeyboardKeyHandler_Backspace,
    KeyboardKeyHandler_OK,
};

static void (*const sInputFuncs[])(void) =
{
    InputState_2,
    InputState_Enabled,
    sub_080E3BD0,
};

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

static void (*const sDrawTextEntryBoxFuncs[])(void) =
{
    sub_080E3D50,
    sub_080E3D50,
    sub_080E3DA4,
    sub_080E3DA4,
    sub_080E3D50,
};

static void (*const sDrawGenderIconFuncs[])(void) =
{
    sub_080E3E78,
    sub_080E3E7C,
};

static const u8 sGenderColors[2][3] =
{
    { TEXT_COLOR_TRANSPARENT, TEXT_COLOR_LIGHT_BLUE, TEXT_COLOR_BLUE },
    { TEXT_COLOR_TRANSPARENT, TEXT_COLOR_LIGHT_RED, TEXT_COLOR_RED },
};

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

static const u8 sKeyboardPagePaletteIds[] =
{
    2,
    1,
    3,
    0,
    0,
};

static const struct TextColor sTextColorStruct =
{
    {
        { 0x0D, 1, 2, 0 },
        { 0x0E, 1, 2, 0 },
        { 0x0F, 1, 2, 0 },
    },
};

static const u8 sFillValues[] =
{
    0xEE,
    0xDD,
    0xFF,
};

static const u8 *const sKeyboardTextColors[] =
{
    sTextColorStruct.colors[1],
    sTextColorStruct.colors[0],
    sTextColorStruct.colors[2],
};

static const u8 *const sKeyboardPageTilemaps[] =
{
    (const u8 *)gNamingScreenKeyboardHiragana_Tilemap,
    (const u8 *)gNamingScreenKeyboardAlphabet_Tilemap,
    (const u8 *)gNamingScreenKeyboardKatakana_Tilemap,
    (const u8 *)gNamingScreenKeyboardHiragana_Tilemap,
    (const u8 *)gNamingScreenKeyboardKatakana_Tilemap,
    (const u8 *)gNamingScreenKeyboardAlphabet_Tilemap,
};

static const u8 sTextColor_Title[] =
{
    0x0F,
    1,
    2,
};

static const struct NamingScreenTemplate sPlayerNamingScreenTemplate =
{
    .copyExistingString = FALSE,
    .maxChars = 5,
    .iconFunction = 1,
    .addGenderIcon = FALSE,
    .initialPage = 1,
    .unused = 0x23,
    .title = gText_YourName,
};

static const struct NamingScreenTemplate sPCBoxNamingTemplate =
{
    .copyExistingString = FALSE,
    .maxChars = 8,
    .iconFunction = 2,
    .addGenderIcon = FALSE,
    .initialPage = 0,
    .unused = 0x13,
    .title = gText_BoxName,
};

static const struct NamingScreenTemplate sMonNamingScreenTemplate =
{
    .copyExistingString = FALSE,
    .maxChars = 5,
    .iconFunction = 3,
    .addGenderIcon = TRUE,
    .initialPage = 0,
    .unused = 0x23,
    .title = gText_PkmnsNickname,
};

static const struct NamingScreenTemplate sWaldaWordsScreenTemplate =
{
    .copyExistingString = TRUE,
    .maxChars = 12,
    .iconFunction = 4,
    .addGenderIcon = FALSE,
    .initialPage = 1,
    .unused = 0x0B,
    .title = gText_TellHimTheWords,
};

static const struct NamingScreenTemplate *const sNamingScreenTemplates[] =
{
    &sPlayerNamingScreenTemplate,
    &sPCBoxNamingTemplate,
    &sMonNamingScreenTemplate,
    &sMonNamingScreenTemplate,
    &sWaldaWordsScreenTemplate,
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

static const struct Subsprite sSubsprites_PageSwapFrame[] =
{
    { .x = -20, .y = -16, .shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .tileOffset = 0,  .priority = 1 },
    { .x =  12, .y = -16, .shape = SPRITE_SHAPE(8x8),  .size = SPRITE_SIZE(8x8),  .tileOffset = 4,  .priority = 1 },
    { .x = -20, .y =  -8, .shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .tileOffset = 5,  .priority = 1 },
    { .x =  12, .y =  -8, .shape = SPRITE_SHAPE(8x8),  .size = SPRITE_SIZE(8x8),  .tileOffset = 9,  .priority = 1 },
    { .x = -20, .y =   0, .shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .tileOffset = 10, .priority = 1 },
    { .x =  12, .y =   0, .shape = SPRITE_SHAPE(8x8),  .size = SPRITE_SIZE(8x8),  .tileOffset = 14, .priority = 1 },
    { .x = -20, .y =   8, .shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .tileOffset = 15, .priority = 1 },
    { .x =  12, .y =   8, .shape = SPRITE_SHAPE(8x8),  .size = SPRITE_SIZE(8x8),  .tileOffset = 19, .priority = 1 },
};

static const struct Subsprite sSubsprites_PageSwapText16x8[] =
{
    { .x = -12, .y = -4, .shape = SPRITE_SHAPE(8x8),  .size = SPRITE_SIZE(8x8), .tileOffset = 0, .priority = 1 },
    { .x =   4, .y = -4, .shape = SPRITE_SHAPE(8x8),  .size = SPRITE_SIZE(8x8), .tileOffset = 1, .priority = 1 },
};

static const struct Subsprite sSubsprites_PageSwapText24x8[] =
{
    { .x = -12, .y = -4, .shape = SPRITE_SHAPE(16x8), .size = SPRITE_SIZE(16x8), .tileOffset = 0, .priority = 1 },
    { .x =   4, .y = -4, .shape = SPRITE_SHAPE(8x8),  .size = SPRITE_SIZE(8x8),  .tileOffset = 2, .priority = 1 },
};

static const struct Subsprite sSubsprites_Button[] =
{
    { .x = -20, .y = -12, .shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .tileOffset = 0,  .priority = 1 },
    { .x =  12, .y = -12, .shape = SPRITE_SHAPE(8x8),  .size = SPRITE_SIZE(8x8),  .tileOffset = 4,  .priority = 1 },
    { .x = -20, .y =  -4, .shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .tileOffset = 5,  .priority = 1 },
    { .x =  12, .y =  -4, .shape = SPRITE_SHAPE(8x8),  .size = SPRITE_SIZE(8x8),  .tileOffset = 9,  .priority = 1 },
    { .x = -20, .y =   4, .shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .tileOffset = 10, .priority = 1 },
    { .x =  12, .y =   4, .shape = SPRITE_SHAPE(8x8),  .size = SPRITE_SIZE(8x8),  .tileOffset = 14, .priority = 1 },
};

static const struct Subsprite sSubsprites_PCIcon[] =
{
    { .x = -8, .y = -12, .shape = SPRITE_SHAPE(16x8), .size = SPRITE_SIZE(16x8), .tileOffset = 0, .priority = 3 },
    { .x = -8, .y =  -4, .shape = SPRITE_SHAPE(16x8), .size = SPRITE_SIZE(16x8), .tileOffset = 2, .priority = 3 },
    { .x = -8, .y =   4, .shape = SPRITE_SHAPE(16x8), .size = SPRITE_SIZE(16x8), .tileOffset = 4, .priority = 3 },
};

static const struct SubspriteTable sSubspriteTable_PageSwapFrame[] =
{
    { ARRAY_COUNT(sSubsprites_PageSwapFrame), sSubsprites_PageSwapFrame },
};

static const struct SubspriteTable sSubspriteTable_PageSwapText[] =
{
    { ARRAY_COUNT(sSubsprites_PageSwapText16x8), sSubsprites_PageSwapText16x8 },
    { ARRAY_COUNT(sSubsprites_PageSwapText24x8), sSubsprites_PageSwapText24x8 },
    { ARRAY_COUNT(sSubsprites_PageSwapText16x8), sSubsprites_PageSwapText16x8 },
};

static const struct SubspriteTable sSubspriteTable_Button[] =
{
    { ARRAY_COUNT(sSubsprites_Button), sSubsprites_Button },
};

static const struct SubspriteTable sSubspriteTable_PCIcon[] =
{
    { ARRAY_COUNT(sSubsprites_PCIcon), sSubsprites_PCIcon },
};

static const struct SpriteFrameImage sImageTable_PCIcon[] =
{
    { sPCIconOff_Gfx, sizeof(sPCIconOff_Gfx) },
    { sPCIconOn_Gfx, sizeof(sPCIconOn_Gfx) },
};

static const union AnimCmd sAnim_Loop[] =
{
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnim_CursorSquish[] =
{
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_FRAME(8, 8),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_PCIcon[] =
{
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sAnims_Loop[] =
{
    sAnim_Loop,
};

static const union AnimCmd *const sAnims_Cursor[] =
{
    sAnim_Loop,
    sAnim_CursorSquish,
};

static const union AnimCmd *const sAnims_PCIcon[] =
{
    sAnim_PCIcon,
};

static const struct SpriteTemplate sSpriteTemplate_PageSwapFrame =
{
    .tileTag = 2,
    .paletteTag = 4,
    .oam = &sOam_8x8,
    .anims = sAnims_Loop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = (SpriteCallback)sub_080E3544,
};

static const struct SpriteTemplate sSpriteTemplate_PageSwapButton =
{
    .tileTag = 3,
    .paletteTag = 1,
    .oam = &sOam_32x16,
    .anims = sAnims_Loop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteTemplate_PageSwapText =
{
    .tileTag = 4,
    .paletteTag = 4,
    .oam = &sOam_8x8,
    .anims = sAnims_Loop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteTemplate_BackButton =
{
    .tileTag = 0,
    .paletteTag = 6,
    .oam = &sOam_8x8,
    .anims = sAnims_Loop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteTemplate_OkButton =
{
    .tileTag = 1,
    .paletteTag = 7,
    .oam = &sOam_8x8,
    .anims = sAnims_Loop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteTemplate_Cursor =
{
    .tileTag = 7,
    .paletteTag = 5,
    .oam = &sOam_16x16,
    .anims = sAnims_Cursor,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = (SpriteCallback)sub_080E3060,
};

static const struct SpriteTemplate sSpriteTemplate_InputArrow =
{
    .tileTag = 10,
    .paletteTag = 3,
    .oam = &sOam_8x8,
    .anims = sAnims_Loop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = (SpriteCallback)sub_080E3144,
};

static const struct SpriteTemplate sSpriteTemplate_Underscore =
{
    .tileTag = 11,
    .paletteTag = 3,
    .oam = &sOam_8x8,
    .anims = sAnims_Loop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = (SpriteCallback)sub_080E3190,
};

static const struct SpriteTemplate sSpriteTemplate_PCIcon =
{
    .tileTag = 0xFFFF,
    .paletteTag = 0,
    .oam = &sOam_8x8,
    .anims = sAnims_PCIcon,
    .images = sImageTable_PCIcon,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const u8 *const sNamingScreenKeyboardText[][4] =
{
    {
        gText_NamingScreenKeyboard_Katakana1,
        gText_NamingScreenKeyboard_Katakana2,
        gText_NamingScreenKeyboard_Katakana3,
        gText_NamingScreenKeyboard_Katakana4,
    },
    {
        gText_NamingScreenKeyboard_Hiragana1,
        gText_NamingScreenKeyboard_Hiragana2,
        gText_NamingScreenKeyboard_Hiragana3,
        gText_NamingScreenKeyboard_Hiragana4,
    },
    {
        gText_NamingScreenKeyboard_LatinUpper1,
        gText_NamingScreenKeyboard_LatinUpper2,
        gText_NamingScreenKeyboard_LatinLower1,
        gText_NamingScreenKeyboard_LatinLower2,
    },
};

static const struct SpriteSheet sSpriteSheets[] =
{
    { gNamingScreenBackButton_Gfx, 0x1E0, 0 },
    { gNamingScreenOKButton_Gfx, 0x1E0, 1 },
    { gNamingScreenPageSwapFrame_Gfx, 0x280, 2 },
    { gNamingScreenPageSwapButton_Gfx, 0x100, 3 },
    { gNamingScreenPageSwapHiragana_Gfx, 0x040, 4 },
    { gNamingScreenPageSwapKatakana_Gfx, 0x040, 5 },
    { gNamingScreenPageSwapAlphabet_Gfx, 0x060, 6 },
    { gNamingScreenCursor_Gfx, 0x080, 7 },
    { gNamingScreenCursorSquished_Gfx, 0x080, 8 },
    { gNamingScreenCursorFilled_Gfx, 0x080, 9 },
    { gNamingScreenInputArrow_Gfx, 0x020, 10 },
    { gNamingScreenUnderscore_Gfx, 0x020, 11 },
    { NULL, 0, 0 },
};

static const struct SpritePalette sSpritePalettes[] =
{
    { gNamingScreenMenu_Pal[0], 0 },
    { gNamingScreenMenu_Pal[1], 1 },
    { gNamingScreenMenu_Pal[2], 2 },
    { gNamingScreenMenu_Pal[3], 3 },
    { gNamingScreenMenu_Pal[4], 4 },
    { gNamingScreenMenu_Pal[5], 5 },
    { gNamingScreenMenu_Pal[4], 6 },
    { gNamingScreenMenu_Pal[4], 7 },
    { NULL, 0 },
};
