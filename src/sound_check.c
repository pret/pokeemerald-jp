#include "global.h"
#include "bg.h"
#include "window.h"
#include "gpu_regs.h"
#include "m4a.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "title_screen.h"
#include "trainer_pokemon_sprites.h"
#include "constants/rgb.h"
#include "constants/characters.h"
#include "constants/songs.h"

extern struct ToneData gCryTable[];
extern struct ToneData gCryTable_Reverse[];

// Music index 0 is reserved for Stop.
#define SOUND_CHECK_MUSIC_ID_BASE (MUS_LITTLEROOT_TEST - 1)
#define SOUND_CHECK_MAX_MUSIC_INDEX (MUS_RG_TEACHY_TV_MENU - SOUND_CHECK_MUSIC_ID_BASE)
#define SOUND_CHECK_MAX_SE_ID SE_SUDOWOODO_SHAKE

enum
{
    CRY_TEST_VOICE,
    CRY_TEST_VOLUME,
    CRY_TEST_PANPOT,
    CRY_TEST_PITCH,
    CRY_TEST_LENGTH,
    CRY_TEST_RELEASE,
    CRY_TEST_PROGRESS,
    CRY_TEST_CHORUS,
    CRY_TEST_PRIORITY,
    CRY_TEST_COUNT,
};

enum
{
    STEREO_TEST_SE_ID,
    STEREO_TEST_PAN_MODE = 2,
    STEREO_TEST_DELAY = 5,
    STEREO_TEST_SWEEPING,
    STEREO_TEST_PAN,
};

static EWRAM_DATA bool8 sSoundCheckAudioUpdateEnabled = FALSE;
static EWRAM_DATA bool8 sSoundCheckCryPlaying = FALSE;
static EWRAM_DATA bool8 sSoundCheckCryState = FALSE;
static EWRAM_DATA s32 sSoundCheckState[CRY_TEST_COUNT] = {0};
static EWRAM_DATA bool8 sSoundCheckReverseCry = FALSE;
static EWRAM_DATA bool8 sSoundCheckStereoState = FALSE;
COMMON_DATA struct MusicPlayerInfo *sSoundCheckCryPlayer = NULL;

static void CB2_SoundCheck(void);
static void VBlankCB_SoundCheck(void);
static void Task_SoundCheck(u8 taskId);
static void Task_SoundCheckDrawSelection(u8 taskId);
static bool8 SoundCheck_HandleInput(u8 taskId);
static void Task_SoundCheckInput(u8 taskId);
static void Task_ExitSoundCheck(u8 taskId);
static void SoundCheck_SetHighlight(u8 row);
static void SoundCheck_PrintId(u16 id, u8 windowId);
static void SoundCheck_PrintName(const u8 *name, u8 windowId);
static void Task_InitSoundCheckTest(u8 taskId);
static void Task_InitCryDriverTest(u8 taskId);
static void Task_CryDriverTest(u8 taskId);
static void SoundCheck_AdjustCryParameter(s8 delta);
static void SoundCheck_DrawCryParameters(void);
static void SoundCheck_PrintNumber(s32 value, u16 x, u16 y, u8 digits);
static void Task_InitStereoTest(u8 taskId);
static void Task_StereoTest(u8 taskId);
static void Task_ReturnToSoundCheck(u8 taskId);
static void SoundCheck_DrawStereoSettings(void);
static void SoundCheck_ResetGpuAndVram(void);
static void SoundCheck_ResetTasksAndSprites(void);
static void SoundCheck_EnableDisplay(void);
static void SoundCheck_ResetBgPositions(void);
static void SoundCheck_PutWindowTilemapAndCopy(u8 windowId);
static void SoundCheck_ClearAndRemoveWindow(u8 windowId);

#include "data/sound_check.h"

static void CB2_SoundCheck(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB_SoundCheck(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    if (sSoundCheckAudioUpdateEnabled)
    {
        m4aSoundMain();
        m4aSoundMain();
        m4aSoundMain();
    }
}

#define tWindowSelected   data[0]
#define tBgmIndex         data[1]
#define tSeIndex          data[2]
#define tPlayingBgmIndex  data[3]
#define tPlayingSeIndex   data[4]
#define tIsCryTest        data[14]
#define tTransitionState  data[15]

void CB2_InitSoundCheck(void)
{
    u8 taskId;

    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        SoundCheck_ResetGpuAndVram();
        gMain.state++;
        break;
    case 1:
        SoundCheck_ResetTasksAndSprites();
        gMain.state++;
        break;
    case 2:
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        SoundCheck_ResetBgPositions();
        gMain.state++;
        break;
    case 3:
        gMain.state++;
        break;
    case 4:
        if (IsDma3ManagerBusyWithBgCopy() == TRUE)
            break;
        ShowBg(0);
        gMain.state++;
        break;
    case 5:
        InitWindows(sMainWindowTemplates);
        DeactivateAllTextPrinters();
        LoadMessageBoxAndBorderGfx();
        gMain.state++;
        break;
    case 6:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        gMain.state++;
        break;
    case 7:
        SoundCheck_EnableDisplay();
        SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG0 | WININ_WIN0_OBJ | WININ_WIN1_BG0 | WININ_WIN1_OBJ);
        SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG0 | WINOUT_WIN01_OBJ | WINOUT_WIN01_CLR);
        SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_TGT1_BD | BLDCNT_EFFECT_DARKEN);
        SetGpuReg(REG_OFFSET_BLDALPHA, 0);
        SetGpuReg(REG_OFFSET_BLDY, 7);
        EnableInterrupts(INTR_FLAG_VBLANK);
        SetVBlankCallback(VBlankCB_SoundCheck);
        SetMainCallback2(CB2_SoundCheck);
        taskId = CreateTask(Task_SoundCheck, 0);
        gTasks[taskId].tWindowSelected = 0;
        gTasks[taskId].tBgmIndex = 0;
        gTasks[taskId].tSeIndex = 0;
        gTasks[taskId].tPlayingBgmIndex = 0;
        gTasks[taskId].tPlayingSeIndex = 0;
        sSoundCheckAudioUpdateEnabled = FALSE;
        m4aSoundInit();
        gMain.state = 0;
        break;
    }
}

static void Task_SoundCheck(u8 taskId)
{
    u8 titleText[sizeof(sText_SoundCheckControls)];
    u8 bgmText[sizeof(sText_Bgm)];
    u8 seText[sizeof(sText_Se)];
    u8 lrText[sizeof(sText_PageControls)];
    u8 driverText[sizeof(sText_DriverTestControls)];

    memcpy(titleText, sText_SoundCheckControls, sizeof(titleText));
    memcpy(bgmText, sText_Bgm, sizeof(bgmText));
    memcpy(seText, sText_Se, sizeof(seText));
    memcpy(lrText, sText_PageControls, sizeof(lrText));
    memcpy(driverText, sText_DriverTestControls, sizeof(driverText));

    if (gPaletteFade.active == FALSE)
    {
        SetStandardWindowBorderStyle(0, FALSE);
        AddTextPrinterParameterized(0, FONT_NORMAL, titleText, 0, 0, TEXT_SKIP_DRAW, NULL);
        AddTextPrinterParameterized(0, FONT_NORMAL, driverText, 100, 14, TEXT_SKIP_DRAW, NULL);
        SoundCheck_PutWindowTilemapAndCopy(0);

        SetStandardWindowBorderStyle(1, FALSE);
        AddTextPrinterParameterized(1, FONT_NORMAL, bgmText, 0, 0, TEXT_SKIP_DRAW, NULL);
        AddTextPrinterParameterized(1, FONT_NORMAL, lrText, 100, 0, TEXT_SKIP_DRAW, NULL);
        SoundCheck_PutWindowTilemapAndCopy(1);

        SetStandardWindowBorderStyle(2, FALSE);
        AddTextPrinterParameterized(2, FONT_NORMAL, seText, 0, 0, TEXT_SKIP_DRAW, NULL);
        AddTextPrinterParameterized(2, FONT_NORMAL, lrText, 100, 0, TEXT_SKIP_DRAW, NULL);
        SoundCheck_PutWindowTilemapAndCopy(2);

        SetGpuReg(REG_OFFSET_WIN0H, 239);
        SetGpuReg(REG_OFFSET_WIN0V, 48);

        SoundCheck_SetHighlight(0);
        gTasks[taskId].func = Task_SoundCheckDrawSelection;
    }
}

static void Task_SoundCheckDrawSelection(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    FillWindowPixelRect(1, PIXEL_FILL(1), 0, 14, 224, 12);
    SoundCheck_PrintId(task->tBgmIndex + SOUND_CHECK_MUSIC_ID_BASE, 1);
    SoundCheck_PrintName(sMusicNames[task->tBgmIndex], 1);
    FillWindowPixelRect(2, PIXEL_FILL(1), 0, 14, 224, 12);
    SoundCheck_PrintId(task->tSeIndex, 2);
    SoundCheck_PrintName(sSoundEffectNames[task->tSeIndex], 2);
    task->func = Task_SoundCheckInput;
}

static bool8 SoundCheck_HandleInput(u8 taskId)
{
    struct Task *menuTask = &gTasks[taskId];

    // Jump to the sound driver test screen.
    if (JOY_NEW(R_BUTTON))
    {
        menuTask->tIsCryTest = 1;
        menuTask->tTransitionState = 0;
        menuTask->func = Task_InitSoundCheckTest;
        return FALSE;
    }

    // Jump to the stereo test screen.
    if (JOY_NEW(L_BUTTON))
    {
        menuTask->tIsCryTest = 0;
        menuTask->tTransitionState = 0;
        menuTask->func = Task_InitSoundCheckTest;
        return FALSE;
    }

    // Play the selected song.
    if (JOY_NEW(A_BUTTON))
    {
        if (menuTask->tWindowSelected)
        {
            // Playing a sound effect.
            if (menuTask->tPlayingSeIndex)
            {
                if (menuTask->tSeIndex)
                {
                    m4aSongNumStop(menuTask->tPlayingSeIndex);
                    m4aSongNumStart(menuTask->tSeIndex);
                    menuTask->tPlayingSeIndex = menuTask->tSeIndex;
                }
                else
                {
                    // No sound effect selected, stop the current one.
                    m4aSongNumStop(menuTask->tPlayingSeIndex);
                    menuTask->tPlayingSeIndex = 0;
                }
            }
            else
            {
                if (menuTask->tSeIndex)
                {
                    m4aSongNumStart(menuTask->tSeIndex);
                    menuTask->tPlayingSeIndex = menuTask->tSeIndex;
                }
            }
        }
        else
        {
            // Playing background music.
            if (menuTask->tPlayingBgmIndex)
            {
                if (menuTask->tBgmIndex)
                {
                    m4aSongNumStop(menuTask->tPlayingBgmIndex + SOUND_CHECK_MUSIC_ID_BASE);
                    m4aSongNumStart(menuTask->tBgmIndex + SOUND_CHECK_MUSIC_ID_BASE);
                    menuTask->tPlayingBgmIndex = menuTask->tBgmIndex;
                }
                else
                {
                    // No background music selected, stop the current one.
                    m4aSongNumStop(menuTask->tPlayingBgmIndex + SOUND_CHECK_MUSIC_ID_BASE);
                    menuTask->tPlayingBgmIndex = 0;
                }
            }
            else
            {
                if (menuTask->tBgmIndex)
                {
                    m4aSongNumStart(menuTask->tBgmIndex + SOUND_CHECK_MUSIC_ID_BASE);
                    menuTask->tPlayingBgmIndex = menuTask->tBgmIndex;
                }
            }
        }

        return FALSE;
    }

    // Leave the sound test screen.
    if (JOY_NEW(B_BUTTON))
    {
        m4aSongNumStart(SE_SELECT);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        menuTask->func = Task_ExitSoundCheck;
        return FALSE;
    }

    // Change between the BGM and SE list.
    if (JOY_REPEAT(DPAD_UP) || JOY_REPEAT(DPAD_DOWN))
    {
        menuTask->tWindowSelected ^= 1;
        SoundCheck_SetHighlight(menuTask->tWindowSelected);
        return FALSE;
    }

    // Decrement the selected song number.
    if (JOY_REPEAT(DPAD_RIGHT))
    {
        if (menuTask->tWindowSelected)
        {
            // SE
            if (menuTask->tSeIndex > 0)
                menuTask->tSeIndex--;
            else
                menuTask->tSeIndex = SOUND_CHECK_MAX_SE_ID;
        }
        else
        {
            // BGM
            if (menuTask->tBgmIndex > 0)
                menuTask->tBgmIndex--;
            else
                menuTask->tBgmIndex = SOUND_CHECK_MAX_MUSIC_INDEX;
        }
        return TRUE;
    }

    // Increment the selected song number.
    if (JOY_REPEAT(DPAD_LEFT))
    {
        if (menuTask->tWindowSelected)
        {
            // SE
            if (menuTask->tSeIndex < SOUND_CHECK_MAX_SE_ID)
                menuTask->tSeIndex++;
            else
                menuTask->tSeIndex = 0;
        }
        else
        {
            // BGM
            if (menuTask->tBgmIndex < SOUND_CHECK_MAX_MUSIC_INDEX)
                menuTask->tBgmIndex++;
            else
                menuTask->tBgmIndex = 0;
        }
        return TRUE;
    }

    if (JOY_HELD(SELECT_BUTTON))
        sSoundCheckAudioUpdateEnabled = TRUE;
    else
        sSoundCheckAudioUpdateEnabled = FALSE;

    return FALSE;
}

static void Task_SoundCheckInput(u8 taskId)
{
    if (SoundCheck_HandleInput(taskId))
        gTasks[taskId].func = Task_SoundCheckDrawSelection;
}

static void Task_ExitSoundCheck(u8 taskId)
{
    u8 i;

    if (!gPaletteFade.active)
    {
        for (i = 0; i < 3; i++)
            SoundCheck_ClearAndRemoveWindow(i);
        DestroyTask(taskId);
        SetMainCallback2(CB2_InitTitleScreen);
    }
}

static void SoundCheck_SetHighlight(u8 row)
{
    switch (row)
    {
    case 0:
        SetGpuReg(REG_OFFSET_WIN1H, WIN_RANGE(0, DISPLAY_WIDTH - 1));
        SetGpuReg(REG_OFFSET_WIN1V, WIN_RANGE(56, 104));
        break;
    case 1:
        SetGpuReg(REG_OFFSET_WIN1H, WIN_RANGE(0, DISPLAY_WIDTH - 1));
        SetGpuReg(REG_OFFSET_WIN1V, WIN_RANGE(112, DISPLAY_HEIGHT));
        break;
    }
}

static void SoundCheck_PrintId(u16 id, u8 windowId)
{
    ConvertIntToDecimalStringN(gStringVar1, id, STR_CONV_MODE_RIGHT_ALIGN, 3);
    gStringVar1[3] = CHAR_ELLIPSIS;
    gStringVar1[4] = EOS;
    AddTextPrinterParameterized(windowId, FONT_NORMAL, gStringVar1, 0, 14, TEXT_SKIP_DRAW, NULL);
    SoundCheck_PutWindowTilemapAndCopy(windowId);
}

static void SoundCheck_PrintName(const u8 *name, u8 windowId)
{
    u8 text[16];
    u8 i;

    for (i = 0; i < sizeof(text); i++)
        text[i] = CHAR_SPACE;
    text[sizeof(text) - 1] = EOS;
    for (i = 0; name[i] != EOS && i < sizeof(text) - 1; i++)
        text[i] = name[i];
    AddTextPrinterParameterized(windowId, FONT_NORMAL, text, 40, 14, TEXT_SKIP_DRAW, NULL);
    SoundCheck_PutWindowTilemapAndCopy(windowId);
}

static void Task_InitSoundCheckTest(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    u8 i;

    switch (task->tTransitionState)
    {
    case 0:
        for (i = 0; i < 3; i++)
            SoundCheck_ClearAndRemoveWindow(i);
        FreeAllWindowBuffers();
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        task->tTransitionState++;
        break;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy() == TRUE)
            break;
        InitWindows(sDriverWindowTemplates);
        SetStandardWindowBorderStyle(0, TRUE);
        task->tTransitionState++;
        break;
    case 2:
        ShowBg(0);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON);
        if (task->tIsCryTest == 0)
            task->func = Task_InitStereoTest;
        else
            task->func = Task_InitCryDriverTest;
        break;
    }
}

static void Task_InitCryDriverTest(u8 taskId)
{
    u8 backText[sizeof(sText_BToReturn)];
    u8 playText[sizeof(sText_AToPlay)];
    u8 voiceText[sizeof(sText_Voice)];
    u8 volumeText[sizeof(sText_Volume)];
    u8 panpotText[sizeof(sText_Panpot)];
    u8 pitchText[sizeof(sText_Pitch)];
    u8 lengthText[sizeof(sText_Length)];
    u8 releaseText[sizeof(sText_Release)];
    u8 progressText[sizeof(sText_Progress)];
    u8 chorusText[sizeof(sText_Chorus)];
    u8 priorityText[sizeof(sText_Priority)];
    u8 playingText[sizeof(sText_Playing)];
    u8 reverseText[sizeof(sText_Reverse)];
    u8 stereoText[sizeof(sText_Stereo)];

    memcpy(backText, sText_BToReturn, sizeof(backText));
    memcpy(playText, sText_AToPlay, sizeof(playText));
    memcpy(voiceText, sText_Voice, sizeof(voiceText));
    memcpy(volumeText, sText_Volume, sizeof(volumeText));
    memcpy(panpotText, sText_Panpot, sizeof(panpotText));
    memcpy(pitchText, sText_Pitch, sizeof(pitchText));
    memcpy(lengthText, sText_Length, sizeof(lengthText));
    memcpy(releaseText, sText_Release, sizeof(releaseText));
    memcpy(progressText, sText_Progress, sizeof(progressText));
    memcpy(chorusText, sText_Chorus, sizeof(chorusText));
    memcpy(priorityText, sText_Priority, sizeof(priorityText));
    memcpy(playingText, sText_Playing, sizeof(playingText));
    memcpy(reverseText, sText_Reverse, sizeof(reverseText));
    memcpy(stereoText, sText_Stereo, sizeof(stereoText));

    SetStandardWindowBorderStyle(0, FALSE);

    AddTextPrinterParameterized(0, FONT_NORMAL, backText, 136, 16, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(0, FONT_NORMAL, playText, 136, 32, TEXT_SKIP_DRAW, NULL);

    AddTextPrinterParameterized(0, FONT_NORMAL, playingText, 136, 80, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(0, FONT_NORMAL, reverseText, 136, 96, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(0, FONT_NORMAL, stereoText, 136, 112, TEXT_SKIP_DRAW, NULL);

    AddTextPrinterParameterized(0, FONT_NORMAL, voiceText, 8, 0, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(0, FONT_NORMAL, volumeText, 8, 16, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(0, FONT_NORMAL, panpotText, 8, 32, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(0, FONT_NORMAL, pitchText, 8, 48, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(0, FONT_NORMAL, lengthText, 8, 64, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(0, FONT_NORMAL, releaseText, 8, 80, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(0, FONT_NORMAL, progressText, 8, 96, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(0, FONT_NORMAL, chorusText, 8, 112, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(0, FONT_NORMAL, priorityText, 8, 128, TEXT_SKIP_DRAW, NULL);

    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(0, DISPLAY_WIDTH));
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(0, DISPLAY_HEIGHT));

    sSoundCheckCryPlaying = FALSE;
    sSoundCheckCryState = FALSE;
    sSoundCheckCryPlayer = NULL;
    sSoundCheckReverseCry = FALSE;
    sSoundCheckStereoState = TRUE;
    sSoundCheckState[CRY_TEST_VOICE] = 0;
    sSoundCheckState[CRY_TEST_VOLUME] = 120;
    sSoundCheckState[CRY_TEST_PANPOT] = 0;
    sSoundCheckState[CRY_TEST_PITCH] = 15360;
    sSoundCheckState[CRY_TEST_LENGTH] = 180;
    sSoundCheckState[CRY_TEST_PROGRESS] = 0;
    sSoundCheckState[CRY_TEST_RELEASE] = 0;
    sSoundCheckState[CRY_TEST_CHORUS] = 0;
    sSoundCheckState[CRY_TEST_PRIORITY] = 2;

    SoundCheck_DrawCryParameters();
    InitMenuDefaultCursorHeight(0, FONT_NORMAL, 0, 0, CRY_TEST_COUNT, 0);
    gTasks[taskId].func = Task_CryDriverTest;
}

static void Task_CryDriverTest(u8 taskId)
{
    u8 cryBank;
    u8 cryIndex;

    // Back to the sound check screen.
    if (JOY_NEW(B_BUTTON))
    {
        gTasks[taskId].tTransitionState = 0;
        gTasks[taskId].func = Task_ReturnToSoundCheck;
        return;
    }

    // Move the cursor.
    if (JOY_REPEAT(DPAD_UP))
    {
        Menu_MoveCursorNoWrapAround(-1);
        return;
    }
    if (JOY_REPEAT(DPAD_DOWN))
    {
        Menu_MoveCursorNoWrapAround(1);
        return;
    }

    // Toggle the reverse playback.
    if (JOY_NEW(START_BUTTON))
    {
        sSoundCheckReverseCry ^= 1;
        SoundCheck_DrawCryParameters();
        return;
    }

    // Toggle mono and stereo.
    if (JOY_NEW(SELECT_BUTTON))
    {
        sSoundCheckStereoState ^= 1;
        SoundCheck_DrawCryParameters();
        SetPokemonCryStereo(sSoundCheckStereoState);
        return;
    }

    // Step forward by ten.
    if (JOY_REPEAT(R_BUTTON))
    {
        SoundCheck_AdjustCryParameter(10);
        SoundCheck_DrawCryParameters();
        return;
    }

    // Step back by ten.
    if (JOY_REPEAT(L_BUTTON))
    {
        SoundCheck_AdjustCryParameter(-10);
        SoundCheck_DrawCryParameters();
        return;
    }

    // Step back by one.
    if (JOY_REPEAT(DPAD_LEFT))
    {
        SoundCheck_AdjustCryParameter(-1);
        SoundCheck_DrawCryParameters();
        return;
    }

    // Step forward by one.
    if (JOY_REPEAT(DPAD_RIGHT))
    {
        SoundCheck_AdjustCryParameter(1);
        SoundCheck_DrawCryParameters();
        return;
    }

    // Play the selected voice.
    if (JOY_NEW(A_BUTTON))
    {
        SetPokemonCryVolume(sSoundCheckState[CRY_TEST_VOLUME]);
        SetPokemonCryPanpot(sSoundCheckState[CRY_TEST_PANPOT]);
        SetPokemonCryPitch(sSoundCheckState[CRY_TEST_PITCH]);
        SetPokemonCryLength(sSoundCheckState[CRY_TEST_LENGTH]);
        SetPokemonCryProgress(sSoundCheckState[CRY_TEST_PROGRESS]);
        SetPokemonCryRelease(sSoundCheckState[CRY_TEST_RELEASE]);
        SetPokemonCryChorus(sSoundCheckState[CRY_TEST_CHORUS]);
        SetPokemonCryPriority(sSoundCheckState[CRY_TEST_PRIORITY]);

        cryIndex = sSoundCheckState[CRY_TEST_VOICE] % 128;
        cryBank = sSoundCheckState[CRY_TEST_VOICE] / 128;

        switch (cryBank)
        {
        case 0:
            if (sSoundCheckReverseCry)
                sSoundCheckCryPlayer = SetPokemonCryTone(&gCryTable_Reverse[cryIndex]);
            else
                sSoundCheckCryPlayer = SetPokemonCryTone(&gCryTable[cryIndex]);
            break;
        case 1:
            if (sSoundCheckReverseCry)
                sSoundCheckCryPlayer = SetPokemonCryTone(&gCryTable_Reverse[1 * 128 + cryIndex]);
            else
                sSoundCheckCryPlayer = SetPokemonCryTone(&gCryTable[1 * 128 + cryIndex]);
            break;
        case 2:
            if (sSoundCheckReverseCry)
                sSoundCheckCryPlayer = SetPokemonCryTone(&gCryTable_Reverse[2 * 128 + cryIndex]);
            else
                sSoundCheckCryPlayer = SetPokemonCryTone(&gCryTable[2 * 128 + cryIndex]);
            break;
        case 3:
            if (sSoundCheckReverseCry)
                sSoundCheckCryPlayer = SetPokemonCryTone(&gCryTable_Reverse[3 * 128 + cryIndex]);
            else
                sSoundCheckCryPlayer = SetPokemonCryTone(&gCryTable[3 * 128 + cryIndex]);
            break;
        }
    }

    if (sSoundCheckCryPlayer)
    {
        sSoundCheckCryPlaying = IsPokemonCryPlaying(sSoundCheckCryPlayer);

        if (sSoundCheckCryPlaying != sSoundCheckCryState)
            SoundCheck_DrawCryParameters();

        sSoundCheckCryState = sSoundCheckCryPlaying;
    }
}

static void SoundCheck_AdjustCryParameter(s8 delta)
{
    s32 paramLimits[sizeof(sDriverParameterRanges) / sizeof(s32)];
    u8 cursorPos;

    // The original menu has nine entries but only eight pairs of limits.
    memcpy(paramLimits, sDriverParameterRanges, sizeof(paramLimits));
    cursorPos = Menu_GetCursorPos();
    sSoundCheckState[cursorPos] += delta;

    if (sSoundCheckState[cursorPos] > paramLimits[cursorPos * 2 + 1])
        sSoundCheckState[cursorPos] = paramLimits[cursorPos * 2];

    if (sSoundCheckState[cursorPos] < paramLimits[cursorPos * 2])
        sSoundCheckState[cursorPos] = paramLimits[cursorPos * 2 + 1];
}

static void SoundCheck_DrawCryParameters(void)
{
    SoundCheck_PrintNumber(sSoundCheckState[CRY_TEST_VOICE] + 1, 80, 0, 5);
    SoundCheck_PrintNumber(sSoundCheckState[CRY_TEST_VOLUME], 80, 16, 5);
    SoundCheck_PrintNumber(sSoundCheckState[CRY_TEST_PANPOT], 80, 32, 5);
    SoundCheck_PrintNumber(sSoundCheckState[CRY_TEST_PITCH], 80, 48, 5);
    SoundCheck_PrintNumber(sSoundCheckState[CRY_TEST_LENGTH], 80, 64, 5);
    SoundCheck_PrintNumber(sSoundCheckState[CRY_TEST_RELEASE], 80, 80, 5);
    SoundCheck_PrintNumber(sSoundCheckState[CRY_TEST_PROGRESS], 80, 96, 5);
    SoundCheck_PrintNumber(sSoundCheckState[CRY_TEST_CHORUS], 80, 112, 5);
    SoundCheck_PrintNumber(sSoundCheckState[CRY_TEST_PRIORITY], 80, 128, 5);
    SoundCheck_PrintNumber(sSoundCheckCryPlaying, 200, 80, 1);
    SoundCheck_PrintNumber(sSoundCheckReverseCry, 200, 96, 1);
    SoundCheck_PrintNumber(sSoundCheckStereoState, 200, 112, 1);
}

static void SoundCheck_PrintNumber(s32 value, u16 x, u16 y, u8 digits)
{
    s32 divisors[ARRAY_COUNT(sDecimalPowers)];
    u8 numberText[8];
    s8 digitIndex, digit, started, negative;

    memcpy(divisors, sDecimalPowers, sizeof(divisors));
    for (digitIndex = 0; digitIndex <= digits; digitIndex++)
        numberText[digitIndex] = CHAR_SPACE;
    numberText[digits + 1] = EOS;

    negative = 0;
    if (value < 0)
    {
        value *= -1;
        negative = 1;
    }

    started = 0;
    if (digits == 1)
        started = 1;

    for (digitIndex = digits - 1; digitIndex >= 0; digitIndex--)
    {
        digit = value / divisors[digitIndex];
        if (digit || started || (digitIndex == 0))
        {
            if (negative && (started == 0))
                numberText[digits - digitIndex - 1] = CHAR_HYPHEN;
            numberText[digits - digitIndex] = digit + CHAR_0;
            started = 1;
        }
        value %= divisors[digitIndex];
    }

    AddTextPrinterParameterized(0, FONT_NORMAL, numberText, x, y, TEXT_SKIP_DRAW, NULL);
    SoundCheck_PutWindowTilemapAndCopy(0);
}

static void Task_InitStereoTest(u8 taskId)
{
    u8 seText[sizeof(sText_StereoSe)];
    u8 panText[sizeof(sText_StereoPan)];

    memcpy(seText, sText_StereoSe, sizeof(seText));
    memcpy(panText, sText_StereoPan, sizeof(panText));

    AddTextPrinterParameterized(0, FONT_NORMAL, seText, 10, 14, TEXT_SKIP_DRAW, NULL);
    AddTextPrinterParameterized(0, FONT_NORMAL, panText, 10, 28, TEXT_SKIP_DRAW, NULL);

    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(0, DISPLAY_WIDTH));
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(0, DISPLAY_HEIGHT));

    sSoundCheckState[STEREO_TEST_SE_ID] = 1;
    sSoundCheckState[STEREO_TEST_PAN_MODE] = 0;
    sSoundCheckState[STEREO_TEST_PAN] = 0;
    sSoundCheckState[STEREO_TEST_SWEEPING] = 0;
    sSoundCheckState[STEREO_TEST_DELAY] = 0;

    SoundCheck_DrawStereoSettings();
    gTasks[taskId].func = Task_StereoTest;
}

static void Task_StereoTest(u8 taskId)
{
    if (sSoundCheckState[STEREO_TEST_SWEEPING])
    {
        if (sSoundCheckState[STEREO_TEST_DELAY])
        {
            sSoundCheckState[STEREO_TEST_DELAY]--;
        }
        else
        {
            switch (sPanValues[sSoundCheckState[STEREO_TEST_PAN_MODE]])
            {
            case 127:
                sSoundCheckState[STEREO_TEST_PAN] += 2;
                if (sSoundCheckState[STEREO_TEST_PAN] >= 63)
                    break;
                SE12PanpotControl(sSoundCheckState[STEREO_TEST_PAN]);
                break;
            case -128:
                sSoundCheckState[STEREO_TEST_PAN] -= 2;
                if (sSoundCheckState[STEREO_TEST_PAN] <= -64)
                    break;
                SE12PanpotControl(sSoundCheckState[STEREO_TEST_PAN]);
                break;
            }
        }
    }

    // Back to the sound check screen.
    if (JOY_NEW(B_BUTTON))
    {
        gTasks[taskId].tTransitionState = 0;
        gTasks[taskId].func = Task_ReturnToSoundCheck;
        return;
    }

    // Play the selected sound effect.
    if (JOY_NEW(A_BUTTON))
    {
        switch (sPanValues[sSoundCheckState[STEREO_TEST_PAN_MODE]])
        {
        case 127:
            PlaySE12WithPanning(sSoundCheckState[STEREO_TEST_SE_ID], -64);
            sSoundCheckState[STEREO_TEST_PAN] = -64;
            sSoundCheckState[STEREO_TEST_SWEEPING] = 1;
            sSoundCheckState[STEREO_TEST_DELAY] = 30;
            break;
        case -128:
            PlaySE12WithPanning(sSoundCheckState[STEREO_TEST_SE_ID], 63);
            sSoundCheckState[STEREO_TEST_PAN] = 63;
            sSoundCheckState[STEREO_TEST_SWEEPING] = 1;
            sSoundCheckState[STEREO_TEST_DELAY] = 30;
            break;
        default:
            PlaySE12WithPanning(sSoundCheckState[STEREO_TEST_SE_ID], sPanValues[sSoundCheckState[STEREO_TEST_PAN_MODE]]);
            sSoundCheckState[STEREO_TEST_SWEEPING] = 0;
            break;
        }

        SoundCheck_DrawStereoSettings();
        return;
    }

    // Switch the pan mode to the right.
    if (JOY_NEW(L_BUTTON))
    {
        sSoundCheckState[STEREO_TEST_PAN_MODE]++;
        if (sSoundCheckState[STEREO_TEST_PAN_MODE] >= (s32)ARRAY_COUNT(sPanValues))
            sSoundCheckState[STEREO_TEST_PAN_MODE] = 0;

        SoundCheck_DrawStereoSettings();
    }

    // Switch the pan mode to the left.
    if (JOY_NEW(R_BUTTON))
    {
        sSoundCheckState[STEREO_TEST_PAN_MODE]--;
        if (sSoundCheckState[STEREO_TEST_PAN_MODE] < 0)
            sSoundCheckState[STEREO_TEST_PAN_MODE] = ARRAY_COUNT(sPanValues) - 1;

        SoundCheck_DrawStereoSettings();
    }

    // Step through the sound effects.
    if (JOY_REPEAT(DPAD_RIGHT))
    {
        sSoundCheckState[STEREO_TEST_SE_ID]++;
        if (sSoundCheckState[STEREO_TEST_SE_ID] > SOUND_CHECK_MAX_SE_ID)
            sSoundCheckState[STEREO_TEST_SE_ID] = 0;

        SoundCheck_DrawStereoSettings();
        return;
    }

    if (JOY_REPEAT(DPAD_LEFT))
    {
        sSoundCheckState[STEREO_TEST_SE_ID]--;
        if (sSoundCheckState[STEREO_TEST_SE_ID] < 0)
            sSoundCheckState[STEREO_TEST_SE_ID] = SOUND_CHECK_MAX_SE_ID;

        SoundCheck_DrawStereoSettings();
        return;
    }
}

static void Task_ReturnToSoundCheck(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    switch (task->tTransitionState)
    {
    case 0:
        SoundCheck_ClearAndRemoveWindow(0);
        FreeAllWindowBuffers();
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        task->tTransitionState++;
        break;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy() == TRUE)
            break;
        InitWindows(sMainWindowTemplates);
        task->tTransitionState++;
        break;
    case 2:
        ShowBg(0);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON);
        SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(17, 223));
        SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(1, 31));
        task->func = Task_SoundCheck;
        break;
    }
}

static void SoundCheck_DrawStereoSettings(void)
{
    u8 sweepRightText[sizeof(sText_LR)];
    u8 sweepLeftText[sizeof(sText_RL)];

    memcpy(sweepRightText, sText_LR, sizeof(sweepRightText));
    memcpy(sweepLeftText, sText_RL, sizeof(sweepLeftText));

    // Clear the pan value.
    FillWindowPixelRect(0, PIXEL_FILL(1), 100, 28, 40, 14);

    SoundCheck_PrintNumber(sSoundCheckState[STEREO_TEST_SE_ID], 100, 14, 3);

    switch (sPanValues[sSoundCheckState[STEREO_TEST_PAN_MODE]])
    {
    case 127:
        AddTextPrinterParameterized(0, FONT_NORMAL, sweepRightText,
                                    100, 28, TEXT_SKIP_DRAW, NULL);
        SoundCheck_PutWindowTilemapAndCopy(0);
        break;
    case -128:
        AddTextPrinterParameterized(0, FONT_NORMAL, sweepLeftText,
                                    100, 28, TEXT_SKIP_DRAW, NULL);
        SoundCheck_PutWindowTilemapAndCopy(0);
        break;
    default:
        SoundCheck_PrintNumber(sPanValues[sSoundCheckState[STEREO_TEST_PAN_MODE]],
                                100, 28, 3);
        break;
    }
}

static void SoundCheck_ResetGpuAndVram(void)
{
    DmaClearLarge16(3, (void *)VRAM, VRAM_SIZE, 0x1000);
    DmaClear32(3, (void *)OAM, OAM_SIZE);
    DmaClear16(3, (void *)PLTT, PLTT_SIZE);

    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    SetGpuReg(REG_OFFSET_BG0CNT, 0);
    SetGpuReg(REG_OFFSET_BG0HOFS, 0);
    SetGpuReg(REG_OFFSET_BG0VOFS, 0);
    SetGpuReg(REG_OFFSET_BG1CNT, 0);
    SetGpuReg(REG_OFFSET_BG1HOFS, 0);
    SetGpuReg(REG_OFFSET_BG1VOFS, 0);
    SetGpuReg(REG_OFFSET_BG2CNT, 0);
    SetGpuReg(REG_OFFSET_BG2HOFS, 0);
    SetGpuReg(REG_OFFSET_BG2VOFS, 0);
    SetGpuReg(REG_OFFSET_BG3CNT, 0);
    SetGpuReg(REG_OFFSET_BG3HOFS, 0);
    SetGpuReg(REG_OFFSET_BG3VOFS, 0);
    SetGpuReg(REG_OFFSET_WIN0H, 0);
    SetGpuReg(REG_OFFSET_WIN0V, 0);
    SetGpuReg(REG_OFFSET_WIN1H, 0);
    SetGpuReg(REG_OFFSET_WIN1V, 0);
    SetGpuReg(REG_OFFSET_WININ, 0);
    SetGpuReg(REG_OFFSET_WINOUT, 0);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
}

static void SoundCheck_ResetTasksAndSprites(void)
{
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    ResetAllPicSprites();
    ResetPaletteFade();
    FreeAllSpritePalettes();
}

static void SoundCheck_EnableDisplay(void)
{
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON);
}

static void SoundCheck_ResetBgPositions(void)
{
    ChangeBgX(0, 0, BG_COORD_SET);
    ChangeBgY(0, 0, BG_COORD_SET);
    ChangeBgX(1, 0, BG_COORD_SET);
    ChangeBgY(1, 0, BG_COORD_SET);
    ChangeBgX(2, 0, BG_COORD_SET);
    ChangeBgY(2, 0, BG_COORD_SET);
    ChangeBgX(3, 0, BG_COORD_SET);
    ChangeBgY(3, 0, BG_COORD_SET);
}

static void SoundCheck_PutWindowTilemapAndCopy(u8 windowId)
{
    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

static void SoundCheck_ClearAndRemoveWindow(u8 windowId)
{
    FillWindowPixelBuffer(windowId, PIXEL_FILL(0));
    ClearWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_GFX);
    RemoveWindow(windowId);
}

#undef tWindowSelected
#undef tBgmIndex
#undef tSeIndex
#undef tPlayingBgmIndex
#undef tPlayingSeIndex
#undef tIsCryTest
#undef tTransitionState
