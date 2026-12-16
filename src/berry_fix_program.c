#include "global.h"
#include "gpu_regs.h"
#include "multiboot.h"
#include "main.h"
#include "sprite.h"
#include "task.h"
#include "scanline_effect.h"
#include "m4a.h"
#include "berry_fix_program.h"

extern const u8 gMultiBootProgram_BerryGlitchFix_Start[0x348C];
extern const u8 gMultiBootProgram_BerryGlitchFix_End[];

COMMON_DATA const u8 *gBerryFixProgram = NULL;
COMMON_DATA s32 gBerryFixResult = 0;
COMMON_DATA u32 gBerryFixProgramSize = 0;
COMMON_DATA struct MultiBootParam gBerryFixMultiBoot = {0};

static void Task_BerryFix(u8 taskId);
static void CB2_RunBerryFixTasks(void);

enum {
    MAINSTATE_INIT,
    MAINSTATE_BEGIN,
    MAINSTATE_CONNECT,
    MAINSTATE_INIT_MULTIBOOT = 4,
    MAINSTATE_MULTIBOOT,
    MAINSTATE_TRANSMIT,
    MAINSTATE_FINISH,
    MAINSTATE_EXIT,
    MAINSTATE_FAILED,
    MAINSTATE_RETRY,
};

void CB2_InitBerryFixProgram(void)
{
    u8 taskId;

    DisableInterrupts(0xFFFF); // all
    EnableInterrupts(INTR_FLAG_VBLANK);
    m4aSoundVSyncOff();
    SetVBlankCallback(NULL);

    DmaFill32(3, 0, VRAM, VRAM_SIZE);
    DmaFill32(3, 0, PLTT, PLTT_SIZE);

    ResetSpriteData();
    ResetTasks();
    ScanlineEffect_Stop();

    taskId = CreateTask(Task_BerryFix, 0);
    gTasks[taskId].data[0] = MAINSTATE_INIT;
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
        case MAINSTATE_INIT:
            LoadBerryFixGraphics(SCENE_BEGIN);
            data[0] = MAINSTATE_BEGIN;
            break;
        case MAINSTATE_BEGIN:
            if (JOY_NEW(A_BUTTON))
            {
                LoadBerryFixGraphics(SCENE_ENSURE_CONNECT);
                data[0] = MAINSTATE_CONNECT;
            }
            break;
        case MAINSTATE_CONNECT:
            if (JOY_NEW(A_BUTTON))
            {
                LoadBerryFixGraphics(SCENE_TURN_OFF_POWER);
                data[0] = MAINSTATE_INIT_MULTIBOOT;
            }
            break;
        case MAINSTATE_INIT_MULTIBOOT:
            gBerryFixProgram = gMultiBootProgram_BerryGlitchFix_Start;
            gBerryFixProgramSize = gMultiBootProgram_BerryGlitchFix_End - gMultiBootProgram_BerryGlitchFix_Start;
            gBerryFixMultiBoot.masterp = gMultiBootProgram_BerryGlitchFix_Start;
            gBerryFixMultiBoot.server_type = 0;
            MultiBootInit(&gBerryFixMultiBoot);
            data[1] = 0;
            data[0] = MAINSTATE_MULTIBOOT;
            break;
        case MAINSTATE_MULTIBOOT:
        {
            u8 probeCount = gBerryFixMultiBoot.probe_count;
            struct MultiBootParam *multiBoot = &gBerryFixMultiBoot;

            if (probeCount == 0
             && (multiBoot->response_bit & 2)
             && (multiBoot->client_bit & 2))
            {
                if (++data[1] > 180)
                {
                    LoadBerryFixGraphics(SCENE_TRANSMITTING);
                    MultiBootStartMaster(multiBoot,
                                         gBerryFixProgram + ROM_HEADER_SIZE,
                                         gBerryFixProgramSize - ROM_HEADER_SIZE,
                                         4,
                                         1);
                    data[1] = probeCount;
                    data[0] = MAINSTATE_TRANSMIT;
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
        case MAINSTATE_TRANSMIT:
            gBerryFixResult = MultiBootMain(&gBerryFixMultiBoot);
            if (MultiBootCheckComplete(&gBerryFixMultiBoot))
            {
                LoadBerryFixGraphics(SCENE_FOLLOW_INSTRUCT);
                data[0] = MAINSTATE_FINISH;
            }
            else if (!(gBerryFixMultiBoot.client_bit & 2))
            {
                data[0] = MAINSTATE_FAILED;
            }
            break;
        case MAINSTATE_FINISH:
            data[0] = MAINSTATE_EXIT;
            break;
        case MAINSTATE_EXIT:
            if (JOY_NEW(A_BUTTON))
            {
                DestroyTask(taskId);
                DoSoftReset();
            }
            break;
        case MAINSTATE_FAILED:
            LoadBerryFixGraphics(SCENE_TRANSMIT_FAILED);
            data[0] = MAINSTATE_RETRY;
            break;
        case MAINSTATE_RETRY:
            if (JOY_NEW(A_BUTTON))
                data[0] = MAINSTATE_INIT;
            break;
    }
}
