#include "global.h"
#include "bard_music.h"
#include "m4a.h"
#include "gba/m4a_internal.h"

// Japanese lyrics use a single phoneme table indexed by character.
struct WordPhoneme
{
    s16 phoneme;
    u16 song;
};

struct WordInfo
{
    u8 pad0[0x14];
    u16 field14; // song/volume
    s16 field16; // pitch index
    s16 field18; // sound table row
    s16 field1A; // sound table column
    s16 field1C; // retry counter
};

#define PITCH_END 0x1800

static const s16 sPitch1_0[] = { -0x300, PITCH_END };
static const s16 sPitch1_1[] = { 0x0900, PITCH_END };
static const s16 sPitch1_2[] = { 0x0100, PITCH_END };
static const s16 sPitch1_3[] = { 0x0400, PITCH_END };
static const s16 sPitch1_4[] = { 0x0b00, PITCH_END };

static const s16 sPitch2_0[] = { -0x300, -0x100, PITCH_END };
static const s16 sPitch2_1[] = { -0x300, 0x0200, PITCH_END };
static const s16 sPitch2_2[] = { 0x0200, 0x0400, PITCH_END };
static const s16 sPitch2_3[] = { 0x0600, 0x0800, PITCH_END };
static const s16 sPitch2_4[] = { 0x0900, 0x0800, PITCH_END };

static const s16 sPitch3_0[] = { -0x300, -0x100, -0x300, PITCH_END };
static const s16 sPitch3_1[] = { 0x0400, -0x300, 0x0400, PITCH_END };
static const s16 sPitch3_2[] = { 0x0900, 0x0800, 0x0600, PITCH_END };
static const s16 sPitch3_3[] = { 0x0100, 0x0200, 0x0400, PITCH_END };
static const s16 sPitch3_4[] = { 0x0600, 0x1000, 0x0d00, PITCH_END };

static const s16 sPitch4_0[] = { 0x0400, 0x0900, 0x0400, 0x0900, PITCH_END };
static const s16 sPitch4_1[] = { 0x0900, 0x0400, 0x0d00, 0x0400, PITCH_END };
static const s16 sPitch4_2[] = { 0x0100, 0x0200, 0x0400, 0x0600, PITCH_END };
static const s16 sPitch4_3[] = { 0x0800, 0x0600, 0x0400, 0x0200, PITCH_END };
static const s16 sPitch4_4[] = { 0x0f00, 0x0d00, 0x0b00, 0x0a00, PITCH_END };

static const s16 sPitch5_0[] = { -0x300, -0x100, 0x0100, 0x0200, 0x0400, PITCH_END };
static const s16 sPitch5_1[] = { 0x0900, 0x0800, 0x0600, 0x0400, 0x0200, PITCH_END };
static const s16 sPitch5_2[] = { 0x0100, 0x0400, 0x0900, 0x0400, 0x0100, PITCH_END };
static const s16 sPitch5_3[] = { 0x0900, 0x0400, 0x0900, 0x0400, -0x300, PITCH_END };
static const s16 sPitch5_4[] = { 0x0b00, 0x0800, 0x0400, 0x0400, 0x0600, PITCH_END };

static const s16 sPitch6_0[] = { -0x300, -0x100, 0x0100, 0x0200, 0x0400, 0x0600, PITCH_END };
static const s16 sPitch6_1[] = { 0x0800, 0x0600, 0x0400, 0x0200, 0x0100, -0x100, PITCH_END };
static const s16 sPitch6_2[] = { 0x0100, 0x0200, 0x0400, 0x0100, 0x0200, 0x1000, PITCH_END };
static const s16 sPitch6_3[] = { 0x0400, -0x300, 0x0900, 0x0400, 0x0900, 0x0400, PITCH_END };
static const s16 sPitch6_4[] = { 0x0800, 0x0900, 0x0800, 0x0900, 0x0800, 0x0900, PITCH_END };

static const s16 sPitch7_0[] = { 0x0200, 0x0100, 0x0200, 0x0100, 0x0200, 0x0400, 0x0200, PITCH_END };
static const s16 sPitch7_1[] = { 0x0100, 0x0100, -0x100, -0x100, -0x300, 0x0400, -0x300, PITCH_END };
static const s16 sPitch7_2[] = { 0x0800, 0x0900, 0x0b00, 0x0d00, 0x0e00, 0x0d00, 0x0b00, PITCH_END };
static const s16 sPitch7_3[] = { 0x0800, 0x0600, 0x0400, 0x0200, 0x0d00, 0x0b00, 0x0900, PITCH_END };
static const s16 sPitch7_4[] = { 0x0300, 0x0400, 0x0600, 0x0800, 0x0700, 0x0800, 0x0400, PITCH_END };

static const s16 *const sPitchTables[NUM_BARD_PITCH_TABLES_PER_SIZE * 7] = {
    sPitch1_0, sPitch1_1, sPitch1_2, sPitch1_3, sPitch1_4,
    sPitch2_0, sPitch2_1, sPitch2_2, sPitch2_3, sPitch2_4,
    sPitch3_0, sPitch3_1, sPitch3_2, sPitch3_3, sPitch3_4,
    sPitch4_0, sPitch4_1, sPitch4_2, sPitch4_3, sPitch4_4,
    sPitch5_0, sPitch5_1, sPitch5_2, sPitch5_3, sPitch5_4,
    sPitch6_0, sPitch6_1, sPitch6_2, sPitch6_3, sPitch6_4,
    sPitch7_0, sPitch7_1, sPitch7_2, sPitch7_3, sPitch7_4
};

const struct WordPhoneme sWordPhonemes[] =
{
    { -2, 0x0100 }, { 25, 0x0100 }, { 26, 0x0100 }, { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 }, { 26, 0x0100 },
    { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 }, { 26, 0x0100 }, { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 },
    { 25, 0x0100 }, { 26, 0x0100 }, { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 }, { 26, 0x0100 }, { 27, 0x0100 },
    { 28, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 }, { 26, 0x0100 }, { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 },
    { 26, 0x0100 }, { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 }, { 27, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 },
    { 26, 0x0100 }, { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 }, { 29, 0x0100 }, { 30, 0x0100 }, { 25, 0x00C0 },
    { 26, 0x00C0 }, { 27, 0x00C0 }, { 28, 0x00C0 }, { 29, 0x00C0 }, { 25, 0x00C0 }, { 27, 0x00C0 }, { 29, 0x00C0 }, { 25, 0x0100 },
    { 26, 0x0100 }, { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 }, { 26, 0x0100 }, { 27, 0x0100 }, { 28, 0x0100 },
    { 29, 0x0100 }, { 25, 0x0100 }, { 26, 0x0100 }, { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 }, { 26, 0x0100 },
    { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 }, { 26, 0x0100 }, { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 },
    { -2, 0x0100 }, { 25, 0x0100 }, { 26, 0x0100 }, { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 }, { 26, 0x0100 },
    { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 }, { 26, 0x0100 }, { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 },
    { 25, 0x0100 }, { 26, 0x0100 }, { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 }, { 26, 0x0100 }, { 27, 0x0100 },
    { 28, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 }, { 26, 0x0100 }, { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 },
    { 26, 0x0100 }, { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 }, { 27, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 },
    { 26, 0x0100 }, { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 }, { 29, 0x0100 }, { 30, 0x0100 }, { 25, 0x00C0 },
    { 26, 0x00C0 }, { 27, 0x00C0 }, { 28, 0x00C0 }, { 29, 0x00C0 }, { 25, 0x00C0 }, { 27, 0x00C0 }, { 29, 0x00C0 }, { 25, 0x0100 },
    { 26, 0x0100 }, { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 }, { 26, 0x0100 }, { 27, 0x0100 }, { 28, 0x0100 },
    { 29, 0x0100 }, { 25, 0x0100 }, { 26, 0x0100 }, { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 }, { 26, 0x0100 },
    { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 }, { 25, 0x0100 }, { 26, 0x0100 }, { 27, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 },
    { -2, 0x0100 }, { 28, 0x0100 }, { 26, 0x0100 }, { 26, 0x0100 }, { 25, 0x0100 }, { 26, 0x0100 }, { 29, 0x0100 }, { 29, 0x0100 },
    { 25, 0x0100 }, { 25, 0x0100 }, { 27, 0x0100 }, { -2, 0x0100 }, { -2, 0x0100 }, { -2, 0x0100 }, { -1, 0x0100 }, { -2, 0x0100 },
    { 0, 0x0100 }, { -2, 0x0100 }, { -2, 0x0100 }, { -2, 0x0100 }, { -2, 0x0100 }, { -2, 0x0100 }, { -2, 0x0100 }, { 25, 0x0100 },
    { -2, 0x0100 }, { -2, 0x0100 }, { -2, 0x0100 }, { 28, 0x0100 }, { 26, 0x0100 }, { 26, 0x0100 }, { 26, 0x0100 }, { 26, 0x0100 },
    { 28, 0x0100 }, { 26, 0x0100 }, { 28, 0x0100 }, { 25, 0x0100 }, { 28, 0x0100 }, { 28, 0x0100 }, { 28, 0x0100 }, { 28, 0x0100 },
    { 28, 0x0100 }, { 29, 0x0100 }, { 26, 0x0100 }, { 27, 0x0100 }, { 25, 0x0100 }, { 28, 0x0100 }, { 26, 0x0100 }, { 27, 0x0100 },
    { 27, 0x0100 }, { 25, 0x0100 }, { 28, 0x0100 }, { 25, 0x0100 }, { 28, 0x0100 }, { 28, 0x0100 }, { 26, 0x0100 }, { 26, 0x0100 },
    { 26, 0x0100 }, { 26, 0x0100 }, { 28, 0x0100 }, { 26, 0x0100 }, { 28, 0x0100 }, { 25, 0x0100 }, { 28, 0x0100 }, { 28, 0x0100 },
    { 28, 0x0100 }, { 28, 0x0100 }, { 28, 0x0100 }, { 29, 0x0100 }, { 26, 0x0100 }, { 27, 0x0100 }, { 25, 0x0100 }, { 28, 0x0100 },
    { 26, 0x0100 }, { 27, 0x0100 }, { 27, 0x0100 }, { 25, 0x0100 }, { 28, 0x0100 }, { 25, 0x0100 }, { 28, 0x0100 }, { -2, 0x0100 },
};

void CalcWordPitch(struct WordInfo *word, u16 pitch, u16 volume)
{
    word->field16 = 0;
    word->field18 = pitch - 1;
    word->field1A = volume;
    word->field1C = 0;
}

// JP byte-exact: agbcc folds `phoneme < -2 || phoneme > 0` into a u16
// range check, but the JP ROM uses two signed comparisons; keep naked asm.
__attribute__((naked)) void GetWordPhonemes(struct WordInfo *word, u8 phonemeId)
{
    __asm__(".syntax unified\n\t"
        "push {r4, lr}\n\t"
        "adds r4, r0, #0\n\t"
        "lsls r1, r1, #0x18\n\t"
        "lsrs r1, r1, #0x18\n\t"
        "ldr r2, _0817C6E0\n\t"
        "lsls r0, r1, #1\n\t"
        "adds r0, #1\n\t"
        "lsls r0, r0, #1\n\t"
        "adds r0, r0, r2\n\t"
        "ldrh r0, [r0]\n\t"
        "strh r0, [r4, #0x14]\n\t"
        "lsls r1, r1, #2\n\t"
        "adds r1, r1, r2\n\t"
        "ldrh r0, [r1]\n\t"
        "movs r2, #0\n\t"
        "ldrsh r1, [r1, r2]\n\t"
        "movs r2, #2\n\t"
        "rsbs r2, r2, #0\n\t"
        "cmp r1, r2\n\t"
        "bne _0817C6E8\n\t"
        "ldr r0, _0817C6E4\n\t"
        "bl m4aMPlayStop\n\t"
        "b _0817C6F0\n\t"
        ".align 2, 0\n\t"
        "_0817C6E0: .4byte sWordPhonemes\n\t"
        "_0817C6E4: .4byte gMPlayInfo_SE1\n\t"
        "_0817C6E8:\n\t"
        "cmp r1, r2\n\t"
        "blt _0817C6F8\n\t"
        "cmp r1, #0\n\t"
        "bgt _0817C6F8\n\t"
        "_0817C6F0:\n\t"
        "ldrh r0, [r4, #0x1c]\n\t"
        "adds r0, #1\n\t"
        "strh r0, [r4, #0x1c]\n\t"
        "b _0817C6FC\n\t"
        "_0817C6F8:\n\t"
        "bl m4aSongNumStart\n\t"
        "_0817C6FC:\n\t"
        "pop {r4}\n\t"
        "pop {r0}\n\t"
        "bx r0\n\t"
        ".syntax divided\n\t"
    );
}

void GetWordSounds(struct WordInfo *word)
{
    if (word->field1C != 0)
    {
        word->field1C = 0;
    }
    else
    {
        s16 pitch;
        const s16 *soundData;

        m4aMPlayVolumeControl(&gMPlayInfo_SE1, TRACKS_ALL, word->field14);
        soundData = sPitchTables[word->field18 * NUM_BARD_PITCH_TABLES_PER_SIZE + word->field1A];
        pitch = soundData[word->field16];
        m4aMPlayPitchControl(&gMPlayInfo_SE1, TRACKS_ALL, pitch);
    }
    word->field16++;
}
