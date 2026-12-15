// The Japanese menu graphics are interleaved with unused PokeNav assets.
const u16 gUsePokeblockUpDown_Pal[] = INCGFX_U16("graphics/pokeblock/use_screen/updown.png", ".gbapal");
const u8 gUsePokeblockUpDown_Gfx[] = INCGFX_U8("graphics/pokeblock/use_screen/updown.png", ".4bpp");
const u32 gUsePokeblockCondition_Gfx[] = INCGFX_U32("graphics/pokeblock/use_screen/condition.png", ".4bpp.lz");
const u16 gUsePokeblockCondition_Pal[] = INCGFX_U16("graphics/pokeblock/use_screen/condition.png", ".gbapal");
const u16 gUnusedPokenavMenu_Pal[16] ALIGNED(4) =
{
    RGB(0, 12, 0), RGB(29, 31, 29), RGB(2, 28, 21), RGB(1, 31, 30),
    RGB(23, 18, 0), RGB(24, 24, 25), RGB(9, 31, 25), RGB(4, 26, 13),
    RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0),
    RGB(0, 0, 0), RGB(0, 0, 0), RGB(31, 31, 31), RGB(18, 18, 18) | RGB_ALPHA,
};
const u32 gUnusedPokenavMenu_Gfx[] ALIGNED(4) = INCGFX_U32("graphics/pokenav/unused/menu.png", ".4bpp.lz", "-num_tiles 127");
const u32 gUnusedPokenavMenu_Tilemap[] ALIGNED(4) = INCGFX_U32("graphics/pokenav/unused/menu.bin", ".lz");
const u16 gUnusedPokenavMenuBlankPrompt_Tilemap[2][17] ALIGNED(4) =
{
    {0x101E, 0x101E, 0x101E, 0x101E, 0x101E, 0x101E, 0x101E, 0x101E, 0x101E, 0x101E, 0x101E, 0x101E, 0x101E, 0x101E, 0x101E, 0x101E, 0x101E},
    {0x1000, 0x1000, 0x1000, 0x1000, 0x1000, 0x1000, 0x1000, 0x1000, 0x1000, 0x1000, 0x1000, 0x1000, 0x1000, 0x1000, 0x1000, 0x1000, 0x1000},
};
const u16 gUnusedPokenavMenuHints_Tilemaps[8][2][12] ALIGNED(4) =
{
    {
        {0x101C, 0x101D, 0x103C, 0x103D, 0x103E, 0x103F, 0x1040, 0x1041, 0x103D, 0x1042, 0x1043, 0x1044},
        {0x102C, 0x102D, 0x104D, 0x104E, 0x104F, 0x1050, 0x1051, 0x1052, 0x104E, 0x1053, 0x1054, 0x1055},
    },
    {
        {0x101C, 0x101D, 0x105E, 0x105F, 0x103D, 0x1042, 0x1043, 0x1044, 0x101E, 0x101E, 0x101E, 0x101E},
        {0x102C, 0x102D, 0x1063, 0x1064, 0x104E, 0x1053, 0x1054, 0x1055, 0x1000, 0x1000, 0x1000, 0x1000},
    },
    {
        {0x101C, 0x101D, 0x105E, 0x105F, 0x103D, 0x1042, 0x1049, 0x106B, 0x104B, 0x101E, 0x101E, 0x101E},
        {0x102C, 0x102D, 0x1063, 0x1064, 0x104E, 0x1053, 0x105A, 0x105B, 0x105C, 0x1000, 0x1000, 0x1000},
    },
    {
        {0x101C, 0x101D, 0x1068, 0x1041, 0x1069, 0x103D, 0x106A, 0x101E, 0x101E, 0x101E, 0x101E, 0x101E},
        {0x102C, 0x102D, 0x106C, 0x106D, 0x106E, 0x104E, 0x106F, 0x1000, 0x1000, 0x1000, 0x1000, 0x1000},
    },
    {
        {0x101C, 0x101D, 0x1068, 0x1041, 0x1070, 0x1042, 0x1071, 0x1072, 0x1073, 0x101E, 0x101E, 0x101E},
        {0x102C, 0x102D, 0x106C, 0x106D, 0x106F, 0x1053, 0x1078, 0x1079, 0x107A, 0x1000, 0x1000, 0x1000},
    },
    {
        {0x101C, 0x101D, 0x1045, 0x1046, 0x1047, 0x1048, 0x101E, 0x101E, 0x101E, 0x101E, 0x101E, 0x101E},
        {0x102C, 0x102D, 0x1056, 0x1057, 0x1058, 0x1059, 0x1000, 0x1000, 0x1000, 0x1000, 0x1000, 0x1000},
    },
    {
        {0x101C, 0x101D, 0x1060, 0x1061, 0x1062, 0x1048, 0x101E, 0x101E, 0x101E, 0x101E, 0x101E, 0x101E},
        {0x102C, 0x102D, 0x1065, 0x1066, 0x1067, 0x1059, 0x1000, 0x1000, 0x1000, 0x1000, 0x1000, 0x1000},
    },
    {
        {0x101C, 0x101D, 0x1049, 0x104A, 0x104B, 0x104C, 0x1048, 0x101E, 0x101E, 0x101E, 0x101E, 0x101E},
        {0x102C, 0x102D, 0x105A, 0x105B, 0x105C, 0x105D, 0x1059, 0x1000, 0x1000, 0x1000, 0x1000, 0x1000},
    },
};
const u16 gUnusedPokenavMenuBackPrompt_Tilemap[2][5] ALIGNED(4) =
{
    {0x101F, 0x101D, 0x1074, 0x1075, 0x1044},
    {0x102E, 0x102F, 0x107B, 0x107C, 0x1055},
};
const u16 gUnusedPokenavMenuCancelPrompt_Tilemap[2][5] ALIGNED(4) =
{
    {0x101F, 0x101D, 0x1076, 0x1077, 0x1044},
    {0x102E, 0x102F, 0x107D, 0x107E, 0x1055},
};
const u16 gUnusedPokenavToolbar_Pal[16] ALIGNED(4) =
{
    RGB(12, 0, 0), RGB(0, 0, 0), RGB(13, 12, 10), RGB(24, 26, 23),
    RGB(7, 8, 9), RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0),
    RGB(24, 24, 24), RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0),
    RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0), RGB(28, 30, 31),
};
const u16 gUnusedPokenavToolbar_Gfx[] ALIGNED(4) = INCGFX_U16("graphics/pokenav/unused/toolbar.png", ".4bpp");
const u32 gUnusedPokenavToolbar_Tilemap[] ALIGNED(4) = INCGFX_U32("graphics/pokenav/unused/toolbar.bin", ".lz");
const u16 gUnusedPokenavBackdrop_Pal[16] ALIGNED(4) =
{
    RGB(0, 0, 0), RGB(29, 31, 29), RGB(25, 31, 25), RGB(29, 28, 31),
    RGB(26, 24, 31), RGB(31, 27, 26), RGB(31, 23, 22), RGB(0, 0, 0),
    RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0),
    RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0),
};
const u16 gUnusedPokenavBackdrop_Gfx[] ALIGNED(4) = INCGFX_U16("graphics/pokenav/unused/backdrop.png", ".4bpp");
const u32 gUnusedPokenavBackdrop_Tilemap[] ALIGNED(4) = INCGFX_U32("graphics/pokenav/unused/backdrop.bin", ".lz");

static const u32 sMonFrame_Pal[] = INCBIN_U32("graphics/pokeblock/use_screen/mon_frame_pal.bin");

const u16 gUnusedPokenavMonFrame_Pal[16] ALIGNED(4) =
{
    RGB(0, 0, 0), RGB(30, 9, 9), RGB(14, 12, 12), RGB(31, 31, 31) | RGB_ALPHA,
    RGB(30, 30, 30), RGB(30, 23, 23), RGB(30, 26, 26) | RGB_ALPHA, RGB(17, 15, 15) | RGB_ALPHA,
    RGB(23, 22, 22), RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0),
    RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0),
};

static const u32 sMonFrame_Gfx[] = INCGFX_U32("graphics/pokeblock/use_screen/mon_frame.png", ".4bpp");
static const u32 sMonFrame_Tilemap[] = INCGFX_U32("graphics/pokeblock/use_screen/mon_frame.bin", ".lz");

const u16 gUsePokeblockGraph_Pal[] = INCGFX_U16("graphics/pokeblock/use_screen/graph.png", ".gbapal");
const u16 gUnusedPokenavGraphAlternate_Pal[2][16] ALIGNED(4) =
{
    {
        RGB(0, 0, 0), RGB(8, 25, 31), RGB(0, 0, 0), RGB(0, 0, 0),
        RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0),
        RGB(0, 17, 23), RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0),
        RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0), RGB(23, 27, 30),
    },
    {
        RGB(0, 0, 0), RGB(31, 19, 18), RGB(0, 0, 0), RGB(0, 0, 0),
        RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0),
        RGB(23, 11, 10), RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0),
        RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0), RGB(23, 27, 30),
    },
};
const u32 gUsePokeblockGraph_Gfx[] = INCGFX_U32("graphics/pokeblock/use_screen/graph.png", ".4bpp.lz", "-num_tiles 125");
const u32 gUsePokeblockGraph_Tilemap[] = INCGFX_U32("graphics/pokeblock/use_screen/graph.bin", ".lz");
const u16 gUnusedPokenavConditionFrameCorner_Tilemap[2][2] ALIGNED(4) =
{
    {0x22F3, 0x22F4},
    {0x22F7, 0x22F8},
};
const u16 gUnusedPokenavConditionFrame_Tilemap[4][9] ALIGNED(4) =
{
    {0x22F5, 0x22F6, 0x22F6, 0x22F6, 0x22F6, 0x22F6, 0x22F6, 0x22F6, 0x26F5},
    {0x22F9, 0x2285, 0x2285, 0x2285, 0x2285, 0x2285, 0x2285, 0x2285, 0x22FA},
    {0x22F9, 0x2285, 0x2285, 0x2285, 0x2285, 0x2285, 0x2285, 0x2285, 0x22FA},
    {0x22FB, 0x22FC, 0x22FC, 0x22FC, 0x22FC, 0x22FC, 0x22FC, 0x22FC, 0x26FB},
};
// The Japanese nature window uses an 11-column tilemap patch.
const u16 gUsePokeblockNatureWin_Pal[] = INCGFX_U16("graphics/pokeblock/use_screen/nature.pal", ".gbapal");
const u16 gUnusedPokenavGraph_Pal[16] ALIGNED(4) =
{
    RGB(0, 31, 0), RGB(0, 31, 0), RGB(0, 31, 0), RGB(0, 31, 0),
    RGB(0, 31, 0), RGB(0, 31, 0), RGB(0, 31, 0), RGB(0, 31, 0),
    RGB(0, 31, 0), RGB(0, 31, 0), RGB(0, 31, 0), RGB(0, 31, 0),
    RGB(0, 31, 0), RGB(0, 31, 0), RGB(0, 31, 0), RGB(0, 31, 0),
};

static const u32 sGraphData_Tilemap[] = INCGFX_U32("graphics/pokeblock/use_screen/graph_data.bin", ".lz");

void SpriteCB_Condition(struct Sprite *sprite);

const u16 gUnusedPokenavOutline_Pal[16] ALIGNED(4) =
{
    RGB(31, 31, 31), RGB(25, 25, 26), RGB(21, 21, 23), RGB(0, 0, 0),
    RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0),
    RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0),
    RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0), RGB(0, 0, 0),
};
const u32 gUnusedPokenavOutline_Gfx[] ALIGNED(4) = INCGFX_U32("graphics/pokenav/unused/outline.png", ".4bpp.lz", "-num_tiles 43");
const u32 gUnusedPokenavOutline_Tilemap[] ALIGNED(4) = INCGFX_U32("graphics/pokenav/unused/outline.bin", ".lz");
const u16 gUnusedPokenavConditionGraph_Tilemap[6][12] ALIGNED(4) =
{
    {0x3281, 0x3281, 0x32A0, 0x32A1, 0x32A2, 0x32A3, 0x32A4, 0x32A5, 0x32A6, 0x32A7, 0x3281, 0x3281},
    {0x3281, 0x3281, 0x32A8, 0x32A9, 0x32AA, 0x32AB, 0x32AC, 0x32AD, 0x32AE, 0x32AF, 0x3281, 0x3281},
    {0x3281, 0x3281, 0x32B0, 0x32B1, 0x32B2, 0x32B3, 0x32B4, 0x32B5, 0x32B6, 0x32B7, 0x3281, 0x3281},
    {0x3281, 0x3281, 0x32B8, 0x32B9, 0x32BA, 0x32BB, 0x32BC, 0x32BD, 0x32BE, 0x32BF, 0x3281, 0x3281},
    {0x3281, 0x3281, 0x32C0, 0x32C1, 0x32C2, 0x32C3, 0x32C4, 0x32C5, 0x32C6, 0x32C7, 0x3281, 0x3281},
    {0x3281, 0x3281, 0x3281, 0x3281, 0x3281, 0x3281, 0x3281, 0x3281, 0x3281, 0x3281, 0x3281, 0x3281},
};
// JP retains this unused two-tile button without an associated palette load.
const u16 gUnusedPokenavButton_Gfx[] ALIGNED(4) = INCGFX_U16("graphics/pokenav/unused/button.png", ".4bpp");
