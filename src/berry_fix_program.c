#include "global.h"
#include "berry_fix_program.h"
#include "gba/m4a_internal.h"
#include "gpu_regs.h"
#include "main.h"
#include "multiboot.h"
#include "scanline_effect.h"
#include "sprite.h"
#include "task.h"

extern void LoadBerryFixGraphics(u32 idx);
extern const u8 gMultiBootProgram_BerryGlitchFix_Start[];
extern const u8 gMultiBootProgram_BerryGlitchFix_End[];

COMMON_DATA const u8 *gBerryFixProgram = NULL;
COMMON_DATA s32 gBerryFixResult = 0;
COMMON_DATA u32 gBerryFixProgramSize = 0;
COMMON_DATA struct MultiBootParam gBerryFixMultiBoot = {0};

static void Task_BerryFix(u8 taskId);
static void CB2_RunBerryFixTasks(void);

void CB2_InitBerryFixProgram(void)
{
    volatile u32 zero;
    vu32 *dma;
    u8 taskId;

    DisableInterrupts(0xFFFF);
    EnableInterrupts(1);
    m4aSoundVSyncOff();
    SetVBlankCallback(NULL);

    zero = 0;
    dma = (vu32 *)REG_ADDR_DMA3SAD;
    dma[0] = (u32)&zero;
    dma[1] = VRAM;
    dma[2] = 0x85006000;
    (void)dma[2];

    zero = 0;
    dma[0] = (u32)&zero;
    dma[1] = PLTT;
    dma[2] = 0x85000100;
    (void)dma[2];

    ResetSpriteData();
    ResetTasks();
    ScanlineEffect_Stop();

    taskId = CreateTask(Task_BerryFix, 0);
    gTasks[taskId].data[0] = 0;
    SetMainCallback2(CB2_RunBerryFixTasks);
}

static void CB2_RunBerryFixTasks(void)
{
    RunTasks();
}

static void Task_BerryFix(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (data[0])
    {
    case 0:
        LoadBerryFixGraphics(5);
        data[0] = 1;
        break;
    case 1:
        if (gMain.newKeys & A_BUTTON)
        {
            LoadBerryFixGraphics(0);
            data[0] = 2;
        }
        break;
    case 2:
        if (gMain.newKeys & A_BUTTON)
        {
            LoadBerryFixGraphics(1);
            data[0] = 4;
        }
        break;
    case 4:
        gBerryFixProgram = gMultiBootProgram_BerryGlitchFix_Start;
        gBerryFixProgramSize = gMultiBootProgram_BerryGlitchFix_End - gMultiBootProgram_BerryGlitchFix_Start;
        gBerryFixMultiBoot.masterp = gMultiBootProgram_BerryGlitchFix_Start;
        gBerryFixMultiBoot.server_type = 0;
        MultiBootInit(&gBerryFixMultiBoot);
        data[1] = 0;
        data[0] = 5;
        break;
    case 5:
    {
        u8 probeCount = gBerryFixMultiBoot.probe_count;
        struct MultiBootParam *multiBoot = &gBerryFixMultiBoot;

        if (probeCount == 0
         && (multiBoot->response_bit & 2)
         && (multiBoot->client_bit & 2))
        {
            if (++data[1] > 180)
            {
                LoadBerryFixGraphics(2);
                MultiBootStartMaster(multiBoot,
                                     gBerryFixProgram + MULTIBOOT_HEADER_SIZE,
                                     gBerryFixProgramSize - MULTIBOOT_HEADER_SIZE,
                                     4,
                                     1);
                data[1] = probeCount;
                data[0] = 6;
                break;
            }
        }
        else
        {
            data[1] = 0;
        }

        gBerryFixResult = MultiBootMain(multiBoot);
        break;
    }
    case 6:
        gBerryFixResult = MultiBootMain(&gBerryFixMultiBoot);
        if (MultiBootCheckComplete(&gBerryFixMultiBoot))
        {
            LoadBerryFixGraphics(3);
            data[0] = 7;
        }
        else if (!(gBerryFixMultiBoot.client_bit & 2))
        {
            data[0] = 9;
        }
        break;
    case 7:
        data[0] = 8;
        break;
    case 8:
        if (gMain.newKeys & A_BUTTON)
        {
            DestroyTask(taskId);
            DoSoftReset();
        }
        break;
    case 9:
        LoadBerryFixGraphics(4);
        data[0] = 10;
        break;
    case 10:
        if (gMain.newKeys & A_BUTTON)
            data[0] = 0;
        break;
    }
}
