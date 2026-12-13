#include "global.h"
#include "battle.h"
#include "battle_gfx_sfx_util.h"
#include "bg.h"
#include "data.h"
#include "decompress.h"
#include "evolution_scene.h"
#include "evolution_graphics.h"
#include "gpu_regs.h"
#include "link.h"
#include "main.h"
#include "malloc.h"
#include "m4a.h"
#include "palette.h"
#include "pokedex.h"
#include "pokemon.h"
#include "scanline_effect.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "trade.h"
#include "window.h"
#include "text.h"
#include "constants/items.h"
#include "constants/battle.h"
#include "constants/pokemon.h"
#include "constants/rgb.h"

COMMON_DATA void (*gCB2_AfterEvolution)(void) = NULL;

struct EvoInfo
{
    u8 preEvoSpriteId;
    u8 postEvoSpriteId;
    u8 evoTaskId;
    u8 delayTimer;
    u16 savedPalette[48];
};

static EWRAM_DATA struct EvoInfo *sEvoStructPtr = NULL;
static EWRAM_DATA u16 *sBgAnimPal = NULL;

extern struct Evolution gEvolutionTable[][EVOS_PER_MON];
extern u8 *StringCopy_Nickname(u8 *dest, const u8 *src);
extern void sub_0813DAB4(void);
extern void sub_0813DAC4(u8 taskId);
extern void Task_EvolutionScene(u8 taskId);
extern void Task_TradeEvolutionScene(u8 taskId);
extern void EvoDummyFunc(void);
extern void VBlankCB_EvolutionScene(void);
extern void VBlankCB_TradeEvolutionScene(void);
extern void CB2_EvolutionSceneUpdate(void);
extern void CB2_TradeEvolutionSceneUpdate(void);
extern void sub_0813FEB4(void);
extern void sub_0813FFB0(u8 taskId);
extern void sub_0814023C(void);

static const u16 sUnusedPal1[] = INCGFX_U16("graphics/evolution_scene/unused_1.pal", ".gbapal");
static const u32 sBgAnim_Gfx[] = INCGFX_U32("graphics/evolution_scene/bg.png", ".4bpp.lz");
static const u32 sBgAnim_Inner_Tilemap[] = INCGFX_U32("graphics/evolution_scene/bg_inner.bin", ".lz");
static const u32 sBgAnim_Outer_Tilemap[] = INCGFX_U32("graphics/evolution_scene/bg_outer.bin", ".lz");
static const u16 sBgAnim_Intro_Pal[] = INCGFX_U16("graphics/evolution_scene/bg_anim_intro.pal", ".gbapal");
static const u16 sUnusedPal2[] = INCGFX_U16("graphics/evolution_scene/unused_2.pal", ".gbapal");
static const u16 sUnusedPal3[] = INCGFX_U16("graphics/evolution_scene/unused_3.pal", ".gbapal");
static const u16 sUnusedPal4[] = INCGFX_U16("graphics/evolution_scene/unused_4.pal", ".gbapal");
static const u16 sBgAnim_Pal[] = INCGFX_U16("graphics/evolution_scene/bg_anim.pal", ".gbapal");

const u8 gText_CommunicationStandby5[] = _("つうしんたいきちゅうです");
const u8 gText_UnusedColoredYesNo[] = _(
    "{COLOR DARK_GRAY}{HIGHLIGHT WHITE}{SHADOW LIGHT_GRAY}はい\n"
    "いいえ");
const u8 gText_UnusedTextColors[] = _("{COLOR DARK_GRAY}{HIGHLIGHT WHITE}{SHADOW LIGHT_GRAY}");

// The JP slots retain leading space glyphs and their six zero padding bytes.
const u8 gText_UnusedArrowPatterns[3][10] =
{
    _("▶\n　"),
    _("　\n▶"),
    _("　\n　"),
};

static const u8 sBgAnim_PaletteControl[][4] =
{
    {  0, 12, 1, 6 },
    { 13, 36, 5, 2 },
    { 13, 24, 1, 2 },
    { 37, 49, 1, 6 },
};

static const u8 sBgAnim_PalIndexes[][16] = {
    {  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  0,  0 },
    {  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  2,  0,  0 },
    {  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  2,  3,  0,  0 },
    {  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  2,  3,  4,  0,  0 },
    {  0,  0,  0,  0,  0,  0,  0,  0,  0,  1,  2,  3,  4,  5,  0,  0 },
    {  0,  0,  0,  0,  0,  0,  0,  0,  1,  2,  3,  4,  5,  6,  0,  0 },
    {  0,  0,  0,  0,  0,  0,  0,  1,  2,  3,  4,  5,  6,  7,  0,  0 },
    {  0,  0,  0,  0,  0,  0,  1,  2,  3,  4,  5,  6,  7,  8,  0,  0 },
    {  0,  0,  0,  0,  0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  0,  0 },
    {  0,  0,  0,  0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10,  0,  0 },
    {  0,  0,  0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  0, 11,  0,  0 },
    {  0,  0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12,  0,  0 },
    {  0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13,  0,  0 },
    {  0,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 12,  0,  0 },
    {  0,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 12, 11,  0,  0 },
    {  0,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 12, 11, 10,  0,  0 },
    {  0,  5,  6,  7,  8,  9, 10, 11, 12, 13, 12, 11, 10,  9,  0,  0 },
    {  0,  6,  7,  8,  9, 10, 11, 12, 13, 12, 11, 10,  9,  8,  0,  0 },
    {  0,  7,  8,  9, 10, 11, 12, 13, 12, 11, 10,  9,  8,  7,  0,  0 },
    {  0,  8,  9, 10, 11, 12, 13, 12, 11, 10,  9,  8,  7,  6,  0,  0 },
    {  0,  9, 10, 11, 12, 13, 12, 11, 10,  9,  8,  7,  6,  5,  0,  0 },
    {  0, 10, 11, 12, 13, 12, 11, 10,  9,  8,  7,  6,  5,  4,  0,  0 },
    {  0, 11, 12, 13, 12, 11, 10,  9,  8,  7,  6,  5,  4,  3,  0,  0 },
    {  0, 12, 13, 12, 11, 10,  9,  8,  7,  6,  5,  4,  3,  2,  0,  0 },
    {  0, 13, 12, 11, 10,  9,  8,  7,  6,  5,  4,  3,  2,  1,  0,  0 },
    {  0, 12, 11, 10,  9,  8,  7,  6,  5,  4,  3,  2,  1,  2,  0,  0 },
    {  0, 11, 10,  9,  8,  7,  6,  5,  4,  3,  2,  1,  2,  3,  0,  0 },
    {  0, 10,  9,  8,  7,  6,  5,  4,  3,  2,  1,  2,  3,  4,  0,  0 },
    {  0,  9,  8,  7,  6,  5,  4,  3,  2,  1,  2,  3,  4,  5,  0,  0 },
    {  0,  8,  7,  6,  5,  4,  3,  2,  1,  2,  3,  4,  5,  6,  0,  0 },
    {  0,  7,  6,  5,  4,  3,  2,  1,  2,  3,  4,  5,  6,  7,  0,  0 },
    {  0,  6,  5,  4,  3,  2,  1,  2,  3,  4,  5,  6,  7,  8,  0,  0 },
    {  0,  5,  4,  3,  2,  1,  2,  3,  4,  5,  6,  7,  8,  9,  0,  0 },
    {  0,  4,  3,  2,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10,  0,  0 },
    {  0,  3,  2,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11,  0,  0 },
    {  0,  2,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12,  0,  0 },
    {  0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13,  0,  0 },
    {  0, 12, 11, 10,  9,  8,  7,  6,  5,  4,  3,  2,  1,  0,  0,  0 },
    {  0, 11, 10,  9,  8,  7,  6,  5,  4,  3,  2,  1,  0,  0,  0,  0 },
    {  0, 10,  9,  8,  7,  6,  5,  4,  3,  2,  1,  0,  0,  0,  0,  0 },
    {  0,  9,  8,  7,  6,  5,  4,  3,  2,  1,  0,  0,  0,  0,  0,  0 },
    {  0,  8,  7,  6,  5,  4,  3,  2,  1,  0,  0,  0,  0,  0,  0,  0 },
    {  0,  7,  6,  5,  4,  3,  2,  1,  0,  0,  0,  0,  0,  0,  0,  0 },
    {  0,  6,  5,  4,  3,  2,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
    {  0,  5,  4,  3,  2,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
    {  0,  4,  3,  2,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
    {  0,  3,  2,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
    {  0,  2,  1,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
    {  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 },
    {  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0 }
};

void BeginEvolutionScene(struct Pokemon *mon, u16 postEvoSpecies, bool8 canStopEvo, u8 partyId)
{
    u8 taskId = CreateTask((TaskFunc)sub_0813DAC4, 0);

    gTasks[taskId].data[0] = 0;
    gTasks[taskId].data[2] = postEvoSpecies;
    gTasks[taskId].data[3] = canStopEvo;
    gTasks[taskId].data[10] = partyId;
    SetMainCallback2(sub_0813DAB4);
}

void EvolutionScene(struct Pokemon *mon, u16 postEvoSpecies, bool8 canStopEvo, u8 partyId)
{
    u8 name[POKEMON_NAME_BUFFER_SIZE];
    u16 currSpecies;
    u32 trainerId;
    u32 personality;
    const struct CompressedSpritePalette *pokePal;
    u8 id;

    SetHBlankCallback(NULL);
    SetVBlankCallback(NULL);
    CpuFill32(0, (void *)VRAM, VRAM_SIZE);

    SetGpuReg(REG_OFFSET_MOSAIC, 0);
    SetGpuReg(REG_OFFSET_WIN0H, 0);
    SetGpuReg(REG_OFFSET_WIN0V, 0);
    SetGpuReg(REG_OFFSET_WIN1H, 0);
    SetGpuReg(REG_OFFSET_WIN1V, 0);
    SetGpuReg(REG_OFFSET_WININ, 0);
    SetGpuReg(REG_OFFSET_WINOUT, 0);

    ResetPaletteFade();

    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;
    gBattle_BG1_X = 0;
    gBattle_BG1_Y = 0;
    gBattle_BG2_X = 0;
    gBattle_BG2_Y = 0;
    gBattle_BG3_X = 256;
    gBattle_BG3_Y = 0;

    gBattleEnvironment = BATTLE_ENVIRONMENT_PLAIN;

    InitBattleBgsVideo();
    LoadBattleTextboxAndBackground();
    ResetSpriteData();
    ScanlineEffect_Stop();
    ResetTasks();
    FreeAllSpritePalettes();

    gReservedSpritePaletteCount = 4;

    sEvoStructPtr = AllocZeroed(sizeof(struct EvoInfo));
    AllocateMonSpritesGfx();

    GetMonData(mon, MON_DATA_NICKNAME, name);
    StringCopy_Nickname(gStringVar1, name);
    StringCopy(gStringVar2, gSpeciesNames[postEvoSpecies]);

    currSpecies = GetMonData(mon, MON_DATA_SPECIES);
    trainerId = GetMonData(mon, MON_DATA_OT_ID);
    personality = GetMonData(mon, MON_DATA_PERSONALITY);
    DecompressPicFromTable_2(&gMonFrontPicTable[currSpecies],
                             gMonSpritesGfxPtr->sprites.ptr[B_POSITION_OPPONENT_LEFT],
                             currSpecies);
    pokePal = GetMonSpritePalStructFromOtIdPersonality(currSpecies, trainerId, personality);
    LoadCompressedPalette(pokePal->data, OBJ_PLTT_ID(1), PLTT_SIZE_4BPP);

    SetMultiuseSpriteTemplateToPokemon(currSpecies, B_POSITION_OPPONENT_LEFT);
    gMultiuseSpriteTemplate.affineAnims = gDummySpriteAffineAnimTable;
    sEvoStructPtr->preEvoSpriteId = id = CreateSprite(&gMultiuseSpriteTemplate, 120, 64, 30);

    gSprites[id].callback = SpriteCallbackDummy_2;
    gSprites[id].oam.paletteNum = 1;
    gSprites[id].invisible = TRUE;

    DecompressPicFromTable_2(&gMonFrontPicTable[postEvoSpecies],
                             gMonSpritesGfxPtr->sprites.ptr[B_POSITION_OPPONENT_RIGHT],
                             postEvoSpecies);
    pokePal = GetMonSpritePalStructFromOtIdPersonality(postEvoSpecies, trainerId, personality);
    LoadCompressedPalette(pokePal->data, OBJ_PLTT_ID(2), PLTT_SIZE_4BPP);

    SetMultiuseSpriteTemplateToPokemon(postEvoSpecies, B_POSITION_OPPONENT_RIGHT);
    gMultiuseSpriteTemplate.affineAnims = gDummySpriteAffineAnimTable;
    sEvoStructPtr->postEvoSpriteId = id = CreateSprite(&gMultiuseSpriteTemplate, 120, 64, 30);
    gSprites[id].callback = SpriteCallbackDummy_2;
    gSprites[id].oam.paletteNum = 2;
    gSprites[id].invisible = TRUE;

    LoadEvoSparkleSpriteAndPal();

    sEvoStructPtr->evoTaskId = id = CreateTask(Task_EvolutionScene, 0);
    gTasks[id].data[0] = 0;
    gTasks[id].data[1] = currSpecies;
    gTasks[id].data[2] = postEvoSpecies;
    gTasks[id].data[3] = canStopEvo;
    gTasks[id].data[4] = TRUE;
    gTasks[id].data[9] = FALSE;
    gTasks[id].data[10] = partyId;

    memcpy(sEvoStructPtr->savedPalette, &gPlttBufferUnfaded[BG_PLTT_ID(2)], sizeof(sEvoStructPtr->savedPalette));

    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_1D_MAP);

    SetHBlankCallback(EvoDummyFunc);
    SetVBlankCallback(VBlankCB_EvolutionScene);
    m4aMPlayAllStop();
    SetMainCallback2(CB2_EvolutionSceneUpdate);
}

void CB2_EvolutionSceneLoadGraphics(void)
{
    u8 id;
    const struct CompressedSpritePalette *pokePal;
    u16 postEvoSpecies;
    u32 trainerId;
    u32 personality;
    struct Pokemon *mon = &gPlayerParty[gTasks[sEvoStructPtr->evoTaskId].data[10]];

    postEvoSpecies = gTasks[sEvoStructPtr->evoTaskId].data[2];
    trainerId = GetMonData(mon, MON_DATA_OT_ID);
    personality = GetMonData(mon, MON_DATA_PERSONALITY);

    SetHBlankCallback(NULL);
    SetVBlankCallback(NULL);
    CpuFill32(0, (void *)VRAM, VRAM_SIZE);

    SetGpuReg(REG_OFFSET_MOSAIC, 0);
    SetGpuReg(REG_OFFSET_WIN0H, 0);
    SetGpuReg(REG_OFFSET_WIN0V, 0);
    SetGpuReg(REG_OFFSET_WIN1H, 0);
    SetGpuReg(REG_OFFSET_WIN1V, 0);
    SetGpuReg(REG_OFFSET_WININ, 0);
    SetGpuReg(REG_OFFSET_WINOUT, 0);

    ResetPaletteFade();

    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;
    gBattle_BG1_X = 0;
    gBattle_BG1_Y = 0;
    gBattle_BG2_X = 0;
    gBattle_BG2_Y = 0;
    gBattle_BG3_X = 256;
    gBattle_BG3_Y = 0;

    gBattleEnvironment = BATTLE_ENVIRONMENT_PLAIN;

    InitBattleBgsVideo();
    LoadBattleTextboxAndBackground();
    ResetSpriteData();
    FreeAllSpritePalettes();
    gReservedSpritePaletteCount = 4;

    DecompressPicFromTable_2(&gMonFrontPicTable[postEvoSpecies],
                             gMonSpritesGfxPtr->sprites.ptr[B_POSITION_OPPONENT_RIGHT],
                             postEvoSpecies);
    pokePal = GetMonSpritePalStructFromOtIdPersonality(postEvoSpecies, trainerId, personality);
    LoadCompressedPalette(pokePal->data, OBJ_PLTT_ID(2), PLTT_SIZE_4BPP);

    SetMultiuseSpriteTemplateToPokemon(postEvoSpecies, B_POSITION_OPPONENT_RIGHT);
    gMultiuseSpriteTemplate.affineAnims = gDummySpriteAffineAnimTable;
    sEvoStructPtr->postEvoSpriteId = id = CreateSprite(&gMultiuseSpriteTemplate, 120, 64, 30);

    gSprites[id].callback = SpriteCallbackDummy_2;
    gSprites[id].oam.paletteNum = 2;

    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_1D_MAP);

    SetHBlankCallback(EvoDummyFunc);
    SetVBlankCallback(VBlankCB_EvolutionScene);
    SetMainCallback2(CB2_EvolutionSceneUpdate);

    BeginNormalPaletteFade(PALETTES_ALL, 0, 0x10, 0, RGB_BLACK);

    ShowBg(0);
    ShowBg(1);
    ShowBg(2);
    ShowBg(3);
}

void CB2_TradeEvolutionSceneLoadGraphics(void)
{
    struct Pokemon *mon = &gPlayerParty[gTasks[sEvoStructPtr->evoTaskId].data[10]];
    u16 postEvoSpecies = gTasks[sEvoStructPtr->evoTaskId].data[2];

    switch (gMain.state)
    {
    case 0:
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        SetHBlankCallback(NULL);
        SetVBlankCallback(NULL);
        ResetSpriteData();
        FreeAllSpritePalettes();
        gReservedSpritePaletteCount = 4;
        gBattle_BG0_X = 0;
        gBattle_BG0_Y = 0;
        gBattle_BG1_X = 0;
        gBattle_BG1_Y = 0;
        gBattle_BG2_X = 0;
        gBattle_BG2_Y = 0;
        gBattle_BG3_X = 256;
        gBattle_BG3_Y = 0;
        gMain.state++;
        break;
    case 1:
        ResetPaletteFade();
        SetHBlankCallback(EvoDummyFunc);
        SetVBlankCallback(VBlankCB_TradeEvolutionScene);
        gMain.state++;
        break;
    case 2:
        LoadTradeAnimGfx();
        gMain.state++;
        break;
    case 3:
        FillBgTilemapBufferRect(1, 0, 0, 0, 0x20, 0x20, 0x11);
        CopyBgTilemapBufferToVram(1);
        gMain.state++;
        break;
    case 4:
        {
            const struct CompressedSpritePalette *pokePal;
            u32 trainerId = GetMonData(mon, MON_DATA_OT_ID);
            u32 personality = GetMonData(mon, MON_DATA_PERSONALITY);

            DecompressPicFromTable_2(&gMonFrontPicTable[postEvoSpecies],
                                     gMonSpritesGfxPtr->sprites.ptr[B_POSITION_OPPONENT_RIGHT],
                                     postEvoSpecies);
            pokePal = GetMonSpritePalStructFromOtIdPersonality(postEvoSpecies, trainerId, personality);
            LoadCompressedPalette(pokePal->data, OBJ_PLTT_ID(2), PLTT_SIZE_4BPP);
            gMain.state++;
        }
        break;
    case 5:
        {
            u8 id;

            SetMultiuseSpriteTemplateToPokemon(postEvoSpecies, B_POSITION_OPPONENT_LEFT);
            gMultiuseSpriteTemplate.affineAnims = gDummySpriteAffineAnimTable;
            sEvoStructPtr->postEvoSpriteId = id = CreateSprite(&gMultiuseSpriteTemplate, 120, 64, 30);

            gSprites[id].callback = SpriteCallbackDummy_2;
            gSprites[id].oam.paletteNum = 2;
            gMain.state++;
            LinkTradeDrawWindow();
        }
        break;
    case 6:
        if (gWirelessCommType)
        {
            LoadWirelessStatusIndicatorSpriteGfx();
            CreateWirelessStatusIndicatorSprite(0, 0);
        }
        BlendPalettes(PALETTES_ALL, 0x10, RGB_BLACK);
        gMain.state++;
        break;
    case 7:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0x10, 0, RGB_BLACK);
        InitTradeSequenceBgGpuRegs();
        ShowBg(0);
        ShowBg(1);
        SetMainCallback2(CB2_TradeEvolutionSceneUpdate);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_1D_MAP);
        break;
    }
}

void TradeEvolutionScene(struct Pokemon *mon, u16 postEvoSpecies, u8 preEvoSpriteId, u8 partyId)
{
    u8 name[POKEMON_NAME_BUFFER_SIZE];
    u16 currSpecies;
    u32 trainerId;
    u32 personality;
    const struct CompressedSpritePalette *pokePal;
    u8 id;

    GetMonData(mon, MON_DATA_NICKNAME, name);
    StringCopy_Nickname(gStringVar1, name);
    StringCopy(gStringVar2, gSpeciesNames[postEvoSpecies]);

    gAffineAnimsDisabled = TRUE;

    currSpecies = GetMonData(mon, MON_DATA_SPECIES);
    personality = GetMonData(mon, MON_DATA_PERSONALITY);
    trainerId = GetMonData(mon, MON_DATA_OT_ID);

    sEvoStructPtr = AllocZeroed(sizeof(struct EvoInfo));
    sEvoStructPtr->preEvoSpriteId = preEvoSpriteId;

    DecompressPicFromTable_2(&gMonFrontPicTable[postEvoSpecies],
                             gMonSpritesGfxPtr->sprites.ptr[B_POSITION_OPPONENT_LEFT],
                             postEvoSpecies);
    pokePal = GetMonSpritePalStructFromOtIdPersonality(postEvoSpecies, trainerId, personality);
    LoadCompressedPalette(pokePal->data, OBJ_PLTT_ID(2), PLTT_SIZE_4BPP);

    SetMultiuseSpriteTemplateToPokemon(postEvoSpecies, B_POSITION_OPPONENT_LEFT);
    gMultiuseSpriteTemplate.affineAnims = gDummySpriteAffineAnimTable;
    sEvoStructPtr->postEvoSpriteId = id = CreateSprite(&gMultiuseSpriteTemplate, 120, 64, 30);

    gSprites[id].callback = SpriteCallbackDummy_2;
    gSprites[id].oam.paletteNum = 2;
    gSprites[id].invisible = TRUE;

    LoadEvoSparkleSpriteAndPal();

    sEvoStructPtr->evoTaskId = id = CreateTask(Task_TradeEvolutionScene, 0);
    gTasks[id].data[0] = 0;
    gTasks[id].data[1] = currSpecies;
    gTasks[id].data[2] = postEvoSpecies;
    gTasks[id].data[4] = TRUE;
    gTasks[id].data[9] = FALSE;
    gTasks[id].data[10] = partyId;

    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;
    gBattle_BG1_X = 0;
    gBattle_BG1_Y = 0;
    gBattle_BG2_X = 0;
    gBattle_BG2_Y = 0;
    gBattle_BG3_X = 256;
    gBattle_BG3_Y = 0;

    gTextFlags.useAlternateDownArrow = TRUE;

    SetVBlankCallback(VBlankCB_TradeEvolutionScene);
    SetMainCallback2(CB2_TradeEvolutionSceneUpdate);
}

void CB2_EvolutionSceneUpdate(void)
{
    AnimateSprites();
    BuildOamBuffer();
    RunTextPrinters();
    UpdatePaletteFade();
    RunTasks();
}

void CB2_TradeEvolutionSceneUpdate(void)
{
    AnimateSprites();
    BuildOamBuffer();
    RunTextPrinters();
    UpdatePaletteFade();
    RunTasks();
}

void CreateShedinja(u16 preEvoSpecies, struct Pokemon *mon)
{
    u32 data = 0;

    if (gEvolutionTable[preEvoSpecies][0].method == EVO_LEVEL_NINJASK && gPlayerPartyCount < PARTY_SIZE)
    {
        s32 i;

        CopyMon(&gPlayerParty[gPlayerPartyCount], mon, sizeof(struct Pokemon));
        SetMonData(&gPlayerParty[gPlayerPartyCount], MON_DATA_SPECIES, &gEvolutionTable[preEvoSpecies][1].targetSpecies);
        SetMonData(&gPlayerParty[gPlayerPartyCount], MON_DATA_NICKNAME, gSpeciesNames[gEvolutionTable[preEvoSpecies][1].targetSpecies]);
        SetMonData(&gPlayerParty[gPlayerPartyCount], MON_DATA_HELD_ITEM, &data);
        SetMonData(&gPlayerParty[gPlayerPartyCount], MON_DATA_MARKINGS, &data);
        SetMonData(&gPlayerParty[gPlayerPartyCount], MON_DATA_ENCRYPT_SEPARATOR, &data);

        for (i = MON_DATA_COOL_RIBBON; i < MON_DATA_COOL_RIBBON + CONTEST_CATEGORIES_COUNT; i++)
            SetMonData(&gPlayerParty[gPlayerPartyCount], i, &data);
        for (i = MON_DATA_CHAMPION_RIBBON; i <= MON_DATA_UNUSED_RIBBONS; i++)
            SetMonData(&gPlayerParty[gPlayerPartyCount], i, &data);

        SetMonData(&gPlayerParty[gPlayerPartyCount], MON_DATA_STATUS, &data);
        data = MAIL_NONE;
        SetMonData(&gPlayerParty[gPlayerPartyCount], MON_DATA_MAIL, &data);

        CalculateMonStats(&gPlayerParty[gPlayerPartyCount]);
        CalculatePlayerPartyCount();

        GetSetPokedexFlag(SpeciesToNationalPokedexNum(gEvolutionTable[preEvoSpecies][1].targetSpecies), FLAG_SET_SEEN);
        GetSetPokedexFlag(SpeciesToNationalPokedexNum(gEvolutionTable[preEvoSpecies][1].targetSpecies), FLAG_SET_CAUGHT);
    }
}

// Kept naked: this 23-state JP move-learning/evolution machine indexes the
// JP gBattleStringsTable entries 207, 208, and 307
// and four JP battle-message text labels.  The US body instead uses symbolic
// gBattleStringsTable entries, so no verified JP C form preserves the original
// call and relocation ordering byte-for-byte.
__attribute__((naked)) void Task_EvolutionScene(u8 taskId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sb\n\t"
        "	mov r6, r8\n\t"
        "	push {r6, r7}\n\t"
        "	sub sp, #0x18\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r7, r0, #0x18\n\t"
        "	ldr r2, _0813E6A8\n\t"
        "	lsls r0, r7, #2\n\t"
        "	adds r0, r0, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r3, r0, r2\n\t"
        "	movs r0, #0x1c\n\t"
        "	ldrsh r1, [r3, r0]\n\t"
        "	movs r0, #0x64\n\t"
        "	muls r1, r0, r1\n\t"
        "	ldr r0, _0813E6AC\n\t"
        "	adds r1, r1, r0\n\t"
        "	mov sb, r1\n\t"
        "	ldr r0, _0813E6B0\n\t"
        "	ldrh r1, [r0, #0x2c]\n\t"
        "	adds r5, r2, #0\n\t"
        "	adds r6, r0, #0\n\t"
        "	cmp r1, #2\n\t"
        "	bne _0813E6B8\n\t"
        "	movs r1, #8\n\t"
        "	ldrsh r0, [r3, r1]\n\t"
        "	cmp r0, #8\n\t"
        "	bne _0813E6B8\n\t"
        "	ldr r4, _0813E6B4\n\t"
        "	ldrb r0, [r4, #2]\n\t"
        "	lsls r1, r0, #2\n\t"
        "	adds r1, r1, r0\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r5\n\t"
        "	ldrb r0, [r1, #4]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813E6B8\n\t"
        "	ldrh r1, [r3, #0xe]\n\t"
        "	movs r2, #1\n\t"
        "	adds r0, r2, #0\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813E6B8\n\t"
        "	movs r0, #0x11\n\t"
        "	strh r0, [r3, #8]\n\t"
        "	ldrb r1, [r4, #2]\n\t"
        "	lsls r0, r1, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r5\n\t"
        "	strh r2, [r0, #0x18]\n\t"
        "	bl sub_081401FC\n\t"
        "	bl _0813F26C\n\t"
        "	.align 2, 0\n\t"
        "_0813E6A8: .4byte gTasks\n\t"
        "_0813E6AC: .4byte gPlayerParty\n\t"
        "_0813E6B0: .4byte gMain\n\t"
        "_0813E6B4: .4byte gBattleCommunication\n\t"
        "_0813E6B8:\n\t"
        "	lsls r1, r7, #2\n\t"
        "	adds r0, r1, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r5\n\t"
        "	movs r2, #8\n\t"
        "	ldrsh r0, [r0, r2]\n\t"
        "	mov r8, r1\n\t"
        "	cmp r0, #0x16\n\t"
        "	bls _0813E6CE\n\t"
        "	bl _0813F26C\n\t"
        "_0813E6CE:\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _0813E6D8\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	mov pc, r0\n\t"
        "	.align 2, 0\n\t"
        "_0813E6D8: .4byte _0813E6DC\n\t"
        "_0813E6DC:\n\t"
        "	.4byte _0813E738\n\t"
        "	.4byte _0813E79C\n\t"
        "	.4byte _0813E7DC\n\t"
        "	.4byte _0813E808\n\t"
        "	.4byte _0813E838\n\t"
        "	.4byte _0813E878\n\t"
        "	.4byte _0813E8B0\n\t"
        "	.4byte _0813E8F0\n\t"
        "	.4byte _0813E928\n\t"
        "	.4byte _0813E96C\n\t"
        "	.4byte _0813E988\n\t"
        "	.4byte _0813E9B4\n\t"
        "	.4byte _0813E9E0\n\t"
        "	.4byte _0813EA2C\n\t"
        "	.4byte _0813EA58\n\t"
        "	.4byte _0813EAE4\n\t"
        "	.4byte _0813EB90\n\t"
        "	.4byte _0813EBFC\n\t"
        "	.4byte _0813EC3C\n\t"
        "	.4byte _0813EC70\n\t"
        "	.4byte _0813ECD8\n\t"
        "	.4byte _0813ED34\n\t"
        "	.4byte _0813ED70\n\t"
        "_0813E738:\n\t"
        "	movs r0, #1\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	movs r1, #0\n\t"
        "	str r1, [sp]\n\t"
        "	movs r2, #0x10\n\t"
        "	movs r3, #0\n\t"
        "	bl BeginNormalPaletteFade\n\t"
        "	ldr r2, _0813E790\n\t"
        "	ldr r0, _0813E794\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrb r1, [r0]\n\t"
        "	lsls r0, r1, #4\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r2\n\t"
        "	adds r0, #0x3e\n\t"
        "	ldrb r2, [r0]\n\t"
        "	movs r1, #5\n\t"
        "	rsbs r1, r1, #0\n\t"
        "	ands r1, r2\n\t"
        "	strb r1, [r0]\n\t"
        "	ldr r0, _0813E798\n\t"
        "	mov r3, r8\n\t"
        "	adds r1, r3, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1, #8]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r1, #8]\n\t"
        "	movs r0, #0\n\t"
        "	bl ShowBg\n\t"
        "	movs r0, #1\n\t"
        "	bl ShowBg\n\t"
        "	movs r0, #2\n\t"
        "	bl ShowBg\n\t"
        "	movs r0, #3\n\t"
        "	bl ShowBg\n\t"
        "	bl _0813F26C\n\t"
        "	.align 2, 0\n\t"
        "_0813E790: .4byte gSprites\n\t"
        "_0813E794: .4byte sEvoStructPtr\n\t"
        "_0813E798: .4byte gTasks\n\t"
        "_0813E79C:\n\t"
        "	ldr r0, _0813E7CC\n\t"
        "	ldrb r1, [r0, #7]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813E7AC\n\t"
        "	bl _0813F26C\n\t"
        "_0813E7AC:\n\t"
        "	ldr r4, _0813E7D0\n\t"
        "	ldr r1, _0813E7D4\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl StringExpandPlaceholders\n\t"
        "	adds r0, r4, #0\n\t"
        "	movs r1, #0\n\t"
        "	bl BattlePutTextOnWindow\n\t"
        "	ldr r0, _0813E7D8\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	b _0813ED1A\n\t"
        "	.align 2, 0\n\t"
        "_0813E7CC: .4byte gPaletteFade\n\t"
        "_0813E7D0: .4byte gStringVar4\n\t"
        "_0813E7D4: .4byte gText_PkmnIsEvolving\n\t"
        "_0813E7D8: .4byte gTasks\n\t"
        "_0813E7DC:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813E7EC\n\t"
        "	bl _0813F26C\n\t"
        "_0813E7EC:\n\t"
        "	ldr r0, _0813E800\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrb r0, [r0]\n\t"
        "	ldr r1, _0813E804\n\t"
        "	mov r3, r8\n\t"
        "	adds r4, r3, r7\n\t"
        "	lsls r4, r4, #3\n\t"
        "	adds r4, r4, r1\n\t"
        "	b _0813EC58\n\t"
        "	.align 2, 0\n\t"
        "_0813E800: .4byte sEvoStructPtr\n\t"
        "_0813E804: .4byte gTasks\n\t"
        "_0813E808:\n\t"
        "	ldr r0, _0813E830\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrb r0, [r0]\n\t"
        "	bl EvoScene_IsMonAnimFinished\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813E81A\n\t"
        "	bl _0813F26C\n\t"
        "_0813E81A:\n\t"
        "	movs r0, #0xbc\n\t"
        "	lsls r0, r0, #1\n\t"
        "	bl PlaySE\n\t"
        "	ldr r0, _0813E834\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	b _0813ED1A\n\t"
        "	.align 2, 0\n\t"
        "_0813E830: .4byte sEvoStructPtr\n\t"
        "_0813E834: .4byte gTasks\n\t"
        "_0813E838:\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r4, r0, #0x18\n\t"
        "	cmp r4, #0\n\t"
        "	beq _0813E848\n\t"
        "	bl _0813F26C\n\t"
        "_0813E848:\n\t"
        "	ldr r0, _0813E870\n\t"
        "	bl PlayNewMapMusic\n\t"
        "	ldr r0, _0813E874\n\t"
        "	mov r3, r8\n\t"
        "	adds r1, r3, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1, #8]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r1, #8]\n\t"
        "	str r4, [sp]\n\t"
        "	movs r0, #0x1c\n\t"
        "	movs r1, #4\n\t"
        "	movs r2, #0\n\t"
        "	movs r3, #0x10\n\t"
        "	bl BeginNormalPaletteFade\n\t"
        "	bl _0813F26C\n\t"
        "	.align 2, 0\n\t"
        "_0813E870: .4byte SPECIAL_QuizLadyShowQuizQuestion\n\t"
        "_0813E874: .4byte gTasks\n\t"
        "_0813E878:\n\t"
        "	ldr r0, _0813E8A4\n\t"
        "	ldrb r1, [r0, #7]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813E888\n\t"
        "	bl _0813F26C\n\t"
        "_0813E888:\n\t"
        "	movs r0, #0\n\t"
        "	bl InitMovingBackgroundTask\n\t"
        "	movs r0, #0x11\n\t"
        "	bl LaunchTask_PreEvoSparklesSet1\n\t"
        "	ldr r1, _0813E8A8\n\t"
        "	strb r0, [r1, #2]\n\t"
        "	ldr r0, _0813E8AC\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	b _0813ED1A\n\t"
        "	.align 2, 0\n\t"
        "_0813E8A4: .4byte gPaletteFade\n\t"
        "_0813E8A8: .4byte gBattleCommunication\n\t"
        "_0813E8AC: .4byte gTasks\n\t"
        "_0813E8B0:\n\t"
        "	ldr r4, _0813E8E8\n\t"
        "	ldrb r0, [r4, #2]\n\t"
        "	lsls r1, r0, #2\n\t"
        "	adds r1, r1, r0\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r5\n\t"
        "	ldrb r0, [r1, #4]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813E8C6\n\t"
        "	bl _0813F26C\n\t"
        "_0813E8C6:\n\t"
        "	mov r3, r8\n\t"
        "	adds r1, r3, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r5\n\t"
        "	ldrh r0, [r1, #8]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r1, #8]\n\t"
        "	ldr r0, _0813E8EC\n\t"
        "	ldr r1, [r0]\n\t"
        "	movs r0, #1\n\t"
        "	strb r0, [r1, #3]\n\t"
        "	bl LaunchTask_PostEvoSparklesSet1\n\t"
        "	strb r0, [r4, #2]\n\t"
        "	bl _0813F26C\n\t"
        "	.align 2, 0\n\t"
        "_0813E8E8: .4byte gBattleCommunication\n\t"
        "_0813E8EC: .4byte sEvoStructPtr\n\t"
        "_0813E8F0:\n\t"
        "	ldr r4, _0813E920\n\t"
        "	ldrb r0, [r4, #2]\n\t"
        "	lsls r1, r0, #2\n\t"
        "	adds r1, r1, r0\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r5\n\t"
        "	ldrb r0, [r1, #4]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813E906\n\t"
        "	bl _0813F26C\n\t"
        "_0813E906:\n\t"
        "	ldr r0, _0813E924\n\t"
        "	ldr r1, [r0]\n\t"
        "	ldrb r0, [r1]\n\t"
        "	ldrb r1, [r1, #1]\n\t"
        "	bl sub_0817C260\n\t"
        "	strb r0, [r4, #2]\n\t"
        "	mov r0, r8\n\t"
        "	adds r1, r0, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r5\n\t"
        "	b _0813ED1A\n\t"
        "	.align 2, 0\n\t"
        "_0813E920: .4byte gBattleCommunication\n\t"
        "_0813E924: .4byte sEvoStructPtr\n\t"
        "_0813E928:\n\t"
        "	ldr r2, _0813E964\n\t"
        "	ldr r1, [r2]\n\t"
        "	ldrb r0, [r1, #3]\n\t"
        "	subs r0, #1\n\t"
        "	strb r0, [r1, #3]\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813E93C\n\t"
        "	bl _0813F26C\n\t"
        "_0813E93C:\n\t"
        "	ldr r1, [r2]\n\t"
        "	movs r0, #3\n\t"
        "	strb r0, [r1, #3]\n\t"
        "	ldr r0, _0813E968\n\t"
        "	ldrb r1, [r0, #2]\n\t"
        "	lsls r0, r1, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r5\n\t"
        "	ldrb r0, [r0, #4]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813E958\n\t"
        "	bl _0813F26C\n\t"
        "_0813E958:\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r5\n\t"
        "	b _0813ED1A\n\t"
        "	.align 2, 0\n\t"
        "_0813E964: .4byte sEvoStructPtr\n\t"
        "_0813E968: .4byte gBattleCommunication\n\t"
        "_0813E96C:\n\t"
        "	bl LaunchTask_PreEvoSparklesSet2\n\t"
        "	ldr r1, _0813E980\n\t"
        "	strb r0, [r1, #2]\n\t"
        "	ldr r0, _0813E984\n\t"
        "	mov r3, r8\n\t"
        "	adds r1, r3, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	b _0813ED1A\n\t"
        "	.align 2, 0\n\t"
        "_0813E980: .4byte gBattleCommunication\n\t"
        "_0813E984: .4byte gTasks\n\t"
        "_0813E988:\n\t"
        "	ldr r6, _0813E9B0\n\t"
        "	ldrb r0, [r6, #2]\n\t"
        "	lsls r1, r0, #2\n\t"
        "	adds r1, r1, r0\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r5\n\t"
        "	ldrb r0, [r1, #4]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813E99E\n\t"
        "	bl _0813F26C\n\t"
        "_0813E99E:\n\t"
        "	mov r0, r8\n\t"
        "	adds r4, r0, r7\n\t"
        "	lsls r4, r4, #3\n\t"
        "	adds r4, r4, r5\n\t"
        "	ldrh r0, [r4, #0xc]\n\t"
        "	bl LaunchTask_PostEvoSparklesSet2AndFlash\n\t"
        "	strb r0, [r6, #2]\n\t"
        "	b _0813EC5E\n\t"
        "	.align 2, 0\n\t"
        "_0813E9B0: .4byte gBattleCommunication\n\t"
        "_0813E9B4:\n\t"
        "	ldr r0, _0813E9DC\n\t"
        "	ldrb r1, [r0, #2]\n\t"
        "	lsls r0, r1, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r5\n\t"
        "	ldrb r0, [r0, #4]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813E9CA\n\t"
        "	bl _0813F26C\n\t"
        "_0813E9CA:\n\t"
        "	movs r0, #0x21\n\t"
        "	bl PlaySE\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r5\n\t"
        "	b _0813ED1A\n\t"
        "	.align 2, 0\n\t"
        "_0813E9DC: .4byte gBattleCommunication\n\t"
        "_0813E9E0:\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813E9EE\n\t"
        "	bl _0813F26C\n\t"
        "_0813E9EE:\n\t"
        "	bl m4aMPlayAllStop\n\t"
        "	ldr r0, _0813EA20\n\t"
        "	ldr r1, _0813EA24\n\t"
        "	ldr r1, [r1]\n\t"
        "	adds r1, #4\n\t"
        "	movs r2, #0x60\n\t"
        "	bl memcpy\n\t"
        "	bl sub_0814023C\n\t"
        "	movs r0, #0\n\t"
        "	str r0, [sp]\n\t"
        "	movs r0, #0x1c\n\t"
        "	movs r1, #0\n\t"
        "	movs r2, #0x10\n\t"
        "	movs r3, #0\n\t"
        "	bl BeginNormalPaletteFade\n\t"
        "	ldr r0, _0813EA28\n\t"
        "	mov r3, r8\n\t"
        "	adds r1, r3, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	b _0813ED1A\n\t"
        "	.align 2, 0\n\t"
        "_0813EA20: .4byte gPlttBufferUnfaded + 0x40\n\t"
        "_0813EA24: .4byte sEvoStructPtr\n\t"
        "_0813EA28: .4byte gTasks\n\t"
        "_0813EA2C:\n\t"
        "	ldr r0, _0813EA50\n\t"
        "	ldrb r1, [r0, #7]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813EA3C\n\t"
        "	bl _0813F26C\n\t"
        "_0813EA3C:\n\t"
        "	ldr r0, _0813EA54\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrb r0, [r0, #1]\n\t"
        "	mov r1, r8\n\t"
        "	adds r4, r1, r7\n\t"
        "	lsls r4, r4, #3\n\t"
        "	adds r4, r4, r5\n\t"
        "	ldrh r1, [r4, #0xc]\n\t"
        "	b _0813EC5A\n\t"
        "	.align 2, 0\n\t"
        "_0813EA50: .4byte gPaletteFade\n\t"
        "_0813EA54: .4byte sEvoStructPtr\n\t"
        "_0813EA58:\n\t"
        "	bl IsCryFinished\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813EA66\n\t"
        "	bl _0813F26C\n\t"
        "_0813EA66:\n\t"
        "	ldr r4, _0813EAD4\n\t"
        "	ldr r1, _0813EAD8\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl StringExpandPlaceholders\n\t"
        "	adds r0, r4, #0\n\t"
        "	movs r1, #0\n\t"
        "	bl BattlePutTextOnWindow\n\t"
        "	ldr r0, _0813EADC\n\t"
        "	bl PlayBGM\n\t"
        "	ldr r2, _0813EAE0\n\t"
        "	mov r3, r8\n\t"
        "	adds r1, r3, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r4, r1, r2\n\t"
        "	ldrh r0, [r4, #8]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r4, #8]\n\t"
        "	adds r2, r2, r1\n\t"
        "	adds r2, #0xc\n\t"
        "	mov r0, sb\n\t"
        "	movs r1, #0xb\n\t"
        "	bl SetMonData\n\t"
        "	mov r0, sb\n\t"
        "	bl CalculateMonStats\n\t"
        "	ldrh r1, [r4, #0xa]\n\t"
        "	ldrh r2, [r4, #0xc]\n\t"
        "	mov r0, sb\n\t"
        "	bl EvolutionRenameMon\n\t"
        "	ldrh r0, [r4, #0xc]\n\t"
        "	bl SpeciesToNationalPokedexNum\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	movs r1, #2\n\t"
        "	bl GetSetPokedexFlag\n\t"
        "	ldrh r0, [r4, #0xc]\n\t"
        "	bl SpeciesToNationalPokedexNum\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	movs r1, #3\n\t"
        "	bl GetSetPokedexFlag\n\t"
        "	movs r0, #0xe\n\t"
        "	bl IncrementGameStat\n\t"
        "	b _0813F26C\n\t"
        "	.align 2, 0\n\t"
        "_0813EAD4: .4byte gStringVar4\n\t"
        "_0813EAD8: .4byte gText_CongratsPkmnEvolved\n\t"
        "_0813EADC: .4byte 0x173\n\t"
        "_0813EAE0: .4byte gTasks\n\t"
        "_0813EAE4:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813EAF2\n\t"
        "	b _0813F26C\n\t"
        "_0813EAF2:\n\t"
        "	ldr r1, _0813EB50\n\t"
        "	mov r2, r8\n\t"
        "	adds r0, r2, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r4, r0, r1\n\t"
        "	ldrb r1, [r4, #0x10]\n\t"
        "	mov r0, sb\n\t"
        "	bl MonTryLearningNewMove\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r6, r0, #0x10\n\t"
        "	cmp r6, #0\n\t"
        "	beq _0813EB70\n\t"
        "	movs r3, #0x1a\n\t"
        "	ldrsh r5, [r4, r3]\n\t"
        "	cmp r5, #0\n\t"
        "	bne _0813EB70\n\t"
        "	ldrh r1, [r4, #0xe]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813EB26\n\t"
        "	bl StopMapMusic\n\t"
        "	bl Overworld_PlaySpecialMapMusic\n\t"
        "_0813EB26:\n\t"
        "	ldrh r0, [r4, #0xe]\n\t"
        "	movs r1, #0x80\n\t"
        "	orrs r0, r1\n\t"
        "	strh r0, [r4, #0xe]\n\t"
        "	strh r5, [r4, #0x10]\n\t"
        "	strh r5, [r4, #0x14]\n\t"
        "	mov r0, sb\n\t"
        "	movs r1, #2\n\t"
        "	add r2, sp, #4\n\t"
        "	bl GetMonData3\n\t"
        "	ldr r0, _0813EB54\n\t"
        "	add r1, sp, #4\n\t"
        "	bl StringCopy_Nickname\n\t"
        "	ldr r0, _0813EB58\n\t"
        "	cmp r6, r0\n\t"
        "	bne _0813EB5C\n\t"
        "	movs r0, #0x16\n\t"
        "	strh r0, [r4, #8]\n\t"
        "	b _0813F26C\n\t"
        "	.align 2, 0\n\t"
        "_0813EB50: .4byte gTasks\n\t"
        "_0813EB54: .4byte gBattleTextBuff1\n\t"
        "_0813EB58: .4byte 0x0000FFFF\n\t"
        "_0813EB5C:\n\t"
        "	ldr r0, _0813EB6C\n\t"
        "	cmp r6, r0\n\t"
        "	bne _0813EB64\n\t"
        "	b _0813F26C\n\t"
        "_0813EB64:\n\t"
        "	movs r0, #0x14\n\t"
        "	strh r0, [r4, #8]\n\t"
        "	b _0813F26C\n\t"
        "	.align 2, 0\n\t"
        "_0813EB6C: .4byte 0x0000FFFE\n\t"
        "_0813EB70:\n\t"
        "	movs r0, #1\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	movs r1, #0\n\t"
        "	str r1, [sp]\n\t"
        "	movs r2, #0\n\t"
        "	movs r3, #0x10\n\t"
        "	bl BeginNormalPaletteFade\n\t"
        "	ldr r0, _0813EB8C\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	b _0813ED1A\n\t"
        "	.align 2, 0\n\t"
        "_0813EB8C: .4byte gTasks\n\t"
        "_0813EB90:\n\t"
        "	ldr r0, _0813EBF0\n\t"
        "	ldrb r1, [r0, #7]\n\t"
        "	movs r2, #0x80\n\t"
        "	adds r0, r2, #0\n\t"
        "	ands r0, r1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r6, r0, #0x18\n\t"
        "	cmp r6, #0\n\t"
        "	beq _0813EBA4\n\t"
        "	b _0813F26C\n\t"
        "_0813EBA4:\n\t"
        "	mov r3, r8\n\t"
        "	adds r0, r3, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r4, r0, r5\n\t"
        "	ldrh r1, [r4, #0xe]\n\t"
        "	adds r0, r2, #0\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813EBBE\n\t"
        "	bl StopMapMusic\n\t"
        "	bl Overworld_PlaySpecialMapMusic\n\t"
        "_0813EBBE:\n\t"
        "	movs r1, #0x1a\n\t"
        "	ldrsh r0, [r4, r1]\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813EBCE\n\t"
        "	ldrh r0, [r4, #0xa]\n\t"
        "	mov r1, sb\n\t"
        "	bl CreateShedinja\n\t"
        "_0813EBCE:\n\t"
        "	adds r0, r7, #0\n\t"
        "	bl DestroyTask\n\t"
        "	bl FreeMonSpritesGfx\n\t"
        "	ldr r4, _0813EBF4\n\t"
        "	ldr r0, [r4]\n\t"
        "	bl Free\n\t"
        "	str r6, [r4]\n\t"
        "	bl FreeAllWindowBuffers\n\t"
        "	ldr r0, _0813EBF8\n\t"
        "	ldr r0, [r0]\n\t"
        "	bl SetMainCallback2\n\t"
        "	b _0813F26C\n\t"
        "	.align 2, 0\n\t"
        "_0813EBF0: .4byte gPaletteFade\n\t"
        "_0813EBF4: .4byte sEvoStructPtr\n\t"
        "_0813EBF8: .4byte gCB2_AfterEvolution\n\t"
        "_0813EBFC:\n\t"
        "	ldr r0, _0813EC30\n\t"
        "	ldrb r1, [r0, #2]\n\t"
        "	lsls r0, r1, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r5\n\t"
        "	ldrb r0, [r0, #4]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813EC10\n\t"
        "	b _0813F26C\n\t"
        "_0813EC10:\n\t"
        "	bl m4aMPlayAllStop\n\t"
        "	ldr r0, _0813EC34\n\t"
        "	ldr r1, _0813EC38\n\t"
        "	str r1, [sp]\n\t"
        "	movs r1, #0\n\t"
        "	movs r2, #0x10\n\t"
        "	movs r3, #0\n\t"
        "	bl BeginNormalPaletteFade\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r5\n\t"
        "	b _0813ED1A\n\t"
        "	.align 2, 0\n\t"
        "_0813EC30: .4byte gBattleCommunication\n\t"
        "_0813EC34: .4byte 0x0006001C\n\t"
        "_0813EC38: .4byte 0x00007FFF\n\t"
        "_0813EC3C:\n\t"
        "	ldr r0, _0813EC68\n\t"
        "	ldrb r1, [r0, #7]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813EC4A\n\t"
        "	b _0813F26C\n\t"
        "_0813EC4A:\n\t"
        "	ldr r0, _0813EC6C\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrb r0, [r0]\n\t"
        "	mov r3, r8\n\t"
        "	adds r4, r3, r7\n\t"
        "	lsls r4, r4, #3\n\t"
        "	adds r4, r4, r5\n\t"
        "_0813EC58:\n\t"
        "	ldrh r1, [r4, #0xa]\n\t"
        "_0813EC5A:\n\t"
        "	bl EvoScene_DoMonAnimation\n\t"
        "_0813EC5E:\n\t"
        "	ldrh r0, [r4, #8]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r4, #8]\n\t"
        "	b _0813F26C\n\t"
        "	.align 2, 0\n\t"
        "_0813EC68: .4byte gPaletteFade\n\t"
        "_0813EC6C: .4byte sEvoStructPtr\n\t"
        "_0813EC70:\n\t"
        "	ldr r0, _0813EC9C\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrb r0, [r0]\n\t"
        "	bl EvoScene_IsMonAnimFinished\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813EC80\n\t"
        "	b _0813F26C\n\t"
        "_0813EC80:\n\t"
        "	ldr r0, _0813ECA0\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	movs r3, #0x1a\n\t"
        "	ldrsh r0, [r1, r3]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813ECAC\n\t"
        "	ldr r0, _0813ECA4\n\t"
        "	ldr r1, _0813ECA8\n\t"
        "	bl StringExpandPlaceholders\n\t"
        "	b _0813ECB4\n\t"
        "	.align 2, 0\n\t"
        "_0813EC9C: .4byte sEvoStructPtr\n\t"
        "_0813ECA0: .4byte gTasks\n\t"
        "_0813ECA4: .4byte gStringVar4\n\t"
        "_0813ECA8: .4byte gText_EllipsisQuestionMark\n\t"
        "_0813ECAC:\n\t"
        "	ldr r0, _0813ECCC\n\t"
        "	ldr r1, _0813ECD0\n\t"
        "	bl StringExpandPlaceholders\n\t"
        "_0813ECB4:\n\t"
        "	ldr r0, _0813ECCC\n\t"
        "	movs r1, #0\n\t"
        "	bl BattlePutTextOnWindow\n\t"
        "	ldr r1, _0813ECD4\n\t"
        "	mov r2, r8\n\t"
        "	adds r0, r2, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #1\n\t"
        "	strh r1, [r0, #0x1a]\n\t"
        "	b _0813F236\n\t"
        "	.align 2, 0\n\t"
        "_0813ECCC: .4byte gStringVar4\n\t"
        "_0813ECD0: .4byte gText_PkmnStoppedEvolving\n\t"
        "_0813ECD4: .4byte gTasks\n\t"
        "_0813ECD8:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813ECE6\n\t"
        "	b _0813F26C\n\t"
        "_0813ECE6:\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813ECF2\n\t"
        "	b _0813F26C\n\t"
        "_0813ECF2:\n\t"
        "	bl BufferMoveToLearnIntoBattleTextBuff2\n\t"
        "	ldr r0, _0813ED24\n\t"
        "	bl PlayFanfare\n\t"
        "	ldr r0, _0813ED28\n\t"
        "	ldr r0, [r0, #0xc]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r0, _0813ED2C\n\t"
        "	movs r1, #0\n\t"
        "	bl BattlePutTextOnWindow\n\t"
        "	ldr r0, _0813ED30\n\t"
        "	mov r3, r8\n\t"
        "	adds r1, r3, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	movs r0, #0x40\n\t"
        "	strh r0, [r1, #0x10]\n\t"
        "_0813ED1A:\n\t"
        "	ldrh r0, [r1, #8]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r1, #8]\n\t"
        "	b _0813F26C\n\t"
        "	.align 2, 0\n\t"
        "_0813ED24: .4byte SPECIAL_BufferFavorLadyPlayerName\n\t"
        "_0813ED28: .4byte gBattleStringsTable\n\t"
        "_0813ED2C: .4byte gDisplayedStringBattle\n\t"
        "_0813ED30: .4byte gTasks\n\t"
        "_0813ED34:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813ED42\n\t"
        "	b _0813F26C\n\t"
        "_0813ED42:\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813ED4E\n\t"
        "	b _0813F26C\n\t"
        "_0813ED4E:\n\t"
        "	ldr r0, _0813ED6C\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1, #0x10]\n\t"
        "	subs r0, #1\n\t"
        "	strh r0, [r1, #0x10]\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813ED66\n\t"
        "	b _0813F26C\n\t"
        "_0813ED66:\n\t"
        "	movs r0, #0xf\n\t"
        "	strh r0, [r1, #8]\n\t"
        "	b _0813F26C\n\t"
        "	.align 2, 0\n\t"
        "_0813ED6C: .4byte gTasks\n\t"
        "_0813ED70:\n\t"
        "	mov r3, r8\n\t"
        "	adds r0, r3, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r5\n\t"
        "	movs r1, #0x14\n\t"
        "	ldrsh r0, [r0, r1]\n\t"
        "	cmp r0, #0xc\n\t"
        "	bls _0813ED82\n\t"
        "	b _0813F26C\n\t"
        "_0813ED82:\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _0813ED8C\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	mov pc, r0\n\t"
        "	.align 2, 0\n\t"
        "_0813ED8C: .4byte _0813ED90\n\t"
        "_0813ED90:\n\t"
        "	.4byte _0813EDC4\n\t"
        "	.4byte _0813EE10\n\t"
        "	.4byte _0813EE58\n\t"
        "	.4byte _0813EE96\n\t"
        "	.4byte _0813EEFC\n\t"
        "	.4byte _0813EFF8\n\t"
        "	.4byte _0813F050\n\t"
        "	.4byte _0813F124\n\t"
        "	.4byte _0813F158\n\t"
        "	.4byte _0813F1A0\n\t"
        "	.4byte _0813F1E8\n\t"
        "	.4byte _0813F21C\n\t"
        "	.4byte _0813F248\n\t"
        "_0813EDC4:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813EDD2\n\t"
        "	b _0813F26C\n\t"
        "_0813EDD2:\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813EDDE\n\t"
        "	b _0813F26C\n\t"
        "_0813EDDE:\n\t"
        "	bl BufferMoveToLearnIntoBattleTextBuff2\n\t"
        "	ldr r0, _0813EE04\n\t"
        "	ldr r0, [r0, #0x10]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r0, _0813EE08\n\t"
        "	movs r1, #0\n\t"
        "	bl BattlePutTextOnWindow\n\t"
        "	ldr r0, _0813EE0C\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1, #0x14]\n\t"
        "	adds r0, #1\n\t"
        "	b _0813F26A\n\t"
        "	.align 2, 0\n\t"
        "_0813EE04: .4byte gBattleStringsTable\n\t"
        "_0813EE08: .4byte gDisplayedStringBattle\n\t"
        "_0813EE0C: .4byte gTasks\n\t"
        "_0813EE10:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813EE1E\n\t"
        "	b _0813F26C\n\t"
        "_0813EE1E:\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813EE2A\n\t"
        "	b _0813F26C\n\t"
        "_0813EE2A:\n\t"
        "	ldr r0, _0813EE4C\n\t"
        "	ldr r0, [r0, #0x14]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r0, _0813EE50\n\t"
        "	movs r1, #0\n\t"
        "	bl BattlePutTextOnWindow\n\t"
        "	ldr r0, _0813EE54\n\t"
        "	mov r3, r8\n\t"
        "	adds r1, r3, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1, #0x14]\n\t"
        "	adds r0, #1\n\t"
        "	b _0813F26A\n\t"
        "	.align 2, 0\n\t"
        "_0813EE4C: .4byte gBattleStringsTable\n\t"
        "_0813EE50: .4byte gDisplayedStringBattle\n\t"
        "_0813EE54: .4byte gTasks\n\t"
        "_0813EE58:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813EE96\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813EE96\n\t"
        "	ldr r0, _0813EEE8\n\t"
        "	ldr r0, [r0, #0x18]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r0, _0813EEEC\n\t"
        "	movs r1, #0\n\t"
        "	bl BattlePutTextOnWindow\n\t"
        "	ldr r0, _0813EEF0\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	movs r0, #5\n\t"
        "	strh r0, [r1, #0x16]\n\t"
        "	movs r0, #0xa\n\t"
        "	strh r0, [r1, #0x18]\n\t"
        "	ldrh r0, [r1, #0x14]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r1, #0x14]\n\t"
        "_0813EE96:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813EEA4\n\t"
        "	b _0813F26C\n\t"
        "_0813EEA4:\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813EEB2\n\t"
        "	b _0813F26C\n\t"
        "_0813EEB2:\n\t"
        "	str r0, [sp]\n\t"
        "	movs r0, #0x18\n\t"
        "	movs r1, #8\n\t"
        "	movs r2, #0x1d\n\t"
        "	movs r3, #0xd\n\t"
        "	bl HandleBattleWindow\n\t"
        "	ldr r0, _0813EEF4\n\t"
        "	movs r1, #0xc\n\t"
        "	bl BattlePutTextOnWindow\n\t"
        "	ldr r0, _0813EEF0\n\t"
        "	mov r3, r8\n\t"
        "	adds r1, r3, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1, #0x14]\n\t"
        "	adds r0, #1\n\t"
        "	movs r2, #0\n\t"
        "	strh r0, [r1, #0x14]\n\t"
        "	ldr r0, _0813EEF8\n\t"
        "	strb r2, [r0, #1]\n\t"
        "	movs r0, #0\n\t"
        "	bl BattleCreateYesNoCursorAt\n\t"
        "	b _0813F26C\n\t"
        "	.align 2, 0\n\t"
        "_0813EEE8: .4byte gBattleStringsTable\n\t"
        "_0813EEEC: .4byte gDisplayedStringBattle\n\t"
        "_0813EEF0: .4byte gTasks\n\t"
        "_0813EEF4: .4byte gText_BattleYesNoChoice\n\t"
        "_0813EEF8: .4byte gBattleCommunication\n\t"
        "_0813EEFC:\n\t"
        "	ldr r0, _0813EF88\n\t"
        "	ldrh r1, [r0, #0x2e]\n\t"
        "	movs r0, #0x40\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813EF24\n\t"
        "	ldr r4, _0813EF8C\n\t"
        "	ldrb r0, [r4, #1]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813EF24\n\t"
        "	movs r0, #5\n\t"
        "	bl PlaySE\n\t"
        "	ldrb r0, [r4, #1]\n\t"
        "	bl BattleDestroyYesNoCursorAt\n\t"
        "	movs r0, #0\n\t"
        "	strb r0, [r4, #1]\n\t"
        "	bl BattleCreateYesNoCursorAt\n\t"
        "_0813EF24:\n\t"
        "	ldr r0, _0813EF88\n\t"
        "	ldrh r1, [r0, #0x2e]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813EF4C\n\t"
        "	ldr r4, _0813EF8C\n\t"
        "	ldrb r0, [r4, #1]\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813EF4C\n\t"
        "	movs r0, #5\n\t"
        "	bl PlaySE\n\t"
        "	ldrb r0, [r4, #1]\n\t"
        "	bl BattleDestroyYesNoCursorAt\n\t"
        "	movs r0, #1\n\t"
        "	strb r0, [r4, #1]\n\t"
        "	bl BattleCreateYesNoCursorAt\n\t"
        "_0813EF4C:\n\t"
        "	ldr r0, _0813EF88\n\t"
        "	ldrh r1, [r0, #0x2e]\n\t"
        "	movs r2, #1\n\t"
        "	adds r0, r2, #0\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813EFBA\n\t"
        "	str r2, [sp]\n\t"
        "	movs r0, #0x18\n\t"
        "	movs r1, #8\n\t"
        "	movs r2, #0x1d\n\t"
        "	movs r3, #0xd\n\t"
        "	bl HandleBattleWindow\n\t"
        "	movs r0, #5\n\t"
        "	bl PlaySE\n\t"
        "	ldr r0, _0813EF8C\n\t"
        "	ldrb r2, [r0, #1]\n\t"
        "	cmp r2, #0\n\t"
        "	beq _0813EF94\n\t"
        "	ldr r0, _0813EF90\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1, #0x18]\n\t"
        "	strh r0, [r1, #0x14]\n\t"
        "	b _0813EFBA\n\t"
        "	.align 2, 0\n\t"
        "_0813EF88: .4byte gMain\n\t"
        "_0813EF8C: .4byte gBattleCommunication\n\t"
        "_0813EF90: .4byte gTasks\n\t"
        "_0813EF94:\n\t"
        "	ldr r0, _0813EFF0\n\t"
        "	mov r3, r8\n\t"
        "	adds r1, r3, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1, #0x16]\n\t"
        "	strh r0, [r1, #0x14]\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	asrs r0, r0, #0x10\n\t"
        "	cmp r0, #5\n\t"
        "	bne _0813EFBA\n\t"
        "	movs r0, #1\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	str r2, [sp]\n\t"
        "	movs r1, #0\n\t"
        "	movs r2, #0\n\t"
        "	movs r3, #0x10\n\t"
        "	bl BeginNormalPaletteFade\n\t"
        "_0813EFBA:\n\t"
        "	ldr r0, _0813EFF4\n\t"
        "	ldrh r1, [r0, #0x2e]\n\t"
        "	movs r0, #2\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813EFC8\n\t"
        "	b _0813F26C\n\t"
        "_0813EFC8:\n\t"
        "	movs r0, #1\n\t"
        "	str r0, [sp]\n\t"
        "	movs r0, #0x18\n\t"
        "	movs r1, #8\n\t"
        "	movs r2, #0x1d\n\t"
        "	movs r3, #0xd\n\t"
        "	bl HandleBattleWindow\n\t"
        "	movs r0, #5\n\t"
        "	bl PlaySE\n\t"
        "	ldr r1, _0813EFF0\n\t"
        "	mov r2, r8\n\t"
        "	adds r0, r2, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r1, [r0, #0x18]\n\t"
        "	strh r1, [r0, #0x14]\n\t"
        "	b _0813F26C\n\t"
        "	.align 2, 0\n\t"
        "_0813EFF0: .4byte gTasks\n\t"
        "_0813EFF4: .4byte gMain\n\t"
        "_0813EFF8:\n\t"
        "	ldr r0, _0813F038\n\t"
        "	ldrb r1, [r0, #7]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F006\n\t"
        "	b _0813F26C\n\t"
        "_0813F006:\n\t"
        "	bl FreeAllWindowBuffers\n\t"
        "	ldr r0, _0813F03C\n\t"
        "	ldr r1, _0813F040\n\t"
        "	mov r3, r8\n\t"
        "	adds r5, r3, r7\n\t"
        "	lsls r5, r5, #3\n\t"
        "	adds r5, r5, r1\n\t"
        "	ldrb r1, [r5, #0x1c]\n\t"
        "	ldr r2, _0813F044\n\t"
        "	ldrb r2, [r2]\n\t"
        "	subs r2, #1\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	lsrs r2, r2, #0x18\n\t"
        "	ldr r3, _0813F048\n\t"
        "	ldr r4, _0813F04C\n\t"
        "	ldrh r4, [r4]\n\t"
        "	str r4, [sp]\n\t"
        "	bl ShowSelectMovePokemonSummaryScreen\n\t"
        "	ldrh r0, [r5, #0x14]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r5, #0x14]\n\t"
        "	b _0813F26C\n\t"
        "	.align 2, 0\n\t"
        "_0813F038: .4byte gPaletteFade\n\t"
        "_0813F03C: .4byte gPlayerParty\n\t"
        "_0813F040: .4byte gTasks\n\t"
        "_0813F044: .4byte gPlayerPartyCount\n\t"
        "_0813F048: .4byte CB2_EvolutionSceneLoadGraphics + 1\n\t"
        "_0813F04C: .4byte gMoveToLearn\n\t"
        "_0813F050:\n\t"
        "	ldr r0, _0813F084\n\t"
        "	ldrb r1, [r0, #7]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F05E\n\t"
        "	b _0813F26C\n\t"
        "_0813F05E:\n\t"
        "	ldr r1, [r6, #4]\n\t"
        "	ldr r0, _0813F088\n\t"
        "	cmp r1, r0\n\t"
        "	beq _0813F068\n\t"
        "	b _0813F26C\n\t"
        "_0813F068:\n\t"
        "	bl GetMoveSlotToReplace\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r6, r0, #0x18\n\t"
        "	cmp r6, #4\n\t"
        "	bne _0813F090\n\t"
        "	ldr r0, _0813F08C\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	movs r0, #0xa\n\t"
        "	b _0813F26A\n\t"
        "	.align 2, 0\n\t"
        "_0813F084: .4byte gPaletteFade\n\t"
        "_0813F088: .4byte CB2_EvolutionSceneUpdate + 1\n\t"
        "_0813F08C: .4byte gTasks\n\t"
        "_0813F090:\n\t"
        "	adds r1, r6, #0\n\t"
        "	adds r1, #0xd\n\t"
        "	mov r0, sb\n\t"
        "	bl GetMonData3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r4, r0, #0x10\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl IsHMMove2\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F0DC\n\t"
        "	ldr r0, _0813F0CC\n\t"
        "	ldr r3, _0813F0D0\n\t"
        "	adds r0, r0, r3\n\t"
        "	ldr r0, [r0]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r0, _0813F0D4\n\t"
        "	movs r1, #0\n\t"
        "	bl BattlePutTextOnWindow\n\t"
        "	ldr r1, _0813F0D8\n\t"
        "	mov r2, r8\n\t"
        "	adds r0, r2, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #0xc\n\t"
        "	strh r1, [r0, #0x14]\n\t"
        "	b _0813F26C\n\t"
        "	.align 2, 0\n\t"
        "_0813F0CC: .4byte gBattleStringsTable\n\t"
        "_0813F0D0: .4byte 0x000004CC\n\t"
        "_0813F0D4: .4byte gDisplayedStringBattle\n\t"
        "_0813F0D8: .4byte gTasks\n\t"
        "_0813F0DC:\n\t"
        "	ldr r1, _0813F118\n\t"
        "	movs r0, #0xfd\n\t"
        "	strb r0, [r1]\n\t"
        "	movs r0, #2\n\t"
        "	strb r0, [r1, #1]\n\t"
        "	strb r4, [r1, #2]\n\t"
        "	lsrs r0, r4, #8\n\t"
        "	strb r0, [r1, #3]\n\t"
        "	movs r0, #0xff\n\t"
        "	strb r0, [r1, #4]\n\t"
        "	lsls r4, r6, #0x18\n\t"
        "	lsrs r4, r4, #0x18\n\t"
        "	mov r0, sb\n\t"
        "	adds r1, r4, #0\n\t"
        "	bl RemoveMonPPBonus\n\t"
        "	ldr r0, _0813F11C\n\t"
        "	ldrh r1, [r0]\n\t"
        "	mov r0, sb\n\t"
        "	adds r2, r4, #0\n\t"
        "	bl SetMonMoveSlot\n\t"
        "	ldr r0, _0813F120\n\t"
        "	mov r3, r8\n\t"
        "	adds r1, r3, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1, #0x14]\n\t"
        "	adds r0, #1\n\t"
        "	b _0813F26A\n\t"
        "	.align 2, 0\n\t"
        "_0813F118: .4byte gBattleTextBuff2\n\t"
        "_0813F11C: .4byte gMoveToLearn\n\t"
        "_0813F120: .4byte gTasks\n\t"
        "_0813F124:\n\t"
        "	ldr r0, _0813F14C\n\t"
        "	movs r1, #0xcf\n\t"
        "	lsls r1, r1, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r0, _0813F150\n\t"
        "	movs r1, #0\n\t"
        "	bl BattlePutTextOnWindow\n\t"
        "	ldr r0, _0813F154\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1, #0x14]\n\t"
        "	adds r0, #1\n\t"
        "	b _0813F26A\n\t"
        "	.align 2, 0\n\t"
        "_0813F14C: .4byte gBattleStringsTable\n\t"
        "_0813F150: .4byte gDisplayedStringBattle\n\t"
        "_0813F154: .4byte gTasks\n\t"
        "_0813F158:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F166\n\t"
        "	b _0813F26C\n\t"
        "_0813F166:\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F172\n\t"
        "	b _0813F26C\n\t"
        "_0813F172:\n\t"
        "	ldr r0, _0813F194\n\t"
        "	ldr r0, [r0, #0x1c]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r0, _0813F198\n\t"
        "	movs r1, #0\n\t"
        "	bl BattlePutTextOnWindow\n\t"
        "	ldr r0, _0813F19C\n\t"
        "	mov r3, r8\n\t"
        "	adds r1, r3, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1, #0x14]\n\t"
        "	adds r0, #1\n\t"
        "	b _0813F26A\n\t"
        "	.align 2, 0\n\t"
        "_0813F194: .4byte gBattleStringsTable\n\t"
        "_0813F198: .4byte gDisplayedStringBattle\n\t"
        "_0813F19C: .4byte gTasks\n\t"
        "_0813F1A0:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813F26C\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813F26C\n\t"
        "	ldr r0, _0813F1DC\n\t"
        "	movs r1, #0xd0\n\t"
        "	lsls r1, r1, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r0, _0813F1E0\n\t"
        "	movs r1, #0\n\t"
        "	bl BattlePutTextOnWindow\n\t"
        "	ldr r1, _0813F1E4\n\t"
        "	mov r2, r8\n\t"
        "	adds r0, r2, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #0x14\n\t"
        "	strh r1, [r0, #8]\n\t"
        "	b _0813F26C\n\t"
        "	.align 2, 0\n\t"
        "_0813F1DC: .4byte gBattleStringsTable\n\t"
        "_0813F1E0: .4byte gDisplayedStringBattle\n\t"
        "_0813F1E4: .4byte gTasks\n\t"
        "_0813F1E8:\n\t"
        "	ldr r0, _0813F210\n\t"
        "	ldr r0, [r0, #0x20]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r0, _0813F214\n\t"
        "	movs r1, #0\n\t"
        "	bl BattlePutTextOnWindow\n\t"
        "	ldr r1, _0813F218\n\t"
        "	mov r3, r8\n\t"
        "	adds r0, r3, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r2, #0\n\t"
        "	movs r1, #0xb\n\t"
        "	strh r1, [r0, #0x16]\n\t"
        "	strh r2, [r0, #0x18]\n\t"
        "	movs r1, #3\n\t"
        "	strh r1, [r0, #0x14]\n\t"
        "	b _0813F26C\n\t"
        "	.align 2, 0\n\t"
        "_0813F210: .4byte gBattleStringsTable\n\t"
        "_0813F214: .4byte gDisplayedStringBattle\n\t"
        "_0813F218: .4byte gTasks\n\t"
        "_0813F21C:\n\t"
        "	ldr r0, _0813F23C\n\t"
        "	ldr r0, [r0, #0x24]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r0, _0813F240\n\t"
        "	movs r1, #0\n\t"
        "	bl BattlePutTextOnWindow\n\t"
        "	ldr r1, _0813F244\n\t"
        "	mov r2, r8\n\t"
        "	adds r0, r2, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "_0813F236:\n\t"
        "	movs r1, #0xf\n\t"
        "	strh r1, [r0, #8]\n\t"
        "	b _0813F26C\n\t"
        "	.align 2, 0\n\t"
        "_0813F23C: .4byte gBattleStringsTable\n\t"
        "_0813F240: .4byte gDisplayedStringBattle\n\t"
        "_0813F244: .4byte gTasks\n\t"
        "_0813F248:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813F26C\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813F26C\n\t"
        "	ldr r0, _0813F27C\n\t"
        "	mov r3, r8\n\t"
        "	adds r1, r3, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	movs r0, #5\n\t"
        "_0813F26A:\n\t"
        "	strh r0, [r1, #0x14]\n\t"
        "_0813F26C:\n\t"
        "	add sp, #0x18\n\t"
        "	pop {r3, r4}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_0813F27C: .4byte gTasks\n\t"
        ".syntax divided\n\t"
    );
}

// Kept naked: the 21-state trade variant combines the JP CreateYesNoMenuAtPos
// ABI, DrawTextOnTradeWindow, and direct gBattleStringsTable table accesses.  Its
// US counterpart uses a WindowTemplate and gBattleStringsTable; no matching JP
// C representation has been verified to retain this call and relocation layout.
__attribute__((naked)) void Task_TradeEvolutionScene(u8 taskId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sb\n\t"
        "	mov r6, r8\n\t"
        "	push {r6, r7}\n\t"
        "	sub sp, #0x20\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r7, r0, #0x18\n\t"
        "	ldr r3, _0813F2C0\n\t"
        "	lsls r0, r7, #2\n\t"
        "	adds r0, r0, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r3\n\t"
        "	movs r1, #0x1c\n\t"
        "	ldrsh r2, [r0, r1]\n\t"
        "	movs r1, #0x64\n\t"
        "	muls r2, r1, r2\n\t"
        "	ldr r1, _0813F2C4\n\t"
        "	adds r2, r2, r1\n\t"
        "	mov sb, r2\n\t"
        "	movs r2, #8\n\t"
        "	ldrsh r0, [r0, r2]\n\t"
        "	adds r5, r3, #0\n\t"
        "	cmp r0, #0x14\n\t"
        "	bls _0813F2B4\n\t"
        "	bl _0813FD8C\n\t"
        "_0813F2B4:\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _0813F2C8\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	mov pc, r0\n\t"
        "	.align 2, 0\n\t"
        "_0813F2C0: .4byte gTasks\n\t"
        "_0813F2C4: .4byte gPlayerParty\n\t"
        "_0813F2C8: .4byte _0813F2CC\n\t"
        "_0813F2CC:\n\t"
        "	.4byte _0813F320\n\t"
        "	.4byte _0813F34C\n\t"
        "	.4byte _0813F374\n\t"
        "	.4byte _0813F3A4\n\t"
        "	.4byte _0813F3DC\n\t"
        "	.4byte _0813F448\n\t"
        "	.4byte _0813F488\n\t"
        "	.4byte _0813F4B8\n\t"
        "	.4byte _0813F4F4\n\t"
        "	.4byte _0813F510\n\t"
        "	.4byte _0813F53C\n\t"
        "	.4byte _0813F560\n\t"
        "	.4byte _0813F5A0\n\t"
        "	.4byte _0813F62C\n\t"
        "	.4byte _0813F6E0\n\t"
        "	.4byte _0813F724\n\t"
        "	.4byte _0813F78C\n\t"
        "	.4byte _0813F7C0\n\t"
        "	.4byte _0813F804\n\t"
        "	.4byte _0813F860\n\t"
        "	.4byte _0813F8A0\n\t"
        "_0813F320:\n\t"
        "	ldr r4, _0813F340\n\t"
        "	ldr r1, _0813F344\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl StringExpandPlaceholders\n\t"
        "	movs r0, #0\n\t"
        "	adds r1, r4, #0\n\t"
        "	movs r2, #1\n\t"
        "	bl DrawTextOnTradeWindow\n\t"
        "	ldr r1, _0813F348\n\t"
        "	lsls r0, r7, #2\n\t"
        "	adds r0, r0, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	b _0813F770\n\t"
        "	.align 2, 0\n\t"
        "_0813F340: .4byte gStringVar4\n\t"
        "_0813F344: .4byte gText_PkmnIsEvolving\n\t"
        "_0813F348: .4byte gTasks\n\t"
        "_0813F34C:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F35C\n\t"
        "	bl _0813FD8C\n\t"
        "_0813F35C:\n\t"
        "	ldr r0, _0813F370\n\t"
        "	lsls r4, r7, #2\n\t"
        "	adds r4, r4, r7\n\t"
        "	lsls r4, r4, #3\n\t"
        "	adds r4, r4, r0\n\t"
        "	ldrh r0, [r4, #0xa]\n\t"
        "	movs r1, #0\n\t"
        "	bl PlayCry_Normal\n\t"
        "	b _0813F7AE\n\t"
        "	.align 2, 0\n\t"
        "_0813F370: .4byte gTasks\n\t"
        "_0813F374:\n\t"
        "	bl IsCryFinished\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813F382\n\t"
        "	bl _0813FD8C\n\t"
        "_0813F382:\n\t"
        "	ldr r0, _0813F39C\n\t"
        "	bl m4aSongNumStop\n\t"
        "	movs r0, #0xbc\n\t"
        "	lsls r0, r0, #1\n\t"
        "	bl PlaySE\n\t"
        "	ldr r1, _0813F3A0\n\t"
        "	lsls r0, r7, #2\n\t"
        "	adds r0, r0, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	b _0813F770\n\t"
        "	.align 2, 0\n\t"
        "_0813F39C: .4byte SPECIAL_QuizLadyShowQuizQuestion\n\t"
        "_0813F3A0: .4byte gTasks\n\t"
        "_0813F3A4:\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r5, r0, #0x18\n\t"
        "	cmp r5, #0\n\t"
        "	beq _0813F3B4\n\t"
        "	bl _0813FD8C\n\t"
        "_0813F3B4:\n\t"
        "	ldr r0, _0813F3D4\n\t"
        "	bl PlayBGM\n\t"
        "	ldr r1, _0813F3D8\n\t"
        "	lsls r0, r7, #2\n\t"
        "	adds r0, r0, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r1, [r0, #8]\n\t"
        "	adds r1, #1\n\t"
        "	strh r1, [r0, #8]\n\t"
        "	str r5, [sp]\n\t"
        "	movs r0, #0x1c\n\t"
        "	movs r1, #4\n\t"
        "	b _0813FA90\n\t"
        "	.align 2, 0\n\t"
        "_0813F3D4: .4byte SPECIAL_QuizLadyShowQuizQuestion\n\t"
        "_0813F3D8: .4byte gTasks\n\t"
        "_0813F3DC:\n\t"
        "	ldr r0, _0813F430\n\t"
        "	ldrb r1, [r0, #7]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F3EC\n\t"
        "	bl _0813FD8C\n\t"
        "_0813F3EC:\n\t"
        "	movs r0, #1\n\t"
        "	bl InitMovingBackgroundTask\n\t"
        "	ldr r2, _0813F434\n\t"
        "	ldr r0, _0813F438\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrb r1, [r0]\n\t"
        "	lsls r0, r1, #4\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrb r0, [r0, #5]\n\t"
        "	lsrs r0, r0, #4\n\t"
        "	adds r6, r0, #0\n\t"
        "	adds r6, #0x10\n\t"
        "	adds r0, r6, #0\n\t"
        "	bl LaunchTask_PreEvoSparklesSet1\n\t"
        "	ldr r1, _0813F43C\n\t"
        "	strb r0, [r1, #2]\n\t"
        "	ldr r1, _0813F440\n\t"
        "	lsls r0, r7, #2\n\t"
        "	adds r0, r0, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r1, [r0, #8]\n\t"
        "	adds r1, #1\n\t"
        "	strh r1, [r0, #8]\n\t"
        "	ldr r1, _0813F444\n\t"
        "	movs r0, #0xe\n\t"
        "	bl SetGpuReg\n\t"
        "	bl _0813FD8C\n\t"
        "	.align 2, 0\n\t"
        "_0813F430: .4byte gPaletteFade\n\t"
        "_0813F434: .4byte gSprites\n\t"
        "_0813F438: .4byte sEvoStructPtr\n\t"
        "_0813F43C: .4byte gBattleCommunication\n\t"
        "_0813F440: .4byte gTasks\n\t"
        "_0813F444: .4byte 0x00000603\n\t"
        "_0813F448:\n\t"
        "	ldr r4, _0813F480\n\t"
        "	ldrb r0, [r4, #2]\n\t"
        "	lsls r1, r0, #2\n\t"
        "	adds r1, r1, r0\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r5\n\t"
        "	ldrb r0, [r1, #4]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F45E\n\t"
        "	bl _0813FD8C\n\t"
        "_0813F45E:\n\t"
        "	lsls r0, r7, #2\n\t"
        "	adds r0, r0, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r5\n\t"
        "	ldrh r1, [r0, #8]\n\t"
        "	adds r1, #1\n\t"
        "	strh r1, [r0, #8]\n\t"
        "	ldr r0, _0813F484\n\t"
        "	ldr r1, [r0]\n\t"
        "	movs r0, #1\n\t"
        "	strb r0, [r1, #3]\n\t"
        "	bl LaunchTask_PostEvoSparklesSet1\n\t"
        "	strb r0, [r4, #2]\n\t"
        "	bl _0813FD8C\n\t"
        "	.align 2, 0\n\t"
        "_0813F480: .4byte gBattleCommunication\n\t"
        "_0813F484: .4byte sEvoStructPtr\n\t"
        "_0813F488:\n\t"
        "	ldr r4, _0813F4B0\n\t"
        "	ldrb r0, [r4, #2]\n\t"
        "	lsls r1, r0, #2\n\t"
        "	adds r1, r1, r0\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r5\n\t"
        "	ldrb r0, [r1, #4]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F49E\n\t"
        "	bl _0813FD8C\n\t"
        "_0813F49E:\n\t"
        "	ldr r0, _0813F4B4\n\t"
        "	ldr r1, [r0]\n\t"
        "	ldrb r0, [r1]\n\t"
        "	ldrb r1, [r1, #1]\n\t"
        "	bl sub_0817C260\n\t"
        "	strb r0, [r4, #2]\n\t"
        "	b _0813F768\n\t"
        "	.align 2, 0\n\t"
        "_0813F4B0: .4byte gBattleCommunication\n\t"
        "_0813F4B4: .4byte sEvoStructPtr\n\t"
        "_0813F4B8:\n\t"
        "	ldr r2, _0813F4EC\n\t"
        "	ldr r1, [r2]\n\t"
        "	ldrb r0, [r1, #3]\n\t"
        "	subs r0, #1\n\t"
        "	strb r0, [r1, #3]\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F4CC\n\t"
        "	bl _0813FD8C\n\t"
        "_0813F4CC:\n\t"
        "	ldr r1, [r2]\n\t"
        "	movs r0, #3\n\t"
        "	strb r0, [r1, #3]\n\t"
        "	ldr r0, _0813F4F0\n\t"
        "	ldrb r1, [r0, #2]\n\t"
        "	lsls r0, r1, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r5\n\t"
        "	ldrb r0, [r0, #4]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F4E8\n\t"
        "	bl _0813FD8C\n\t"
        "_0813F4E8:\n\t"
        "	b _0813F768\n\t"
        "	.align 2, 0\n\t"
        "_0813F4EC: .4byte sEvoStructPtr\n\t"
        "_0813F4F0: .4byte gBattleCommunication\n\t"
        "_0813F4F4:\n\t"
        "	bl LaunchTask_PreEvoSparklesSet2\n\t"
        "	ldr r1, _0813F508\n\t"
        "	strb r0, [r1, #2]\n\t"
        "	ldr r1, _0813F50C\n\t"
        "	lsls r0, r7, #2\n\t"
        "	adds r0, r0, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	b _0813F770\n\t"
        "	.align 2, 0\n\t"
        "_0813F508: .4byte gBattleCommunication\n\t"
        "_0813F50C: .4byte gTasks\n\t"
        "_0813F510:\n\t"
        "	ldr r6, _0813F538\n\t"
        "	ldrb r0, [r6, #2]\n\t"
        "	lsls r1, r0, #2\n\t"
        "	adds r1, r1, r0\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r5\n\t"
        "	ldrb r0, [r1, #4]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F526\n\t"
        "	bl _0813FD8C\n\t"
        "_0813F526:\n\t"
        "	lsls r4, r7, #2\n\t"
        "	adds r4, r4, r7\n\t"
        "	lsls r4, r4, #3\n\t"
        "	adds r4, r4, r5\n\t"
        "	ldrh r0, [r4, #0xc]\n\t"
        "	bl LaunchTask_PostEvoSparklesSet2AndFlash_Trade\n\t"
        "	strb r0, [r6, #2]\n\t"
        "	b _0813F7AE\n\t"
        "	.align 2, 0\n\t"
        "_0813F538: .4byte gBattleCommunication\n\t"
        "_0813F53C:\n\t"
        "	ldr r0, _0813F55C\n\t"
        "	ldrb r1, [r0, #2]\n\t"
        "	lsls r0, r1, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r5\n\t"
        "	ldrb r0, [r0, #4]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F552\n\t"
        "	bl _0813FD8C\n\t"
        "_0813F552:\n\t"
        "	movs r0, #0x21\n\t"
        "	bl PlaySE\n\t"
        "	b _0813F768\n\t"
        "	.align 2, 0\n\t"
        "_0813F55C: .4byte gBattleCommunication\n\t"
        "_0813F560:\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813F56E\n\t"
        "	bl _0813FD8C\n\t"
        "_0813F56E:\n\t"
        "	ldr r5, _0813F594\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldrb r0, [r0, #1]\n\t"
        "	ldr r1, _0813F598\n\t"
        "	lsls r4, r7, #2\n\t"
        "	adds r4, r4, r7\n\t"
        "	lsls r4, r4, #3\n\t"
        "	adds r4, r4, r1\n\t"
        "	ldrh r1, [r4, #0xc]\n\t"
        "	bl EvoScene_DoMonAnimation\n\t"
        "	ldr r0, _0813F59C\n\t"
        "	ldr r1, [r5]\n\t"
        "	adds r1, #4\n\t"
        "	movs r2, #0x60\n\t"
        "	bl memcpy\n\t"
        "	b _0813F7AE\n\t"
        "	.align 2, 0\n\t"
        "_0813F594: .4byte sEvoStructPtr\n\t"
        "_0813F598: .4byte gTasks\n\t"
        "_0813F59C: .4byte gPlttBufferUnfaded + 0x40\n\t"
        "_0813F5A0:\n\t"
        "	bl IsCryFinished\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813F5AE\n\t"
        "	bl _0813FD8C\n\t"
        "_0813F5AE:\n\t"
        "	ldr r4, _0813F61C\n\t"
        "	ldr r1, _0813F620\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl StringExpandPlaceholders\n\t"
        "	movs r0, #0\n\t"
        "	adds r1, r4, #0\n\t"
        "	movs r2, #1\n\t"
        "	bl DrawTextOnTradeWindow\n\t"
        "	ldr r0, _0813F624\n\t"
        "	bl PlayFanfare\n\t"
        "	ldr r2, _0813F628\n\t"
        "	lsls r1, r7, #2\n\t"
        "	adds r1, r1, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r4, r1, r2\n\t"
        "	ldrh r0, [r4, #8]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r4, #8]\n\t"
        "	adds r2, r2, r1\n\t"
        "	adds r2, #0xc\n\t"
        "	mov r0, sb\n\t"
        "	movs r1, #0xb\n\t"
        "	bl SetMonData\n\t"
        "	mov r0, sb\n\t"
        "	bl CalculateMonStats\n\t"
        "	ldrh r1, [r4, #0xa]\n\t"
        "	ldrh r2, [r4, #0xc]\n\t"
        "	mov r0, sb\n\t"
        "	bl EvolutionRenameMon\n\t"
        "	ldrh r0, [r4, #0xc]\n\t"
        "	bl SpeciesToNationalPokedexNum\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	movs r1, #2\n\t"
        "	bl GetSetPokedexFlag\n\t"
        "	ldrh r0, [r4, #0xc]\n\t"
        "	bl SpeciesToNationalPokedexNum\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	movs r1, #3\n\t"
        "	bl GetSetPokedexFlag\n\t"
        "	movs r0, #0xe\n\t"
        "	bl IncrementGameStat\n\t"
        "	b _0813FD8C\n\t"
        "	.align 2, 0\n\t"
        "_0813F61C: .4byte gStringVar4\n\t"
        "_0813F620: .4byte gText_CongratsPkmnEvolved\n\t"
        "_0813F624: .4byte 0x173\n\t"
        "_0813F628: .4byte gTasks\n\t"
        "_0813F62C:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F63A\n\t"
        "	b _0813FD8C\n\t"
        "_0813F63A:\n\t"
        "	bl IsFanfareTaskInactive\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #1\n\t"
        "	beq _0813F648\n\t"
        "	b _0813FD8C\n\t"
        "_0813F648:\n\t"
        "	ldr r1, _0813F698\n\t"
        "	lsls r4, r7, #2\n\t"
        "	adds r0, r4, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r5, r0, r1\n\t"
        "	ldrb r1, [r5, #0x10]\n\t"
        "	mov r0, sb\n\t"
        "	bl MonTryLearningNewMove\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r6, r0, #0x10\n\t"
        "	mov r8, r4\n\t"
        "	cmp r6, #0\n\t"
        "	beq _0813F6B8\n\t"
        "	movs r0, #0x1a\n\t"
        "	ldrsh r2, [r5, r0]\n\t"
        "	cmp r2, #0\n\t"
        "	bne _0813F6B8\n\t"
        "	ldrh r1, [r5, #0xe]\n\t"
        "	movs r0, #0x80\n\t"
        "	orrs r0, r1\n\t"
        "	strh r0, [r5, #0xe]\n\t"
        "	strh r2, [r5, #0x10]\n\t"
        "	strh r2, [r5, #0x14]\n\t"
        "	mov r0, sb\n\t"
        "	movs r1, #2\n\t"
        "	add r2, sp, #0xc\n\t"
        "	bl GetMonData3\n\t"
        "	ldr r0, _0813F69C\n\t"
        "	add r1, sp, #0xc\n\t"
        "	bl StringCopy_Nickname\n\t"
        "	ldr r0, _0813F6A0\n\t"
        "	cmp r6, r0\n\t"
        "	bne _0813F6A4\n\t"
        "	movs r0, #0x14\n\t"
        "	strh r0, [r5, #8]\n\t"
        "	b _0813FD8C\n\t"
        "	.align 2, 0\n\t"
        "_0813F698: .4byte gTasks\n\t"
        "_0813F69C: .4byte gBattleTextBuff1\n\t"
        "_0813F6A0: .4byte 0x0000FFFF\n\t"
        "_0813F6A4:\n\t"
        "	ldr r0, _0813F6B4\n\t"
        "	cmp r6, r0\n\t"
        "	bne _0813F6AC\n\t"
        "	b _0813FD8C\n\t"
        "_0813F6AC:\n\t"
        "	movs r0, #0x12\n\t"
        "	strh r0, [r5, #8]\n\t"
        "	b _0813FD8C\n\t"
        "	.align 2, 0\n\t"
        "_0813F6B4: .4byte 0x0000FFFE\n\t"
        "_0813F6B8:\n\t"
        "	ldr r0, _0813F6D4\n\t"
        "	bl PlayBGM\n\t"
        "	ldr r1, _0813F6D8\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #1\n\t"
        "	bl DrawTextOnTradeWindow\n\t"
        "	ldr r0, _0813F6DC\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	b _0813F848\n\t"
        "	.align 2, 0\n\t"
        "_0813F6D4: .4byte SPECIAL_QuizLadyShowQuizQuestion\n\t"
        "_0813F6D8: .4byte gText_CommunicationStandby5\n\t"
        "_0813F6DC: .4byte gTasks\n\t"
        "_0813F6E0:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r5, r0, #0x10\n\t"
        "	cmp r5, #0\n\t"
        "	beq _0813F6F0\n\t"
        "	b _0813FD8C\n\t"
        "_0813F6F0:\n\t"
        "	adds r0, r7, #0\n\t"
        "	bl DestroyTask\n\t"
        "	ldr r4, _0813F718\n\t"
        "	ldr r0, [r4]\n\t"
        "	bl Free\n\t"
        "	str r5, [r4]\n\t"
        "	ldr r2, _0813F71C\n\t"
        "	ldrb r1, [r2]\n\t"
        "	movs r0, #3\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	ands r0, r1\n\t"
        "	strb r0, [r2]\n\t"
        "	ldr r0, _0813F720\n\t"
        "	ldr r0, [r0]\n\t"
        "	bl SetMainCallback2\n\t"
        "	b _0813FD8C\n\t"
        "	.align 2, 0\n\t"
        "_0813F718: .4byte sEvoStructPtr\n\t"
        "_0813F71C: .4byte gTextFlags\n\t"
        "_0813F720: .4byte gCB2_AfterEvolution\n\t"
        "_0813F724:\n\t"
        "	ldr r0, _0813F778\n\t"
        "	ldrb r1, [r0, #2]\n\t"
        "	lsls r0, r1, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r5\n\t"
        "	ldrb r0, [r0, #4]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F738\n\t"
        "	b _0813FD8C\n\t"
        "_0813F738:\n\t"
        "	bl m4aMPlayAllStop\n\t"
        "	ldr r2, _0813F77C\n\t"
        "	ldr r0, _0813F780\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrb r1, [r0]\n\t"
        "	lsls r0, r1, #4\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrb r1, [r0, #5]\n\t"
        "	lsrs r1, r1, #4\n\t"
        "	adds r1, #0x10\n\t"
        "	movs r0, #1\n\t"
        "	lsls r0, r1\n\t"
        "	ldr r1, _0813F784\n\t"
        "	orrs r0, r1\n\t"
        "	ldr r1, _0813F788\n\t"
        "	str r1, [sp]\n\t"
        "	movs r1, #0\n\t"
        "	movs r2, #0x10\n\t"
        "	movs r3, #0\n\t"
        "	bl BeginNormalPaletteFade\n\t"
        "_0813F768:\n\t"
        "	lsls r0, r7, #2\n\t"
        "	adds r0, r0, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r5\n\t"
        "_0813F770:\n\t"
        "	ldrh r1, [r0, #8]\n\t"
        "	adds r1, #1\n\t"
        "	strh r1, [r0, #8]\n\t"
        "	b _0813FD8C\n\t"
        "	.align 2, 0\n\t"
        "_0813F778: .4byte gBattleCommunication\n\t"
        "_0813F77C: .4byte gSprites\n\t"
        "_0813F780: .4byte sEvoStructPtr\n\t"
        "_0813F784: .4byte 0x0004001C\n\t"
        "_0813F788: .4byte 0x00007FFF\n\t"
        "_0813F78C:\n\t"
        "	ldr r0, _0813F7B8\n\t"
        "	ldrb r1, [r0, #7]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F79A\n\t"
        "	b _0813FD8C\n\t"
        "_0813F79A:\n\t"
        "	ldr r0, _0813F7BC\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r4, r7, #2\n\t"
        "	adds r4, r4, r7\n\t"
        "	lsls r4, r4, #3\n\t"
        "	adds r4, r4, r5\n\t"
        "	ldrh r1, [r4, #0xa]\n\t"
        "	bl EvoScene_DoMonAnimation\n\t"
        "_0813F7AE:\n\t"
        "	ldrh r0, [r4, #8]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r4, #8]\n\t"
        "	b _0813FD8C\n\t"
        "	.align 2, 0\n\t"
        "_0813F7B8: .4byte gPaletteFade\n\t"
        "_0813F7BC: .4byte sEvoStructPtr\n\t"
        "_0813F7C0:\n\t"
        "	ldr r0, _0813F7F4\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrb r0, [r0]\n\t"
        "	bl EvoScene_IsMonAnimFinished\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813F7D0\n\t"
        "	b _0813FD8C\n\t"
        "_0813F7D0:\n\t"
        "	ldr r4, _0813F7F8\n\t"
        "	ldr r1, _0813F7FC\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl StringExpandPlaceholders\n\t"
        "	movs r0, #0\n\t"
        "	adds r1, r4, #0\n\t"
        "	movs r2, #1\n\t"
        "	bl DrawTextOnTradeWindow\n\t"
        "	ldr r1, _0813F800\n\t"
        "	lsls r0, r7, #2\n\t"
        "	adds r0, r0, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #1\n\t"
        "	strh r1, [r0, #0x1a]\n\t"
        "	b _0813FD54\n\t"
        "	.align 2, 0\n\t"
        "_0813F7F4: .4byte sEvoStructPtr\n\t"
        "_0813F7F8: .4byte gStringVar4\n\t"
        "_0813F7FC: .4byte gText_EllipsisQuestionMark\n\t"
        "_0813F800: .4byte gTasks\n\t"
        "_0813F804:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F812\n\t"
        "	b _0813FD8C\n\t"
        "_0813F812:\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F81E\n\t"
        "	b _0813FD8C\n\t"
        "_0813F81E:\n\t"
        "	bl BufferMoveToLearnIntoBattleTextBuff2\n\t"
        "	ldr r0, _0813F850\n\t"
        "	bl PlayFanfare\n\t"
        "	ldr r0, _0813F854\n\t"
        "	ldr r0, [r0, #0xc]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r1, _0813F858\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #1\n\t"
        "	bl DrawTextOnTradeWindow\n\t"
        "	ldr r0, _0813F85C\n\t"
        "	lsls r1, r7, #2\n\t"
        "	adds r1, r1, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	movs r0, #0x40\n\t"
        "	strh r0, [r1, #0x10]\n\t"
        "_0813F848:\n\t"
        "	ldrh r0, [r1, #8]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r1, #8]\n\t"
        "	b _0813FD8C\n\t"
        "	.align 2, 0\n\t"
        "_0813F850: .4byte SPECIAL_BufferFavorLadyPlayerName\n\t"
        "_0813F854: .4byte gBattleStringsTable\n\t"
        "_0813F858: .4byte gDisplayedStringBattle\n\t"
        "_0813F85C: .4byte gTasks\n\t"
        "_0813F860:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F86E\n\t"
        "	b _0813FD8C\n\t"
        "_0813F86E:\n\t"
        "	bl IsFanfareTaskInactive\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #1\n\t"
        "	beq _0813F87C\n\t"
        "	b _0813FD8C\n\t"
        "_0813F87C:\n\t"
        "	ldr r0, _0813F89C\n\t"
        "	lsls r1, r7, #2\n\t"
        "	adds r1, r1, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1, #0x10]\n\t"
        "	subs r0, #1\n\t"
        "	strh r0, [r1, #0x10]\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F894\n\t"
        "	b _0813FD8C\n\t"
        "_0813F894:\n\t"
        "	movs r0, #0xd\n\t"
        "	strh r0, [r1, #8]\n\t"
        "	b _0813FD8C\n\t"
        "	.align 2, 0\n\t"
        "_0813F89C: .4byte gTasks\n\t"
        "_0813F8A0:\n\t"
        "	lsls r1, r7, #2\n\t"
        "	adds r0, r1, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r5\n\t"
        "	movs r2, #0x14\n\t"
        "	ldrsh r0, [r0, r2]\n\t"
        "	mov r8, r1\n\t"
        "	cmp r0, #0xb\n\t"
        "	bls _0813F8B4\n\t"
        "	b _0813FD8C\n\t"
        "_0813F8B4:\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _0813F8C0\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	mov pc, r0\n\t"
        "	.align 2, 0\n\t"
        "_0813F8C0: .4byte _0813F8C4\n\t"
        "_0813F8C4:\n\t"
        "	.4byte _0813F8F4\n\t"
        "	.4byte _0813F940\n\t"
        "	.4byte _0813F988\n\t"
        "	.4byte _0813F9C8\n\t"
        "	.4byte _0813FA34\n\t"
        "	.4byte _0813FAEC\n\t"
        "	.4byte _0813FB70\n\t"
        "	.4byte _0813FC6C\n\t"
        "	.4byte _0813FCB4\n\t"
        "	.4byte _0813FD00\n\t"
        "	.4byte _0813FD38\n\t"
        "	.4byte _0813FD68\n\t"
        "_0813F8F4:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F902\n\t"
        "	b _0813FD8C\n\t"
        "_0813F902:\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F90E\n\t"
        "	b _0813FD8C\n\t"
        "_0813F90E:\n\t"
        "	bl BufferMoveToLearnIntoBattleTextBuff2\n\t"
        "	ldr r0, _0813F934\n\t"
        "	ldr r0, [r0, #0x10]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r1, _0813F938\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #1\n\t"
        "	bl DrawTextOnTradeWindow\n\t"
        "	ldr r0, _0813F93C\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1, #0x14]\n\t"
        "	adds r0, #1\n\t"
        "	b _0813FD8A\n\t"
        "	.align 2, 0\n\t"
        "_0813F934: .4byte gBattleStringsTable\n\t"
        "_0813F938: .4byte gDisplayedStringBattle\n\t"
        "_0813F93C: .4byte gTasks\n\t"
        "_0813F940:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F94E\n\t"
        "	b _0813FD8C\n\t"
        "_0813F94E:\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F95A\n\t"
        "	b _0813FD8C\n\t"
        "_0813F95A:\n\t"
        "	ldr r0, _0813F97C\n\t"
        "	ldr r0, [r0, #0x14]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r1, _0813F980\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #1\n\t"
        "	bl DrawTextOnTradeWindow\n\t"
        "	ldr r0, _0813F984\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1, #0x14]\n\t"
        "	adds r0, #1\n\t"
        "	b _0813FD8A\n\t"
        "	.align 2, 0\n\t"
        "_0813F97C: .4byte gBattleStringsTable\n\t"
        "_0813F980: .4byte gDisplayedStringBattle\n\t"
        "_0813F984: .4byte gTasks\n\t"
        "_0813F988:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813F9C8\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813F9C8\n\t"
        "	ldr r0, _0813FA20\n\t"
        "	ldr r0, [r0, #0x18]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r1, _0813FA24\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #1\n\t"
        "	bl DrawTextOnTradeWindow\n\t"
        "	ldr r0, _0813FA28\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	movs r0, #5\n\t"
        "	strh r0, [r1, #0x16]\n\t"
        "	movs r0, #9\n\t"
        "	strh r0, [r1, #0x18]\n\t"
        "	ldrh r0, [r1, #0x14]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r1, #0x14]\n\t"
        "_0813F9C8:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813F9D6\n\t"
        "	b _0813FD8C\n\t"
        "_0813F9D6:\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r4, r0, #0x18\n\t"
        "	cmp r4, #0\n\t"
        "	beq _0813F9E4\n\t"
        "	b _0813FD8C\n\t"
        "_0813F9E4:\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #0xa8\n\t"
        "	movs r2, #0xe0\n\t"
        "	bl LoadUserWindowBorderGfx\n\t"
        "	ldr r0, _0813FA2C\n\t"
        "	movs r1, #0xa8\n\t"
        "	str r1, [sp]\n\t"
        "	movs r1, #0xe\n\t"
        "	str r1, [sp, #4]\n\t"
        "	str r4, [sp, #8]\n\t"
        "	movs r1, #1\n\t"
        "	movs r2, #2\n\t"
        "	movs r3, #2\n\t"
        "	bl CreateYesNoMenuAtPos\n\t"
        "	ldr r3, _0813FA30\n\t"
        "	strb r4, [r3, #1]\n\t"
        "	ldr r0, _0813FA28\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1, #0x14]\n\t"
        "	adds r0, #1\n\t"
        "	movs r2, #0\n\t"
        "	strh r0, [r1, #0x14]\n\t"
        "	strb r2, [r3, #1]\n\t"
        "	b _0813FD8C\n\t"
        "	.align 2, 0\n\t"
        "_0813FA20: .4byte gBattleStringsTable\n\t"
        "_0813FA24: .4byte gDisplayedStringBattle\n\t"
        "_0813FA28: .4byte gTasks\n\t"
        "_0813FA2C: .4byte gTradeEvolutionSceneYesNoWindowTemplate\n\t"
        "_0813FA30: .4byte gBattleCommunication\n\t"
        "_0813FA34:\n\t"
        "	bl Menu_ProcessInputNoWrapClearOnChoose\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	asrs r6, r0, #0x18\n\t"
        "	cmp r6, #0\n\t"
        "	beq _0813FA54\n\t"
        "	cmp r6, #0\n\t"
        "	bgt _0813FA4E\n\t"
        "	movs r0, #1\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	cmp r6, r0\n\t"
        "	beq _0813FAAC\n\t"
        "	b _0813FD8C\n\t"
        "_0813FA4E:\n\t"
        "	cmp r6, #1\n\t"
        "	beq _0813FAAC\n\t"
        "	b _0813FD8C\n\t"
        "_0813FA54:\n\t"
        "	ldr r0, _0813FA9C\n\t"
        "	strb r6, [r0, #1]\n\t"
        "	ldr r0, _0813FAA0\n\t"
        "	movs r1, #0x92\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r1, _0813FAA4\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #1\n\t"
        "	bl DrawTextOnTradeWindow\n\t"
        "	ldr r1, _0813FAA8\n\t"
        "	mov r2, r8\n\t"
        "	adds r0, r2, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r1, [r0, #0x16]\n\t"
        "	strh r1, [r0, #0x14]\n\t"
        "	lsls r1, r1, #0x10\n\t"
        "	asrs r1, r1, #0x10\n\t"
        "	cmp r1, #5\n\t"
        "	beq _0813FA88\n\t"
        "	b _0813FD8C\n\t"
        "_0813FA88:\n\t"
        "	movs r0, #1\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	str r6, [sp]\n\t"
        "	movs r1, #0\n\t"
        "_0813FA90:\n\t"
        "	movs r2, #0\n\t"
        "	movs r3, #0x10\n\t"
        "	bl BeginNormalPaletteFade\n\t"
        "	b _0813FD8C\n\t"
        "	.align 2, 0\n\t"
        "_0813FA9C: .4byte gBattleCommunication\n\t"
        "_0813FAA0: .4byte gBattleStringsTable\n\t"
        "_0813FAA4: .4byte gDisplayedStringBattle\n\t"
        "_0813FAA8: .4byte gTasks\n\t"
        "_0813FAAC:\n\t"
        "	ldr r1, _0813FADC\n\t"
        "	movs r0, #1\n\t"
        "	strb r0, [r1, #1]\n\t"
        "	ldr r0, _0813FAE0\n\t"
        "	movs r1, #0x92\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r1, _0813FAE4\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #1\n\t"
        "	bl DrawTextOnTradeWindow\n\t"
        "	ldr r1, _0813FAE8\n\t"
        "	mov r2, r8\n\t"
        "	adds r0, r2, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r1, [r0, #0x18]\n\t"
        "	strh r1, [r0, #0x14]\n\t"
        "	b _0813FD8C\n\t"
        "	.align 2, 0\n\t"
        "_0813FADC: .4byte gBattleCommunication\n\t"
        "_0813FAE0: .4byte gBattleStringsTable\n\t"
        "_0813FAE4: .4byte gDisplayedStringBattle\n\t"
        "_0813FAE8: .4byte gTasks\n\t"
        "_0813FAEC:\n\t"
        "	ldr r0, _0813FB54\n\t"
        "	ldrb r1, [r0, #7]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813FAFA\n\t"
        "	b _0813FD8C\n\t"
        "_0813FAFA:\n\t"
        "	ldr r0, _0813FB58\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813FB06\n\t"
        "	bl DestroyWirelessStatusIndicatorSprite\n\t"
        "_0813FB06:\n\t"
        "	movs r0, #3\n\t"
        "	bl GetBgTilemapBuffer\n\t"
        "	bl Free\n\t"
        "	movs r0, #1\n\t"
        "	bl GetBgTilemapBuffer\n\t"
        "	bl Free\n\t"
        "	movs r0, #0\n\t"
        "	bl GetBgTilemapBuffer\n\t"
        "	bl Free\n\t"
        "	bl FreeAllWindowBuffers\n\t"
        "	ldr r0, _0813FB5C\n\t"
        "	ldr r1, _0813FB60\n\t"
        "	mov r2, r8\n\t"
        "	adds r5, r2, r7\n\t"
        "	lsls r5, r5, #3\n\t"
        "	adds r5, r5, r1\n\t"
        "	ldrb r1, [r5, #0x1c]\n\t"
        "	ldr r2, _0813FB64\n\t"
        "	ldrb r2, [r2]\n\t"
        "	subs r2, #1\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	lsrs r2, r2, #0x18\n\t"
        "	ldr r3, _0813FB68\n\t"
        "	ldr r4, _0813FB6C\n\t"
        "	ldrh r4, [r4]\n\t"
        "	str r4, [sp]\n\t"
        "	bl ShowSelectMovePokemonSummaryScreen\n\t"
        "	ldrh r0, [r5, #0x14]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r5, #0x14]\n\t"
        "	b _0813FD8C\n\t"
        "	.align 2, 0\n\t"
        "_0813FB54: .4byte gPaletteFade\n\t"
        "_0813FB58: .4byte gWirelessCommType\n\t"
        "_0813FB5C: .4byte gPlayerParty\n\t"
        "_0813FB60: .4byte gTasks\n\t"
        "_0813FB64: .4byte gPlayerPartyCount\n\t"
        "_0813FB68: .4byte CB2_TradeEvolutionSceneLoadGraphics + 1\n\t"
        "_0813FB6C: .4byte gMoveToLearn\n\t"
        "_0813FB70:\n\t"
        "	ldr r0, _0813FBA4\n\t"
        "	ldrb r1, [r0, #7]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813FB7E\n\t"
        "	b _0813FD8C\n\t"
        "_0813FB7E:\n\t"
        "	ldr r0, _0813FBA8\n\t"
        "	ldr r1, [r0, #4]\n\t"
        "	ldr r0, _0813FBAC\n\t"
        "	cmp r1, r0\n\t"
        "	beq _0813FB8A\n\t"
        "	b _0813FD8C\n\t"
        "_0813FB8A:\n\t"
        "	bl GetMoveSlotToReplace\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r6, r0, #0x18\n\t"
        "	cmp r6, #4\n\t"
        "	bne _0813FBB4\n\t"
        "	ldr r0, _0813FBB0\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	movs r0, #9\n\t"
        "	b _0813FD8A\n\t"
        "	.align 2, 0\n\t"
        "_0813FBA4: .4byte gPaletteFade\n\t"
        "_0813FBA8: .4byte gMain\n\t"
        "_0813FBAC: .4byte CB2_TradeEvolutionSceneUpdate + 1\n\t"
        "_0813FBB0: .4byte gTasks\n\t"
        "_0813FBB4:\n\t"
        "	adds r1, r6, #0\n\t"
        "	adds r1, #0xd\n\t"
        "	mov r0, sb\n\t"
        "	bl GetMonData3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r4, r0, #0x10\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl IsHMMove2\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813FC04\n\t"
        "	ldr r0, _0813FBF4\n\t"
        "	ldr r1, _0813FBF8\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r1, _0813FBFC\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #1\n\t"
        "	bl DrawTextOnTradeWindow\n\t"
        "	ldr r1, _0813FC00\n\t"
        "	mov r2, r8\n\t"
        "	adds r0, r2, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #0xb\n\t"
        "	strh r1, [r0, #0x14]\n\t"
        "	b _0813FD8C\n\t"
        "	.align 2, 0\n\t"
        "_0813FBF4: .4byte gBattleStringsTable\n\t"
        "_0813FBF8: .4byte 0x000004CC\n\t"
        "_0813FBFC: .4byte gDisplayedStringBattle\n\t"
        "_0813FC00: .4byte gTasks\n\t"
        "_0813FC04:\n\t"
        "	ldr r1, _0813FC58\n\t"
        "	movs r0, #0xfd\n\t"
        "	strb r0, [r1]\n\t"
        "	movs r0, #2\n\t"
        "	strb r0, [r1, #1]\n\t"
        "	strb r4, [r1, #2]\n\t"
        "	lsrs r0, r4, #8\n\t"
        "	strb r0, [r1, #3]\n\t"
        "	movs r0, #0xff\n\t"
        "	strb r0, [r1, #4]\n\t"
        "	lsls r4, r6, #0x18\n\t"
        "	lsrs r4, r4, #0x18\n\t"
        "	mov r0, sb\n\t"
        "	adds r1, r4, #0\n\t"
        "	bl RemoveMonPPBonus\n\t"
        "	ldr r0, _0813FC5C\n\t"
        "	ldrh r1, [r0]\n\t"
        "	mov r0, sb\n\t"
        "	adds r2, r4, #0\n\t"
        "	bl SetMonMoveSlot\n\t"
        "	ldr r0, _0813FC60\n\t"
        "	movs r1, #0xcf\n\t"
        "	lsls r1, r1, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r1, _0813FC64\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #1\n\t"
        "	bl DrawTextOnTradeWindow\n\t"
        "	ldr r0, _0813FC68\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1, #0x14]\n\t"
        "	adds r0, #1\n\t"
        "	b _0813FD8A\n\t"
        "	.align 2, 0\n\t"
        "_0813FC58: .4byte gBattleTextBuff2\n\t"
        "_0813FC5C: .4byte gMoveToLearn\n\t"
        "_0813FC60: .4byte gBattleStringsTable\n\t"
        "_0813FC64: .4byte gDisplayedStringBattle\n\t"
        "_0813FC68: .4byte gTasks\n\t"
        "_0813FC6C:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813FC7A\n\t"
        "	b _0813FD8C\n\t"
        "_0813FC7A:\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _0813FC86\n\t"
        "	b _0813FD8C\n\t"
        "_0813FC86:\n\t"
        "	ldr r0, _0813FCA8\n\t"
        "	ldr r0, [r0, #0x1c]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r1, _0813FCAC\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #1\n\t"
        "	bl DrawTextOnTradeWindow\n\t"
        "	ldr r0, _0813FCB0\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1, #0x14]\n\t"
        "	adds r0, #1\n\t"
        "	b _0813FD8A\n\t"
        "	.align 2, 0\n\t"
        "_0813FCA8: .4byte gBattleStringsTable\n\t"
        "_0813FCAC: .4byte gDisplayedStringBattle\n\t"
        "_0813FCB0: .4byte gTasks\n\t"
        "_0813FCB4:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813FD8C\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813FD8C\n\t"
        "	ldr r0, _0813FCF4\n\t"
        "	movs r1, #0xd0\n\t"
        "	lsls r1, r1, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r1, _0813FCF8\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #1\n\t"
        "	bl DrawTextOnTradeWindow\n\t"
        "	ldr r1, _0813FCFC\n\t"
        "	mov r2, r8\n\t"
        "	adds r0, r2, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #0x12\n\t"
        "	strh r1, [r0, #8]\n\t"
        "	b _0813FD8C\n\t"
        "	.align 2, 0\n\t"
        "_0813FCF4: .4byte gBattleStringsTable\n\t"
        "_0813FCF8: .4byte gDisplayedStringBattle\n\t"
        "_0813FCFC: .4byte gTasks\n\t"
        "_0813FD00:\n\t"
        "	ldr r0, _0813FD2C\n\t"
        "	ldr r0, [r0, #0x20]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r1, _0813FD30\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #1\n\t"
        "	bl DrawTextOnTradeWindow\n\t"
        "	ldr r1, _0813FD34\n\t"
        "	mov r2, r8\n\t"
        "	adds r0, r2, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r2, #0\n\t"
        "	movs r1, #0xa\n\t"
        "	strh r1, [r0, #0x16]\n\t"
        "	strh r2, [r0, #0x18]\n\t"
        "	movs r1, #3\n\t"
        "	strh r1, [r0, #0x14]\n\t"
        "	b _0813FD8C\n\t"
        "	.align 2, 0\n\t"
        "_0813FD2C: .4byte gBattleStringsTable\n\t"
        "_0813FD30: .4byte gDisplayedStringBattle\n\t"
        "_0813FD34: .4byte gTasks\n\t"
        "_0813FD38:\n\t"
        "	ldr r0, _0813FD5C\n\t"
        "	ldr r0, [r0, #0x24]\n\t"
        "	bl BattleStringExpandPlaceholdersToDisplayedString\n\t"
        "	ldr r1, _0813FD60\n\t"
        "	movs r0, #0\n\t"
        "	movs r2, #1\n\t"
        "	bl DrawTextOnTradeWindow\n\t"
        "	ldr r1, _0813FD64\n\t"
        "	mov r2, r8\n\t"
        "	adds r0, r2, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "_0813FD54:\n\t"
        "	movs r1, #0xd\n\t"
        "	strh r1, [r0, #8]\n\t"
        "	b _0813FD8C\n\t"
        "	.align 2, 0\n\t"
        "_0813FD5C: .4byte gBattleStringsTable\n\t"
        "_0813FD60: .4byte gDisplayedStringBattle\n\t"
        "_0813FD64: .4byte gTasks\n\t"
        "_0813FD68:\n\t"
        "	movs r0, #0\n\t"
        "	bl IsTextPrinterActive\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813FD8C\n\t"
        "	bl IsSEPlaying\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0813FD8C\n\t"
        "	ldr r0, _0813FD9C\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	movs r0, #5\n\t"
        "_0813FD8A:\n\t"
        "	strh r0, [r1, #0x14]\n\t"
        "_0813FD8C:\n\t"
        "	add sp, #0x20\n\t"
        "	pop {r3, r4}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_0813FD9C: .4byte gTasks\n\t"
        ".syntax divided\n\t"
    );
}

void EvoDummyFunc(void) {}
void VBlankCB_EvolutionScene(void)
{
    SetGpuReg(REG_OFFSET_BG0HOFS, gBattle_BG0_X);
    SetGpuReg(REG_OFFSET_BG0VOFS, gBattle_BG0_Y);
    SetGpuReg(REG_OFFSET_BG1HOFS, gBattle_BG1_X);
    SetGpuReg(REG_OFFSET_BG1VOFS, gBattle_BG1_Y);
    SetGpuReg(REG_OFFSET_BG2HOFS, gBattle_BG2_X);
    SetGpuReg(REG_OFFSET_BG2VOFS, gBattle_BG2_Y);
    SetGpuReg(REG_OFFSET_BG3HOFS, gBattle_BG3_X);
    SetGpuReg(REG_OFFSET_BG3VOFS, gBattle_BG3_Y);

    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    ScanlineEffect_InitHBlankDmaTransfer();
}

void VBlankCB_TradeEvolutionScene(void)
{
    SetGpuReg(REG_OFFSET_BG0HOFS, gBattle_BG0_X);
    SetGpuReg(REG_OFFSET_BG0VOFS, gBattle_BG0_Y);
    SetGpuReg(REG_OFFSET_BG1HOFS, gBattle_BG1_X);
    SetGpuReg(REG_OFFSET_BG1VOFS, gBattle_BG1_Y);
    SetGpuReg(REG_OFFSET_BG2HOFS, gBattle_BG2_X);
    SetGpuReg(REG_OFFSET_BG2VOFS, gBattle_BG2_Y);
    SetGpuReg(REG_OFFSET_BG3HOFS, gBattle_BG3_X);
    SetGpuReg(REG_OFFSET_BG3VOFS, gBattle_BG3_Y);

    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    ScanlineEffect_InitHBlankDmaTransfer();
}

// Kept naked: using the externally owned JP palette-control bytes makes agbcc
// fold row offsets into relocations, unlike the original in-object
// base-plus-offset sequence.
__attribute__((naked)) void sub_0813FEB4(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r6, r0, #0x18\n\t"
        "	lsls r0, r6, #2\n\t"
        "	adds r0, r0, r6\n\t"
        "	lsls r0, r0, #3\n\t"
        "	ldr r1, _0813FF34\n\t"
        "	adds r4, r0, r1\n\t"
        "	movs r0, #0xc\n\t"
        "	ldrsh r5, [r4, r0]\n\t"
        "	cmp r5, #0\n\t"
        "	bne _0813FF62\n\t"
        "	ldrh r0, [r4, #0xa]\n\t"
        "	adds r1, r0, #1\n\t"
        "	strh r1, [r4, #0xa]\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	asrs r0, r0, #0x10\n\t"
        "	cmp r0, #0x13\n\t"
        "	ble _0813FF62\n\t"
        "	ldrh r1, [r4]\n\t"
        "	adds r0, r1, #1\n\t"
        "	strh r0, [r4]\n\t"
        "	lsls r1, r1, #0x10\n\t"
        "	asrs r1, r1, #0x10\n\t"
        "	ldr r3, _0813FF38\n\t"
        "	movs r2, #4\n\t"
        "	ldrsh r0, [r4, r2]\n\t"
        "	lsls r2, r0, #2\n\t"
        "	adds r0, r3, #3\n\t"
        "	adds r0, r2, r0\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r1, r0\n\t"
        "	ble _0813FF54\n\t"
        "	adds r0, r3, #1\n\t"
        "	adds r0, r2, r0\n\t"
        "	ldrb r0, [r0]\n\t"
        "	movs r2, #2\n\t"
        "	ldrsh r1, [r4, r2]\n\t"
        "	cmp r0, r1\n\t"
        "	bne _0813FF3C\n\t"
        "	ldrh r0, [r4, #6]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r4, #6]\n\t"
        "	movs r0, #6\n\t"
        "	ldrsh r2, [r4, r0]\n\t"
        "	movs r1, #4\n\t"
        "	ldrsh r0, [r4, r1]\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r1, r3, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r2, r0\n\t"
        "	bne _0813FF26\n\t"
        "	strh r5, [r4, #6]\n\t"
        "	ldrh r0, [r4, #4]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r4, #4]\n\t"
        "_0813FF26:\n\t"
        "	movs r2, #4\n\t"
        "	ldrsh r0, [r4, r2]\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r3\n\t"
        "	ldrb r0, [r0]\n\t"
        "	b _0813FF52\n\t"
        "	.align 2, 0\n\t"
        "_0813FF34: .4byte gTasks + 0x8\n\t"
        "_0813FF38: .4byte sBgAnim_PaletteControl\n\t"
        "_0813FF3C:\n\t"
        "	ldr r0, _0813FF68\n\t"
        "	lsls r1, r1, #5\n\t"
        "	ldr r0, [r0]\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #0xa0\n\t"
        "	movs r2, #0x20\n\t"
        "	bl LoadPalette\n\t"
        "	strh r5, [r4]\n\t"
        "	ldrh r0, [r4, #2]\n\t"
        "	adds r0, #1\n\t"
        "_0813FF52:\n\t"
        "	strh r0, [r4, #2]\n\t"
        "_0813FF54:\n\t"
        "	movs r1, #4\n\t"
        "	ldrsh r0, [r4, r1]\n\t"
        "	cmp r0, #4\n\t"
        "	bne _0813FF62\n\t"
        "	adds r0, r6, #0\n\t"
        "	bl DestroyTask\n\t"
        "_0813FF62:\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_0813FF68: .4byte sBgAnimPal\n\t"
        ".syntax divided\n\t"
    );
}
void sub_0813FF6C(bool8 isLink)
{
    u8 taskId = CreateTask((TaskFunc)sub_0813FFB0, 7);

    if (!isLink)
        gTasks[taskId].data[2] = FALSE;
    else
        gTasks[taskId].data[2] = TRUE;
}

void sub_0813FFB0(u8 taskId)
{
    u16 *outer_X;
    u16 *outer_Y;
    u16 *inner_X = &gBattle_BG1_X;
    u16 *inner_Y = &gBattle_BG1_Y;

    if (!gTasks[taskId].data[2])
    {
        outer_X = &gBattle_BG2_X;
        outer_Y = &gBattle_BG2_Y;
    }
    else
    {
        outer_X = &gBattle_BG3_X;
        outer_Y = &gBattle_BG3_Y;
    }

    gTasks[taskId].data[0] = (gTasks[taskId].data[0] + 5) & 0xFF;
    gTasks[taskId].data[1] = (gTasks[taskId].data[0] + 0x80) & 0xFF;

    *inner_X = Cos(gTasks[taskId].data[0], 4) + 8;
    *inner_Y = Sin(gTasks[taskId].data[0], 4) + 16;
    *outer_X = Cos(gTasks[taskId].data[1], 4) + 8;
    *outer_Y = Sin(gTasks[taskId].data[1], 4) + 16;

    if (!FuncIsActiveTask((TaskFunc)sub_0813FEB4))
    {
        DestroyTask(taskId);
        *inner_X = 0;
        *inner_Y = 0;
        *outer_X = 256;
        *outer_Y = 0;
    }
}

void InitMovingBgValues(u16 *palette)
{
    s32 i;
    s32 j;

    for (i = 0; i < 50; i++)
    {
        for (j = 0; j < 16; j++)
            palette[i * 16 + j] = sBgAnim_Pal[sBgAnim_PalIndexes[i][j]];
    }
}

void InitMovingBackgroundTask(bool8 isLink)
{
    u8 innerBgId;
    u8 outerBgId;

    sBgAnimPal = AllocZeroed(0x640);
    InitMovingBgValues(sBgAnimPal);

    if (!isLink)
    {
        innerBgId = 1;
        outerBgId = 2;
    }
    else
    {
        innerBgId = 1;
        outerBgId = 3;
    }

    LoadPalette(sBgAnim_Intro_Pal, BG_PLTT_ID(10), PLTT_SIZE_4BPP);
    DecompressAndLoadBgGfxUsingHeap(1, sBgAnim_Gfx, FALSE, 0, 0);
    CopyToBgTilemapBuffer(innerBgId, sBgAnim_Inner_Tilemap, 0, 0);
    CopyToBgTilemapBuffer(outerBgId, sBgAnim_Outer_Tilemap, 0, 0);
    CopyBgTilemapBufferToVram(innerBgId);
    CopyBgTilemapBufferToVram(outerBgId);

    if (!isLink)
    {
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG1 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BG2);
        SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(8, 8));
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_BG2_ON | DISPCNT_BG1_ON | DISPCNT_BG0_ON | DISPCNT_OBJ_1D_MAP);
        SetBgAttribute(innerBgId, BG_ATTR_PRIORITY, 2);
        SetBgAttribute(outerBgId, BG_ATTR_PRIORITY, 2);
        ShowBg(1);
        ShowBg(2);
    }
    else
    {
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG1 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BG3);
        SetGpuReg(REG_OFFSET_BLDALPHA, BLDALPHA_BLEND(8, 8));
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_BG3_ON | DISPCNT_BG1_ON | DISPCNT_BG0_ON | DISPCNT_OBJ_1D_MAP);
    }

    CreateTask((TaskFunc)sub_0813FEB4, 5);
    sub_0813FF6C(isLink);
}

void sub_081401C8(void)
{
    u8 taskId = FindTaskIdByFunc((TaskFunc)sub_0813FEB4);

    if (taskId != TASK_NONE)
        gTasks[taskId].data[6] = TRUE;

    FillPalette(RGB_BLACK, BG_PLTT_ID(10), PLTT_SIZE_4BPP);
}

void sub_081401FC(void)
{
    u8 taskId;

    if ((taskId = FindTaskIdByFunc((TaskFunc)sub_0813FEB4)) != TASK_NONE)
        DestroyTask(taskId);
    if ((taskId = FindTaskIdByFunc((TaskFunc)sub_0813FFB0)) != TASK_NONE)
        DestroyTask(taskId);

    FillPalette(RGB_BLACK, BG_PLTT_ID(10), PLTT_SIZE_4BPP);
    sub_0814023C();
}

void sub_0814023C(void)
{
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    gBattle_BG1_X = 0;
    gBattle_BG1_Y = 0;
    gBattle_BG2_X = 0;
    SetBgAttribute(1, BG_ATTR_PRIORITY, GetBattleBgTemplateData(1, 5));
    SetBgAttribute(2, BG_ATTR_PRIORITY, GetBattleBgTemplateData(2, 5));
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_BG3_ON | DISPCNT_BG0_ON | DISPCNT_OBJ_1D_MAP);
    Free(sBgAnimPal);
}

// Kept naked: the original normalizes the unused species argument before the
// call; an equivalent C implementation discards it, so agbcc cannot reproduce
// the prologue byte-for-byte.
__attribute__((naked)) void EvoScene_DoMonAnimation(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	adds r2, r0, #0\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	lsrs r2, r2, #0x18\n\t"
        "	lsls r1, r1, #0x10\n\t"
        "	lsrs r1, r1, #0x10\n\t"
        "	lsls r0, r2, #4\n\t"
        "	adds r0, r0, r2\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r2, _081402CC\n\t"
        "	adds r0, r0, r2\n\t"
        "	movs r2, #0\n\t"
        "	movs r3, #0\n\t"
        "	bl DoMonFrontSpriteAnimation\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081402CC: .4byte gSprites\n\t"
        ".syntax divided\n\t"
    );
}

bool32 EvoScene_IsMonAnimFinished(u8 monSpriteId)
{
    if (gSprites[monSpriteId].callback == SpriteCallbackDummy)
        return TRUE;
    return FALSE;
}
