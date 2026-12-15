#include "global.h"
#include "bg.h"
#include "window.h"
#include "gpu_regs.h"
#include "m4a.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "scanline_effect.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "title_screen.h"
#include "trainer_pokemon_sprites.h"
#include "constants/rgb.h"
#include "constants/characters.h"
#include "constants/songs.h"

// Music index 0 is reserved for Stop.
#define SOUND_CHECK_MUSIC_ID_BASE (MUS_LITTLEROOT_TEST - 1)
#define SOUND_CHECK_MAX_MUSIC_INDEX (MUS_RG_TEACHY_TV_MENU - SOUND_CHECK_MUSIC_ID_BASE)
#define SOUND_CHECK_MAX_SE_ID SE_SUDOWOODO_SHAKE
#define SOUND_CHECK_ASM_STRINGIFY_(value) #value
#define SOUND_CHECK_ASM_STRINGIFY(value) SOUND_CHECK_ASM_STRINGIFY_(value)

static EWRAM_DATA bool8 sSoundCheckAudioUpdateEnabled = FALSE;
static EWRAM_DATA bool8 sSoundCheckCryPlaying = FALSE;
static EWRAM_DATA bool8 sSoundCheckCryState = FALSE;
static EWRAM_DATA s32 sSoundCheckState[9] = {0};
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
        gTasks[taskId].data[0] = 0;
        gTasks[taskId].data[1] = 0;
        gTasks[taskId].data[2] = 0;
        gTasks[taskId].data[3] = 0;
        gTasks[taskId].data[4] = 0;
        sSoundCheckAudioUpdateEnabled = FALSE;
        m4aSoundInit();
        gMain.state = 0;
        break;
    }
}

static __attribute__((naked)) void Task_SoundCheck(u8 taskId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sl\n\t"
        "	mov r6, sb\n\t"
        "	mov r5, r8\n\t"
        "	push {r5, r6, r7}\n\t"
        "	sub sp, #0x48\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	mov sl, r0\n\t"
        "	ldr r1, _080E85D4\n\t"
        "	add r0, sp, #0xc\n\t"
        "	movs r2, #0x16\n\t"
        "	bl memcpy\n\t"
        "	add r0, sp, #0x24\n\t"
        "	mov r8, r0\n\t"
        "	ldr r1, _080E85D8\n\t"
        "	movs r2, #4\n\t"
        "	bl memcpy\n\t"
        "	add r2, sp, #0x28\n\t"
        "	mov sb, r2\n\t"
        "	ldr r1, _080E85DC\n\t"
        "	mov r0, sb\n\t"
        "	movs r2, #4\n\t"
        "	bl memcpy\n\t"
        "	add r6, sp, #0x2c\n\t"
        "	ldr r1, _080E85E0\n\t"
        "	adds r0, r6, #0\n\t"
        "	movs r2, #0xc\n\t"
        "	bl memcpy\n\t"
        "	add r7, sp, #0x38\n\t"
        "	ldr r1, _080E85E4\n\t"
        "	adds r0, r7, #0\n\t"
        "	movs r2, #0xe\n\t"
        "	bl memcpy\n\t"
        "	ldr r0, _080E85E8\n\t"
        "	ldrb r1, [r0, #7]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r5, r0, #0x18\n\t"
        "	cmp r5, #0\n\t"
        "	bne _080E85C2\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #0\n\t"
        "	bl SetStandardWindowBorderStyle\n\t"
        "	str r5, [sp]\n\t"
        "	movs r4, #0xff\n\t"
        "	str r4, [sp, #4]\n\t"
        "	str r5, [sp, #8]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	add r2, sp, #0xc\n\t"
        "	movs r3, #0\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	movs r0, #0xe\n\t"
        "	str r0, [sp]\n\t"
        "	str r4, [sp, #4]\n\t"
        "	str r5, [sp, #8]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	adds r2, r7, #0\n\t"
        "	movs r3, #0x64\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	movs r0, #0\n\t"
        "	bl SoundCheck_PutWindowTilemapAndCopy\n\t"
        "	movs r0, #1\n\t"
        "	movs r1, #0\n\t"
        "	bl SetStandardWindowBorderStyle\n\t"
        "	str r5, [sp]\n\t"
        "	str r4, [sp, #4]\n\t"
        "	str r5, [sp, #8]\n\t"
        "	movs r0, #1\n\t"
        "	movs r1, #1\n\t"
        "	mov r2, r8\n\t"
        "	movs r3, #0\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	str r5, [sp]\n\t"
        "	str r4, [sp, #4]\n\t"
        "	str r5, [sp, #8]\n\t"
        "	movs r0, #1\n\t"
        "	movs r1, #1\n\t"
        "	adds r2, r6, #0\n\t"
        "	movs r3, #0x64\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	movs r0, #1\n\t"
        "	bl SoundCheck_PutWindowTilemapAndCopy\n\t"
        "	movs r0, #2\n\t"
        "	movs r1, #0\n\t"
        "	bl SetStandardWindowBorderStyle\n\t"
        "	str r5, [sp]\n\t"
        "	str r4, [sp, #4]\n\t"
        "	str r5, [sp, #8]\n\t"
        "	movs r0, #2\n\t"
        "	movs r1, #1\n\t"
        "	mov r2, sb\n\t"
        "	movs r3, #0\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	str r5, [sp]\n\t"
        "	str r4, [sp, #4]\n\t"
        "	str r5, [sp, #8]\n\t"
        "	movs r0, #2\n\t"
        "	movs r1, #1\n\t"
        "	adds r2, r6, #0\n\t"
        "	movs r3, #0x64\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	movs r0, #2\n\t"
        "	bl SoundCheck_PutWindowTilemapAndCopy\n\t"
        "	movs r0, #0x40\n\t"
        "	movs r1, #0xef\n\t"
        "	bl SetGpuReg\n\t"
        "	movs r0, #0x44\n\t"
        "	movs r1, #0x30\n\t"
        "	bl SetGpuReg\n\t"
        "	movs r0, #0\n\t"
        "	bl SoundCheck_SetHighlight\n\t"
        "	ldr r1, _080E85EC\n\t"
        "	mov r2, sl\n\t"
        "	lsls r0, r2, #2\n\t"
        "	add r0, sl\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r1, _080E85F0\n\t"
        "	str r1, [r0]\n\t"
        "_080E85C2:\n\t"
        "	add sp, #0x48\n\t"
        "	pop {r3, r4, r5}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	mov sl, r5\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080E85D4: .4byte sText_SoundCheckControls\n\t"
        "_080E85D8: .4byte sText_Bgm\n\t"
        "_080E85DC: .4byte sText_Se\n\t"
        "_080E85E0: .4byte sText_PageControls\n\t"
        "_080E85E4: .4byte sText_DriverTestControls\n\t"
        "_080E85E8: .4byte gPaletteFade\n\t"
        "_080E85EC: .4byte gTasks\n\t"
        "_080E85F0: .4byte Task_SoundCheckDrawSelection + 1\n\t"
        ".syntax divided\n\t"
    );
}

static void Task_SoundCheckDrawSelection(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    FillWindowPixelRect(1, PIXEL_FILL(1), 0, 14, 224, 12);
    SoundCheck_PrintId(task->data[1] + SOUND_CHECK_MUSIC_ID_BASE, 1);
    SoundCheck_PrintName(sMusicNames[task->data[1]], 1);
    FillWindowPixelRect(2, PIXEL_FILL(1), 0, 14, 224, 12);
    SoundCheck_PrintId(task->data[2], 2);
    SoundCheck_PrintName(sSoundEffectNames[task->data[2]], 2);
    task->func = Task_SoundCheckInput;
}

static __attribute__((naked)) bool8 SoundCheck_HandleInput(u8 taskId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	sub sp, #4\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	lsls r1, r0, #2\n\t"
        "	adds r1, r1, r0\n\t"
        "	lsls r1, r1, #3\n\t"
        "	ldr r0, _080E86BC\n\t"
        "	adds r5, r1, r0\n\t"
        "	ldr r6, _080E86C0\n\t"
        "	ldrh r2, [r6, #0x2e]\n\t"
        "	movs r0, #0x80\n\t"
        "	lsls r0, r0, #1\n\t"
        "	ands r0, r2\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r1, r0, #0x10\n\t"
        "	cmp r1, #0\n\t"
        "	beq _080E86C8\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	strh r1, [r5, #0x24]\n\t"
        "	strh r0, [r5, #0x26]\n\t"
        "_080E86B4:\n\t"
        "	ldr r0, _080E86C4\n\t"
        "	str r0, [r5]\n\t"
        "	b _080E8868\n\t"
        "	.align 2, 0\n\t"
        "_080E86BC: .4byte gTasks\n\t"
        "_080E86C0: .4byte gMain\n\t"
        "_080E86C4: .4byte Task_InitSoundCheckTest + 1\n\t"
        "_080E86C8:\n\t"
        "	movs r0, #0x80\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ands r0, r2\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E86D8\n\t"
        "	strh r1, [r5, #0x24]\n\t"
        "	strh r1, [r5, #0x26]\n\t"
        "	b _080E86B4\n\t"
        "_080E86D8:\n\t"
        "	movs r7, #1\n\t"
        "	movs r4, #1\n\t"
        "	ands r4, r2\n\t"
        "	cmp r4, #0\n\t"
        "	beq _080E878C\n\t"
        "	movs r1, #8\n\t"
        "	ldrsh r0, [r5, r1]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E8722\n\t"
        "	movs r2, #0x10\n\t"
        "	ldrsh r0, [r5, r2]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E870C\n\t"
        "	movs r3, #0xc\n\t"
        "	ldrsh r4, [r5, r3]\n\t"
        "	cmp r4, #0\n\t"
        "	beq _080E8702\n\t"
        "	ldrh r0, [r5, #0x10]\n\t"
        "	bl m4aSongNumStop\n\t"
        "	b _080E8716\n\t"
        "_080E8702:\n\t"
        "	ldrh r0, [r5, #0x10]\n\t"
        "	bl m4aSongNumStop\n\t"
        "	strh r4, [r5, #0x10]\n\t"
        "	b _080E8868\n\t"
        "_080E870C:\n\t"
        "	movs r1, #0xc\n\t"
        "	ldrsh r0, [r5, r1]\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080E8716\n\t"
        "	b _080E8868\n\t"
        "_080E8716:\n\t"
        "	ldrh r0, [r5, #0xc]\n\t"
        "	bl m4aSongNumStart\n\t"
        "	ldrh r0, [r5, #0xc]\n\t"
        "	strh r0, [r5, #0x10]\n\t"
        "	b _080E8868\n\t"
        "_080E8722:\n\t"
        "	ldrh r1, [r5, #0xe]\n\t"
        "	movs r2, #0xe\n\t"
        "	ldrsh r0, [r5, r2]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E8768\n\t"
        "	movs r3, #0xa\n\t"
        "	ldrsh r4, [r5, r3]\n\t"
        "	cmp r4, #0\n\t"
        "	beq _080E8754\n\t"
        "	ldr r0, _080E8750\n\t"
        "	adds r4, r0, #0\n\t"
        "	adds r0, r1, r4\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	bl m4aSongNumStop\n\t"
        "	ldrh r1, [r5, #0xa]\n\t"
        "	adds r4, r4, r1\n\t"
        "	lsls r4, r4, #0x10\n\t"
        "	lsrs r4, r4, #0x10\n\t"
        "	adds r0, r4, #0\n\t"
        "	b _080E877C\n\t"
        "	.align 2, 0\n\t"
        "_080E8750: .4byte " SOUND_CHECK_ASM_STRINGIFY(SOUND_CHECK_MUSIC_ID_BASE) "\n\t"
        "_080E8754:\n\t"
        "	ldr r2, _080E8764\n\t"
        "	adds r0, r1, r2\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	bl m4aSongNumStop\n\t"
        "	strh r4, [r5, #0xe]\n\t"
        "	b _080E8868\n\t"
        "	.align 2, 0\n\t"
        "_080E8764: .4byte " SOUND_CHECK_ASM_STRINGIFY(SOUND_CHECK_MUSIC_ID_BASE) "\n\t"
        "_080E8768:\n\t"
        "	ldrh r1, [r5, #0xa]\n\t"
        "	movs r3, #0xa\n\t"
        "	ldrsh r0, [r5, r3]\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080E8774\n\t"
        "	b _080E8868\n\t"
        "_080E8774:\n\t"
        "	ldr r2, _080E8788\n\t"
        "	adds r0, r1, r2\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "_080E877C:\n\t"
        "	bl m4aSongNumStart\n\t"
        "	ldrh r0, [r5, #0xa]\n\t"
        "	strh r0, [r5, #0xe]\n\t"
        "	b _080E8868\n\t"
        "	.align 2, 0\n\t"
        "_080E8788: .4byte " SOUND_CHECK_ASM_STRINGIFY(SOUND_CHECK_MUSIC_ID_BASE) "\n\t"
        "_080E878C:\n\t"
        "	movs r0, #2\n\t"
        "	ands r0, r2\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E87B4\n\t"
        "	movs r0, #5\n\t"
        "	bl m4aSongNumStart\n\t"
        "	movs r0, #1\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	str r4, [sp]\n\t"
        "	movs r1, #0\n\t"
        "	movs r2, #0\n\t"
        "	movs r3, #0x10\n\t"
        "	bl BeginNormalPaletteFade\n\t"
        "	ldr r0, _080E87B0\n\t"
        "	str r0, [r5]\n\t"
        "	b _080E8868\n\t"
        "	.align 2, 0\n\t"
        "_080E87B0: .4byte Task_ExitSoundCheck + 1\n\t"
        "_080E87B4:\n\t"
        "	ldrh r1, [r6, #0x30]\n\t"
        "	movs r0, #0xc0\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E87CE\n\t"
        "	ldrh r0, [r5, #8]\n\t"
        "	eors r0, r7\n\t"
        "	strh r0, [r5, #8]\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	bl SoundCheck_SetHighlight\n\t"
        "	b _080E8868\n\t"
        "_080E87CE:\n\t"
        "	movs r0, #0x10\n\t"
        "	ands r0, r1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r3, r0, #0x10\n\t"
        "	cmp r3, #0\n\t"
        "	beq _080E880E\n\t"
        "	movs r3, #8\n\t"
        "	ldrsh r0, [r5, r3]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E87FC\n\t"
        "	ldrh r1, [r5, #0xc]\n\t"
        "	movs r2, #0xc\n\t"
        "	ldrsh r0, [r5, r2]\n\t"
        "	cmp r0, #0\n\t"
        "	ble _080E87F2\n\t"
        "	subs r0, r1, #1\n\t"
        "	strh r0, [r5, #0xc]\n\t"
        "	b _080E8848\n\t"
        "_080E87F2:\n\t"
        "	ldr r0, _080E87F8\n\t"
        "	strh r0, [r5, #0xc]\n\t"
        "	b _080E8848\n\t"
        "	.align 2, 0\n\t"
        "_080E87F8: .4byte " SOUND_CHECK_ASM_STRINGIFY(SOUND_CHECK_MAX_SE_ID) "\n\t"
        "_080E87FC:\n\t"
        "	ldrh r1, [r5, #0xa]\n\t"
        "	movs r3, #0xa\n\t"
        "	ldrsh r0, [r5, r3]\n\t"
        "	cmp r0, #0\n\t"
        "	ble _080E880A\n\t"
        "	subs r0, r1, #1\n\t"
        "	b _080E8842\n\t"
        "_080E880A:\n\t"
        "	movs r0, #" SOUND_CHECK_ASM_STRINGIFY(SOUND_CHECK_MAX_MUSIC_INDEX) "\n\t"
        "	b _080E8842\n\t"
        "_080E880E:\n\t"
        "	movs r0, #0x20\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E884C\n\t"
        "	movs r0, #8\n\t"
        "	ldrsh r1, [r5, r0]\n\t"
        "	cmp r1, #0\n\t"
        "	beq _080E8836\n\t"
        "	ldrh r2, [r5, #0xc]\n\t"
        "	movs r0, #0xc\n\t"
        "	ldrsh r1, [r5, r0]\n\t"
        "	movs r0, #" SOUND_CHECK_ASM_STRINGIFY((SOUND_CHECK_MAX_SE_ID - 1) / 2) "\n\t"
        "	lsls r0, r0, #1\n\t"
        "	cmp r1, r0\n\t"
        "	bgt _080E8832\n\t"
        "	adds r0, r2, #1\n\t"
        "	strh r0, [r5, #0xc]\n\t"
        "	b _080E8848\n\t"
        "_080E8832:\n\t"
        "	strh r3, [r5, #0xc]\n\t"
        "	b _080E8848\n\t"
        "_080E8836:\n\t"
        "	ldrh r2, [r5, #0xa]\n\t"
        "	movs r3, #0xa\n\t"
        "	ldrsh r0, [r5, r3]\n\t"
        "	cmp r0, #" SOUND_CHECK_ASM_STRINGIFY(SOUND_CHECK_MAX_MUSIC_INDEX - 1) "\n\t"
        "	bgt _080E8846\n\t"
        "	adds r0, r2, #1\n\t"
        "_080E8842:\n\t"
        "	strh r0, [r5, #0xa]\n\t"
        "	b _080E8848\n\t"
        "_080E8846:\n\t"
        "	strh r1, [r5, #0xa]\n\t"
        "_080E8848:\n\t"
        "	movs r0, #1\n\t"
        "	b _080E886A\n\t"
        "_080E884C:\n\t"
        "	ldrh r1, [r6, #0x2c]\n\t"
        "	movs r0, #4\n\t"
        "	ands r0, r1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r1, r0, #0x10\n\t"
        "	cmp r1, #0\n\t"
        "	beq _080E8864\n\t"
        "	ldr r0, _080E8860\n\t"
        "	strb r7, [r0]\n\t"
        "	b _080E8868\n\t"
        "	.align 2, 0\n\t"
        "_080E8860: .4byte sSoundCheckAudioUpdateEnabled\n\t"
        "_080E8864:\n\t"
        "	ldr r0, _080E8874\n\t"
        "	strb r1, [r0]\n\t"
        "_080E8868:\n\t"
        "	movs r0, #0\n\t"
        "_080E886A:\n\t"
        "	add sp, #4\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        "	.align 2, 0\n\t"
        "_080E8874: .4byte sSoundCheckAudioUpdateEnabled\n\t"
        ".syntax divided\n\t"
    );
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

    switch (task->data[15])
    {
    case 0:
        for (i = 0; i < 3; i++)
            SoundCheck_ClearAndRemoveWindow(i);
        FreeAllWindowBuffers();
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        task->data[15]++;
        break;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy() == TRUE)
            break;
        InitWindows(sDriverWindowTemplates);
        SetStandardWindowBorderStyle(0, TRUE);
        task->data[15]++;
        break;
    case 2:
        ShowBg(0);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON);
        if (task->data[14] == 0)
            task->func = Task_InitStereoTest;
        else
            task->func = Task_InitCryDriverTest;
        break;
    }
}

static __attribute__((naked)) void Task_InitCryDriverTest(u8 taskId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sl\n\t"
        "	mov r6, sb\n\t"
        "	mov r5, r8\n\t"
        "	push {r5, r6, r7}\n\t"
        "	sub sp, #0xdc\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	str r0, [sp, #0xb4]\n\t"
        "	ldr r1, _080E8D10\n\t"
        "	add r0, sp, #0xc\n\t"
        "	movs r2, #0xa\n\t"
        "	bl memcpy\n\t"
        "	add r7, sp, #0x18\n\t"
        "	ldr r1, _080E8D14\n\t"
        "	adds r0, r7, #0\n\t"
        "	movs r2, #0xb\n\t"
        "	bl memcpy\n\t"
        "	mov r0, sp\n\t"
        "	adds r0, #0x24\n\t"
        "	str r0, [sp, #0xb8]\n\t"
        "	ldr r1, _080E8D18\n\t"
        "	movs r2, #0xa\n\t"
        "	bl memcpy\n\t"
        "	mov r2, sp\n\t"
        "	adds r2, #0x30\n\t"
        "	str r2, [sp, #0xbc]\n\t"
        "	ldr r1, _080E8D1C\n\t"
        "	adds r0, r2, #0\n\t"
        "	movs r2, #0xa\n\t"
        "	bl memcpy\n\t"
        "	mov r0, sp\n\t"
        "	adds r0, #0x3c\n\t"
        "	str r0, [sp, #0xc0]\n\t"
        "	ldr r1, _080E8D20\n\t"
        "	movs r2, #0xa\n\t"
        "	bl memcpy\n\t"
        "	mov r2, sp\n\t"
        "	adds r2, #0x48\n\t"
        "	str r2, [sp, #0xc4]\n\t"
        "	ldr r1, _080E8D24\n\t"
        "	adds r0, r2, #0\n\t"
        "	movs r2, #0xa\n\t"
        "	bl memcpy\n\t"
        "	mov r0, sp\n\t"
        "	adds r0, #0x54\n\t"
        "	str r0, [sp, #0xc8]\n\t"
        "	ldr r1, _080E8D28\n\t"
        "	movs r2, #0xa\n\t"
        "	bl memcpy\n\t"
        "	mov r2, sp\n\t"
        "	adds r2, #0x60\n\t"
        "	str r2, [sp, #0xcc]\n\t"
        "	ldr r1, _080E8D2C\n\t"
        "	adds r0, r2, #0\n\t"
        "	movs r2, #0xa\n\t"
        "	bl memcpy\n\t"
        "	mov r0, sp\n\t"
        "	adds r0, #0x6c\n\t"
        "	str r0, [sp, #0xd0]\n\t"
        "	ldr r1, _080E8D30\n\t"
        "	movs r2, #0xa\n\t"
        "	bl memcpy\n\t"
        "	mov r2, sp\n\t"
        "	adds r2, #0x78\n\t"
        "	str r2, [sp, #0xd4]\n\t"
        "	ldr r1, _080E8D34\n\t"
        "	adds r0, r2, #0\n\t"
        "	movs r2, #0xa\n\t"
        "	bl memcpy\n\t"
        "	mov r0, sp\n\t"
        "	adds r0, #0x84\n\t"
        "	str r0, [sp, #0xd8]\n\t"
        "	ldr r1, _080E8D38\n\t"
        "	movs r2, #0xa\n\t"
        "	bl memcpy\n\t"
        "	add r6, sp, #0x90\n\t"
        "	ldr r1, _080E8D3C\n\t"
        "	adds r0, r6, #0\n\t"
        "	movs r2, #9\n\t"
        "	bl memcpy\n\t"
        "	add r2, sp, #0x9c\n\t"
        "	mov r8, r2\n\t"
        "	ldr r1, _080E8D40\n\t"
        "	mov r0, r8\n\t"
        "	movs r2, #9\n\t"
        "	bl memcpy\n\t"
        "	add r0, sp, #0xa8\n\t"
        "	mov sl, r0\n\t"
        "	ldr r1, _080E8D44\n\t"
        "	movs r2, #9\n\t"
        "	bl memcpy\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #0\n\t"
        "	bl SetStandardWindowBorderStyle\n\t"
        "	movs r2, #0x10\n\t"
        "	str r2, [sp]\n\t"
        "	movs r5, #0xff\n\t"
        "	str r5, [sp, #4]\n\t"
        "	movs r4, #0\n\t"
        "	str r4, [sp, #8]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	add r2, sp, #0xc\n\t"
        "	movs r3, #0x88\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	movs r0, #0x20\n\t"
        "	mov sb, r0\n\t"
        "	str r0, [sp]\n\t"
        "	str r5, [sp, #4]\n\t"
        "	str r4, [sp, #8]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	adds r2, r7, #0\n\t"
        "	movs r3, #0x88\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	movs r2, #0x50\n\t"
        "	str r2, [sp]\n\t"
        "	str r5, [sp, #4]\n\t"
        "	str r4, [sp, #8]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	adds r2, r6, #0\n\t"
        "	movs r3, #0x88\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	movs r7, #0x60\n\t"
        "	str r7, [sp]\n\t"
        "	str r5, [sp, #4]\n\t"
        "	str r4, [sp, #8]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	mov r2, r8\n\t"
        "	movs r3, #0x88\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	movs r6, #0x70\n\t"
        "	str r6, [sp]\n\t"
        "	str r5, [sp, #4]\n\t"
        "	str r4, [sp, #8]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	mov r2, sl\n\t"
        "	movs r3, #0x88\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	str r4, [sp]\n\t"
        "	str r5, [sp, #4]\n\t"
        "	str r4, [sp, #8]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	ldr r2, [sp, #0xb8]\n\t"
        "	movs r3, #8\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	movs r0, #0x10\n\t"
        "	str r0, [sp]\n\t"
        "	str r5, [sp, #4]\n\t"
        "	str r4, [sp, #8]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	ldr r2, [sp, #0xbc]\n\t"
        "	movs r3, #8\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	mov r2, sb\n\t"
        "	str r2, [sp]\n\t"
        "	str r5, [sp, #4]\n\t"
        "	str r4, [sp, #8]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	ldr r2, [sp, #0xc0]\n\t"
        "	movs r3, #8\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	movs r0, #0x30\n\t"
        "	str r0, [sp]\n\t"
        "	str r5, [sp, #4]\n\t"
        "	str r4, [sp, #8]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	ldr r2, [sp, #0xc4]\n\t"
        "	movs r3, #8\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	movs r0, #0x40\n\t"
        "	str r0, [sp]\n\t"
        "	str r5, [sp, #4]\n\t"
        "	str r4, [sp, #8]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	ldr r2, [sp, #0xc8]\n\t"
        "	movs r3, #8\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	movs r0, #0x50\n\t"
        "	str r0, [sp]\n\t"
        "	str r5, [sp, #4]\n\t"
        "	str r4, [sp, #8]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	ldr r2, [sp, #0xcc]\n\t"
        "	movs r3, #8\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	str r7, [sp]\n\t"
        "	str r5, [sp, #4]\n\t"
        "	str r4, [sp, #8]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	ldr r2, [sp, #0xd0]\n\t"
        "	movs r3, #8\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	str r6, [sp]\n\t"
        "	str r5, [sp, #4]\n\t"
        "	str r4, [sp, #8]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	ldr r2, [sp, #0xd4]\n\t"
        "	movs r3, #8\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	movs r0, #0x80\n\t"
        "	str r0, [sp]\n\t"
        "	str r5, [sp, #4]\n\t"
        "	str r4, [sp, #8]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	ldr r2, [sp, #0xd8]\n\t"
        "	movs r3, #8\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	movs r0, #0x40\n\t"
        "	movs r1, #0xf0\n\t"
        "	bl SetGpuReg\n\t"
        "	movs r0, #0x44\n\t"
        "	movs r1, #0xa0\n\t"
        "	bl SetGpuReg\n\t"
        "	ldr r0, _080E8D48\n\t"
        "	strb r4, [r0]\n\t"
        "	ldr r0, _080E8D4C\n\t"
        "	strb r4, [r0]\n\t"
        "	ldr r0, _080E8D50\n\t"
        "	str r4, [r0]\n\t"
        "	ldr r0, _080E8D54\n\t"
        "	strb r4, [r0]\n\t"
        "	ldr r1, _080E8D58\n\t"
        "	movs r0, #1\n\t"
        "	strb r0, [r1]\n\t"
        "	ldr r0, _080E8D5C\n\t"
        "	str r4, [r0]\n\t"
        "	movs r1, #0x78\n\t"
        "	str r1, [r0, #4]\n\t"
        "	str r4, [r0, #8]\n\t"
        "	movs r1, #0xf0\n\t"
        "	lsls r1, r1, #6\n\t"
        "	str r1, [r0, #0xc]\n\t"
        "	movs r1, #0xb4\n\t"
        "	str r1, [r0, #0x10]\n\t"
        "	str r4, [r0, #0x18]\n\t"
        "	str r4, [r0, #0x14]\n\t"
        "	str r4, [r0, #0x1c]\n\t"
        "	movs r1, #2\n\t"
        "	str r1, [r0, #0x20]\n\t"
        "	bl SoundCheck_DrawCryParameters\n\t"
        "	movs r0, #9\n\t"
        "	str r0, [sp]\n\t"
        "	str r4, [sp, #4]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	movs r2, #0\n\t"
        "	movs r3, #0\n\t"
        "	bl InitMenuDefaultCursorHeight\n\t"
        "	ldr r1, _080E8D60\n\t"
        "	ldr r2, [sp, #0xb4]\n\t"
        "	lsls r0, r2, #2\n\t"
        "	adds r0, r0, r2\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r1, _080E8D64\n\t"
        "	str r1, [r0]\n\t"
        "	add sp, #0xdc\n\t"
        "	pop {r3, r4, r5}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	mov sl, r5\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080E8D10: .4byte sText_BToReturn\n\t"
        "_080E8D14: .4byte sText_AToPlay\n\t"
        "_080E8D18: .4byte sText_Voice\n\t"
        "_080E8D1C: .4byte sText_Volume\n\t"
        "_080E8D20: .4byte sText_Panpot\n\t"
        "_080E8D24: .4byte sText_Pitch\n\t"
        "_080E8D28: .4byte sText_Length\n\t"
        "_080E8D2C: .4byte sText_Release\n\t"
        "_080E8D30: .4byte sText_Progress\n\t"
        "_080E8D34: .4byte sText_Chorus\n\t"
        "_080E8D38: .4byte sText_Priority\n\t"
        "_080E8D3C: .4byte sText_Playing\n\t"
        "_080E8D40: .4byte sText_Reverse\n\t"
        "_080E8D44: .4byte sText_Stereo\n\t"
        "_080E8D48: .4byte sSoundCheckCryPlaying\n\t"
        "_080E8D4C: .4byte sSoundCheckCryState\n\t"
        "_080E8D50: .4byte sSoundCheckCryPlayer\n\t"
        "_080E8D54: .4byte sSoundCheckReverseCry\n\t"
        "_080E8D58: .4byte sSoundCheckStereoState\n\t"
        "_080E8D5C: .4byte sSoundCheckState\n\t"
        "_080E8D60: .4byte gTasks\n\t"
        "_080E8D64: .4byte Task_CryDriverTest + 1\n\t"
        ".syntax divided\n\t"
    );
}

static __attribute__((naked)) void Task_CryDriverTest(u8 taskId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r2, r0, #0x18\n\t"
        "	ldr r1, _080E8D90\n\t"
        "	ldrh r3, [r1, #0x2e]\n\t"
        "	movs r0, #2\n\t"
        "	ands r0, r3\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E8D9C\n\t"
        "	ldr r1, _080E8D94\n\t"
        "	lsls r0, r2, #2\n\t"
        "	adds r0, r0, r2\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #0\n\t"
        "	strh r1, [r0, #0x26]\n\t"
        "	ldr r1, _080E8D98\n\t"
        "	str r1, [r0]\n\t"
        "	b _080E8F8E\n\t"
        "	.align 2, 0\n\t"
        "_080E8D90: .4byte gMain\n\t"
        "_080E8D94: .4byte gTasks\n\t"
        "_080E8D98: .4byte Task_ReturnToSoundCheck + 1\n\t"
        "_080E8D9C:\n\t"
        "	ldrh r1, [r1, #0x30]\n\t"
        "	movs r0, #0x40\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E8DB0\n\t"
        "	movs r0, #1\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	bl Menu_MoveCursorNoWrapAround\n\t"
        "	b _080E8F8E\n\t"
        "_080E8DB0:\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E8DC0\n\t"
        "	movs r0, #1\n\t"
        "	bl Menu_MoveCursorNoWrapAround\n\t"
        "	b _080E8F8E\n\t"
        "_080E8DC0:\n\t"
        "	movs r0, #8\n\t"
        "	ands r0, r3\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E8DDC\n\t"
        "	ldr r0, _080E8DD8\n\t"
        "	ldrb r1, [r0]\n\t"
        "	movs r2, #1\n\t"
        "	eors r1, r2\n\t"
        "	strb r1, [r0]\n\t"
        "	bl SoundCheck_DrawCryParameters\n\t"
        "	b _080E8F8E\n\t"
        "	.align 2, 0\n\t"
        "_080E8DD8: .4byte sSoundCheckReverseCry\n\t"
        "_080E8DDC:\n\t"
        "	movs r0, #4\n\t"
        "	ands r0, r3\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E8E00\n\t"
        "	ldr r4, _080E8DFC\n\t"
        "	ldrb r0, [r4]\n\t"
        "	movs r1, #1\n\t"
        "	eors r0, r1\n\t"
        "	strb r0, [r4]\n\t"
        "	bl SoundCheck_DrawCryParameters\n\t"
        "	ldrb r0, [r4]\n\t"
        "	bl SetPokemonCryStereo\n\t"
        "	b _080E8F8E\n\t"
        "	.align 2, 0\n\t"
        "_080E8DFC: .4byte sSoundCheckStereoState\n\t"
        "_080E8E00:\n\t"
        "	movs r0, #0x80\n\t"
        "	lsls r0, r0, #1\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E8E0E\n\t"
        "	movs r0, #0xa\n\t"
        "	b _080E8E36\n\t"
        "_080E8E0E:\n\t"
        "	movs r0, #0x80\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E8E1E\n\t"
        "	movs r0, #0xa\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	b _080E8E36\n\t"
        "_080E8E1E:\n\t"
        "	movs r0, #0x20\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E8E2C\n\t"
        "	movs r0, #1\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	b _080E8E36\n\t"
        "_080E8E2C:\n\t"
        "	movs r0, #0x10\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E8E40\n\t"
        "	movs r0, #1\n\t"
        "_080E8E36:\n\t"
        "	bl SoundCheck_AdjustCryParameter\n\t"
        "	bl SoundCheck_DrawCryParameters\n\t"
        "	b _080E8F8E\n\t"
        "_080E8E40:\n\t"
        "	movs r0, #1\n\t"
        "	ands r0, r3\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080E8E4A\n\t"
        "	b _080E8F6A\n\t"
        "_080E8E4A:\n\t"
        "	ldr r4, _080E8EAC\n\t"
        "	ldrb r0, [r4, #4]\n\t"
        "	bl SetPokemonCryVolume\n\t"
        "	movs r0, #8\n\t"
        "	ldrsb r0, [r4, r0]\n\t"
        "	bl SetPokemonCryPanpot\n\t"
        "	movs r1, #0xc\n\t"
        "	ldrsh r0, [r4, r1]\n\t"
        "	bl SetPokemonCryPitch\n\t"
        "	ldrh r0, [r4, #0x10]\n\t"
        "	bl SetPokemonCryLength\n\t"
        "	ldr r0, [r4, #0x18]\n\t"
        "	bl SetPokemonCryProgress\n\t"
        "	ldrb r0, [r4, #0x14]\n\t"
        "	bl SetPokemonCryRelease\n\t"
        "	movs r0, #0x1c\n\t"
        "	ldrsb r0, [r4, r0]\n\t"
        "	bl SetPokemonCryChorus\n\t"
        "	ldr r0, [r4, #0x20]\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	bl SetPokemonCryPriority\n\t"
        "	ldr r4, [r4]\n\t"
        "	adds r0, r4, #0\n\t"
        "	cmp r4, #0\n\t"
        "	bge _080E8E90\n\t"
        "	adds r0, #0x7f\n\t"
        "_080E8E90:\n\t"
        "	asrs r2, r0, #7\n\t"
        "	lsls r0, r2, #7\n\t"
        "	subs r0, r4, r0\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r1, r0, #0x18\n\t"
        "	lsls r0, r2, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #1\n\t"
        "	beq _080E8EE4\n\t"
        "	cmp r0, #1\n\t"
        "	bgt _080E8EB0\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E8EBA\n\t"
        "	b _080E8F6A\n\t"
        "	.align 2, 0\n\t"
        "_080E8EAC: .4byte sSoundCheckState\n\t"
        "_080E8EB0:\n\t"
        "	cmp r0, #2\n\t"
        "	beq _080E8F10\n\t"
        "	cmp r0, #3\n\t"
        "	beq _080E8F3C\n\t"
        "	b _080E8F6A\n\t"
        "_080E8EBA:\n\t"
        "	ldr r0, _080E8ECC\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E8ED4\n\t"
        "	lsls r0, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _080E8ED0\n\t"
        "	b _080E8F60\n\t"
        "	.align 2, 0\n\t"
        "_080E8ECC: .4byte sSoundCheckReverseCry\n\t"
        "_080E8ED0: .4byte gCryTable_Reverse\n\t"
        "_080E8ED4:\n\t"
        "	lsls r0, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _080E8EE0\n\t"
        "	b _080E8F60\n\t"
        "	.align 2, 0\n\t"
        "_080E8EE0: .4byte gCryTable\n\t"
        "_080E8EE4:\n\t"
        "	ldr r0, _080E8EF8\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E8F00\n\t"
        "	lsls r0, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _080E8EFC\n\t"
        "	b _080E8F60\n\t"
        "	.align 2, 0\n\t"
        "_080E8EF8: .4byte sSoundCheckReverseCry\n\t"
        "_080E8EFC: .4byte gCryTable_Reverse + 0x600\n\t"
        "_080E8F00:\n\t"
        "	lsls r0, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _080E8F0C\n\t"
        "	b _080E8F60\n\t"
        "	.align 2, 0\n\t"
        "_080E8F0C: .4byte gCryTable + 0x600\n\t"
        "_080E8F10:\n\t"
        "	ldr r0, _080E8F24\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E8F2C\n\t"
        "	lsls r0, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _080E8F28\n\t"
        "	b _080E8F60\n\t"
        "	.align 2, 0\n\t"
        "_080E8F24: .4byte sSoundCheckReverseCry\n\t"
        "_080E8F28: .4byte gCryTable_Reverse + 0xC00\n\t"
        "_080E8F2C:\n\t"
        "	lsls r0, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _080E8F38\n\t"
        "	b _080E8F60\n\t"
        "	.align 2, 0\n\t"
        "_080E8F38: .4byte gCryTable + 0xC00\n\t"
        "_080E8F3C:\n\t"
        "	ldr r0, _080E8F50\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E8F58\n\t"
        "	lsls r0, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _080E8F54\n\t"
        "	b _080E8F60\n\t"
        "	.align 2, 0\n\t"
        "_080E8F50: .4byte sSoundCheckReverseCry\n\t"
        "_080E8F54: .4byte gCryTable_Reverse + 0x1200\n\t"
        "_080E8F58:\n\t"
        "	lsls r0, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _080E8F94\n\t"
        "_080E8F60:\n\t"
        "	adds r0, r0, r1\n\t"
        "	bl SetPokemonCryTone\n\t"
        "	ldr r1, _080E8F98\n\t"
        "	str r0, [r1]\n\t"
        "_080E8F6A:\n\t"
        "	ldr r0, _080E8F98\n\t"
        "	ldr r0, [r0]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E8F8E\n\t"
        "	ldr r5, _080E8F9C\n\t"
        "	bl IsPokemonCryPlaying\n\t"
        "	strb r0, [r5]\n\t"
        "	ldr r4, _080E8FA0\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	ldrb r1, [r4]\n\t"
        "	cmp r0, r1\n\t"
        "	beq _080E8F8A\n\t"
        "	bl SoundCheck_DrawCryParameters\n\t"
        "_080E8F8A:\n\t"
        "	ldrb r0, [r5]\n\t"
        "	strb r0, [r4]\n\t"
        "_080E8F8E:\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080E8F94: .4byte gCryTable + 0x1200\n\t"
        "_080E8F98: .4byte sSoundCheckCryPlayer\n\t"
        "_080E8F9C: .4byte sSoundCheckCryPlaying\n\t"
        "_080E8FA0: .4byte sSoundCheckCryState\n\t"
        ".syntax divided\n\t"
    );
}

static __attribute__((naked)) void SoundCheck_AdjustCryParameter(s8 delta)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	sub sp, #0x40\n\t"
        "	adds r4, r0, #0\n\t"
        "	lsls r4, r4, #0x18\n\t"
        "	lsrs r4, r4, #0x18\n\t"
        "	ldr r1, _080E9004\n\t"
        "	mov r0, sp\n\t"
        "	movs r2, #0x40\n\t"
        "	bl memcpy\n\t"
        "	bl Menu_GetCursorPos\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r2, r0, #0x18\n\t"
        "	adds r5, r2, #0\n\t"
        "	ldr r1, _080E9008\n\t"
        "	lsls r0, r2, #2\n\t"
        "	adds r3, r0, r1\n\t"
        "	lsls r4, r4, #0x18\n\t"
        "	asrs r4, r4, #0x18\n\t"
        "	ldr r1, [r3]\n\t"
        "	adds r1, r1, r4\n\t"
        "	str r1, [r3]\n\t"
        "	lsls r0, r2, #1\n\t"
        "	adds r0, #1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	mov r6, sp\n\t"
        "	adds r4, r6, r0\n\t"
        "	ldr r0, [r4]\n\t"
        "	cmp r1, r0\n\t"
        "	ble _080E8FEA\n\t"
        "	lsls r0, r2, #3\n\t"
        "	add r0, sp\n\t"
        "	ldr r0, [r0]\n\t"
        "	str r0, [r3]\n\t"
        "_080E8FEA:\n\t"
        "	lsls r0, r5, #3\n\t"
        "	add r0, sp\n\t"
        "	ldr r1, [r3]\n\t"
        "	ldr r0, [r0]\n\t"
        "	cmp r1, r0\n\t"
        "	bge _080E8FFA\n\t"
        "	ldr r0, [r4]\n\t"
        "	str r0, [r3]\n\t"
        "_080E8FFA:\n\t"
        "	add sp, #0x40\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080E9004: .4byte sDriverParameterRanges\n\t"
        "_080E9008: .4byte sSoundCheckState\n\t"
        ".syntax divided\n\t"
    );
}

static void SoundCheck_DrawCryParameters(void)
{
    SoundCheck_PrintNumber(sSoundCheckState[0] + 1, 80, 0, 5);
    SoundCheck_PrintNumber(sSoundCheckState[1], 80, 16, 5);
    SoundCheck_PrintNumber(sSoundCheckState[2], 80, 32, 5);
    SoundCheck_PrintNumber(sSoundCheckState[3], 80, 48, 5);
    SoundCheck_PrintNumber(sSoundCheckState[4], 80, 64, 5);
    SoundCheck_PrintNumber(sSoundCheckState[5], 80, 80, 5);
    SoundCheck_PrintNumber(sSoundCheckState[6], 80, 96, 5);
    SoundCheck_PrintNumber(sSoundCheckState[7], 80, 112, 5);
    SoundCheck_PrintNumber(sSoundCheckState[8], 80, 128, 5);
    SoundCheck_PrintNumber(sSoundCheckCryPlaying, 200, 80, 1);
    SoundCheck_PrintNumber(sSoundCheckReverseCry, 200, 96, 1);
    SoundCheck_PrintNumber(sSoundCheckStereoState, 200, 112, 1);
}

static __attribute__((naked)) void SoundCheck_PrintNumber(s32 value, u16 x, u16 y, u8 digits)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sl\n\t"
        "	mov r6, sb\n\t"
        "	mov r5, r8\n\t"
        "	push {r5, r6, r7}\n\t"
        "	sub sp, #0x38\n\t"
        "	mov r8, r0\n\t"
        "	lsls r1, r1, #0x10\n\t"
        "	lsrs r6, r1, #0x10\n\t"
        "	lsls r2, r2, #0x10\n\t"
        "	lsrs r2, r2, #0x10\n\t"
        "	lsls r3, r3, #0x18\n\t"
        "	lsrs r7, r3, #0x18\n\t"
        "	add r1, sp, #0xc\n\t"
        "	ldr r0, _080E91E0\n\t"
        "	ldm r0!, {r3, r4, r5}\n\t"
        "	stm r1!, {r3, r4, r5}\n\t"
        "	ldm r0!, {r3, r4, r5}\n\t"
        "	stm r1!, {r3, r4, r5}\n\t"
        "	movs r5, #0\n\t"
        "	add r0, sp, #0x24\n\t"
        "	mov sb, r0\n\t"
        "	cmp r5, r7\n\t"
        "	bgt _080E9108\n\t"
        "	mov r4, sb\n\t"
        "	movs r3, #0\n\t"
        "_080E90F4:\n\t"
        "	lsls r0, r5, #0x18\n\t"
        "	asrs r0, r0, #0x18\n\t"
        "	adds r1, r4, r0\n\t"
        "	strb r3, [r1]\n\t"
        "	adds r0, #1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r5, r0, #0x18\n\t"
        "	asrs r0, r0, #0x18\n\t"
        "	cmp r0, r7\n\t"
        "	ble _080E90F4\n\t"
        "_080E9108:\n\t"
        "	adds r0, r7, #1\n\t"
        "	add r0, sb\n\t"
        "	movs r1, #0xff\n\t"
        "	strb r1, [r0]\n\t"
        "	movs r1, #0\n\t"
        "	mov r3, r8\n\t"
        "	cmp r3, #0\n\t"
        "	bge _080E911E\n\t"
        "	rsbs r3, r3, #0\n\t"
        "	mov r8, r3\n\t"
        "	movs r1, #1\n\t"
        "_080E911E:\n\t"
        "	movs r4, #0\n\t"
        "	mov sl, r4\n\t"
        "	cmp r7, #1\n\t"
        "	bne _080E912A\n\t"
        "	movs r5, #1\n\t"
        "	mov sl, r5\n\t"
        "_080E912A:\n\t"
        "	subs r0, r7, #1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r5, r0, #0x18\n\t"
        "	lsls r0, r5, #0x18\n\t"
        "	lsls r6, r6, #0x18\n\t"
        "	str r6, [sp, #0x30]\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	str r2, [sp, #0x34]\n\t"
        "	cmp r0, #0\n\t"
        "	blt _080E91AE\n\t"
        "	str r1, [sp, #0x2c]\n\t"
        "_080E9140:\n\t"
        "	asrs r6, r0, #0x18\n\t"
        "	lsls r0, r6, #2\n\t"
        "	add r0, sp\n\t"
        "	adds r0, #0xc\n\t"
        "	ldr r1, [r0]\n\t"
        "	mov r0, r8\n\t"
        "	bl __divsi3\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r2, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080E9164\n\t"
        "	mov r0, sl\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080E9164\n\t"
        "	lsls r4, r5, #0x18\n\t"
        "	cmp r6, #0\n\t"
        "	bne _080E9190\n\t"
        "_080E9164:\n\t"
        "	lsls r4, r5, #0x18\n\t"
        "	ldr r1, [sp, #0x2c]\n\t"
        "	cmp r1, #0\n\t"
        "	beq _080E917E\n\t"
        "	mov r3, sl\n\t"
        "	cmp r3, #0\n\t"
        "	bne _080E917E\n\t"
        "	asrs r0, r4, #0x18\n\t"
        "	subs r0, r7, r0\n\t"
        "	subs r0, #1\n\t"
        "	add r0, sb\n\t"
        "	movs r1, #0xae\n\t"
        "	strb r1, [r0]\n\t"
        "_080E917E:\n\t"
        "	asrs r1, r4, #0x18\n\t"
        "	subs r1, r7, r1\n\t"
        "	add r1, sb\n\t"
        "	lsls r0, r2, #0x18\n\t"
        "	asrs r0, r0, #0x18\n\t"
        "	subs r0, #0x5f\n\t"
        "	strb r0, [r1]\n\t"
        "	movs r5, #1\n\t"
        "	mov sl, r5\n\t"
        "_080E9190:\n\t"
        "	asrs r4, r4, #0x18\n\t"
        "	lsls r0, r4, #2\n\t"
        "	add r0, sp\n\t"
        "	adds r0, #0xc\n\t"
        "	ldr r1, [r0]\n\t"
        "	mov r0, r8\n\t"
        "	bl __modsi3\n\t"
        "	mov r8, r0\n\t"
        "	subs r4, #1\n\t"
        "	lsls r4, r4, #0x18\n\t"
        "	lsrs r5, r4, #0x18\n\t"
        "	lsls r0, r5, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bge _080E9140\n\t"
        "_080E91AE:\n\t"
        "	ldr r0, [sp, #0x30]\n\t"
        "	lsrs r3, r0, #0x18\n\t"
        "	ldr r1, [sp, #0x34]\n\t"
        "	lsrs r0, r1, #0x18\n\t"
        "	str r0, [sp]\n\t"
        "	movs r0, #0xff\n\t"
        "	str r0, [sp, #4]\n\t"
        "	movs r0, #0\n\t"
        "	str r0, [sp, #8]\n\t"
        "	movs r1, #1\n\t"
        "	mov r2, sb\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	movs r0, #0\n\t"
        "	bl SoundCheck_PutWindowTilemapAndCopy\n\t"
        "	add sp, #0x38\n\t"
        "	pop {r3, r4, r5}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	mov sl, r5\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080E91E0: .4byte sDecimalPowers\n\t"
        ".syntax divided\n\t"
    );
}

static __attribute__((naked)) void Task_InitStereoTest(u8 taskId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	mov r6, r8\n\t"
        "	push {r6}\n\t"
        "	sub sp, #0x14\n\t"
        "	adds r5, r0, #0\n\t"
        "	lsls r5, r5, #0x18\n\t"
        "	lsrs r5, r5, #0x18\n\t"
        "	ldr r1, _080E9270\n\t"
        "	add r0, sp, #0xc\n\t"
        "	movs r2, #3\n\t"
        "	bl memcpy\n\t"
        "	add r0, sp, #0x10\n\t"
        "	mov r8, r0\n\t"
        "	ldr r1, _080E9274\n\t"
        "	movs r2, #4\n\t"
        "	bl memcpy\n\t"
        "	movs r0, #0xe\n\t"
        "	str r0, [sp]\n\t"
        "	movs r6, #0xff\n\t"
        "	str r6, [sp, #4]\n\t"
        "	movs r4, #0\n\t"
        "	str r4, [sp, #8]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	add r2, sp, #0xc\n\t"
        "	movs r3, #0xa\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	movs r0, #0x1c\n\t"
        "	str r0, [sp]\n\t"
        "	str r6, [sp, #4]\n\t"
        "	str r4, [sp, #8]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	mov r2, r8\n\t"
        "	movs r3, #0xa\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	movs r0, #0x40\n\t"
        "	movs r1, #0xf0\n\t"
        "	bl SetGpuReg\n\t"
        "	movs r0, #0x44\n\t"
        "	movs r1, #0xa0\n\t"
        "	bl SetGpuReg\n\t"
        "	ldr r0, _080E9278\n\t"
        "	movs r1, #1\n\t"
        "	str r1, [r0]\n\t"
        "	str r4, [r0, #8]\n\t"
        "	str r4, [r0, #0x1c]\n\t"
        "	str r4, [r0, #0x18]\n\t"
        "	str r4, [r0, #0x14]\n\t"
        "	bl SoundCheck_DrawStereoSettings\n\t"
        "	ldr r1, _080E927C\n\t"
        "	lsls r0, r5, #2\n\t"
        "	adds r0, r0, r5\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r1, _080E9280\n\t"
        "	str r1, [r0]\n\t"
        "	add sp, #0x14\n\t"
        "	pop {r3}\n\t"
        "	mov r8, r3\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080E9270: .4byte sText_StereoSe\n\t"
        "_080E9274: .4byte sText_StereoPan\n\t"
        "_080E9278: .4byte sSoundCheckState\n\t"
        "_080E927C: .4byte gTasks\n\t"
        "_080E9280: .4byte Task_StereoTest + 1\n\t"
        ".syntax divided\n\t"
    );
}

static __attribute__((naked)) void Task_StereoTest(u8 taskId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r5, r0, #0x18\n\t"
        "	ldr r2, _080E92A0\n\t"
        "	ldr r0, [r2, #0x18]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E92EA\n\t"
        "	ldr r0, [r2, #0x14]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E92A4\n\t"
        "	subs r0, #1\n\t"
        "	str r0, [r2, #0x14]\n\t"
        "	b _080E92EA\n\t"
        "	.align 2, 0\n\t"
        "_080E92A0: .4byte sSoundCheckState\n\t"
        "_080E92A4:\n\t"
        "	ldr r0, _080E92D0\n\t"
        "	ldr r1, [r2, #8]\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrb r1, [r1]\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	asrs r1, r1, #0x18\n\t"
        "	movs r0, #0x80\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	cmp r1, r0\n\t"
        "	beq _080E92D4\n\t"
        "	cmp r1, #0x7f\n\t"
        "	bne _080E92EA\n\t"
        "	ldr r0, [r2, #0x1c]\n\t"
        "	adds r0, #2\n\t"
        "	str r0, [r2, #0x1c]\n\t"
        "	cmp r0, #0x3e\n\t"
        "	bgt _080E92EA\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	asrs r0, r0, #0x18\n\t"
        "	bl SE12PanpotControl\n\t"
        "	b _080E92EA\n\t"
        "	.align 2, 0\n\t"
        "_080E92D0: .4byte sPanValues\n\t"
        "_080E92D4:\n\t"
        "	ldr r0, [r2, #0x1c]\n\t"
        "	subs r1, r0, #2\n\t"
        "	str r1, [r2, #0x1c]\n\t"
        "	movs r0, #0x40\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	cmp r1, r0\n\t"
        "	ble _080E92EA\n\t"
        "	lsls r0, r1, #0x18\n\t"
        "	asrs r0, r0, #0x18\n\t"
        "	bl SE12PanpotControl\n\t"
        "_080E92EA:\n\t"
        "	ldr r0, _080E9310\n\t"
        "	ldrh r1, [r0, #0x2e]\n\t"
        "	movs r0, #2\n\t"
        "	ands r0, r1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r4, r0, #0x10\n\t"
        "	cmp r4, #0\n\t"
        "	beq _080E931C\n\t"
        "	ldr r1, _080E9314\n\t"
        "	lsls r0, r5, #2\n\t"
        "	adds r0, r0, r5\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #0\n\t"
        "	strh r1, [r0, #0x26]\n\t"
        "	ldr r1, _080E9318\n\t"
        "	str r1, [r0]\n\t"
        "	b _080E9400\n\t"
        "	.align 2, 0\n\t"
        "_080E9310: .4byte gMain\n\t"
        "_080E9314: .4byte gTasks\n\t"
        "_080E9318: .4byte Task_ReturnToSoundCheck + 1\n\t"
        "_080E931C:\n\t"
        "	movs r6, #1\n\t"
        "	adds r2, r6, #0\n\t"
        "	ands r2, r1\n\t"
        "	cmp r2, #0\n\t"
        "	beq _080E9376\n\t"
        "	ldr r0, _080E9350\n\t"
        "	ldr r5, _080E9354\n\t"
        "	ldr r1, [r5, #8]\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrb r1, [r1]\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	asrs r1, r1, #0x18\n\t"
        "	movs r0, #0x80\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	cmp r1, r0\n\t"
        "	beq _080E9358\n\t"
        "	cmp r1, #0x7f\n\t"
        "	bne _080E936C\n\t"
        "	ldrh r0, [r5]\n\t"
        "	movs r4, #0x40\n\t"
        "	rsbs r4, r4, #0\n\t"
        "	adds r1, r4, #0\n\t"
        "	bl PlaySE12WithPanning\n\t"
        "	str r4, [r5, #0x1c]\n\t"
        "	b _080E9364\n\t"
        "	.align 2, 0\n\t"
        "_080E9350: .4byte sPanValues\n\t"
        "_080E9354: .4byte sSoundCheckState\n\t"
        "_080E9358:\n\t"
        "	ldrh r0, [r5]\n\t"
        "	movs r1, #0x3f\n\t"
        "	bl PlaySE12WithPanning\n\t"
        "	movs r0, #0x3f\n\t"
        "	str r0, [r5, #0x1c]\n\t"
        "_080E9364:\n\t"
        "	str r6, [r5, #0x18]\n\t"
        "	movs r0, #0x1e\n\t"
        "	str r0, [r5, #0x14]\n\t"
        "	b _080E93D2\n\t"
        "_080E936C:\n\t"
        "	ldrh r0, [r5]\n\t"
        "	bl PlaySE12WithPanning\n\t"
        "	str r4, [r5, #0x18]\n\t"
        "	b _080E93D2\n\t"
        "_080E9376:\n\t"
        "	movs r0, #0x80\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E9392\n\t"
        "	ldr r1, _080E93D8\n\t"
        "	ldr r0, [r1, #8]\n\t"
        "	adds r0, #1\n\t"
        "	str r0, [r1, #8]\n\t"
        "	cmp r0, #4\n\t"
        "	ble _080E938E\n\t"
        "	str r2, [r1, #8]\n\t"
        "_080E938E:\n\t"
        "	bl SoundCheck_DrawStereoSettings\n\t"
        "_080E9392:\n\t"
        "	ldr r0, _080E93DC\n\t"
        "	ldrh r1, [r0, #0x2e]\n\t"
        "	movs r0, #0x80\n\t"
        "	lsls r0, r0, #1\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E93B4\n\t"
        "	ldr r1, _080E93D8\n\t"
        "	ldr r0, [r1, #8]\n\t"
        "	subs r0, #1\n\t"
        "	str r0, [r1, #8]\n\t"
        "	cmp r0, #0\n\t"
        "	bge _080E93B0\n\t"
        "	movs r0, #4\n\t"
        "	str r0, [r1, #8]\n\t"
        "_080E93B0:\n\t"
        "	bl SoundCheck_DrawStereoSettings\n\t"
        "_080E93B4:\n\t"
        "	ldr r0, _080E93DC\n\t"
        "	ldrh r1, [r0, #0x30]\n\t"
        "	movs r0, #0x10\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E93E4\n\t"
        "	ldr r2, _080E93D8\n\t"
        "	ldr r0, [r2]\n\t"
        "	adds r0, #1\n\t"
        "	str r0, [r2]\n\t"
        "	ldr r1, _080E93E0\n\t"
        "	cmp r0, r1\n\t"
        "	ble _080E93D2\n\t"
        "	movs r0, #0\n\t"
        "	str r0, [r2]\n\t"
        "_080E93D2:\n\t"
        "	bl SoundCheck_DrawStereoSettings\n\t"
        "	b _080E9400\n\t"
        "	.align 2, 0\n\t"
        "_080E93D8: .4byte sSoundCheckState\n\t"
        "_080E93DC: .4byte gMain\n\t"
        "_080E93E0: .4byte " SOUND_CHECK_ASM_STRINGIFY(SOUND_CHECK_MAX_SE_ID) "\n\t"
        "_080E93E4:\n\t"
        "	movs r0, #0x20\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E9400\n\t"
        "	ldr r1, _080E9408\n\t"
        "	ldr r0, [r1]\n\t"
        "	subs r0, #1\n\t"
        "	str r0, [r1]\n\t"
        "	cmp r0, #0\n\t"
        "	bge _080E93FC\n\t"
        "	ldr r0, _080E940C\n\t"
        "	str r0, [r1]\n\t"
        "_080E93FC:\n\t"
        "	bl SoundCheck_DrawStereoSettings\n\t"
        "_080E9400:\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080E9408: .4byte sSoundCheckState\n\t"
        "_080E940C: .4byte " SOUND_CHECK_ASM_STRINGIFY(SOUND_CHECK_MAX_SE_ID) "\n\t"
        ".syntax divided\n\t"
    );
}

static void Task_ReturnToSoundCheck(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    switch (task->data[15])
    {
    case 0:
        SoundCheck_ClearAndRemoveWindow(0);
        FreeAllWindowBuffers();
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        task->data[15]++;
        break;
    case 1:
        if (IsDma3ManagerBusyWithBgCopy() == TRUE)
            break;
        InitWindows(sMainWindowTemplates);
        task->data[15]++;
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

static __attribute__((naked)) void SoundCheck_DrawStereoSettings(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	sub sp, #0x1c\n\t"
        "	ldr r1, _080E951C\n\t"
        "	add r0, sp, #0xc\n\t"
        "	movs r2, #5\n\t"
        "	bl memcpy\n\t"
        "	add r5, sp, #0x14\n\t"
        "	ldr r1, _080E9520\n\t"
        "	adds r0, r5, #0\n\t"
        "	movs r2, #5\n\t"
        "	bl memcpy\n\t"
        "	movs r0, #0x28\n\t"
        "	str r0, [sp]\n\t"
        "	movs r0, #0xe\n\t"
        "	str r0, [sp, #4]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #0x11\n\t"
        "	movs r2, #0x64\n\t"
        "	movs r3, #0x1c\n\t"
        "	bl FillWindowPixelRect\n\t"
        "	ldr r4, _080E9524\n\t"
        "	ldr r0, [r4]\n\t"
        "	movs r1, #0x64\n\t"
        "	movs r2, #0xe\n\t"
        "	movs r3, #3\n\t"
        "	bl SoundCheck_PrintNumber\n\t"
        "	ldr r1, _080E9528\n\t"
        "	ldr r0, [r4, #8]\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #0\n\t"
        "	ldrsb r1, [r0, r1]\n\t"
        "	movs r0, #0x80\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	cmp r1, r0\n\t"
        "	beq _080E952C\n\t"
        "	cmp r1, #0x7f\n\t"
        "	bne _080E954A\n\t"
        "	movs r0, #0x1c\n\t"
        "	str r0, [sp]\n\t"
        "	movs r0, #0xff\n\t"
        "	str r0, [sp, #4]\n\t"
        "	movs r0, #0\n\t"
        "	str r0, [sp, #8]\n\t"
        "	movs r1, #1\n\t"
        "	add r2, sp, #0xc\n\t"
        "	b _080E953C\n\t"
        "	.align 2, 0\n\t"
        "_080E951C: .4byte sText_LR\n\t"
        "_080E9520: .4byte sText_RL\n\t"
        "_080E9524: .4byte sSoundCheckState\n\t"
        "_080E9528: .4byte sPanValues\n\t"
        "_080E952C:\n\t"
        "	movs r0, #0x1c\n\t"
        "	str r0, [sp]\n\t"
        "	movs r0, #0xff\n\t"
        "	str r0, [sp, #4]\n\t"
        "	movs r0, #0\n\t"
        "	str r0, [sp, #8]\n\t"
        "	movs r1, #1\n\t"
        "	adds r2, r5, #0\n\t"
        "_080E953C:\n\t"
        "	movs r3, #0x64\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	movs r0, #0\n\t"
        "	bl SoundCheck_PutWindowTilemapAndCopy\n\t"
        "	b _080E9556\n\t"
        "_080E954A:\n\t"
        "	adds r0, r1, #0\n\t"
        "	movs r1, #0x64\n\t"
        "	movs r2, #0x1c\n\t"
        "	movs r3, #3\n\t"
        "	bl SoundCheck_PrintNumber\n\t"
        "_080E9556:\n\t"
        "	add sp, #0x1c\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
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
