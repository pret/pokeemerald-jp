#include "global.h"
#include "palette.h"
#include "battle_pyramid.h"
#include "strings.h"
#include "constants/battle_frontier.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/pokemon.h"
#include "constants/species.h"
#include "constants/trainers.h"

#define NUM_LAYOUT_OFFSETS 8
#define ABILITY_RANDOM 2

struct PyramidWildMon
{
    u16 species;
    u8 lvl;
    u8 abilityNum;
    u16 moves[MAX_MON_MOVES];
};

struct PyramidFloorTemplate
{
    u8 numItems;
    u8 numTrainers;
    u8 itemPositions;
    u8 trainerPositions;
    u8 runMultiplier;
    u8 layoutOffsets[NUM_LAYOUT_OFFSETS];
};

struct PyramidTrainerEncounterMusic
{
    u8 trainerClass;
    u8 trainerEncounterMusic;
};


__attribute__((naked)) void CallBattlePyramidFunction()
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	ldr r1, _081A8C14\n\t"
        "	ldr r0, _081A8C18\n\t"
        "	ldrh r0, [r0]\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	bl _call_via_r0\n\t"
        "	pop {r0}\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void sub_081A8C10(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A8C14: .4byte sBattlePyramidFunctions\n\t"
        "_081A8C18: .4byte gSpecialVar_0x8004\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void InitPyramidChallenge(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	ldr r3, _081A8C5C\n\t"
        "	ldr r1, [r3]\n\t"
        "	ldr r4, _081A8C60\n\t"
        "	adds r0, r1, r4\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1e\n\t"
        "	lsrs r5, r0, #0x1e\n\t"
        "	ldr r0, _081A8C64\n\t"
        "	adds r1, r1, r0\n\t"
        "	movs r2, #0\n\t"
        "	strb r2, [r1]\n\t"
        "	ldr r1, [r3]\n\t"
        "	ldr r6, _081A8C68\n\t"
        "	adds r0, r1, r6\n\t"
        "	strh r2, [r0]\n\t"
        "	adds r1, r1, r4\n\t"
        "	ldrb r2, [r1]\n\t"
        "	movs r0, #5\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	ands r0, r2\n\t"
        "	strb r0, [r1]\n\t"
        "	cmp r5, #0\n\t"
        "	beq _081A8C70\n\t"
        "	ldr r0, [r3]\n\t"
        "	ldr r1, _081A8C6C\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r2, [r0]\n\t"
        "	movs r0, #0x80\n\t"
        "	lsls r0, r0, #6\n\t"
        "	b _081A8C7C\n\t"
        "	.align 2, 0\n\t"
        "_081A8C5C: .4byte gSaveBlock2Ptr\n\t"
        "_081A8C60: .4byte 0x00000CA9\n\t"
        "_081A8C64: .4byte 0x00000CA8\n\t"
        "_081A8C68: .4byte 0x00000CB2\n\t"
        "_081A8C6C: .4byte 0x00000CDC\n\t"
        "_081A8C70:\n\t"
        "	ldr r0, [r3]\n\t"
        "	ldr r6, _081A8CA8\n\t"
        "	adds r0, r0, r6\n\t"
        "	ldr r2, [r0]\n\t"
        "	movs r0, #0x80\n\t"
        "	lsls r0, r0, #5\n\t"
        "_081A8C7C:\n\t"
        "	ands r2, r0\n\t"
        "	cmp r2, #0\n\t"
        "	bne _081A8C94\n\t"
        "	ldr r0, [r3]\n\t"
        "	lsls r1, r5, #1\n\t"
        "	ldr r3, _081A8CAC\n\t"
        "	adds r0, r0, r3\n\t"
        "	adds r0, r0, r1\n\t"
        "	strh r2, [r0]\n\t"
        "	adds r0, r5, #0\n\t"
        "	bl InitPyramidBagItems\n\t"
        "_081A8C94:\n\t"
        "	bl InitBattlePyramidBagCursorPosition\n\t"
        "	ldr r0, _081A8CB0\n\t"
        "	movs r1, #0\n\t"
        "	strh r1, [r0]\n\t"
        "	ldr r0, _081A8CB4\n\t"
        "	strb r1, [r0]\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A8CA8: .4byte 0x00000CDC\n\t"
        "_081A8CAC: .4byte 0x00000E1A\n\t"
        "_081A8CB0: .4byte gTrainerBattleOpponent_A\n\t"
        "_081A8CB4: .4byte gBattleOutcome\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void GetBattlePyramidData(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, lr}\n\t"
        "	ldr r1, _081A8CE0\n\t"
        "	ldr r0, [r1]\n\t"
        "	ldr r2, _081A8CE4\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1e\n\t"
        "	lsrs r4, r0, #0x1e\n\t"
        "	ldr r0, _081A8CE8\n\t"
        "	ldrh r0, [r0]\n\t"
        "	adds r3, r1, #0\n\t"
        "	cmp r0, #6\n\t"
        "	bls _081A8CD4\n\t"
        "	b _081A8DBA\n\t"
        "_081A8CD4:\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _081A8CEC\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	mov pc, r0\n\t"
        "	.align 2, 0\n\t"
        "_081A8CE0: .4byte gSaveBlock2Ptr\n\t"
        "_081A8CE4: .4byte 0x00000CA9\n\t"
        "_081A8CE8: .4byte gSpecialVar_0x8005\n\t"
        "_081A8CEC: .4byte _081A8CF0\n\t"
        "_081A8CF0:\n\t"
        "	.4byte _081A8D0C\n\t"
        "	.4byte _081A8D1C\n\t"
        "	.4byte _081A8D34\n\t"
        "	.4byte _081A8D64\n\t"
        "	.4byte _081A8D78\n\t"
        "	.4byte _081A8D90\n\t"
        "	.4byte _081A8DA8\n\t"
        "_081A8D0C:\n\t"
        "	ldr r0, _081A8D14\n\t"
        "	ldr r1, [r3]\n\t"
        "	ldr r3, _081A8D18\n\t"
        "	b _081A8D7E\n\t"
        "	.align 2, 0\n\t"
        "_081A8D14: .4byte gSpecialVar_Result\n\t"
        "_081A8D18: .4byte 0x00000E18\n\t"
        "_081A8D1C:\n\t"
        "	ldr r2, _081A8D2C\n\t"
        "	ldr r0, [r3]\n\t"
        "	lsls r1, r4, #1\n\t"
        "	ldr r3, _081A8D30\n\t"
        "	adds r0, r0, r3\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r0, [r0]\n\t"
        "	b _081A8DB8\n\t"
        "	.align 2, 0\n\t"
        "_081A8D2C: .4byte gSpecialVar_Result\n\t"
        "_081A8D30: .4byte 0x00000E1A\n\t"
        "_081A8D34:\n\t"
        "	cmp r4, #0\n\t"
        "	beq _081A8D4C\n\t"
        "	ldr r2, _081A8D44\n\t"
        "	ldr r0, [r3]\n\t"
        "	ldr r1, _081A8D48\n\t"
        "	adds r0, r0, r1\n\t"
        "	b _081A8DB0\n\t"
        "	.align 2, 0\n\t"
        "_081A8D44: .4byte gSpecialVar_Result\n\t"
        "_081A8D48: .4byte 0x00000CDC\n\t"
        "_081A8D4C:\n\t"
        "	ldr r2, _081A8D5C\n\t"
        "	ldr r0, [r3]\n\t"
        "	ldr r3, _081A8D60\n\t"
        "	adds r0, r0, r3\n\t"
        "	ldr r0, [r0]\n\t"
        "	movs r1, #0x80\n\t"
        "	lsls r1, r1, #5\n\t"
        "	b _081A8DB6\n\t"
        "	.align 2, 0\n\t"
        "_081A8D5C: .4byte gSpecialVar_Result\n\t"
        "_081A8D60: .4byte 0x00000CDC\n\t"
        "_081A8D64:\n\t"
        "	ldr r0, _081A8D70\n\t"
        "	ldr r1, [r3]\n\t"
        "	ldr r2, _081A8D74\n\t"
        "	adds r1, r1, r2\n\t"
        "	b _081A8D80\n\t"
        "	.align 2, 0\n\t"
        "_081A8D70: .4byte gSpecialVar_Result\n\t"
        "_081A8D74: .4byte 0x00000E1A\n\t"
        "_081A8D78:\n\t"
        "	ldr r0, _081A8D88\n\t"
        "	ldr r1, [r3]\n\t"
        "	ldr r3, _081A8D8C\n\t"
        "_081A8D7E:\n\t"
        "	adds r1, r1, r3\n\t"
        "_081A8D80:\n\t"
        "	ldrh r1, [r1]\n\t"
        "	strh r1, [r0]\n\t"
        "	b _081A8DBA\n\t"
        "	.align 2, 0\n\t"
        "_081A8D88: .4byte gSpecialVar_Result\n\t"
        "_081A8D8C: .4byte 0x00000E1C\n\t"
        "_081A8D90:\n\t"
        "	ldr r2, _081A8DA0\n\t"
        "	ldr r0, [r3]\n\t"
        "	ldr r1, _081A8DA4\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	movs r1, #0x80\n\t"
        "	lsls r1, r1, #5\n\t"
        "	b _081A8DB6\n\t"
        "	.align 2, 0\n\t"
        "_081A8DA0: .4byte gSpecialVar_Result\n\t"
        "_081A8DA4: .4byte 0x00000CDC\n\t"
        "_081A8DA8:\n\t"
        "	ldr r2, _081A8DC0\n\t"
        "	ldr r0, [r3]\n\t"
        "	ldr r3, _081A8DC4\n\t"
        "	adds r0, r0, r3\n\t"
        "_081A8DB0:\n\t"
        "	ldr r0, [r0]\n\t"
        "	movs r1, #0x80\n\t"
        "	lsls r1, r1, #6\n\t"
        "_081A8DB6:\n\t"
        "	ands r0, r1\n\t"
        "_081A8DB8:\n\t"
        "	strh r0, [r2]\n\t"
        "_081A8DBA:\n\t"
        "	pop {r4}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A8DC0: .4byte gSpecialVar_Result\n\t"
        "_081A8DC4: .4byte 0x00000CDC\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void SetBattlePyramidData(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	ldr r0, _081A8DEC\n\t"
        "	ldr r2, [r0]\n\t"
        "	ldr r1, _081A8DF0\n\t"
        "	adds r0, r2, r1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1e\n\t"
        "	lsrs r1, r0, #0x1e\n\t"
        "	ldr r0, _081A8DF4\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r0, #1\n\t"
        "	beq _081A8E18\n\t"
        "	cmp r0, #1\n\t"
        "	bgt _081A8DF8\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081A8E02\n\t"
        "	b _081A8EA6\n\t"
        "	.align 2, 0\n\t"
        "_081A8DEC: .4byte gSaveBlock2Ptr\n\t"
        "_081A8DF0: .4byte 0x00000CA9\n\t"
        "_081A8DF4: .4byte gSpecialVar_0x8005\n\t"
        "_081A8DF8:\n\t"
        "	cmp r0, #2\n\t"
        "	beq _081A8E30\n\t"
        "	cmp r0, #7\n\t"
        "	beq _081A8E9C\n\t"
        "	b _081A8EA6\n\t"
        "_081A8E02:\n\t"
        "	ldr r0, _081A8E10\n\t"
        "	ldrh r1, [r0]\n\t"
        "	ldr r3, _081A8E14\n\t"
        "	adds r0, r2, r3\n\t"
        "	strh r1, [r0]\n\t"
        "	b _081A8EA6\n\t"
        "	.align 2, 0\n\t"
        "_081A8E10: .4byte gSpecialVar_0x8006\n\t"
        "_081A8E14: .4byte 0x00000E18\n\t"
        "_081A8E18:\n\t"
        "	lsls r1, r1, #1\n\t"
        "	ldr r3, _081A8E28\n\t"
        "	adds r0, r2, r3\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r1, _081A8E2C\n\t"
        "	ldrh r1, [r1]\n\t"
        "	strh r1, [r0]\n\t"
        "	b _081A8EA6\n\t"
        "	.align 2, 0\n\t"
        "_081A8E28: .4byte 0x00000E1A\n\t"
        "_081A8E2C: .4byte gSpecialVar_0x8006\n\t"
        "_081A8E30:\n\t"
        "	cmp r1, #0\n\t"
        "	beq _081A8E64\n\t"
        "	ldr r0, _081A8E48\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081A8E50\n\t"
        "	ldr r1, _081A8E4C\n\t"
        "	adds r0, r2, r1\n\t"
        "	ldr r1, [r0]\n\t"
        "	movs r2, #0x80\n\t"
        "	lsls r2, r2, #6\n\t"
        "	b _081A8E76\n\t"
        "	.align 2, 0\n\t"
        "_081A8E48: .4byte gSpecialVar_0x8006\n\t"
        "_081A8E4C: .4byte 0x00000CDC\n\t"
        "_081A8E50:\n\t"
        "	ldr r3, _081A8E5C\n\t"
        "	adds r0, r2, r3\n\t"
        "	ldr r1, [r0]\n\t"
        "	ldr r2, _081A8E60\n\t"
        "	b _081A8E8C\n\t"
        "	.align 2, 0\n\t"
        "_081A8E5C: .4byte 0x00000CDC\n\t"
        "_081A8E60: .4byte 0xFFFFDFFF\n\t"
        "_081A8E64:\n\t"
        "	ldr r0, _081A8E7C\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081A8E84\n\t"
        "	ldr r1, _081A8E80\n\t"
        "	adds r0, r2, r1\n\t"
        "	ldr r1, [r0]\n\t"
        "	movs r2, #0x80\n\t"
        "	lsls r2, r2, #5\n\t"
        "_081A8E76:\n\t"
        "	orrs r1, r2\n\t"
        "	str r1, [r0]\n\t"
        "	b _081A8EA6\n\t"
        "	.align 2, 0\n\t"
        "_081A8E7C: .4byte gSpecialVar_0x8006\n\t"
        "_081A8E80: .4byte 0x00000CDC\n\t"
        "_081A8E84:\n\t"
        "	ldr r3, _081A8E94\n\t"
        "	adds r0, r2, r3\n\t"
        "	ldr r1, [r0]\n\t"
        "	ldr r2, _081A8E98\n\t"
        "_081A8E8C:\n\t"
        "	ands r1, r2\n\t"
        "	str r1, [r0]\n\t"
        "	b _081A8EA6\n\t"
        "	.align 2, 0\n\t"
        "_081A8E94: .4byte 0x00000CDC\n\t"
        "_081A8E98: .4byte 0xFFFFEFFF\n\t"
        "_081A8E9C:\n\t"
        "	ldr r0, _081A8EAC\n\t"
        "	ldrh r1, [r0]\n\t"
        "	ldr r3, _081A8EB0\n\t"
        "	adds r0, r2, r3\n\t"
        "	strb r1, [r0]\n\t"
        "_081A8EA6:\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A8EAC: .4byte gSpecialVar_0x8006\n\t"
        "_081A8EB0: .4byte 0x00000E2A\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void sub_081A8EB4(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, lr}\n\t"
        "	ldr r4, _081A8EEC\n\t"
        "	ldr r0, [r4]\n\t"
        "	ldr r1, _081A8EF0\n\t"
        "	ldrh r1, [r1]\n\t"
        "	ldr r2, _081A8EF4\n\t"
        "	adds r0, r0, r2\n\t"
        "	strb r1, [r0]\n\t"
        "	movs r0, #0x80\n\t"
        "	lsls r0, r0, #7\n\t"
        "	movs r1, #0\n\t"
        "	bl VarSet\n\t"
        "	ldr r1, [r4]\n\t"
        "	ldr r0, _081A8EF8\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrb r0, [r1]\n\t"
        "	movs r2, #4\n\t"
        "	orrs r0, r2\n\t"
        "	strb r0, [r1]\n\t"
        "	bl SaveMapView\n\t"
        "	movs r0, #1\n\t"
        "	bl TrySavingData\n\t"
        "	pop {r4}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A8EEC: .4byte gSaveBlock2Ptr\n\t"
        "_081A8EF0: .4byte gSpecialVar_0x8005\n\t"
        "_081A8EF4: .4byte 0x00000CA8\n\t"
        "_081A8EF8: .4byte 0x00000CA9\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void SetBattlePyramidRewardItem(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	ldr r4, _081A8F38\n\t"
        "	ldr r1, [r4]\n\t"
        "	ldr r2, _081A8F3C\n\t"
        "	adds r0, r1, r2\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1e\n\t"
        "	lsrs r0, r0, #0x1d\n\t"
        "	ldr r2, _081A8F40\n\t"
        "	adds r1, r1, r2\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1]\n\t"
        "	cmp r0, #0x29\n\t"
        "	bls _081A8F4C\n\t"
        "	bl Random\n\t"
        "	ldr r4, [r4]\n\t"
        "	ldr r5, _081A8F44\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	movs r1, #9\n\t"
        "	bl __umodsi3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0xf\n\t"
        "	adds r0, r0, r5\n\t"
        "	ldrh r0, [r0]\n\t"
        "	ldr r1, _081A8F48\n\t"
        "	adds r4, r4, r1\n\t"
        "	b _081A8F6A\n\t"
        "	.align 2, 0\n\t"
        "_081A8F38: .4byte gSaveBlock2Ptr\n\t"
        "_081A8F3C: .4byte 0x00000CA9\n\t"
        "_081A8F40: .4byte 0x00000E1A\n\t"
        "_081A8F44: .4byte sLongStreakRewardItems\n\t"
        "_081A8F48: .4byte 0x00000E18\n\t"
        "_081A8F4C:\n\t"
        "	bl Random\n\t"
        "	ldr r4, [r4]\n\t"
        "	ldr r5, _081A8F74\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	movs r1, #6\n\t"
        "	bl __umodsi3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0xf\n\t"
        "	adds r0, r0, r5\n\t"
        "	ldrh r0, [r0]\n\t"
        "	ldr r2, _081A8F78\n\t"
        "	adds r4, r4, r2\n\t"
        "_081A8F6A:\n\t"
        "	strh r0, [r4]\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A8F74: .4byte sShortStreakRewardItems\n\t"
        "_081A8F78: .4byte 0x00000E18\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void GiveBattlePyramidRewardItem(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	ldr r4, _081A8FB4\n\t"
        "	ldr r0, [r4]\n\t"
        "	ldr r1, _081A8FB8\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r0, [r0]\n\t"
        "	movs r1, #1\n\t"
        "	bl AddBagItem\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r5, r0, #0x18\n\t"
        "	cmp r5, #1\n\t"
        "	bne _081A8FC4\n\t"
        "	ldr r0, [r4]\n\t"
        "	ldr r1, _081A8FB8\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r0, [r0]\n\t"
        "	ldr r1, _081A8FBC\n\t"
        "	bl CopyItemName\n\t"
        "	ldr r0, [r4]\n\t"
        "	ldr r1, _081A8FB8\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #0\n\t"
        "	strh r1, [r0]\n\t"
        "	ldr r0, _081A8FC0\n\t"
        "	strh r5, [r0]\n\t"
        "	b _081A8FCA\n\t"
        "	.align 2, 0\n\t"
        "_081A8FB4: .4byte gSaveBlock2Ptr\n\t"
        "_081A8FB8: .4byte 0x00000E18\n\t"
        "_081A8FBC: .4byte gStringVar1\n\t"
        "_081A8FC0: .4byte gSpecialVar_Result\n\t"
        "_081A8FC4:\n\t"
        "	ldr r1, _081A8FD0\n\t"
        "	movs r0, #0\n\t"
        "	strh r0, [r1]\n\t"
        "_081A8FCA:\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A8FD0: .4byte gSpecialVar_Result\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void SeedPyramidFloor(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	movs r4, #0\n\t"
        "	ldr r5, _081A9004\n\t"
        "_081A8FDA:\n\t"
        "	bl Random\n\t"
        "	ldr r1, [r5]\n\t"
        "	lsls r2, r4, #1\n\t"
        "	ldr r3, _081A9008\n\t"
        "	adds r1, r1, r3\n\t"
        "	adds r1, r1, r2\n\t"
        "	strh r0, [r1]\n\t"
        "	adds r4, #1\n\t"
        "	cmp r4, #3\n\t"
        "	ble _081A8FDA\n\t"
        "	ldr r0, _081A9004\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _081A900C\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #0\n\t"
        "	strb r1, [r0]\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A9004: .4byte gSaveBlock2Ptr\n\t"
        "_081A9008: .4byte 0x00000E22\n\t"
        "_081A900C: .4byte 0x00000E2A\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void SetPickupItem(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sl\n\t"
        "	mov r6, sb\n\t"
        "	mov r5, r8\n\t"
        "	push {r5, r6, r7}\n\t"
        "	sub sp, #4\n\t"
        "	ldr r5, _081A90E0\n\t"
        "	ldr r1, [r5]\n\t"
        "	ldr r2, _081A90E4\n\t"
        "	adds r0, r1, r2\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1e\n\t"
        "	lsrs r0, r0, #0x1e\n\t"
        "	mov sl, r0\n\t"
        "	adds r2, #9\n\t"
        "	adds r0, r1, r2\n\t"
        "	ldrh r0, [r0]\n\t"
        "	str r0, [sp]\n\t"
        "	mov r2, sl\n\t"
        "	lsls r0, r2, #1\n\t"
        "	ldr r2, _081A90E8\n\t"
        "	adds r1, r1, r2\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1]\n\t"
        "	movs r1, #7\n\t"
        "	bl __udivsi3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	mov r8, r0\n\t"
        "	cmp r0, #0x13\n\t"
        "	bls _081A9054\n\t"
        "	movs r0, #0x13\n\t"
        "	mov r8, r0\n\t"
        "_081A9054:\n\t"
        "	bl GetPyramidFloorTemplateId\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	ldr r1, _081A90EC\n\t"
        "	ldrh r4, [r1]\n\t"
        "	ldr r1, _081A90F0\n\t"
        "	lsrs r0, r0, #0x14\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r0, [r0, #1]\n\t"
        "	subs r4, r4, r0\n\t"
        "	subs r7, r4, #1\n\t"
        "	ldr r1, [r5]\n\t"
        "	lsrs r0, r7, #0x1f\n\t"
        "	adds r0, r7, r0\n\t"
        "	asrs r0, r0, #1\n\t"
        "	lsls r0, r0, #1\n\t"
        "	ldr r2, _081A90F4\n\t"
        "	adds r1, r1, r2\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r6, [r1]\n\t"
        "	adds r0, r6, #0\n\t"
        "	bl SeedRng2\n\t"
        "	movs r5, #0\n\t"
        "	mov r0, r8\n\t"
        "	lsls r0, r0, #2\n\t"
        "	mov sb, r0\n\t"
        "	cmp r5, r4\n\t"
        "	bge _081A90A8\n\t"
        "_081A908E:\n\t"
        "	bl Random2\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	movs r1, #0x64\n\t"
        "	bl __umodsi3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r6, r0, #0x10\n\t"
        "	adds r5, #1\n\t"
        "	adds r0, r7, #1\n\t"
        "	cmp r5, r0\n\t"
        "	blt _081A908E\n\t"
        "_081A90A8:\n\t"
        "	ldr r0, _081A90F8\n\t"
        "	ldr r1, [sp]\n\t"
        "	adds r0, r1, r0\n\t"
        "	ldrb r5, [r0]\n\t"
        "	ldr r1, _081A90FC\n\t"
        "	ldr r3, _081A9100\n\t"
        "	ldr r4, _081A9104\n\t"
        "	cmp r5, #0x3e\n\t"
        "	bhi _081A90D4\n\t"
        "	lsls r2, r5, #1\n\t"
        "	adds r0, r2, r1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r6, r0\n\t"
        "	blt _081A90D4\n\t"
        "	adds r0, r2, r1\n\t"
        "_081A90C6:\n\t"
        "	adds r0, #2\n\t"
        "	adds r5, #1\n\t"
        "	cmp r5, #0x3e\n\t"
        "	bhi _081A90D4\n\t"
        "	ldrb r2, [r0]\n\t"
        "	cmp r6, r2\n\t"
        "	bge _081A90C6\n\t"
        "_081A90D4:\n\t"
        "	mov r0, sl\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081A910C\n\t"
        "	ldr r2, _081A9108\n\t"
        "	b _081A910E\n\t"
        "	.align 2, 0\n\t"
        "_081A90E0: .4byte gSaveBlock2Ptr\n\t"
        "_081A90E4: .4byte 0x00000CA9\n\t"
        "_081A90E8: .4byte 0x00000E1A\n\t"
        "_081A90EC: .4byte gSpecialVar_LastTalked\n\t"
        "_081A90F0: .4byte sPyramidFloorTemplates\n\t"
        "_081A90F4: .4byte 0x00000E22\n\t"
        "_081A90F8: .4byte sPickupItemOffsets\n\t"
        "_081A90FC: .4byte sPickupItemSlots\n\t"
        "_081A9100: .4byte gSpecialVar_0x8000\n\t"
        "_081A9104: .4byte gSpecialVar_0x8001\n\t"
        "_081A9108: .4byte sPickupItemsLvlOpen\n\t"
        "_081A910C:\n\t"
        "	ldr r2, _081A913C\n\t"
        "_081A910E:\n\t"
        "	lsls r0, r5, #1\n\t"
        "	adds r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #1\n\t"
        "	mov r1, sb\n\t"
        "	add r1, r8\n\t"
        "	lsls r1, r1, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrh r0, [r0]\n\t"
        "	strh r0, [r3]\n\t"
        "	movs r0, #1\n\t"
        "	strh r0, [r4]\n\t"
        "	add sp, #4\n\t"
        "	pop {r3, r4, r5}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	mov sl, r5\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A913C: .4byte sPickupItemsLvl50\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void HidePyramidItem(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	ldr r0, _081A9154\n\t"
        "	ldr r0, [r0]\n\t"
        "	movs r1, #0xc7\n\t"
        "	lsls r1, r1, #4\n\t"
        "	adds r3, r0, r1\n\t"
        "	movs r2, #0\n\t"
        "	ldr r4, _081A9158\n\t"
        "	b _081A916C\n\t"
        "	.align 2, 0\n\t"
        "_081A9154: .4byte gSaveBlock1Ptr\n\t"
        "_081A9158: .4byte gSpecialVar_LastTalked\n\t"
        "_081A915C:\n\t"
        "	adds r2, #1\n\t"
        "	lsls r0, r2, #1\n\t"
        "	adds r0, r0, r2\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r3\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081A9182\n\t"
        "_081A916C:\n\t"
        "	lsls r0, r2, #1\n\t"
        "	adds r0, r0, r2\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r1, r0, r3\n\t"
        "	ldrb r0, [r1]\n\t"
        "	ldrh r5, [r4]\n\t"
        "	cmp r0, r5\n\t"
        "	bne _081A915C\n\t"
        "	ldr r0, _081A9188\n\t"
        "	strh r0, [r1, #4]\n\t"
        "	strh r0, [r1, #6]\n\t"
        "_081A9182:\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A9188: .4byte 0x00007FFF\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void InitPyramidFacilityTrainers(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	ldr r1, _081A9194\n\t"
        "	ldr r0, _081A9198\n\t"
        "	str r0, [r1]\n\t"
        "	bx lr\n\t"
        "	.align 2, 0\n\t"
        "_081A9194: .4byte gFacilityTrainers\n\t"
        "_081A9198: .4byte gBattleFrontierTrainers\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void ShowPostBattleHintText(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sb\n\t"
        "	mov r6, r8\n\t"
        "	push {r6, r7}\n\t"
        "	sub sp, #8\n\t"
        "	movs r0, #0\n\t"
        "	mov sb, r0\n\t"
        "	movs r7, #0\n\t"
        "	ldr r0, _081A91EC\n\t"
        "	ldr r0, [r0]\n\t"
        "	movs r1, #0xc7\n\t"
        "	lsls r1, r1, #4\n\t"
        "	adds r1, r1, r0\n\t"
        "	mov r8, r1\n\t"
        "	ldr r2, _081A91F0\n\t"
        "	ldr r0, _081A91F4\n\t"
        "	ldrb r1, [r0]\n\t"
        "	lsls r0, r1, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrb r0, [r0, #8]\n\t"
        "	bl LocalIdToPyramidTrainerId\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r5, r0, #0x10\n\t"
        "	movs r6, #0\n\t"
        "	ldr r2, _081A91F8\n\t"
        "	ldr r0, _081A91FC\n\t"
        "	ldr r1, [r0]\n\t"
        "	movs r0, #0x34\n\t"
        "	muls r0, r5, r0\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r1, [r2]\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r1, r0\n\t"
        "	bne _081A9200\n\t"
        "	ldrb r2, [r2, #1]\n\t"
        "	mov sb, r2\n\t"
        "	b _081A9226\n\t"
        "	.align 2, 0\n\t"
        "_081A91EC: .4byte gSaveBlock1Ptr\n\t"
        "_081A91F0: .4byte gObjectEvents\n\t"
        "_081A91F4: .4byte gSelectedObjectEvent\n\t"
        "_081A91F8: .4byte sTrainerTextGroups\n\t"
        "_081A91FC: .4byte gFacilityTrainers\n\t"
        "_081A9200:\n\t"
        "	adds r6, #1\n\t"
        "	cmp r6, #0x31\n\t"
        "	bhi _081A9226\n\t"
        "	ldr r4, _081A925C\n\t"
        "	lsls r3, r6, #1\n\t"
        "	adds r2, r3, r4\n\t"
        "	ldr r0, _081A9260\n\t"
        "	ldr r1, [r0]\n\t"
        "	movs r0, #0x34\n\t"
        "	muls r0, r5, r0\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r1, [r2]\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r1, r0\n\t"
        "	bne _081A9200\n\t"
        "	adds r0, r4, #1\n\t"
        "	adds r0, r3, r0\n\t"
        "	ldrb r0, [r0]\n\t"
        "	mov sb, r0\n\t"
        "_081A9226:\n\t"
        "	ldr r3, _081A9264\n\t"
        "	ldr r2, _081A9268\n\t"
        "	ldr r0, _081A926C\n\t"
        "	ldrb r1, [r0]\n\t"
        "	lsls r0, r1, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrb r0, [r0, #8]\n\t"
        "	subs r0, #1\n\t"
        "	adds r0, r0, r3\n\t"
        "	ldrb r0, [r0]\n\t"
        "	str r0, [sp]\n\t"
        "	movs r6, #0\n\t"
        "	mov r3, sb\n\t"
        "	lsls r3, r3, #2\n\t"
        "	mov sb, r3\n\t"
        "_081A9248:\n\t"
        "	ldr r0, [sp]\n\t"
        "	cmp r0, #8\n\t"
        "	bls _081A9250\n\t"
        "	b _081A9360\n\t"
        "_081A9250:\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _081A9270\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	mov pc, r0\n\t"
        "	.align 2, 0\n\t"
        "_081A925C: .4byte sTrainerTextGroups\n\t"
        "_081A9260: .4byte gFacilityTrainers\n\t"
        "_081A9264: .4byte sHintTextTypes\n\t"
        "_081A9268: .4byte gObjectEvents\n\t"
        "_081A926C: .4byte gSelectedObjectEvent\n\t"
        "_081A9270: .4byte _081A9274\n\t"
        "_081A9274:\n\t"
        "	.4byte _081A9298\n\t"
        "	.4byte _081A92A8\n\t"
        "	.4byte _081A92EA\n\t"
        "	.4byte _081A932C\n\t"
        "	.4byte _081A9332\n\t"
        "	.4byte _081A9338\n\t"
        "	.4byte _081A933E\n\t"
        "	.4byte _081A934A\n\t"
        "	.4byte _081A9356\n\t"
        "_081A9298:\n\t"
        "	mov r0, sp\n\t"
        "	movs r1, #8\n\t"
        "	movs r2, #0\n\t"
        "	bl GetPostBattleDirectionHintTextIndex\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r7, r0, #0x18\n\t"
        "	b _081A9366\n\t"
        "_081A92A8:\n\t"
        "	movs r6, #0\n\t"
        "	ldr r2, _081A92B4\n\t"
        "	mov r4, r8\n\t"
        "	adds r4, #4\n\t"
        "	mov r5, r8\n\t"
        "	b _081A92D8\n\t"
        "	.align 2, 0\n\t"
        "_081A92B4: .4byte 0x7FFF0000\n\t"
        "_081A92B8:\n\t"
        "	ldrb r0, [r5, #1]\n\t"
        "	cmp r0, #0x3b\n\t"
        "	bne _081A92D2\n\t"
        "	movs r1, #0\n\t"
        "	ldrsh r0, [r4, r1]\n\t"
        "	asrs r1, r2, #0x10\n\t"
        "	cmp r0, r1\n\t"
        "	beq _081A92D2\n\t"
        "	movs r3, #2\n\t"
        "	ldrsh r0, [r4, r3]\n\t"
        "	cmp r0, r1\n\t"
        "	beq _081A92D2\n\t"
        "	adds r7, #1\n\t"
        "_081A92D2:\n\t"
        "	adds r4, #0x18\n\t"
        "	adds r5, #0x18\n\t"
        "	adds r6, #1\n\t"
        "_081A92D8:\n\t"
        "	str r2, [sp, #4]\n\t"
        "	bl GetNumBattlePyramidEventObjects\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	ldr r2, [sp, #4]\n\t"
        "	cmp r6, r0\n\t"
        "	blt _081A92B8\n\t"
        "	b _081A9366\n\t"
        "_081A92EA:\n\t"
        "	bl GetPyramidFloorTemplateId\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	ldr r1, _081A931C\n\t"
        "	lsrs r0, r0, #0x14\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r7, [r0, #1]\n\t"
        "	ldr r0, _081A9320\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _081A9324\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r2, [r0]\n\t"
        "	ldr r1, _081A9328\n\t"
        "	movs r6, #7\n\t"
        "_081A9306:\n\t"
        "	ldr r0, [r1]\n\t"
        "	ands r0, r2\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081A9310\n\t"
        "	subs r7, #1\n\t"
        "_081A9310:\n\t"
        "	adds r1, #4\n\t"
        "	subs r6, #1\n\t"
        "	cmp r6, #0\n\t"
        "	bge _081A9306\n\t"
        "	b _081A9366\n\t"
        "	.align 2, 0\n\t"
        "_081A931C: .4byte sPyramidFloorTemplates\n\t"
        "_081A9320: .4byte gSaveBlock2Ptr\n\t"
        "_081A9324: .4byte 0x00000E2A\n\t"
        "_081A9328: .4byte gBitTable\n\t"
        "_081A932C:\n\t"
        "	mov r0, sp\n\t"
        "	movs r1, #8\n\t"
        "	b _081A934E\n\t"
        "_081A9332:\n\t"
        "	mov r0, sp\n\t"
        "	movs r1, #8\n\t"
        "	b _081A9342\n\t"
        "_081A9338:\n\t"
        "	mov r0, sp\n\t"
        "	movs r1, #0x10\n\t"
        "	b _081A934E\n\t"
        "_081A933E:\n\t"
        "	mov r0, sp\n\t"
        "	movs r1, #0x10\n\t"
        "_081A9342:\n\t"
        "	movs r2, #1\n\t"
        "	bl GetPostBattleDirectionHintTextIndex\n\t"
        "	b _081A9360\n\t"
        "_081A934A:\n\t"
        "	mov r0, sp\n\t"
        "	movs r1, #0x18\n\t"
        "_081A934E:\n\t"
        "	movs r2, #2\n\t"
        "	bl GetPostBattleDirectionHintTextIndex\n\t"
        "	b _081A9360\n\t"
        "_081A9356:\n\t"
        "	mov r0, sp\n\t"
        "	movs r1, #0x18\n\t"
        "	movs r2, #1\n\t"
        "	bl GetPostBattleDirectionHintTextIndex\n\t"
        "_081A9360:\n\t"
        "	cmp r6, #0\n\t"
        "	bne _081A9366\n\t"
        "	b _081A9248\n\t"
        "_081A9366:\n\t"
        "	ldr r1, _081A938C\n\t"
        "	add r1, sb\n\t"
        "	ldr r0, [sp]\n\t"
        "	ldr r1, [r1]\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r1, [r0]\n\t"
        "	lsls r0, r7, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	bl ShowFieldMessage\n\t"
        "	add sp, #8\n\t"
        "	pop {r3, r4}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A938C: .4byte sPostBattleTexts\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void UpdatePyramidWinStreak(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	ldr r5, _081A93D0\n\t"
        "	ldr r1, [r5]\n\t"
        "	ldr r2, _081A93D4\n\t"
        "	adds r0, r1, r2\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1e\n\t"
        "	lsrs r2, r0, #0x1d\n\t"
        "	ldr r4, _081A93D8\n\t"
        "	adds r1, r1, r4\n\t"
        "	adds r1, r1, r2\n\t"
        "	ldrh r3, [r1]\n\t"
        "	ldr r0, _081A93DC\n\t"
        "	cmp r3, r0\n\t"
        "	bhi _081A93B2\n\t"
        "	adds r0, r3, #1\n\t"
        "	strh r0, [r1]\n\t"
        "_081A93B2:\n\t"
        "	ldr r0, [r5]\n\t"
        "	adds r1, r0, r4\n\t"
        "	adds r1, r1, r2\n\t"
        "	ldr r3, _081A93E0\n\t"
        "	adds r0, r0, r3\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrh r1, [r1]\n\t"
        "	ldrh r2, [r0]\n\t"
        "	cmp r1, r2\n\t"
        "	bls _081A93C8\n\t"
        "	strh r1, [r0]\n\t"
        "_081A93C8:\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A93D0: .4byte gSaveBlock2Ptr\n\t"
        "_081A93D4: .4byte 0x00000CA9\n\t"
        "_081A93D8: .4byte 0x00000E1A\n\t"
        "_081A93DC: .4byte 0x000003E6\n\t"
        "_081A93E0: .4byte 0x00000E1E\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void GetInBattlePyramid(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, lr}\n\t"
        "	ldr r4, _081A93F8\n\t"
        "	bl CurrentBattlePyramidLocation\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	strh r0, [r4]\n\t"
        "	pop {r4}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A93F8: .4byte gSpecialVar_Result\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void UpdatePyramidLightRadius(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, lr}\n\t"
        "	ldr r0, _081A940C\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081A9410\n\t"
        "	cmp r0, #1\n\t"
        "	beq _081A942C\n\t"
        "	b _081A94CC\n\t"
        "	.align 2, 0\n\t"
        "_081A940C: .4byte gSpecialVar_0x8006\n\t"
        "_081A9410:\n\t"
        "	ldr r0, _081A9420\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _081A9424\n\t"
        "	ldrh r1, [r1]\n\t"
        "	ldr r2, _081A9428\n\t"
        "	adds r0, r0, r2\n\t"
        "	strb r1, [r0]\n\t"
        "	b _081A94CC\n\t"
        "	.align 2, 0\n\t"
        "_081A9420: .4byte gSaveBlock2Ptr\n\t"
        "_081A9424: .4byte gSpecialVar_0x8005\n\t"
        "_081A9428: .4byte 0x00000E68\n\t"
        "_081A942C:\n\t"
        "	ldr r4, _081A945C\n\t"
        "	ldrh r0, [r4]\n\t"
        "	cmp r0, #1\n\t"
        "	beq _081A9488\n\t"
        "	cmp r0, #1\n\t"
        "	bgt _081A94CC\n\t"
        "	cmp r0, #0\n\t"
        "	bne _081A94CC\n\t"
        "	ldr r0, _081A9460\n\t"
        "	ldrb r1, [r0, #7]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	bne _081A94CC\n\t"
        "	ldr r0, _081A9464\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r2, _081A9468\n\t"
        "	adds r1, r0, r2\n\t"
        "	ldrb r0, [r1]\n\t"
        "	cmp r0, #0x77\n\t"
        "	bls _081A946C\n\t"
        "	movs r0, #0x78\n\t"
        "	strb r0, [r1]\n\t"
        "	b _081A9474\n\t"
        "	.align 2, 0\n\t"
        "_081A945C: .4byte gSpecialVar_Result\n\t"
        "_081A9460: .4byte gPaletteFade\n\t"
        "_081A9464: .4byte gSaveBlock2Ptr\n\t"
        "_081A9468: .4byte 0x00000E68\n\t"
        "_081A946C:\n\t"
        "	ldr r0, _081A9480\n\t"
        "	ldrh r0, [r0]\n\t"
        "	bl PlaySE\n\t"
        "_081A9474:\n\t"
        "	ldr r1, _081A9484\n\t"
        "	ldrh r0, [r1]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r1]\n\t"
        "	b _081A94CC\n\t"
        "	.align 2, 0\n\t"
        "_081A9480: .4byte gSpecialVar_0x8007\n\t"
        "_081A9484: .4byte gSpecialVar_Result\n\t"
        "_081A9488:\n\t"
        "	ldr r1, _081A94BC\n\t"
        "	ldrh r0, [r1]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081A94C8\n\t"
        "	subs r0, #1\n\t"
        "	strh r0, [r1]\n\t"
        "	ldr r3, _081A94C0\n\t"
        "	ldr r1, [r3]\n\t"
        "	ldr r2, _081A94C4\n\t"
        "	adds r1, r1, r2\n\t"
        "	ldrb r0, [r1]\n\t"
        "	adds r0, #1\n\t"
        "	strb r0, [r1]\n\t"
        "	ldr r0, [r3]\n\t"
        "	adds r1, r0, r2\n\t"
        "	ldrb r0, [r1]\n\t"
        "	cmp r0, #0x78\n\t"
        "	bls _081A94B6\n\t"
        "	movs r0, #0x78\n\t"
        "	strb r0, [r1]\n\t"
        "	ldrh r0, [r4]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r4]\n\t"
        "_081A94B6:\n\t"
        "	bl WriteBattlePyramidViewScanlineEffectBuffer\n\t"
        "	b _081A94CC\n\t"
        "	.align 2, 0\n\t"
        "_081A94BC: .4byte gSpecialVar_0x8005\n\t"
        "_081A94C0: .4byte gSaveBlock2Ptr\n\t"
        "_081A94C4: .4byte 0x00000E68\n\t"
        "_081A94C8:\n\t"
        "	movs r0, #2\n\t"
        "	strh r0, [r4]\n\t"
        "_081A94CC:\n\t"
        "	pop {r4}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void ClearPyramidPartyHeldItems(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sb\n\t"
        "	mov r6, r8\n\t"
        "	push {r6, r7}\n\t"
        "	sub sp, #4\n\t"
        "	movs r1, #0\n\t"
        "	mov r0, sp\n\t"
        "	strh r1, [r0]\n\t"
        "	movs r5, #0\n\t"
        "	movs r0, #0x64\n\t"
        "	mov sb, r0\n\t"
        "	ldr r1, _081A9534\n\t"
        "	mov r8, r1\n\t"
        "_081A94EE:\n\t"
        "	movs r4, #0\n\t"
        "	adds r7, r5, #1\n\t"
        "	mov r6, sb\n\t"
        "	muls r6, r5, r6\n\t"
        "_081A94F6:\n\t"
        "	ldr r0, _081A9538\n\t"
        "	ldr r0, [r0]\n\t"
        "	lsls r1, r4, #1\n\t"
        "	ldr r2, _081A953C\n\t"
        "	adds r0, r0, r2\n\t"
        "	adds r1, r0, r1\n\t"
        "	ldrh r0, [r1]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081A951A\n\t"
        "	subs r0, #1\n\t"
        "	cmp r0, r5\n\t"
        "	bne _081A951A\n\t"
        "	mov r1, r8\n\t"
        "	adds r0, r6, r1\n\t"
        "	movs r1, #0xc\n\t"
        "	mov r2, sp\n\t"
        "	bl SetMonData\n\t"
        "_081A951A:\n\t"
        "	adds r4, #1\n\t"
        "	cmp r4, #3\n\t"
        "	ble _081A94F6\n\t"
        "	adds r5, r7, #0\n\t"
        "	cmp r5, #5\n\t"
        "	ble _081A94EE\n\t"
        "	add sp, #4\n\t"
        "	pop {r3, r4}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A9534: .4byte gPlayerParty\n\t"
        "_081A9538: .4byte gSaveBlock2Ptr\n\t"
        "_081A953C: .4byte 0x00000CAA\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void SetPyramidFloorPalette(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	ldr r0, _081A9550\n\t"
        "	movs r1, #0\n\t"
        "	bl CreateTask\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A9550: .4byte Task_SetPyramidFloorPalette + 1\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void Task_SetPyramidFloorPalette(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, lr}\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r4, r0, #0x18\n\t"
        "	ldr r0, _081A958C\n\t"
        "	ldrb r1, [r0, #7]\n\t"
        "	movs r0, #0x80\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081A9584\n\t"
        "	ldr r0, _081A9590\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _081A9594\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r0, [r0]\n\t"
        "	lsls r0, r0, #5\n\t"
        "	ldr r1, _081A9598\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r1, _081A959C\n\t"
        "	movs r2, #0x10\n\t"
        "	bl CpuSet\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl DestroyTask\n\t"
        "_081A9584:\n\t"
        "	pop {r4}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A958C: .4byte gPaletteFade\n\t"
        "_081A9590: .4byte gSaveBlock2Ptr\n\t"
        "_081A9594: .4byte 0x00000CB2\n\t"
        "_081A9598: .4byte gBattlePyramidFloor_Pal\n\t"
        "_081A959C: .4byte gPlttBufferUnfaded + 0xc0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void sub_081A95A0(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	bl ShowBattlePyramidStartMenu\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void RestorePyramidPlayerParty(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sl\n\t"
        "	mov r6, sb\n\t"
        "	mov r5, r8\n\t"
        "	push {r5, r6, r7}\n\t"
        "	sub sp, #0x18\n\t"
        "	movs r0, #0\n\t"
        "	str r0, [sp]\n\t"
        "_081A95BC:\n\t"
        "	ldr r0, _081A962C\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r2, [sp]\n\t"
        "	lsls r1, r2, #1\n\t"
        "	ldr r5, _081A9630\n\t"
        "	adds r0, r0, r5\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r0, [r0]\n\t"
        "	subs r5, r0, #1\n\t"
        "	movs r0, #0\n\t"
        "	str r0, [sp, #4]\n\t"
        "	movs r2, #0x64\n\t"
        "	adds r1, r5, #0\n\t"
        "	muls r1, r2, r1\n\t"
        "	str r1, [sp, #8]\n\t"
        "	movs r0, #0x8e\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r6, r1, r0\n\t"
        "	movs r1, #0\n\t"
        "	str r1, [sp, #0x10]\n\t"
        "_081A95E4:\n\t"
        "	ldr r2, _081A9634\n\t"
        "	ldr r0, [r2]\n\t"
        "	adds r0, r0, r6\n\t"
        "	movs r1, #0xb\n\t"
        "	movs r2, #0\n\t"
        "	bl GetMonData3\n\t"
        "	adds r4, r0, #0\n\t"
        "	ldr r3, _081A9638\n\t"
        "	ldr r1, [sp, #0x10]\n\t"
        "	adds r0, r1, r3\n\t"
        "	movs r1, #0xb\n\t"
        "	movs r2, #0\n\t"
        "	str r3, [sp, #0x14]\n\t"
        "	bl GetMonData3\n\t"
        "	ldr r3, [sp, #0x14]\n\t"
        "	cmp r4, r0\n\t"
        "	bne _081A96B4\n\t"
        "	movs r6, #0\n\t"
        "	adds r2, r5, #1\n\t"
        "	str r2, [sp, #0xc]\n\t"
        "	movs r1, #0x64\n\t"
        "	adds r0, r5, #0\n\t"
        "	muls r0, r1, r0\n\t"
        "	movs r5, #0x8e\n\t"
        "	lsls r5, r5, #2\n\t"
        "	adds r5, r5, r0\n\t"
        "	mov sb, r5\n\t"
        "	ldr r7, [sp, #4]\n\t"
        "	muls r7, r1, r7\n\t"
        "	mov sl, r3\n\t"
        "_081A9624:\n\t"
        "	movs r5, #0\n\t"
        "	adds r0, r6, #1\n\t"
        "	mov r8, r0\n\t"
        "	b _081A963E\n\t"
        "	.align 2, 0\n\t"
        "_081A962C: .4byte gSaveBlock2Ptr\n\t"
        "_081A9630: .4byte 0x00000CAA\n\t"
        "_081A9634: .4byte gSaveBlock1Ptr\n\t"
        "_081A9638: .4byte gPlayerParty\n\t"
        "_081A963C:\n\t"
        "	adds r5, #1\n\t"
        "_081A963E:\n\t"
        "	cmp r5, #3\n\t"
        "	bgt _081A9666\n\t"
        "	ldr r1, _081A96A8\n\t"
        "	ldr r0, [r1]\n\t"
        "	add r0, sb\n\t"
        "	adds r1, r5, #0\n\t"
        "	adds r1, #0xd\n\t"
        "	movs r2, #0\n\t"
        "	bl GetMonData3\n\t"
        "	adds r4, r0, #0\n\t"
        "	adds r1, r6, #0\n\t"
        "	adds r1, #0xd\n\t"
        "	mov r2, sl\n\t"
        "	adds r0, r7, r2\n\t"
        "	movs r2, #0\n\t"
        "	bl GetMonData3\n\t"
        "	cmp r4, r0\n\t"
        "	bne _081A963C\n\t"
        "_081A9666:\n\t"
        "	cmp r5, #4\n\t"
        "	bne _081A9678\n\t"
        "	lsls r2, r6, #0x18\n\t"
        "	lsrs r2, r2, #0x18\n\t"
        "	mov r5, sl\n\t"
        "	adds r0, r7, r5\n\t"
        "	movs r1, #0xa6\n\t"
        "	bl SetMonMoveSlot\n\t"
        "_081A9678:\n\t"
        "	mov r6, r8\n\t"
        "	cmp r6, #3\n\t"
        "	ble _081A9624\n\t"
        "	ldr r1, _081A96A8\n\t"
        "	ldr r0, [r1]\n\t"
        "	ldr r2, [sp, #8]\n\t"
        "	adds r0, r0, r2\n\t"
        "	movs r5, #0x8e\n\t"
        "	lsls r5, r5, #2\n\t"
        "	adds r0, r0, r5\n\t"
        "	ldr r1, _081A96AC\n\t"
        "	ldr r2, [sp, #0x10]\n\t"
        "	adds r1, r2, r1\n\t"
        "	movs r2, #0x64\n\t"
        "	bl memcpy\n\t"
        "	ldr r0, _081A96B0\n\t"
        "	ldr r5, [sp, #4]\n\t"
        "	adds r0, r5, r0\n\t"
        "	mov r1, sp\n\t"
        "	ldrb r1, [r1, #0xc]\n\t"
        "	strb r1, [r0]\n\t"
        "	b _081A96C4\n\t"
        "	.align 2, 0\n\t"
        "_081A96A8: .4byte gSaveBlock1Ptr\n\t"
        "_081A96AC: .4byte gPlayerParty\n\t"
        "_081A96B0: .4byte gSelectedOrderFromParty\n\t"
        "_081A96B4:\n\t"
        "	ldr r2, [sp, #0x10]\n\t"
        "	adds r2, #0x64\n\t"
        "	str r2, [sp, #0x10]\n\t"
        "	ldr r0, [sp, #4]\n\t"
        "	adds r0, #1\n\t"
        "	str r0, [sp, #4]\n\t"
        "	cmp r0, #2\n\t"
        "	ble _081A95E4\n\t"
        "_081A96C4:\n\t"
        "	ldr r1, [sp]\n\t"
        "	adds r1, #1\n\t"
        "	str r1, [sp]\n\t"
        "	cmp r1, #2\n\t"
        "	bgt _081A96D0\n\t"
        "	b _081A95BC\n\t"
        "_081A96D0:\n\t"
        "	movs r2, #0\n\t"
        "	str r2, [sp]\n\t"
        "	ldr r4, _081A9704\n\t"
        "	ldr r3, _081A9708\n\t"
        "	ldr r2, _081A970C\n\t"
        "_081A96DA:\n\t"
        "	ldr r1, [r4]\n\t"
        "	ldr r5, [sp]\n\t"
        "	lsls r0, r5, #1\n\t"
        "	adds r1, r1, r3\n\t"
        "	adds r1, r1, r0\n\t"
        "	adds r0, r5, r2\n\t"
        "	ldrb r0, [r0]\n\t"
        "	strh r0, [r1]\n\t"
        "	adds r5, #1\n\t"
        "	str r5, [sp]\n\t"
        "	cmp r5, #2\n\t"
        "	ble _081A96DA\n\t"
        "	add sp, #0x18\n\t"
        "	pop {r3, r4, r5}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	mov sl, r5\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A9704: .4byte gSaveBlock2Ptr\n\t"
        "_081A9708: .4byte 0x00000CAA\n\t"
        "_081A970C: .4byte gSelectedOrderFromParty\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void GetPostBattleDirectionHintTextIndex(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sl\n\t"
        "	mov r6, sb\n\t"
        "	mov r5, r8\n\t"
        "	push {r5, r6, r7}\n\t"
        "	mov sl, r0\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	lsrs r6, r1, #0x18\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	lsrs r7, r2, #0x18\n\t"
        "	movs r4, #0\n\t"
        "	ldr r0, _081A9798\n\t"
        "	ldr r5, [r0, #8]\n\t"
        "	ldr r1, [r0]\n\t"
        "	lsls r0, r1, #3\n\t"
        "	subs r0, r0, r1\n\t"
        "	lsls r0, r0, #1\n\t"
        "	adds r0, #0xe\n\t"
        "	adds r5, r5, r0\n\t"
        "	movs r3, #0\n\t"
        "	ldr r0, _081A979C\n\t"
        "	mov r8, r0\n\t"
        "	ldr r1, _081A97A0\n\t"
        "	mov ip, r1\n\t"
        "	ldr r0, _081A97A4\n\t"
        "	mov sb, r0\n\t"
        "_081A9744:\n\t"
        "	movs r2, #0\n\t"
        "_081A9746:\n\t"
        "	lsls r0, r2, #1\n\t"
        "	adds r0, r0, r5\n\t"
        "	ldrh r1, [r0]\n\t"
        "	mov r0, r8\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, ip\n\t"
        "	bne _081A9802\n\t"
        "	adds r2, #7\n\t"
        "	ldr r0, _081A97A8\n\t"
        "	ldrb r1, [r0]\n\t"
        "	lsls r0, r1, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	add r0, sb\n\t"
        "	movs r5, #0xc\n\t"
        "	ldrsh r1, [r0, r5]\n\t"
        "	subs r2, r2, r1\n\t"
        "	adds r1, r3, #7\n\t"
        "	movs r3, #0xe\n\t"
        "	ldrsh r0, [r0, r3]\n\t"
        "	subs r3, r1, r0\n\t"
        "	cmp r2, r6\n\t"
        "	bge _081A9786\n\t"
        "	rsbs r0, r6, #0\n\t"
        "	cmp r2, r0\n\t"
        "	ble _081A9786\n\t"
        "	cmp r3, r6\n\t"
        "	bge _081A9786\n\t"
        "	cmp r3, r0\n\t"
        "	ble _081A9786\n\t"
        "	cmp r7, #0\n\t"
        "	bne _081A97FC\n\t"
        "_081A9786:\n\t"
        "	cmp r2, #0\n\t"
        "	ble _081A97AC\n\t"
        "	cmp r3, #0\n\t"
        "	ble _081A97AC\n\t"
        "	movs r4, #3\n\t"
        "	cmp r2, r3\n\t"
        "	blt _081A97F4\n\t"
        "	movs r4, #2\n\t"
        "	b _081A97F4\n\t"
        "	.align 2, 0\n\t"
        "_081A9798: .4byte gBackupMapLayout\n\t"
        "_081A979C: .4byte 0x000003FF\n\t"
        "_081A97A0: .4byte 0x0000028E\n\t"
        "_081A97A4: .4byte gObjectEvents\n\t"
        "_081A97A8: .4byte gSelectedObjectEvent\n\t"
        "_081A97AC:\n\t"
        "	cmp r2, #0\n\t"
        "	bge _081A97BE\n\t"
        "	cmp r3, #0\n\t"
        "	bge _081A97BE\n\t"
        "	movs r4, #1\n\t"
        "	cmp r2, r3\n\t"
        "	ble _081A97F4\n\t"
        "	movs r4, #0\n\t"
        "	b _081A97F4\n\t"
        "_081A97BE:\n\t"
        "	cmp r2, #0\n\t"
        "	bne _081A97CC\n\t"
        "	movs r4, #0\n\t"
        "	cmp r3, #0\n\t"
        "	ble _081A97F4\n\t"
        "	movs r4, #3\n\t"
        "	b _081A97F4\n\t"
        "_081A97CC:\n\t"
        "	cmp r3, #0\n\t"
        "	bne _081A97DA\n\t"
        "	movs r4, #1\n\t"
        "	cmp r2, #0\n\t"
        "	ble _081A97F4\n\t"
        "	movs r4, #2\n\t"
        "	b _081A97F4\n\t"
        "_081A97DA:\n\t"
        "	cmp r2, #0\n\t"
        "	bge _081A97EA\n\t"
        "	adds r0, r2, r3\n\t"
        "	movs r4, #1\n\t"
        "	cmp r0, #0\n\t"
        "	ble _081A97F4\n\t"
        "	movs r4, #3\n\t"
        "	b _081A97F4\n\t"
        "_081A97EA:\n\t"
        "	adds r0, r2, r3\n\t"
        "	mvns r0, r0\n\t"
        "	asrs r4, r0, #0x1f\n\t"
        "	movs r0, #2\n\t"
        "	ands r4, r0\n\t"
        "_081A97F4:\n\t"
        "	movs r0, #0\n\t"
        "	mov r5, sl\n\t"
        "	str r0, [r5]\n\t"
        "	b _081A9810\n\t"
        "_081A97FC:\n\t"
        "	mov r0, sl\n\t"
        "	str r7, [r0]\n\t"
        "	b _081A9810\n\t"
        "_081A9802:\n\t"
        "	adds r2, #1\n\t"
        "	cmp r2, #0x1f\n\t"
        "	ble _081A9746\n\t"
        "	adds r5, #0x5e\n\t"
        "	adds r3, #1\n\t"
        "	cmp r3, #0x1f\n\t"
        "	ble _081A9744\n\t"
        "_081A9810:\n\t"
        "	adds r0, r4, #0\n\t"
        "	pop {r3, r4, r5}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	mov sl, r5\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) u16 LocalIdToPyramidTrainerId(u8 localId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	ldr r1, _081A9834\n\t"
        "	ldr r1, [r1]\n\t"
        "	lsrs r0, r0, #0x17\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldr r0, _081A9838\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1]\n\t"
        "	bx lr\n\t"
        "	.align 2, 0\n\t"
        "_081A9834: .4byte gSaveBlock2Ptr\n\t"
        "_081A9838: .4byte 0x00000CB2\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) bool8 GetBattlePyramidTrainerFlag(u8 eventId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, lr}\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	ldr r1, _081A986C\n\t"
        "	ldr r2, [r1]\n\t"
        "	ldr r1, _081A9870\n\t"
        "	adds r2, r2, r1\n\t"
        "	ldr r4, _081A9874\n\t"
        "	ldr r3, _081A9878\n\t"
        "	lsls r1, r0, #3\n\t"
        "	adds r1, r1, r0\n\t"
        "	lsls r1, r1, #2\n\t"
        "	adds r1, r1, r3\n\t"
        "	ldrb r0, [r1, #8]\n\t"
        "	subs r0, #1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r4\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrb r1, [r2]\n\t"
        "	ands r0, r1\n\t"
        "	pop {r4}\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        "	.align 2, 0\n\t"
        "_081A986C: .4byte gSaveBlock2Ptr\n\t"
        "_081A9870: .4byte 0x00000E2A\n\t"
        "_081A9874: .4byte gBitTable\n\t"
        "_081A9878: .4byte gObjectEvents\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void MarkApproachingPyramidTrainersAsBattled()
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	ldr r0, _081A98AC\n\t"
        "	ldrh r0, [r0]\n\t"
        "	bl MarkPyramidTrainerAsBattled\n\t"
        "	ldr r0, _081A98B0\n\t"
        "	ldr r0, [r0]\n\t"
        "	movs r1, #0x80\n\t"
        "	lsls r1, r1, #8\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081A98A6\n\t"
        "	movs r0, #1\n\t"
        "	bl GetChosenApproachingTrainerObjectEventId\n\t"
        "	ldr r1, _081A98B4\n\t"
        "	strb r0, [r1]\n\t"
        "	ldr r0, _081A98B8\n\t"
        "	ldrh r0, [r0]\n\t"
        "	bl MarkPyramidTrainerAsBattled\n\t"
        "_081A98A6:\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A98AC: .4byte gTrainerBattleOpponent_A\n\t"
        "_081A98B0: .4byte gBattleTypeFlags\n\t"
        "_081A98B4: .4byte gSelectedObjectEvent\n\t"
        "_081A98B8: .4byte gTrainerBattleOpponent_B\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void MarkPyramidTrainerAsBattled(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sl\n\t"
        "	mov r6, sb\n\t"
        "	mov r5, r8\n\t"
        "	push {r5, r6, r7}\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r5, r0, #0x10\n\t"
        "	movs r3, #0\n\t"
        "	ldr r0, _081A9958\n\t"
        "	mov ip, r0\n\t"
        "	ldr r6, _081A995C\n\t"
        "	ldr r1, _081A9960\n\t"
        "	mov sl, r1\n\t"
        "	ldr r7, _081A9964\n\t"
        "	mov sb, r7\n\t"
        "	ldr r0, _081A9968\n\t"
        "	mov r8, r0\n\t"
        "	ldr r4, _081A996C\n\t"
        "_081A98E0:\n\t"
        "	mov r1, sb\n\t"
        "	ldr r2, [r1]\n\t"
        "	lsls r0, r3, #1\n\t"
        "	mov r7, r8\n\t"
        "	adds r1, r2, r7\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1]\n\t"
        "	cmp r0, r5\n\t"
        "	bne _081A98FE\n\t"
        "	ldr r1, _081A9970\n\t"
        "	adds r0, r2, r1\n\t"
        "	ldr r1, [r4]\n\t"
        "	ldrb r2, [r0]\n\t"
        "	orrs r1, r2\n\t"
        "	strb r1, [r0]\n\t"
        "_081A98FE:\n\t"
        "	adds r4, #4\n\t"
        "	adds r3, #1\n\t"
        "	cmp r3, #7\n\t"
        "	ble _081A98E0\n\t"
        "	ldrb r1, [r6]\n\t"
        "	lsls r0, r1, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	add r0, ip\n\t"
        "	movs r3, #2\n\t"
        "	strb r3, [r0, #6]\n\t"
        "	mov r7, sl\n\t"
        "	ldr r2, [r7]\n\t"
        "	ldr r0, _081A9974\n\t"
        "	ldrh r1, [r0]\n\t"
        "	subs r1, #1\n\t"
        "	lsls r0, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r2, r2, r0\n\t"
        "	ldr r1, _081A9978\n\t"
        "	adds r2, r2, r1\n\t"
        "	strb r3, [r2]\n\t"
        "	ldrb r1, [r6]\n\t"
        "	lsls r0, r1, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	add r0, ip\n\t"
        "	ldrh r1, [r0, #0x10]\n\t"
        "	strh r1, [r0, #0xc]\n\t"
        "	ldrb r1, [r6]\n\t"
        "	lsls r0, r1, #3\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	add r0, ip\n\t"
        "	ldrh r1, [r0, #0x12]\n\t"
        "	strh r1, [r0, #0xe]\n\t"
        "	pop {r3, r4, r5}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	mov sl, r5\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A9958: .4byte gObjectEvents\n\t"
        "_081A995C: .4byte gSelectedObjectEvent\n\t"
        "_081A9960: .4byte gSaveBlock1Ptr\n\t"
        "_081A9964: .4byte gSaveBlock2Ptr\n\t"
        "_081A9968: .4byte 0x00000CB4\n\t"
        "_081A996C: .4byte gBitTable\n\t"
        "_081A9970: .4byte 0x00000E2A\n\t"
        "_081A9974: .4byte gSpecialVar_LastTalked\n\t"
        "_081A9978: .4byte 0x00000C79\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void GenerateBattlePyramidWildMon()
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	sub sp, #0x14\n\t"
        "	ldr r0, _081A99BC\n\t"
        "	ldr r1, [r0]\n\t"
        "	ldr r2, _081A99C0\n\t"
        "	adds r0, r1, r2\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1e\n\t"
        "	lsrs r5, r0, #0x1e\n\t"
        "	lsls r0, r5, #1\n\t"
        "	ldr r2, _081A99C4\n\t"
        "	adds r1, r1, r2\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1]\n\t"
        "	movs r1, #7\n\t"
        "	bl __udivsi3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	movs r1, #0x14\n\t"
        "	bl __umodsi3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	cmp r0, #0x13\n\t"
        "	bls _081A99B2\n\t"
        "	movs r0, #0x13\n\t"
        "_081A99B2:\n\t"
        "	cmp r5, #0\n\t"
        "	beq _081A99CC\n\t"
        "	ldr r1, _081A99C8\n\t"
        "	b _081A99CE\n\t"
        "	.align 2, 0\n\t"
        "_081A99BC: .4byte gSaveBlock2Ptr\n\t"
        "_081A99C0: .4byte 0x00000CA9\n\t"
        "_081A99C4: .4byte 0x00000E1A\n\t"
        "_081A99C8: .4byte sOpenLevelWildMonPointers\n\t"
        "_081A99CC:\n\t"
        "	ldr r1, _081A9A44\n\t"
        "_081A99CE:\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r6, [r0]\n\t"
        "	ldr r4, _081A9A48\n\t"
        "	adds r0, r4, #0\n\t"
        "	movs r1, #0xb\n\t"
        "	movs r2, #0\n\t"
        "	bl GetMonData3\n\t"
        "	subs r0, #1\n\t"
        "	str r0, [sp, #0x10]\n\t"
        "	lsls r2, r0, #1\n\t"
        "	adds r2, r2, r0\n\t"
        "	lsls r2, r2, #2\n\t"
        "	adds r2, r6, r2\n\t"
        "	adds r0, r4, #0\n\t"
        "	movs r1, #0xb\n\t"
        "	bl SetMonData\n\t"
        "	ldr r1, [sp, #0x10]\n\t"
        "	lsls r0, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r6\n\t"
        "	ldrh r1, [r0]\n\t"
        "	mov r0, sp\n\t"
        "	bl GetSpeciesName\n\t"
        "	adds r0, r4, #0\n\t"
        "	movs r1, #2\n\t"
        "	mov r2, sp\n\t"
        "	bl SetMonData\n\t"
        "	cmp r5, #0\n\t"
        "	beq _081A9A4C\n\t"
        "	bl SetFacilityPtrsGetLevel\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r5, r0, #0x18\n\t"
        "	ldr r1, [sp, #0x10]\n\t"
        "	lsls r0, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r6\n\t"
        "	ldrb r0, [r0, #2]\n\t"
        "	subs r5, r5, r0\n\t"
        "	bl Random\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	movs r1, #0xb\n\t"
        "	bl __umodsi3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	subs r0, #5\n\t"
        "	adds r5, r5, r0\n\t"
        "	b _081A9A6E\n\t"
        "	.align 2, 0\n\t"
        "_081A9A44: .4byte sLevel50WildMonPointers\n\t"
        "_081A9A48: .4byte gEnemyParty\n\t"
        "_081A9A4C:\n\t"
        "	bl Random\n\t"
        "	ldr r2, [sp, #0x10]\n\t"
        "	lsls r1, r2, #1\n\t"
        "	adds r1, r1, r2\n\t"
        "	lsls r1, r1, #2\n\t"
        "	adds r1, r1, r6\n\t"
        "	ldrb r4, [r1, #2]\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	movs r1, #0xb\n\t"
        "	bl __umodsi3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	subs r0, #5\n\t"
        "	adds r5, r4, r0\n\t"
        "_081A9A6E:\n\t"
        "	ldr r4, _081A9AB8\n\t"
        "	ldr r2, _081A9ABC\n\t"
        "	ldr r1, [sp, #0x10]\n\t"
        "	lsls r0, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r6\n\t"
        "	ldrh r1, [r0]\n\t"
        "	lsls r0, r1, #3\n\t"
        "	subs r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrb r1, [r0, #0x13]\n\t"
        "	movs r0, #0xca\n\t"
        "	lsls r0, r0, #1\n\t"
        "	adds r2, r1, #0\n\t"
        "	muls r2, r0, r2\n\t"
        "	lsls r0, r5, #2\n\t"
        "	ldr r1, _081A9AC0\n\t"
        "	adds r0, r0, r1\n\t"
        "	adds r2, r2, r0\n\t"
        "	adds r0, r4, #0\n\t"
        "	movs r1, #0x19\n\t"
        "	bl SetMonData\n\t"
        "	ldr r1, [sp, #0x10]\n\t"
        "	lsls r0, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r6\n\t"
        "	ldrb r1, [r0, #3]\n\t"
        "	cmp r1, #0\n\t"
        "	blt _081A9AC4\n\t"
        "	cmp r1, #1\n\t"
        "	bgt _081A9AC4\n\t"
        "	adds r2, r0, #3\n\t"
        "	b _081A9AF4\n\t"
        "	.align 2, 0\n\t"
        "_081A9AB8: .4byte gEnemyParty\n\t"
        "_081A9ABC: .4byte gSpeciesInfo\n\t"
        "_081A9AC0: .4byte gExperienceTables\n\t"
        "_081A9AC4:\n\t"
        "	ldr r2, _081A9B00\n\t"
        "	ldr r1, [sp, #0x10]\n\t"
        "	lsls r0, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r6\n\t"
        "	ldrh r1, [r0]\n\t"
        "	lsls r0, r1, #3\n\t"
        "	subs r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrb r0, [r0, #0x17]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081A9B08\n\t"
        "	ldr r4, _081A9B04\n\t"
        "	adds r0, r4, #0\n\t"
        "	movs r1, #0\n\t"
        "	movs r2, #0\n\t"
        "	bl GetMonData3\n\t"
        "	movs r1, #1\n\t"
        "	ands r1, r0\n\t"
        "	str r1, [sp, #0xc]\n\t"
        "	add r2, sp, #0xc\n\t"
        "_081A9AF4:\n\t"
        "	adds r0, r4, #0\n\t"
        "	movs r1, #0x2e\n\t"
        "	bl SetMonData\n\t"
        "	b _081A9B14\n\t"
        "	.align 2, 0\n\t"
        "_081A9B00: .4byte gSpeciesInfo\n\t"
        "_081A9B04: .4byte gEnemyParty\n\t"
        "_081A9B08:\n\t"
        "	str r0, [sp, #0xc]\n\t"
        "	ldr r0, _081A9B94\n\t"
        "	add r2, sp, #0xc\n\t"
        "	movs r1, #0x2e\n\t"
        "	bl SetMonData\n\t"
        "_081A9B14:\n\t"
        "	movs r0, #0\n\t"
        "	str r0, [sp, #0xc]\n\t"
        "	movs r2, #0\n\t"
        "	lsls r4, r5, #1\n\t"
        "_081A9B1C:\n\t"
        "	ldr r1, [sp, #0x10]\n\t"
        "	lsls r0, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r6\n\t"
        "	lsls r1, r2, #1\n\t"
        "	adds r0, #4\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r1, [r0]\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	lsrs r2, r2, #0x18\n\t"
        "	ldr r0, _081A9B94\n\t"
        "	bl SetMonMoveSlot\n\t"
        "	ldr r0, [sp, #0xc]\n\t"
        "	adds r0, #1\n\t"
        "	str r0, [sp, #0xc]\n\t"
        "	adds r2, r0, #0\n\t"
        "	cmp r2, #3\n\t"
        "	ble _081A9B1C\n\t"
        "	ldr r0, _081A9B98\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _081A9B9C\n\t"
        "	adds r0, r0, r1\n\t"
        "	adds r0, r0, r4\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r0, #0x8b\n\t"
        "	bls _081A9B84\n\t"
        "	bl Random\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	movs r1, #0x11\n\t"
        "	bl __umodsi3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	adds r0, #0xf\n\t"
        "	str r0, [sp, #0x10]\n\t"
        "	movs r0, #0\n\t"
        "	str r0, [sp, #0xc]\n\t"
        "_081A9B6E:\n\t"
        "	adds r1, r0, #0\n\t"
        "	adds r1, #0x27\n\t"
        "	ldr r0, _081A9B94\n\t"
        "	add r2, sp, #0x10\n\t"
        "	bl SetMonData\n\t"
        "	ldr r0, [sp, #0xc]\n\t"
        "	adds r0, #1\n\t"
        "	str r0, [sp, #0xc]\n\t"
        "	cmp r0, #5\n\t"
        "	ble _081A9B6E\n\t"
        "_081A9B84:\n\t"
        "	ldr r0, _081A9B94\n\t"
        "	bl CalculateMonStats\n\t"
        "	add sp, #0x14\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A9B94: .4byte gEnemyParty\n\t"
        "_081A9B98: .4byte gSaveBlock2Ptr\n\t"
        "_081A9B9C: .4byte 0x00000E1A\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) u8 GetPyramidRunMultiplier()
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	bl GetPyramidFloorTemplateId\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	ldr r1, _081A9BB4\n\t"
        "	lsrs r0, r0, #0x14\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r0, [r0, #4]\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        "	.align 2, 0\n\t"
        "_081A9BB4: .4byte sPyramidFloorTemplates\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) u8 CurrentBattlePyramidLocation()
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	ldr r0, _081A9BC8\n\t"
        "	ldrh r1, [r0, #0x12]\n\t"
        "	ldr r0, _081A9BCC\n\t"
        "	cmp r1, r0\n\t"
        "	bne _081A9BD0\n\t"
        "	movs r0, #1\n\t"
        "	b _081A9BDE\n\t"
        "	.align 2, 0\n\t"
        "_081A9BC8: .4byte gMapHeader\n\t"
        "_081A9BCC: .4byte 0x169\n\t"
        "_081A9BD0:\n\t"
        "	movs r0, #0xbd\n\t"
        "	lsls r0, r0, #1\n\t"
        "	cmp r1, r0\n\t"
        "	beq _081A9BDC\n\t"
        "	movs r0, #0\n\t"
        "	b _081A9BDE\n\t"
        "_081A9BDC:\n\t"
        "	movs r0, #2\n\t"
        "_081A9BDE:\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) bool8 InBattlePyramid_()
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	movs r2, #0\n\t"
        "	ldr r0, _081A9C00\n\t"
        "	ldrh r1, [r0, #0x12]\n\t"
        "	ldr r0, _081A9C04\n\t"
        "	cmp r1, r0\n\t"
        "	beq _081A9BF8\n\t"
        "	adds r0, #0x11\n\t"
        "	cmp r1, r0\n\t"
        "	bne _081A9BFA\n\t"
        "_081A9BF8:\n\t"
        "	movs r2, #1\n\t"
        "_081A9BFA:\n\t"
        "	adds r0, r2, #0\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        "	.align 2, 0\n\t"
        "_081A9C00: .4byte gMapHeader\n\t"
        "_081A9C04: .4byte 0x169\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void sub_081A9C08(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	bl CurrentBattlePyramidLocation\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081A9C30\n\t"
        "	bl RestorePyramidPlayerParty\n\t"
        "	ldr r0, _081A9C34\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _081A9C38\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #2\n\t"
        "	strb r1, [r0]\n\t"
        "	ldr r0, _081A9C3C\n\t"
        "	movs r1, #0\n\t"
        "	bl VarSet\n\t"
        "	bl LoadPlayerParty\n\t"
        "_081A9C30:\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A9C34: .4byte gSaveBlock2Ptr\n\t"
        "_081A9C38: .4byte 0x00000CA8\n\t"
        "_081A9C3C: .4byte 0x0000400E\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void SoftResetInBattlePyramid()
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	bl CurrentBattlePyramidLocation\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081A9C50\n\t"
        "	bl DoSoftReset\n\t"
        "_081A9C50:\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void CopyPyramidTrainerSpeechBefore(u16 trainerId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	ldr r2, _081A9C70\n\t"
        "	movs r1, #0x34\n\t"
        "	muls r1, r0, r1\n\t"
        "	ldr r0, [r2]\n\t"
        "	adds r0, r0, r1\n\t"
        "	adds r0, #0xc\n\t"
        "	bl FrontierSpeechToString\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A9C70: .4byte gFacilityTrainers\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void CopyPyramidTrainerWinSpeech(u16 trainerId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	ldr r2, _081A9C90\n\t"
        "	movs r1, #0x34\n\t"
        "	muls r1, r0, r1\n\t"
        "	ldr r0, [r2]\n\t"
        "	adds r0, r0, r1\n\t"
        "	adds r0, #0x18\n\t"
        "	bl FrontierSpeechToString\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A9C90: .4byte gFacilityTrainers\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void CopyPyramidTrainerLoseSpeech(u16 trainerId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	ldr r2, _081A9CB0\n\t"
        "	movs r1, #0x34\n\t"
        "	muls r1, r0, r1\n\t"
        "	ldr r0, [r2]\n\t"
        "	adds r0, r0, r1\n\t"
        "	adds r0, #0x24\n\t"
        "	bl FrontierSpeechToString\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A9CB0: .4byte gFacilityTrainers\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void GetBattlePyramindTrainerEncounterMusicId(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, lr}\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	movs r4, #0\n\t"
        "	ldr r3, _081A9CDC\n\t"
        "	ldr r1, _081A9CE0\n\t"
        "	ldr r2, [r1]\n\t"
        "	movs r1, #0x34\n\t"
        "	muls r0, r1, r0\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrb r0, [r0]\n\t"
        "	adds r0, r0, r3\n\t"
        "	ldrb r2, [r0]\n\t"
        "	ldr r1, _081A9CE4\n\t"
        "_081A9CD0:\n\t"
        "	ldrb r0, [r1]\n\t"
        "	cmp r0, r2\n\t"
        "	bne _081A9CE8\n\t"
        "	ldrb r0, [r1, #1]\n\t"
        "	b _081A9CF2\n\t"
        "	.align 2, 0\n\t"
        "_081A9CDC: .4byte gFacilityClassToTrainerClass\n\t"
        "_081A9CE0: .4byte gFacilityTrainers\n\t"
        "_081A9CE4: .4byte sTrainerClassEncounterMusic\n\t"
        "_081A9CE8:\n\t"
        "	adds r1, #4\n\t"
        "	adds r4, #1\n\t"
        "	cmp r4, #0x35\n\t"
        "	bls _081A9CD0\n\t"
        "	movs r0, #0\n\t"
        "_081A9CF2:\n\t"
        "	pop {r4}\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void sub_081A9CF8(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	ldr r0, _081A9D04\n\t"
        "	bl ScriptContext_SetupScript\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A9D04: .4byte 0x0822D751\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void GetUniqueTrainerId(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, r8\n\t"
        "	push {r7}\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r5, r0, #0x18\n\t"
        "	ldr r0, _081A9D84\n\t"
        "	ldr r4, [r0]\n\t"
        "	ldr r1, _081A9D88\n\t"
        "	adds r0, r4, r1\n\t"
        "	ldrb r1, [r0]\n\t"
        "	lsls r1, r1, #0x1e\n\t"
        "	lsrs r1, r1, #0x1d\n\t"
        "	ldr r2, _081A9D8C\n\t"
        "	adds r0, r4, r2\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r0, [r0]\n\t"
        "	movs r1, #7\n\t"
        "	bl __udivsi3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	ldr r1, _081A9D90\n\t"
        "	adds r4, r4, r1\n\t"
        "	ldrh r1, [r4]\n\t"
        "	cmp r1, #7\n\t"
        "	bne _081A9D98\n\t"
        "	adds r0, #1\n\t"
        "	lsls r7, r0, #0x18\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	mov r8, r1\n\t"
        "_081A9D44:\n\t"
        "	lsrs r0, r7, #0x18\n\t"
        "	mov r2, r8\n\t"
        "	lsrs r1, r2, #0x18\n\t"
        "	bl sub_0816245C\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r3, r0, #0x10\n\t"
        "	movs r2, #0\n\t"
        "	cmp r2, r5\n\t"
        "	bge _081A9D7C\n\t"
        "	ldr r1, _081A9D84\n\t"
        "	ldr r0, [r1]\n\t"
        "	ldr r4, _081A9D94\n\t"
        "	adds r0, r0, r4\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r0, r3\n\t"
        "	beq _081A9D7C\n\t"
        "	adds r6, r1, #0\n\t"
        "_081A9D68:\n\t"
        "	adds r2, #1\n\t"
        "	cmp r2, r5\n\t"
        "	bge _081A9D7C\n\t"
        "	ldr r0, [r6]\n\t"
        "	lsls r1, r2, #1\n\t"
        "	adds r0, r0, r4\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r0, r3\n\t"
        "	bne _081A9D68\n\t"
        "_081A9D7C:\n\t"
        "	cmp r2, r5\n\t"
        "	bne _081A9D44\n\t"
        "	b _081A9DDA\n\t"
        "	.align 2, 0\n\t"
        "_081A9D84: .4byte gSaveBlock2Ptr\n\t"
        "_081A9D88: .4byte 0x00000CA9\n\t"
        "_081A9D8C: .4byte 0x00000E1A\n\t"
        "_081A9D90: .4byte 0x00000CB2\n\t"
        "_081A9D94: .4byte 0x00000CB4\n\t"
        "_081A9D98:\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	mov r8, r1\n\t"
        "	lsls r7, r0, #0x18\n\t"
        "_081A9D9E:\n\t"
        "	lsrs r0, r7, #0x18\n\t"
        "	mov r2, r8\n\t"
        "	lsrs r1, r2, #0x18\n\t"
        "	bl sub_0816245C\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r3, r0, #0x10\n\t"
        "	movs r2, #0\n\t"
        "	cmp r2, r5\n\t"
        "	bge _081A9DD6\n\t"
        "	ldr r1, _081A9DE8\n\t"
        "	ldr r0, [r1]\n\t"
        "	ldr r4, _081A9DEC\n\t"
        "	adds r0, r0, r4\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r0, r3\n\t"
        "	beq _081A9DD6\n\t"
        "	adds r6, r1, #0\n\t"
        "_081A9DC2:\n\t"
        "	adds r2, #1\n\t"
        "	cmp r2, r5\n\t"
        "	bge _081A9DD6\n\t"
        "	ldr r0, [r6]\n\t"
        "	lsls r1, r2, #1\n\t"
        "	adds r0, r0, r4\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r0, r3\n\t"
        "	bne _081A9DC2\n\t"
        "_081A9DD6:\n\t"
        "	cmp r2, r5\n\t"
        "	bne _081A9D9E\n\t"
        "_081A9DDA:\n\t"
        "	adds r0, r3, #0\n\t"
        "	pop {r3}\n\t"
        "	mov r8, r3\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        "	.align 2, 0\n\t"
        "_081A9DE8: .4byte gSaveBlock2Ptr\n\t"
        "_081A9DEC: .4byte 0x00000CB4\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void GenerateBattlePyramidFloorLayout(u16 *backupMapData, bool8 setPlayerPosition)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sl\n\t"
        "	mov r6, sb\n\t"
        "	mov r5, r8\n\t"
        "	push {r5, r6, r7}\n\t"
        "	sub sp, #0x1c\n\t"
        "	str r0, [sp, #4]\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	lsrs r1, r1, #0x18\n\t"
        "	str r1, [sp, #8]\n\t"
        "	movs r0, #0x10\n\t"
        "	bl AllocZeroed\n\t"
        "	str r0, [sp, #0xc]\n\t"
        "	bl GetPyramidFloorLayoutOffsets\n\t"
        "	mov r4, sp\n\t"
        "	adds r4, #1\n\t"
        "	mov r0, sp\n\t"
        "	adds r1, r4, #0\n\t"
        "	bl GetPyramidEntranceAndExitSquareIds\n\t"
        "	movs r7, #0\n\t"
        "_081A9E1E:\n\t"
        "	ldr r1, [sp, #0xc]\n\t"
        "	adds r0, r1, r7\n\t"
        "	ldrb r0, [r0]\n\t"
        "	ldr r2, _081A9EF0\n\t"
        "	adds r0, r0, r2\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _081A9EF4\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r6, [r0]\n\t"
        "	ldr r2, [r6, #0xc]\n\t"
        "	mov sl, r2\n\t"
        "	ldr r0, [sp, #4]\n\t"
        "	ldr r1, _081A9EF8\n\t"
        "	str r0, [r1, #8]\n\t"
        "	ldr r0, [r6]\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r2, r0, #0\n\t"
        "	adds r2, #0xf\n\t"
        "	str r2, [r1]\n\t"
        "	ldr r0, [r6, #4]\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, #0xe\n\t"
        "	str r0, [r1, #4]\n\t"
        "	ldr r0, [sp, #4]\n\t"
        "	mov sb, r0\n\t"
        "	adds r1, r7, #0\n\t"
        "	cmp r7, #0\n\t"
        "	bge _081A9E58\n\t"
        "	adds r1, r7, #3\n\t"
        "_081A9E58:\n\t"
        "	asrs r1, r1, #2\n\t"
        "	ldr r4, [r6, #4]\n\t"
        "	adds r0, r1, #0\n\t"
        "	muls r0, r4, r0\n\t"
        "	adds r0, #7\n\t"
        "	muls r2, r0, r2\n\t"
        "	lsls r1, r1, #2\n\t"
        "	subs r1, r7, r1\n\t"
        "	ldr r3, [r6]\n\t"
        "	adds r0, r1, #0\n\t"
        "	muls r0, r3, r0\n\t"
        "	adds r0, #7\n\t"
        "	adds r2, r2, r0\n\t"
        "	lsls r2, r2, #1\n\t"
        "	add sb, r2\n\t"
        "	movs r1, #0\n\t"
        "	mov r8, r1\n\t"
        "	adds r2, r7, #1\n\t"
        "	str r2, [sp, #0x10]\n\t"
        "	cmp r8, r4\n\t"
        "	bge _081A9F2E\n\t"
        "_081A9E82:\n\t"
        "	movs r0, #0\n\t"
        "	mov ip, r0\n\t"
        "	mov r1, r8\n\t"
        "	adds r1, #1\n\t"
        "	str r1, [sp, #0x14]\n\t"
        "	cmp ip, r3\n\t"
        "	bge _081A9F1A\n\t"
        "	ldr r2, _081A9EFC\n\t"
        "	str r2, [sp, #0x18]\n\t"
        "	mov r4, sb\n\t"
        "	mov r5, sl\n\t"
        "_081A9E98:\n\t"
        "	ldrh r1, [r5]\n\t"
        "	ldr r0, _081A9F00\n\t"
        "	ands r0, r1\n\t"
        "	ldr r2, _081A9F04\n\t"
        "	cmp r0, r2\n\t"
        "	bne _081A9F0C\n\t"
        "	mov r0, sp\n\t"
        "	ldrb r0, [r0, #1]\n\t"
        "	cmp r7, r0\n\t"
        "	beq _081A9F0C\n\t"
        "	mov r0, sp\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r7, r0\n\t"
        "	bne _081A9EDC\n\t"
        "	ldr r1, [sp, #8]\n\t"
        "	cmp r1, #0\n\t"
        "	bne _081A9EDC\n\t"
        "	ldr r2, [sp, #0x18]\n\t"
        "	ldr r3, [r2]\n\t"
        "	adds r2, r7, #0\n\t"
        "	cmp r7, #0\n\t"
        "	bge _081A9EC6\n\t"
        "	adds r2, r7, #3\n\t"
        "_081A9EC6:\n\t"
        "	asrs r2, r2, #2\n\t"
        "	lsls r1, r2, #2\n\t"
        "	subs r1, r7, r1\n\t"
        "	ldr r0, [r6]\n\t"
        "	muls r0, r1, r0\n\t"
        "	add r0, ip\n\t"
        "	strh r0, [r3]\n\t"
        "	ldr r0, [r6, #4]\n\t"
        "	muls r0, r2, r0\n\t"
        "	add r0, r8\n\t"
        "	strh r0, [r3, #2]\n\t"
        "_081A9EDC:\n\t"
        "	ldrh r0, [r5]\n\t"
        "	movs r1, #0xfc\n\t"
        "	lsls r1, r1, #8\n\t"
        "	ands r1, r0\n\t"
        "	ldr r2, _081A9F08\n\t"
        "	adds r0, r2, #0\n\t"
        "	orrs r1, r0\n\t"
        "	strh r1, [r4]\n\t"
        "	ldr r3, [r6]\n\t"
        "	b _081A9F0E\n\t"
        "	.align 2, 0\n\t"
        "_081A9EF0: .4byte 0x169\n\t"
        "_081A9EF4: .4byte gMapLayouts\n\t"
        "_081A9EF8: .4byte gBackupMapLayout\n\t"
        "_081A9EFC: .4byte gSaveBlock1Ptr\n\t"
        "_081A9F00: .4byte 0x000003FF\n\t"
        "_081A9F04: .4byte 0x0000028E\n\t"
        "_081A9F08: .4byte 0x0000028D\n\t"
        "_081A9F0C:\n\t"
        "	strh r1, [r4]\n\t"
        "_081A9F0E:\n\t"
        "	adds r4, #2\n\t"
        "	adds r5, #2\n\t"
        "	movs r0, #1\n\t"
        "	add ip, r0\n\t"
        "	cmp ip, r3\n\t"
        "	blt _081A9E98\n\t"
        "_081A9F1A:\n\t"
        "	lsls r0, r3, #3\n\t"
        "	adds r0, #0x1e\n\t"
        "	add sb, r0\n\t"
        "	lsls r0, r3, #1\n\t"
        "	add sl, r0\n\t"
        "	ldr r1, [sp, #0x14]\n\t"
        "	mov r8, r1\n\t"
        "	ldr r0, [r6, #4]\n\t"
        "	cmp r8, r0\n\t"
        "	blt _081A9E82\n\t"
        "_081A9F2E:\n\t"
        "	ldr r7, [sp, #0x10]\n\t"
        "	cmp r7, #0xf\n\t"
        "	bgt _081A9F36\n\t"
        "	b _081A9E1E\n\t"
        "_081A9F36:\n\t"
        "	bl RunOnLoadMapScript\n\t"
        "	ldr r0, [sp, #0xc]\n\t"
        "	bl Free\n\t"
        "	add sp, #0x1c\n\t"
        "	pop {r3, r4, r5}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	mov sl, r5\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void LoadBattlePyramidEventObjectTemplates(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, r8\n\t"
        "	push {r7}\n\t"
        "	sub sp, #8\n\t"
        "	movs r5, #0\n\t"
        "	mov r6, sp\n\t"
        "	adds r6, #1\n\t"
        "	add r0, sp, #4\n\t"
        "	mov r8, r0\n\t"
        "	ldr r4, _081A9FB4\n\t"
        "	ldr r3, _081A9FB8\n\t"
        "	ldr r0, _081A9FBC\n\t"
        "	adds r2, r0, #0\n\t"
        "_081A9F6A:\n\t"
        "	ldr r0, [r4]\n\t"
        "	lsls r1, r5, #1\n\t"
        "	adds r0, r0, r3\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r1, [r0]\n\t"
        "	orrs r1, r2\n\t"
        "	strh r1, [r0]\n\t"
        "	adds r5, #1\n\t"
        "	cmp r5, #7\n\t"
        "	ble _081A9F6A\n\t"
        "	bl GetPyramidFloorTemplateId\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r7, r0, #0x18\n\t"
        "	mov r0, sp\n\t"
        "	adds r1, r6, #0\n\t"
        "	bl GetPyramidEntranceAndExitSquareIds\n\t"
        "	movs r0, #0\n\t"
        "	str r0, [sp, #4]\n\t"
        "	ldr r0, _081A9FC0\n\t"
        "	ldr r1, [r0]\n\t"
        "	movs r0, #0xc7\n\t"
        "	lsls r0, r0, #4\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldr r2, _081A9FC4\n\t"
        "	mov r0, r8\n\t"
        "	bl CpuSet\n\t"
        "	movs r5, #0\n\t"
        "_081A9FA6:\n\t"
        "	cmp r5, #0\n\t"
        "	bne _081A9FCC\n\t"
        "	ldr r1, _081A9FC8\n\t"
        "	lsls r0, r7, #4\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r0, [r0, #3]\n\t"
        "	b _081A9FD4\n\t"
        "	.align 2, 0\n\t"
        "_081A9FB4: .4byte gSaveBlock2Ptr\n\t"
        "_081A9FB8: .4byte 0x00000CB4\n\t"
        "_081A9FBC: .4byte 0x0000FFFF\n\t"
        "_081A9FC0: .4byte gSaveBlock1Ptr\n\t"
        "_081A9FC4: .4byte 0x05000180\n\t"
        "_081A9FC8: .4byte sPyramidFloorTemplates\n\t"
        "_081A9FCC:\n\t"
        "	ldr r1, _081A9FE4\n\t"
        "	lsls r0, r7, #4\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r0, [r0, #2]\n\t"
        "_081A9FD4:\n\t"
        "	cmp r0, #4\n\t"
        "	bhi _081AA05C\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _081A9FE8\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	mov pc, r0\n\t"
        "	.align 2, 0\n\t"
        "_081A9FE4: .4byte sPyramidFloorTemplates\n\t"
        "_081A9FE8: .4byte _081A9FEC\n\t"
        "_081A9FEC:\n\t"
        "	.4byte _081AA000\n\t"
        "	.4byte _081AA00A\n\t"
        "	.4byte _081AA01A\n\t"
        "	.4byte _081AA028\n\t"
        "	.4byte _081AA044\n\t"
        "_081AA000:\n\t"
        "	lsls r0, r5, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	bl SetPyramidObjectPositionsUniformly\n\t"
        "	b _081AA05C\n\t"
        "_081AA00A:\n\t"
        "	lsls r0, r5, #0x18\n\t"
        "	lsrs r4, r0, #0x18\n\t"
        "	mov r0, sp\n\t"
        "	ldrb r1, [r0]\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl SetPyramidObjectPositionsInAndNearSquare\n\t"
        "	b _081AA036\n\t"
        "_081AA01A:\n\t"
        "	lsls r0, r5, #0x18\n\t"
        "	lsrs r4, r0, #0x18\n\t"
        "	ldrb r1, [r6]\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl SetPyramidObjectPositionsInAndNearSquare\n\t"
        "	b _081AA036\n\t"
        "_081AA028:\n\t"
        "	lsls r0, r5, #0x18\n\t"
        "	lsrs r4, r0, #0x18\n\t"
        "	mov r0, sp\n\t"
        "	ldrb r1, [r0]\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl SetPyramidObjectPositionsNearSquare\n\t"
        "_081AA036:\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081AA05C\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl SetPyramidObjectPositionsUniformly\n\t"
        "	b _081AA05C\n\t"
        "_081AA044:\n\t"
        "	lsls r0, r5, #0x18\n\t"
        "	lsrs r4, r0, #0x18\n\t"
        "	ldrb r1, [r6]\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl SetPyramidObjectPositionsNearSquare\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081AA05C\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl SetPyramidObjectPositionsUniformly\n\t"
        "_081AA05C:\n\t"
        "	adds r5, #1\n\t"
        "	cmp r5, #1\n\t"
        "	ble _081A9FA6\n\t"
        "	add sp, #8\n\t"
        "	pop {r3}\n\t"
        "	mov r8, r3\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void LoadBattlePyramidFloorEventObjectScripts(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	ldr r0, _081AA094\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r5, _081AA098\n\t"
        "	ldr r4, _081AA09C\n\t"
        "	movs r2, #0xc8\n\t"
        "	lsls r2, r2, #4\n\t"
        "	adds r1, r0, r2\n\t"
        "	movs r3, #0xc7\n\t"
        "	lsls r3, r3, #4\n\t"
        "	adds r2, r0, r3\n\t"
        "	movs r3, #0x3f\n\t"
        "_081AA088:\n\t"
        "	ldrb r0, [r2, #1]\n\t"
        "	cmp r0, #0x3b\n\t"
        "	beq _081AA0A0\n\t"
        "	str r5, [r1]\n\t"
        "	b _081AA0A2\n\t"
        "	.align 2, 0\n\t"
        "_081AA094: .4byte gSaveBlock1Ptr\n\t"
        "_081AA098: .4byte 0x0822D718\n\t"
        "_081AA09C: .4byte 0x0822D733\n\t"
        "_081AA0A0:\n\t"
        "	str r4, [r1]\n\t"
        "_081AA0A2:\n\t"
        "	adds r1, #0x18\n\t"
        "	adds r2, #0x18\n\t"
        "	subs r3, #1\n\t"
        "	cmp r3, #0\n\t"
        "	bge _081AA088\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void GetPyramidEntranceAndExitSquareIds(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	adds r4, r0, #0\n\t"
        "	adds r6, r1, #0\n\t"
        "	ldr r5, _081AA104\n\t"
        "	ldr r1, [r5]\n\t"
        "	ldr r2, _081AA108\n\t"
        "	adds r0, r1, r2\n\t"
        "	ldrh r2, [r0]\n\t"
        "	movs r3, #0xf\n\t"
        "	ands r2, r3\n\t"
        "	strb r2, [r4]\n\t"
        "	ldr r7, _081AA10C\n\t"
        "	adds r1, r1, r7\n\t"
        "	ldrh r0, [r1]\n\t"
        "	ands r0, r3\n\t"
        "	strb r0, [r6]\n\t"
        "	cmp r2, r0\n\t"
        "	bne _081AA0FE\n\t"
        "	ldr r1, [r5]\n\t"
        "	ldr r2, _081AA108\n\t"
        "	adds r0, r1, r2\n\t"
        "	ldrh r2, [r0]\n\t"
        "	adds r3, r2, #1\n\t"
        "	adds r0, r3, #0\n\t"
        "	asrs r0, r0, #4\n\t"
        "	lsls r0, r0, #4\n\t"
        "	subs r0, r3, r0\n\t"
        "	strb r0, [r4]\n\t"
        "	adds r0, r1, r7\n\t"
        "	ldrh r1, [r0]\n\t"
        "	adds r2, r1, #0\n\t"
        "	adds r2, #0xf\n\t"
        "	adds r0, r2, #0\n\t"
        "	asrs r0, r0, #4\n\t"
        "	lsls r0, r0, #4\n\t"
        "	subs r0, r2, r0\n\t"
        "	strb r0, [r6]\n\t"
        "_081AA0FE:\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081AA104: .4byte gSaveBlock2Ptr\n\t"
        "_081AA108: .4byte 0x00000E28\n\t"
        "_081AA10C: .4byte 0x00000E22\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void SetPyramidObjectPositionsUniformly(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sl\n\t"
        "	mov r6, sb\n\t"
        "	mov r5, r8\n\t"
        "	push {r5, r6, r7}\n\t"
        "	sub sp, #0xc\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	str r0, [sp]\n\t"
        "	movs r5, #0\n\t"
        "	bl GetPyramidFloorTemplateId\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r6, r0, #0x18\n\t"
        "	movs r0, #0x10\n\t"
        "	bl AllocZeroed\n\t"
        "	str r0, [sp, #8]\n\t"
        "	bl GetPyramidFloorLayoutOffsets\n\t"
        "	ldr r0, _081AA15C\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _081AA160\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r4, [r0]\n\t"
        "	movs r0, #0xf\n\t"
        "	ands r4, r0\n\t"
        "	ldr r0, [sp]\n\t"
        "	cmp r0, #0\n\t"
        "	bne _081AA168\n\t"
        "	ldr r1, _081AA164\n\t"
        "	lsls r0, r6, #4\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r0, [r0, #1]\n\t"
        "	mov sl, r0\n\t"
        "	movs r1, #0\n\t"
        "	str r1, [sp, #4]\n\t"
        "	b _081AA176\n\t"
        "	.align 2, 0\n\t"
        "_081AA15C: .4byte gSaveBlock2Ptr\n\t"
        "_081AA160: .4byte 0x00000E26\n\t"
        "_081AA164: .4byte sPyramidFloorTemplates\n\t"
        "_081AA168:\n\t"
        "	ldr r1, _081AA188\n\t"
        "	lsls r0, r6, #4\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r1, [r0]\n\t"
        "	mov sl, r1\n\t"
        "	ldrb r0, [r0, #1]\n\t"
        "	str r0, [sp, #4]\n\t"
        "_081AA176:\n\t"
        "	movs r0, #0\n\t"
        "	mov r8, r0\n\t"
        "	cmp r8, sl\n\t"
        "	bge _081AA238\n\t"
        "_081AA17E:\n\t"
        "	movs r1, #1\n\t"
        "	add r1, r8\n\t"
        "	mov sb, r1\n\t"
        "	b _081AA1A6\n\t"
        "	.align 2, 0\n\t"
        "_081AA188: .4byte sPyramidFloorTemplates\n\t"
        "_081AA18C:\n\t"
        "	lsls r2, r4, #0x18\n\t"
        "	lsrs r2, r2, #0x18\n\t"
        "	ldr r3, [sp, #4]\n\t"
        "	add r3, r8\n\t"
        "	lsls r3, r3, #0x18\n\t"
        "	lsrs r3, r3, #0x18\n\t"
        "	ldr r0, [sp]\n\t"
        "	ldr r1, [sp, #8]\n\t"
        "	bl TrySetPyramidEventObjectPositionInSquare\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081AA22E\n\t"
        "_081AA1A6:\n\t"
        "	ldr r0, _081AA1D0\n\t"
        "	mov ip, r0\n\t"
        "	ldr r6, _081AA1D4\n\t"
        "	ldr r7, _081AA1D8\n\t"
        "	movs r3, #2\n\t"
        "	lsls r0, r4, #2\n\t"
        "	mov r1, ip\n\t"
        "	adds r2, r0, r1\n\t"
        "_081AA1B6:\n\t"
        "	movs r0, #1\n\t"
        "	ands r0, r5\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081AA1DC\n\t"
        "	ldr r0, [r6]\n\t"
        "	adds r0, r0, r7\n\t"
        "	ldrh r1, [r0]\n\t"
        "	ldr r0, [r2]\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	bne _081AA1EC\n\t"
        "	b _081AA1EA\n\t"
        "	.align 2, 0\n\t"
        "_081AA1D0: .4byte gBitTable\n\t"
        "_081AA1D4: .4byte gSaveBlock2Ptr\n\t"
        "_081AA1D8: .4byte 0x00000E28\n\t"
        "_081AA1DC:\n\t"
        "	ldr r0, [r6]\n\t"
        "	adds r0, r0, r7\n\t"
        "	ldrh r1, [r0]\n\t"
        "	ldr r0, [r2]\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081AA1EC\n\t"
        "_081AA1EA:\n\t"
        "	orrs r5, r3\n\t"
        "_081AA1EC:\n\t"
        "	adds r2, #4\n\t"
        "	adds r4, #1\n\t"
        "	cmp r4, #0xf\n\t"
        "	ble _081AA1F8\n\t"
        "	mov r2, ip\n\t"
        "	movs r4, #0\n\t"
        "_081AA1F8:\n\t"
        "	ldr r0, [r6]\n\t"
        "	ldr r1, _081AA218\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r1, [r0]\n\t"
        "	movs r0, #0xf\n\t"
        "	ands r1, r0\n\t"
        "	cmp r4, r1\n\t"
        "	bne _081AA21E\n\t"
        "	movs r1, #1\n\t"
        "	adds r0, r5, #0\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081AA21C\n\t"
        "	movs r0, #6\n\t"
        "	orrs r5, r0\n\t"
        "	b _081AA21E\n\t"
        "	.align 2, 0\n\t"
        "_081AA218: .4byte 0x00000E26\n\t"
        "_081AA21C:\n\t"
        "	orrs r5, r1\n\t"
        "_081AA21E:\n\t"
        "	adds r0, r5, #0\n\t"
        "	ands r0, r3\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081AA1B6\n\t"
        "	movs r0, #4\n\t"
        "	ands r0, r5\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081AA18C\n\t"
        "_081AA22E:\n\t"
        "	movs r0, #1\n\t"
        "	ands r5, r0\n\t"
        "	mov r8, sb\n\t"
        "	cmp r8, sl\n\t"
        "	blt _081AA17E\n\t"
        "_081AA238:\n\t"
        "	ldr r0, [sp, #8]\n\t"
        "	bl Free\n\t"
        "	add sp, #0xc\n\t"
        "	pop {r3, r4, r5}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	mov sl, r5\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void SetPyramidObjectPositionsInAndNearSquare(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sl\n\t"
        "	mov r6, sb\n\t"
        "	mov r5, r8\n\t"
        "	push {r5, r6, r7}\n\t"
        "	sub sp, #0x20\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	str r0, [sp]\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	lsrs r1, r1, #0x18\n\t"
        "	str r1, [sp, #4]\n\t"
        "	movs r6, #0\n\t"
        "	movs r7, #0\n\t"
        "	movs r0, #0\n\t"
        "	str r0, [sp, #0xc]\n\t"
        "	bl GetPyramidFloorTemplateId\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r4, r0, #0x18\n\t"
        "	movs r0, #0x10\n\t"
        "	bl AllocZeroed\n\t"
        "	str r0, [sp, #0x14]\n\t"
        "	bl GetPyramidFloorLayoutOffsets\n\t"
        "	ldr r1, [sp]\n\t"
        "	cmp r1, #0\n\t"
        "	bne _081AA29C\n\t"
        "	ldr r1, _081AA298\n\t"
        "	lsls r0, r4, #4\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r0, [r0, #1]\n\t"
        "	str r0, [sp, #0x10]\n\t"
        "	movs r0, #0\n\t"
        "	b _081AA2A8\n\t"
        "	.align 2, 0\n\t"
        "_081AA298: .4byte sPyramidFloorTemplates\n\t"
        "_081AA29C:\n\t"
        "	ldr r1, _081AA2DC\n\t"
        "	lsls r0, r4, #4\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r2, [r0]\n\t"
        "	str r2, [sp, #0x10]\n\t"
        "	ldrb r0, [r0, #1]\n\t"
        "_081AA2A8:\n\t"
        "	movs r3, #0\n\t"
        "	str r3, [sp, #8]\n\t"
        "	ldr r1, [sp, #0x10]\n\t"
        "	asrs r1, r1, #0x1f\n\t"
        "	str r1, [sp, #0x18]\n\t"
        "	ldr r2, [sp, #0x10]\n\t"
        "	cmp r3, r2\n\t"
        "	bge _081AA39A\n\t"
        "	str r0, [sp, #0x1c]\n\t"
        "	adds r3, r0, #0\n\t"
        "	lsls r3, r3, #0x18\n\t"
        "	mov sb, r3\n\t"
        "_081AA2C0:\n\t"
        "	cmp r7, #0\n\t"
        "	bne _081AA2E6\n\t"
        "	mov r0, sb\n\t"
        "	lsrs r3, r0, #0x18\n\t"
        "	ldr r0, [sp]\n\t"
        "	ldr r1, [sp, #0x14]\n\t"
        "	ldr r2, [sp, #4]\n\t"
        "	bl TrySetPyramidEventObjectPositionInSquare\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081AA2E0\n\t"
        "	movs r7, #1\n\t"
        "	b _081AA2E6\n\t"
        "	.align 2, 0\n\t"
        "_081AA2DC: .4byte sPyramidFloorTemplates\n\t"
        "_081AA2E0:\n\t"
        "	ldr r1, [sp, #0xc]\n\t"
        "	adds r1, #1\n\t"
        "	str r1, [sp, #0xc]\n\t"
        "_081AA2E6:\n\t"
        "	movs r0, #1\n\t"
        "	ands r0, r7\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081AA378\n\t"
        "	ldr r2, _081AA31C\n\t"
        "	mov r8, r2\n\t"
        "	ldr r3, [sp, #4]\n\t"
        "	lsls r4, r3, #2\n\t"
        "	adds r0, r6, r4\n\t"
        "	add r0, r8\n\t"
        "	ldrb r2, [r0]\n\t"
        "	mov r0, sb\n\t"
        "	lsrs r3, r0, #0x18\n\t"
        "	ldr r0, [sp]\n\t"
        "	ldr r1, [sp, #0x14]\n\t"
        "	bl TrySetPyramidEventObjectPositionInSquare\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	ldr r1, [sp, #0x1c]\n\t"
        "	mov sl, r1\n\t"
        "	adds r5, r4, #0\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081AA360\n\t"
        "	ldr r4, [sp, #0xc]\n\t"
        "	adds r4, #1\n\t"
        "	b _081AA33A\n\t"
        "	.align 2, 0\n\t"
        "_081AA31C: .4byte sBorderedSquareIds\n\t"
        "_081AA320:\n\t"
        "	adds r0, r6, r5\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrb r2, [r0]\n\t"
        "	mov r0, sl\n\t"
        "	lsls r3, r0, #0x18\n\t"
        "	lsrs r3, r3, #0x18\n\t"
        "	ldr r0, [sp]\n\t"
        "	ldr r1, [sp, #0x14]\n\t"
        "	bl TrySetPyramidEventObjectPositionInSquare\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081AA358\n\t"
        "_081AA33A:\n\t"
        "	adds r6, #1\n\t"
        "	ldr r0, _081AA35C\n\t"
        "	adds r1, r6, r5\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrb r1, [r1]\n\t"
        "	adds r2, r0, #0\n\t"
        "	cmp r1, #0xff\n\t"
        "	beq _081AA34E\n\t"
        "	cmp r6, #3\n\t"
        "	ble _081AA350\n\t"
        "_081AA34E:\n\t"
        "	movs r6, #0\n\t"
        "_081AA350:\n\t"
        "	adds r7, #2\n\t"
        "	asrs r0, r7, #1\n\t"
        "	cmp r0, #4\n\t"
        "	bne _081AA320\n\t"
        "_081AA358:\n\t"
        "	str r4, [sp, #0xc]\n\t"
        "	b _081AA378\n\t"
        "	.align 2, 0\n\t"
        "_081AA35C: .4byte sBorderedSquareIds\n\t"
        "_081AA360:\n\t"
        "	adds r6, #1\n\t"
        "	adds r0, r6, r4\n\t"
        "	add r0, r8\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, #0xff\n\t"
        "	beq _081AA370\n\t"
        "	cmp r6, #3\n\t"
        "	ble _081AA372\n\t"
        "_081AA370:\n\t"
        "	movs r6, #0\n\t"
        "_081AA372:\n\t"
        "	ldr r1, [sp, #0xc]\n\t"
        "	adds r1, #1\n\t"
        "	str r1, [sp, #0xc]\n\t"
        "_081AA378:\n\t"
        "	asrs r0, r7, #1\n\t"
        "	cmp r0, #4\n\t"
        "	beq _081AA39A\n\t"
        "	movs r0, #1\n\t"
        "	ands r7, r0\n\t"
        "	ldr r2, [sp, #0x1c]\n\t"
        "	adds r2, #1\n\t"
        "	str r2, [sp, #0x1c]\n\t"
        "	movs r3, #0x80\n\t"
        "	lsls r3, r3, #0x11\n\t"
        "	add sb, r3\n\t"
        "	ldr r0, [sp, #8]\n\t"
        "	adds r0, #1\n\t"
        "	str r0, [sp, #8]\n\t"
        "	ldr r1, [sp, #0x10]\n\t"
        "	cmp r0, r1\n\t"
        "	blt _081AA2C0\n\t"
        "_081AA39A:\n\t"
        "	movs r1, #0\n\t"
        "	ldr r2, [sp, #0x10]\n\t"
        "	ldr r3, [sp, #0x18]\n\t"
        "	subs r0, r2, r3\n\t"
        "	asrs r0, r0, #1\n\t"
        "	ldr r2, [sp, #0xc]\n\t"
        "	cmp r0, r2\n\t"
        "	ble _081AA3AC\n\t"
        "	movs r1, #1\n\t"
        "_081AA3AC:\n\t"
        "	adds r0, r1, #0\n\t"
        "	add sp, #0x20\n\t"
        "	pop {r3, r4, r5}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	mov sl, r5\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void SetPyramidObjectPositionsNearSquare(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sl\n\t"
        "	mov r6, sb\n\t"
        "	mov r5, r8\n\t"
        "	push {r5, r6, r7}\n\t"
        "	sub sp, #0x10\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	str r0, [sp]\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	lsrs r6, r1, #0x18\n\t"
        "	movs r4, #0\n\t"
        "	movs r7, #0\n\t"
        "	movs r0, #0\n\t"
        "	mov r8, r0\n\t"
        "	bl GetPyramidFloorTemplateId\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r5, r0, #0x18\n\t"
        "	movs r0, #0x10\n\t"
        "	bl AllocZeroed\n\t"
        "	str r0, [sp, #8]\n\t"
        "	bl GetPyramidFloorLayoutOffsets\n\t"
        "	ldr r1, [sp]\n\t"
        "	cmp r1, #0\n\t"
        "	bne _081AA40C\n\t"
        "	ldr r1, _081AA408\n\t"
        "	lsls r0, r5, #4\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r0, [r0, #1]\n\t"
        "	mov sl, r0\n\t"
        "	movs r0, #0\n\t"
        "	b _081AA418\n\t"
        "	.align 2, 0\n\t"
        "_081AA408: .4byte sPyramidFloorTemplates\n\t"
        "_081AA40C:\n\t"
        "	ldr r1, _081AA448\n\t"
        "	lsls r0, r5, #4\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r2, [r0]\n\t"
        "	mov sl, r2\n\t"
        "	ldrb r0, [r0, #1]\n\t"
        "_081AA418:\n\t"
        "	movs r3, #0\n\t"
        "	str r3, [sp, #4]\n\t"
        "	mov r1, sl\n\t"
        "	asrs r1, r1, #0x1f\n\t"
        "	str r1, [sp, #0xc]\n\t"
        "	cmp r3, sl\n\t"
        "	bge _081AA4B6\n\t"
        "	ldr r2, _081AA44C\n\t"
        "	mov sb, r2\n\t"
        "	lsls r5, r6, #2\n\t"
        "	lsls r6, r0, #0x18\n\t"
        "_081AA42E:\n\t"
        "	adds r0, r4, r5\n\t"
        "	add r0, sb\n\t"
        "	ldrb r2, [r0]\n\t"
        "	lsrs r3, r6, #0x18\n\t"
        "	ldr r0, [sp]\n\t"
        "	ldr r1, [sp, #8]\n\t"
        "	bl TrySetPyramidEventObjectPositionInSquare\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081AA48C\n\t"
        "	adds r7, #1\n\t"
        "	b _081AA466\n\t"
        "	.align 2, 0\n\t"
        "_081AA448: .4byte sPyramidFloorTemplates\n\t"
        "_081AA44C: .4byte sBorderedSquareIds\n\t"
        "_081AA450:\n\t"
        "	adds r0, r4, r5\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r2, [r0]\n\t"
        "	lsrs r3, r6, #0x18\n\t"
        "	ldr r0, [sp]\n\t"
        "	ldr r1, [sp, #8]\n\t"
        "	bl TrySetPyramidEventObjectPositionInSquare\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081AA4A0\n\t"
        "_081AA466:\n\t"
        "	adds r4, #1\n\t"
        "	adds r0, r4, r5\n\t"
        "	add r0, sb\n\t"
        "	ldrb r0, [r0]\n\t"
        "	ldr r1, _081AA488\n\t"
        "	cmp r0, #0xff\n\t"
        "	beq _081AA478\n\t"
        "	cmp r4, #3\n\t"
        "	ble _081AA47A\n\t"
        "_081AA478:\n\t"
        "	movs r4, #0\n\t"
        "_081AA47A:\n\t"
        "	movs r3, #1\n\t"
        "	add r8, r3\n\t"
        "	mov r0, r8\n\t"
        "	cmp r0, #4\n\t"
        "	bne _081AA450\n\t"
        "	b _081AA4A0\n\t"
        "	.align 2, 0\n\t"
        "_081AA488: .4byte sBorderedSquareIds\n\t"
        "_081AA48C:\n\t"
        "	adds r4, #1\n\t"
        "	adds r0, r4, r5\n\t"
        "	add r0, sb\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, #0xff\n\t"
        "	beq _081AA49C\n\t"
        "	cmp r4, #3\n\t"
        "	ble _081AA49E\n\t"
        "_081AA49C:\n\t"
        "	movs r4, #0\n\t"
        "_081AA49E:\n\t"
        "	adds r7, #1\n\t"
        "_081AA4A0:\n\t"
        "	mov r1, r8\n\t"
        "	cmp r1, #4\n\t"
        "	beq _081AA4B6\n\t"
        "	movs r2, #0x80\n\t"
        "	lsls r2, r2, #0x11\n\t"
        "	adds r6, r6, r2\n\t"
        "	ldr r3, [sp, #4]\n\t"
        "	adds r3, #1\n\t"
        "	str r3, [sp, #4]\n\t"
        "	cmp r3, sl\n\t"
        "	blt _081AA42E\n\t"
        "_081AA4B6:\n\t"
        "	movs r1, #0\n\t"
        "	mov r2, sl\n\t"
        "	ldr r3, [sp, #0xc]\n\t"
        "	subs r0, r2, r3\n\t"
        "	asrs r0, r0, #1\n\t"
        "	cmp r0, r7\n\t"
        "	ble _081AA4C6\n\t"
        "	movs r1, #1\n\t"
        "_081AA4C6:\n\t"
        "	adds r0, r1, #0\n\t"
        "	add sp, #0x10\n\t"
        "	pop {r3, r4, r5}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	mov sl, r5\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void TrySetPyramidEventObjectPositionInSquare(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sl\n\t"
        "	mov r6, sb\n\t"
        "	mov r5, r8\n\t"
        "	push {r5, r6, r7}\n\t"
        "	sub sp, #8\n\t"
        "	mov sl, r1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	mov sb, r0\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	lsrs r2, r2, #0x18\n\t"
        "	mov r8, r2\n\t"
        "	lsls r3, r3, #0x18\n\t"
        "	lsrs r7, r3, #0x18\n\t"
        "	ldr r0, _081AA53C\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _081AA540\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r1, [r0]\n\t"
        "	movs r0, #1\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081AA548\n\t"
        "	movs r6, #7\n\t"
        "_081AA50A:\n\t"
        "	movs r4, #7\n\t"
        "	lsls r5, r6, #0x18\n\t"
        "_081AA50E:\n\t"
        "	lsls r1, r4, #0x18\n\t"
        "	lsrs r1, r1, #0x18\n\t"
        "	mov r0, r8\n\t"
        "	str r0, [sp]\n\t"
        "	str r7, [sp, #4]\n\t"
        "	mov r0, sb\n\t"
        "	lsrs r2, r5, #0x18\n\t"
        "	mov r3, sl\n\t"
        "	bl TrySetPyramidEventObjectPositionAtCoords\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081AA544\n\t"
        "	subs r4, #1\n\t"
        "	cmp r4, #0\n\t"
        "	bge _081AA50E\n\t"
        "	subs r6, #1\n\t"
        "	movs r1, #1\n\t"
        "	rsbs r1, r1, #0\n\t"
        "	cmp r6, r1\n\t"
        "	bgt _081AA50A\n\t"
        "	b _081AA574\n\t"
        "	.align 2, 0\n\t"
        "_081AA53C: .4byte gSaveBlock2Ptr\n\t"
        "_081AA540: .4byte 0x00000E22\n\t"
        "_081AA544:\n\t"
        "	movs r0, #0\n\t"
        "	b _081AA576\n\t"
        "_081AA548:\n\t"
        "	movs r6, #0\n\t"
        "_081AA54A:\n\t"
        "	movs r4, #0\n\t"
        "	lsls r5, r6, #0x18\n\t"
        "_081AA54E:\n\t"
        "	lsls r1, r4, #0x18\n\t"
        "	lsrs r1, r1, #0x18\n\t"
        "	mov r0, r8\n\t"
        "	str r0, [sp]\n\t"
        "	str r7, [sp, #4]\n\t"
        "	mov r0, sb\n\t"
        "	lsrs r2, r5, #0x18\n\t"
        "	mov r3, sl\n\t"
        "	bl TrySetPyramidEventObjectPositionAtCoords\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081AA544\n\t"
        "	adds r4, #1\n\t"
        "	cmp r4, #7\n\t"
        "	ble _081AA54E\n\t"
        "	adds r6, #1\n\t"
        "	cmp r6, #7\n\t"
        "	ble _081AA54A\n\t"
        "_081AA574:\n\t"
        "	movs r0, #1\n\t"
        "_081AA576:\n\t"
        "	add sp, #8\n\t"
        "	pop {r3, r4, r5}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	mov sl, r5\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void TrySetPyramidEventObjectPositionAtCoords(void)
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
        "	str r0, [sp]\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	lsrs r1, r1, #0x18\n\t"
        "	str r1, [sp, #4]\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	lsrs r2, r2, #0x18\n\t"
        "	mov r8, r2\n\t"
        "	lsls r4, r4, #0x18\n\t"
        "	lsrs r4, r4, #0x18\n\t"
        "	mov sl, r4\n\t"
        "	lsls r5, r5, #0x18\n\t"
        "	lsrs r6, r5, #0x18\n\t"
        "	ldr r0, _081AA6BC\n\t"
        "	ldr r0, [r0]\n\t"
        "	movs r1, #0xc7\n\t"
        "	lsls r1, r1, #4\n\t"
        "	adds r1, r0, r1\n\t"
        "	str r1, [sp, #8]\n\t"
        "	add r3, sl\n\t"
        "	ldrb r1, [r3]\n\t"
        "	adds r1, #0x2c\n\t"
        "	movs r0, #0x19\n\t"
        "	bl Overworld_GetMapHeaderByGroupAndId\n\t"
        "	adds r5, r0, #0\n\t"
        "	movs r7, #0\n\t"
        "	ldr r1, [r5, #4]\n\t"
        "	ldrb r2, [r1]\n\t"
        "	cmp r7, r2\n\t"
        "	bge _081AA6D2\n\t"
        "	movs r0, #3\n\t"
        "	ands r0, r4\n\t"
        "	lsls r0, r0, #3\n\t"
        "	str r0, [sp, #0xc]\n\t"
        "_081AA5E0:\n\t"
        "	ldr r1, [r1, #4]\n\t"
        "	lsls r2, r7, #1\n\t"
        "	adds r0, r2, r7\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r3, r0, r1\n\t"
        "	movs r4, #4\n\t"
        "	ldrsh r0, [r3, r4]\n\t"
        "	ldr r1, [r5, #4]\n\t"
        "	mov ip, r1\n\t"
        "	mov sb, r2\n\t"
        "	ldr r2, [sp, #4]\n\t"
        "	cmp r0, r2\n\t"
        "	bne _081AA6C8\n\t"
        "	movs r4, #6\n\t"
        "	ldrsh r0, [r3, r4]\n\t"
        "	cmp r0, r8\n\t"
        "	bne _081AA6C8\n\t"
        "	ldr r0, [sp]\n\t"
        "	cmp r0, #0\n\t"
        "	bne _081AA60E\n\t"
        "	ldrb r0, [r3, #1]\n\t"
        "	cmp r0, #0x3b\n\t"
        "	bne _081AA61A\n\t"
        "_081AA60E:\n\t"
        "	ldr r1, [sp]\n\t"
        "	cmp r1, #1\n\t"
        "	bne _081AA6C8\n\t"
        "	ldrb r0, [r3, #1]\n\t"
        "	cmp r0, #0x3b\n\t"
        "	bne _081AA6C8\n\t"
        "_081AA61A:\n\t"
        "	movs r3, #0\n\t"
        "	ldr r2, [r5, #4]\n\t"
        "	mov ip, r2\n\t"
        "	cmp r3, r6\n\t"
        "	bge _081AA654\n\t"
        "	ldr r4, [sp, #4]\n\t"
        "	ldr r0, [sp, #0xc]\n\t"
        "	adds r4, r4, r0\n\t"
        "	str r4, [sp, #0x10]\n\t"
        "	mov r1, sl\n\t"
        "	lsrs r0, r1, #2\n\t"
        "	lsls r0, r0, #3\n\t"
        "	mov r2, r8\n\t"
        "	adds r1, r2, r0\n\t"
        "	ldr r2, [sp, #8]\n\t"
        "	adds r2, #4\n\t"
        "_081AA63A:\n\t"
        "	movs r4, #0\n\t"
        "	ldrsh r0, [r2, r4]\n\t"
        "	ldr r4, [sp, #0x10]\n\t"
        "	cmp r0, r4\n\t"
        "	bne _081AA64C\n\t"
        "	movs r4, #2\n\t"
        "	ldrsh r0, [r2, r4]\n\t"
        "	cmp r0, r1\n\t"
        "	beq _081AA654\n\t"
        "_081AA64C:\n\t"
        "	adds r2, #0x18\n\t"
        "	adds r3, #1\n\t"
        "	cmp r3, r6\n\t"
        "	blt _081AA63A\n\t"
        "_081AA654:\n\t"
        "	cmp r3, r6\n\t"
        "	bne _081AA6C8\n\t"
        "	lsls r0, r6, #1\n\t"
        "	mov r8, r0\n\t"
        "	adds r0, r0, r6\n\t"
        "	lsls r0, r0, #3\n\t"
        "	ldr r1, [sp, #8]\n\t"
        "	adds r5, r0, r1\n\t"
        "	mov r3, ip\n\t"
        "	ldr r2, [r3, #4]\n\t"
        "	mov r4, sb\n\t"
        "	adds r1, r4, r7\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r0, r5, #0\n\t"
        "	adds r1, r1, r2\n\t"
        "	ldm r1!, {r2, r3, r4}\n\t"
        "	stm r0!, {r2, r3, r4}\n\t"
        "	ldm r1!, {r2, r3, r4}\n\t"
        "	stm r0!, {r2, r3, r4}\n\t"
        "	ldrh r0, [r5, #4]\n\t"
        "	ldr r1, [sp, #0xc]\n\t"
        "	adds r0, r0, r1\n\t"
        "	strh r0, [r5, #4]\n\t"
        "	mov r2, sl\n\t"
        "	lsrs r0, r2, #2\n\t"
        "	lsls r0, r0, #3\n\t"
        "	ldrh r3, [r5, #6]\n\t"
        "	adds r0, r0, r3\n\t"
        "	strh r0, [r5, #6]\n\t"
        "	adds r0, r6, #1\n\t"
        "	strb r0, [r5]\n\t"
        "	ldrb r0, [r5, #1]\n\t"
        "	cmp r0, #0x3b\n\t"
        "	beq _081AA6B8\n\t"
        "	adds r0, r6, #0\n\t"
        "	bl GetUniqueTrainerId\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r7, r0, #0x10\n\t"
        "	adds r4, r7, #0\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl GetBattleFacilityTrainerGfxId\n\t"
        "	strb r0, [r5, #1]\n\t"
        "	ldr r0, _081AA6C0\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _081AA6C4\n\t"
        "	adds r0, r0, r1\n\t"
        "	add r0, r8\n\t"
        "	strh r4, [r0]\n\t"
        "_081AA6B8:\n\t"
        "	movs r0, #0\n\t"
        "	b _081AA6D4\n\t"
        "	.align 2, 0\n\t"
        "_081AA6BC: .4byte gSaveBlock1Ptr\n\t"
        "_081AA6C0: .4byte gSaveBlock2Ptr\n\t"
        "_081AA6C4: .4byte 0x00000CB4\n\t"
        "_081AA6C8:\n\t"
        "	adds r7, #1\n\t"
        "	mov r1, ip\n\t"
        "	ldrb r2, [r1]\n\t"
        "	cmp r7, r2\n\t"
        "	blt _081AA5E0\n\t"
        "_081AA6D2:\n\t"
        "	movs r0, #1\n\t"
        "_081AA6D4:\n\t"
        "	add sp, #0x14\n\t"
        "	pop {r3, r4, r5}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	mov sl, r5\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void GetPyramidFloorLayoutOffsets(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	adds r6, r0, #0\n\t"
        "	ldr r0, _081AA744\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r2, _081AA748\n\t"
        "	adds r1, r0, r2\n\t"
        "	ldrh r4, [r1]\n\t"
        "	ldr r1, _081AA74C\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r0, [r0]\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	orrs r4, r0\n\t"
        "	bl GetPyramidFloorTemplateId\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r5, r0, #0x18\n\t"
        "	movs r3, #0\n\t"
        "	ldr r2, _081AA750\n\t"
        "	mov ip, r2\n\t"
        "	movs r7, #7\n\t"
        "_081AA70C:\n\t"
        "	adds r2, r6, r3\n\t"
        "	adds r0, r4, #0\n\t"
        "	ands r0, r7\n\t"
        "	lsls r1, r5, #4\n\t"
        "	adds r0, r0, r1\n\t"
        "	add r0, ip\n\t"
        "	ldrb r0, [r0]\n\t"
        "	strb r0, [r2]\n\t"
        "	asrs r4, r4, #3\n\t"
        "	cmp r3, #7\n\t"
        "	bne _081AA738\n\t"
        "	ldr r0, _081AA744\n\t"
        "	ldr r1, [r0]\n\t"
        "	ldr r2, _081AA754\n\t"
        "	adds r0, r1, r2\n\t"
        "	ldrh r4, [r0]\n\t"
        "	ldr r0, _081AA758\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1]\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	orrs r4, r0\n\t"
        "	asrs r4, r4, #8\n\t"
        "_081AA738:\n\t"
        "	adds r3, #1\n\t"
        "	cmp r3, #0xf\n\t"
        "	ble _081AA70C\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081AA744: .4byte gSaveBlock2Ptr\n\t"
        "_081AA748: .4byte 0x00000E22\n\t"
        "_081AA74C: .4byte 0x00000E24\n\t"
        "_081AA750: .4byte sPyramidFloorTemplates + 5\n\t"
        "_081AA754: .4byte 0x00000E26\n\t"
        "_081AA758: .4byte 0x00000E28\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void GetPyramidFloorTemplateId(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, lr}\n\t"
        "	ldr r0, _081AA794\n\t"
        "	ldr r4, [r0]\n\t"
        "	ldr r1, _081AA798\n\t"
        "	adds r0, r4, r1\n\t"
        "	ldrh r0, [r0]\n\t"
        "	movs r1, #0x64\n\t"
        "	bl __umodsi3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r3, r0, #0x10\n\t"
        "	ldr r0, _081AA79C\n\t"
        "	adds r4, r4, r0\n\t"
        "	ldrh r0, [r4]\n\t"
        "	ldr r1, _081AA7A0\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r2, [r0]\n\t"
        "	cmp r2, #0x21\n\t"
        "	bhi _081AA7B0\n\t"
        "	ldr r1, _081AA7A4\n\t"
        "	lsls r0, r2, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "_081AA788:\n\t"
        "	ldrb r1, [r0]\n\t"
        "	cmp r3, r1\n\t"
        "	bge _081AA7A8\n\t"
        "	ldrb r0, [r0, #1]\n\t"
        "	b _081AA7B2\n\t"
        "	.align 2, 0\n\t"
        "_081AA794: .4byte gSaveBlock2Ptr\n\t"
        "_081AA798: .4byte 0x00000E28\n\t"
        "_081AA79C: .4byte 0x00000CB2\n\t"
        "_081AA7A0: .4byte sFloorTemplateOffsets\n\t"
        "_081AA7A4: .4byte sPyramidFloorTemplateOptions\n\t"
        "_081AA7A8:\n\t"
        "	adds r0, #2\n\t"
        "	adds r2, #1\n\t"
        "	cmp r2, #0x21\n\t"
        "	bls _081AA788\n\t"
        "_081AA7B0:\n\t"
        "	movs r0, #0\n\t"
        "_081AA7B2:\n\t"
        "	pop {r4}\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void GetNumBattlePyramidEventObjects(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	ldr r0, _081AA7D0\n\t"
        "	ldr r0, [r0]\n\t"
        "	movs r1, #0xc7\n\t"
        "	lsls r1, r1, #4\n\t"
        "	adds r2, r0, r1\n\t"
        "	movs r1, #0\n\t"
        "	movs r3, #0xc7\n\t"
        "	lsls r3, r3, #4\n\t"
        "	adds r0, r0, r3\n\t"
        "	b _081AA7E6\n\t"
        "	.align 2, 0\n\t"
        "_081AA7D0: .4byte gSaveBlock1Ptr\n\t"
        "_081AA7D4:\n\t"
        "	adds r0, r1, #1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r1, r0, #0x18\n\t"
        "	cmp r1, #0xf\n\t"
        "	bhi _081AA7EC\n\t"
        "	lsls r0, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r0, r0, r2\n\t"
        "_081AA7E6:\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, #0\n\t"
        "	bne _081AA7D4\n\t"
        "_081AA7EC:\n\t"
        "	adds r0, r1, #0\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void InitPyramidBagItems(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, r8\n\t"
        "	push {r7}\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	movs r3, #0\n\t"
        "	ldr r1, _081AA84C\n\t"
        "	mov r8, r1\n\t"
        "	lsls r1, r0, #2\n\t"
        "	adds r1, r1, r0\n\t"
        "	movs r0, #0\n\t"
        "	mov ip, r0\n\t"
        "	lsls r4, r1, #1\n\t"
        "	ldr r7, _081AA850\n\t"
        "	movs r6, #0\n\t"
        "	ldr r5, _081AA854\n\t"
        "	lsls r2, r1, #2\n\t"
        "_081AA816:\n\t"
        "	mov r1, r8\n\t"
        "	ldr r0, [r1]\n\t"
        "	adds r1, r0, r7\n\t"
        "	adds r1, r1, r2\n\t"
        "	strh r6, [r1]\n\t"
        "	adds r1, r3, r4\n\t"
        "	adds r0, r0, r5\n\t"
        "	adds r0, r0, r1\n\t"
        "	mov r1, ip\n\t"
        "	strb r1, [r0]\n\t"
        "	adds r2, #2\n\t"
        "	adds r3, #1\n\t"
        "	cmp r3, #9\n\t"
        "	ble _081AA816\n\t"
        "	movs r0, #0x15\n\t"
        "	movs r1, #1\n\t"
        "	bl AddPyramidBagItem\n\t"
        "	movs r0, #0x22\n\t"
        "	movs r1, #1\n\t"
        "	bl AddPyramidBagItem\n\t"
        "	pop {r3}\n\t"
        "	mov r8, r3\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081AA84C: .4byte gSaveBlock2Ptr\n\t"
        "_081AA850: .4byte 0x00000E2C\n\t"
        "_081AA854: .4byte 0x00000E54\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) u16 GetBattlePyramidPickupItemId()
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	ldr r0, _081AA8BC\n\t"
        "	ldr r1, [r0]\n\t"
        "	ldr r2, _081AA8C0\n\t"
        "	adds r0, r1, r2\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1e\n\t"
        "	lsrs r6, r0, #0x1e\n\t"
        "	lsls r0, r6, #1\n\t"
        "	ldr r2, _081AA8C4\n\t"
        "	adds r1, r1, r2\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrh r0, [r1]\n\t"
        "	movs r1, #7\n\t"
        "	bl __udivsi3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r4, r0, #0x10\n\t"
        "	cmp r4, #0x13\n\t"
        "	ble _081AA882\n\t"
        "	movs r4, #0x13\n\t"
        "_081AA882:\n\t"
        "	bl Random\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	movs r1, #0x64\n\t"
        "	bl __umodsi3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r2, r0, #0x10\n\t"
        "	movs r1, #0\n\t"
        "	ldr r3, _081AA8C8\n\t"
        "	ldrb r0, [r3]\n\t"
        "	lsls r5, r4, #2\n\t"
        "	cmp r0, r2\n\t"
        "	bgt _081AA8AE\n\t"
        "_081AA8A0:\n\t"
        "	adds r1, #1\n\t"
        "	cmp r1, #9\n\t"
        "	bhi _081AA8B2\n\t"
        "	adds r0, r1, r3\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, r2\n\t"
        "	ble _081AA8A0\n\t"
        "_081AA8AE:\n\t"
        "	cmp r1, #9\n\t"
        "	bls _081AA8B4\n\t"
        "_081AA8B2:\n\t"
        "	movs r1, #9\n\t"
        "_081AA8B4:\n\t"
        "	cmp r6, #0\n\t"
        "	bne _081AA8D0\n\t"
        "	ldr r2, _081AA8CC\n\t"
        "	b _081AA8D2\n\t"
        "	.align 2, 0\n\t"
        "_081AA8BC: .4byte gSaveBlock2Ptr\n\t"
        "_081AA8C0: .4byte 0x00000CA9\n\t"
        "_081AA8C4: .4byte 0x00000E1A\n\t"
        "_081AA8C8: .4byte sPickupPercentages\n\t"
        "_081AA8CC: .4byte sPickupItemsLvl50\n\t"
        "_081AA8D0:\n\t"
        "	ldr r2, _081AA8E4\n\t"
        "_081AA8D2:\n\t"
        "	lsls r1, r1, #1\n\t"
        "	adds r0, r5, r4\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r1, r1, r0\n\t"
        "	adds r1, r1, r2\n\t"
        "	ldrh r0, [r1]\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        "	.align 2, 0\n\t"
        "_081AA8E4: .4byte sPickupItemsLvlOpen\n\t"
        ".syntax divided\n\t"
    );
}



#include "data/battle_frontier/battle_pyramid_level_50_wild_mons.h"
#include "data/battle_frontier/battle_pyramid_open_level_wild_mons.h"

static const struct PyramidFloorTemplate sPyramidFloorTemplates[] __attribute__((aligned(4), used)) =
{
    {
        .numItems = 7,
        .numTrainers = 3,
        .itemPositions = OBJ_POSITIONS_UNIFORM,
        .trainerPositions = OBJ_POSITIONS_UNIFORM,
        .runMultiplier = 128,
        .layoutOffsets = {0, 0, 1, 1, 2, 2, 3, 3},
    },
    {
        .numItems = 6,
        .numTrainers = 3,
        .itemPositions = OBJ_POSITIONS_UNIFORM,
        .trainerPositions = OBJ_POSITIONS_UNIFORM,
        .runMultiplier = 128,
        .layoutOffsets = {1, 1, 2, 2, 3, 3, 4, 4},
    },
    {
        .numItems = 5,
        .numTrainers = 3,
        .itemPositions = OBJ_POSITIONS_UNIFORM,
        .trainerPositions = OBJ_POSITIONS_UNIFORM,
        .runMultiplier = 120,
        .layoutOffsets = {2, 2, 3, 3, 4, 4, 5, 5},
    },
    {
        .numItems = 4,
        .numTrainers = 4,
        .itemPositions = OBJ_POSITIONS_UNIFORM,
        .trainerPositions = OBJ_POSITIONS_UNIFORM,
        .runMultiplier = 120,
        .layoutOffsets = {3, 3, 4, 4, 5, 5, 6, 6},
    },
    {
        .numItems = 4,
        .numTrainers = 4,
        .itemPositions = OBJ_POSITIONS_UNIFORM,
        .trainerPositions = OBJ_POSITIONS_IN_AND_NEAR_ENTRANCE,
        .runMultiplier = 112,
        .layoutOffsets = {4, 4, 5, 5, 6, 6, 7, 7},
    },
    {
        .numItems = 3,
        .numTrainers = 5,
        .itemPositions = OBJ_POSITIONS_UNIFORM,
        .trainerPositions = OBJ_POSITIONS_IN_AND_NEAR_EXIT,
        .runMultiplier = 112,
        .layoutOffsets = {5, 6, 7, 8, 9, 10, 11, 12},
    },
    {
        .numItems = 3,
        .numTrainers = 5,
        .itemPositions = OBJ_POSITIONS_UNIFORM,
        .trainerPositions = OBJ_POSITIONS_UNIFORM,
        .runMultiplier = 104,
        .layoutOffsets = {6, 7, 8, 9, 10, 11, 12, 13},
    },
    {
        .numItems = 2,
        .numTrainers = 4,
        .itemPositions = OBJ_POSITIONS_UNIFORM,
        .trainerPositions = OBJ_POSITIONS_IN_AND_NEAR_ENTRANCE,
        .runMultiplier = 104,
        .layoutOffsets = {7, 8, 9, 10, 11, 12, 13, 14},
    },
    {
        .numItems = 4,
        .numTrainers = 5,
        .itemPositions = OBJ_POSITIONS_UNIFORM,
        .trainerPositions = OBJ_POSITIONS_IN_AND_NEAR_EXIT,
        .runMultiplier = 96,
        .layoutOffsets = {8, 9, 10, 11, 12, 13, 14, 15},
    },
    {
        .numItems = 3,
        .numTrainers = 6,
        .itemPositions = OBJ_POSITIONS_UNIFORM,
        .trainerPositions = OBJ_POSITIONS_NEAR_EXIT,
        .runMultiplier = 96,
        .layoutOffsets = {8, 9, 10, 11, 12, 13, 14, 15},
    },
    {
        .numItems = 2,
        .numTrainers = 3,
        .itemPositions = OBJ_POSITIONS_UNIFORM,
        .trainerPositions = OBJ_POSITIONS_UNIFORM,
        .runMultiplier = 88,
        .layoutOffsets = {12, 13, 14, 12, 13, 14, 12, 13},
    },
    {
        .numItems = 4,
        .numTrainers = 5,
        .itemPositions = OBJ_POSITIONS_UNIFORM,
        .trainerPositions = OBJ_POSITIONS_UNIFORM,
        .runMultiplier = 88,
        .layoutOffsets = {11, 11, 11, 11, 11, 11, 11, 11},
    },
    {
        .numItems = 3,
        .numTrainers = 7,
        .itemPositions = OBJ_POSITIONS_UNIFORM,
        .trainerPositions = OBJ_POSITIONS_UNIFORM,
        .runMultiplier = 80,
        .layoutOffsets = {12, 12, 12, 12, 12, 12, 12, 12},
    },
    {
        .numItems = 2,
        .numTrainers = 4,
        .itemPositions = OBJ_POSITIONS_UNIFORM,
        .trainerPositions = OBJ_POSITIONS_UNIFORM,
        .runMultiplier = 80,
        .layoutOffsets = {13, 13, 13, 13, 13, 13, 13, 13},
    },
    {
        .numItems = 3,
        .numTrainers = 6,
        .itemPositions = OBJ_POSITIONS_UNIFORM,
        .trainerPositions = OBJ_POSITIONS_UNIFORM,
        .runMultiplier = 80,
        .layoutOffsets = {14, 14, 14, 14, 14, 14, 14, 14},
    },
    {
        .numItems = 3,
        .numTrainers = 8,
        .itemPositions = OBJ_POSITIONS_UNIFORM,
        .trainerPositions = OBJ_POSITIONS_UNIFORM,
        .runMultiplier = 80,
        .layoutOffsets = {15, 15, 15, 15, 15, 15, 15, 15},
    }
};

static const u8 sPyramidFloorTemplateOptions[][2] __attribute__((aligned(1), used)) =
{
    // Floor 0
    {40,  0},
    {70,  1},
    {90,  2},
    {100, 3},
    // Floor 1
    {35,  1},
    {55,  2},
    {75,  3},
    {90,  4},
    {100, 10},
    // Floor 2
    {35,  2},
    {55,  3},
    {75,  4},
    {90,  5},
    {100, 11},
    // Floor 3
    {35,  3},
    {55,  4},
    {75,  5},
    {90,  6},
    {100, 12},
    // Floor 4
    {35,  4},
    {55,  5},
    {75,  6},
    {90,  7},
    {100, 13},
    // Floor 5
    {35,  5},
    {55,  6},
    {75,  7},
    {90,  8},
    {100, 14},
    // Floor 6
    {35,  6},
    {55,  7},
    {75,  8},
    {90,  9},
    {100, 15}
};

static const u8 sFloorTemplateOffsets[FRONTIER_STAGES_PER_CHALLENGE] __attribute__((aligned(1), used)) =
{
    0, 4, 9, 14, 19, 24, 29
};

static const u16 sPickupItemsLvl50[TOTAL_PYRAMID_ROUNDS][PICKUP_ITEMS_PER_ROUND] __attribute__((aligned(2), used)) =
{
    {ITEM_HYPER_POTION, ITEM_FLUFFY_TAIL, ITEM_CHERI_BERRY, ITEM_ETHER, ITEM_LUM_BERRY, ITEM_REVIVE, ITEM_BRIGHT_POWDER, ITEM_SHELL_BELL, ITEM_MAX_REVIVE, ITEM_SACRED_ASH},
    {ITEM_HYPER_POTION, ITEM_DIRE_HIT, ITEM_PECHA_BERRY, ITEM_ETHER, ITEM_LEPPA_BERRY, ITEM_REVIVE, ITEM_LEFTOVERS, ITEM_CHOICE_BAND, ITEM_FULL_RESTORE, ITEM_MAX_ELIXIR},
    {ITEM_HYPER_POTION, ITEM_X_ATTACK, ITEM_RAWST_BERRY, ITEM_ETHER, ITEM_LUM_BERRY, ITEM_REVIVE, ITEM_SCOPE_LENS, ITEM_FOCUS_BAND, ITEM_MAX_REVIVE, ITEM_SACRED_ASH},
    {ITEM_HYPER_POTION, ITEM_X_DEFEND, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LEPPA_BERRY, ITEM_REVIVE, ITEM_QUICK_CLAW, ITEM_KINGS_ROCK, ITEM_FULL_RESTORE, ITEM_MAX_ELIXIR},
    {ITEM_HYPER_POTION, ITEM_X_SPEED, ITEM_CHESTO_BERRY, ITEM_ETHER, ITEM_LUM_BERRY, ITEM_REVIVE, ITEM_BRIGHT_POWDER, ITEM_SHELL_BELL, ITEM_MAX_REVIVE, ITEM_SACRED_ASH},
    {ITEM_HYPER_POTION, ITEM_X_ACCURACY, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LEPPA_BERRY, ITEM_REVIVE, ITEM_LEFTOVERS, ITEM_CHOICE_BAND, ITEM_FULL_RESTORE, ITEM_MAX_ELIXIR},
    {ITEM_HYPER_POTION, ITEM_X_SPECIAL, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LUM_BERRY, ITEM_REVIVE, ITEM_SCOPE_LENS, ITEM_FOCUS_BAND, ITEM_MAX_REVIVE, ITEM_SACRED_ASH},
    {ITEM_HYPER_POTION, ITEM_GUARD_SPEC, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LEPPA_BERRY, ITEM_REVIVE, ITEM_QUICK_CLAW, ITEM_KINGS_ROCK, ITEM_FULL_RESTORE, ITEM_MAX_ELIXIR},
    {ITEM_HYPER_POTION, ITEM_FLUFFY_TAIL, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LUM_BERRY, ITEM_REVIVE, ITEM_BRIGHT_POWDER, ITEM_SHELL_BELL, ITEM_MAX_REVIVE, ITEM_SACRED_ASH},
    {ITEM_HYPER_POTION, ITEM_DIRE_HIT, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LEPPA_BERRY, ITEM_REVIVE, ITEM_LEFTOVERS, ITEM_CHOICE_BAND, ITEM_FULL_RESTORE, ITEM_MAX_ELIXIR},
    {ITEM_HYPER_POTION, ITEM_X_ATTACK, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LUM_BERRY, ITEM_REVIVE, ITEM_SCOPE_LENS, ITEM_FOCUS_BAND, ITEM_MAX_REVIVE, ITEM_SACRED_ASH},
    {ITEM_HYPER_POTION, ITEM_X_DEFEND, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LEPPA_BERRY, ITEM_REVIVE, ITEM_QUICK_CLAW, ITEM_KINGS_ROCK, ITEM_FULL_RESTORE, ITEM_MAX_ELIXIR},
    {ITEM_HYPER_POTION, ITEM_X_SPEED, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LUM_BERRY, ITEM_REVIVE, ITEM_BRIGHT_POWDER, ITEM_SHELL_BELL, ITEM_MAX_REVIVE, ITEM_SACRED_ASH},
    {ITEM_HYPER_POTION, ITEM_X_ACCURACY, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LEPPA_BERRY, ITEM_REVIVE, ITEM_LEFTOVERS, ITEM_CHOICE_BAND, ITEM_FULL_RESTORE, ITEM_MAX_ELIXIR},
    {ITEM_HYPER_POTION, ITEM_X_SPECIAL, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LUM_BERRY, ITEM_REVIVE, ITEM_SCOPE_LENS, ITEM_FOCUS_BAND, ITEM_MAX_REVIVE, ITEM_SACRED_ASH},
    {ITEM_HYPER_POTION, ITEM_GUARD_SPEC, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LEPPA_BERRY, ITEM_REVIVE, ITEM_QUICK_CLAW, ITEM_KINGS_ROCK, ITEM_FULL_RESTORE, ITEM_MAX_ELIXIR},
    {ITEM_HYPER_POTION, ITEM_FLUFFY_TAIL, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LUM_BERRY, ITEM_REVIVE, ITEM_BRIGHT_POWDER, ITEM_SHELL_BELL, ITEM_MAX_REVIVE, ITEM_SACRED_ASH},
    {ITEM_HYPER_POTION, ITEM_DIRE_HIT, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LEPPA_BERRY, ITEM_REVIVE, ITEM_LEFTOVERS, ITEM_CHOICE_BAND, ITEM_FULL_RESTORE, ITEM_MAX_ELIXIR},
    {ITEM_HYPER_POTION, ITEM_X_ATTACK, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LUM_BERRY, ITEM_REVIVE, ITEM_SCOPE_LENS, ITEM_FOCUS_BAND, ITEM_MAX_REVIVE, ITEM_SACRED_ASH},
    {ITEM_HYPER_POTION, ITEM_X_DEFEND, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LEPPA_BERRY, ITEM_REVIVE, ITEM_QUICK_CLAW, ITEM_KINGS_ROCK, ITEM_FULL_RESTORE, ITEM_MAX_ELIXIR},
};

static const u16 sPickupItemsLvlOpen[TOTAL_PYRAMID_ROUNDS][PICKUP_ITEMS_PER_ROUND] __attribute__((aligned(2), used)) =
{
    {ITEM_HYPER_POTION, ITEM_FLUFFY_TAIL, ITEM_CHERI_BERRY, ITEM_ETHER, ITEM_LUM_BERRY, ITEM_REVIVE, ITEM_BRIGHT_POWDER, ITEM_SHELL_BELL, ITEM_MAX_REVIVE, ITEM_SACRED_ASH},
    {ITEM_HYPER_POTION, ITEM_DIRE_HIT, ITEM_PECHA_BERRY, ITEM_ETHER, ITEM_LEPPA_BERRY, ITEM_REVIVE, ITEM_LEFTOVERS, ITEM_CHOICE_BAND, ITEM_FULL_RESTORE, ITEM_MAX_ELIXIR},
    {ITEM_HYPER_POTION, ITEM_X_ATTACK, ITEM_RAWST_BERRY, ITEM_ETHER, ITEM_LUM_BERRY, ITEM_REVIVE, ITEM_SCOPE_LENS, ITEM_FOCUS_BAND, ITEM_MAX_REVIVE, ITEM_SACRED_ASH},
    {ITEM_HYPER_POTION, ITEM_X_DEFEND, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LEPPA_BERRY, ITEM_REVIVE, ITEM_QUICK_CLAW, ITEM_KINGS_ROCK, ITEM_FULL_RESTORE, ITEM_MAX_ELIXIR},
    {ITEM_HYPER_POTION, ITEM_X_SPEED, ITEM_CHESTO_BERRY, ITEM_ETHER, ITEM_LUM_BERRY, ITEM_REVIVE, ITEM_BRIGHT_POWDER, ITEM_SHELL_BELL, ITEM_MAX_REVIVE, ITEM_SACRED_ASH},
    {ITEM_HYPER_POTION, ITEM_X_ACCURACY, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LEPPA_BERRY, ITEM_REVIVE, ITEM_LEFTOVERS, ITEM_CHOICE_BAND, ITEM_FULL_RESTORE, ITEM_MAX_ELIXIR},
    {ITEM_HYPER_POTION, ITEM_X_SPECIAL, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LUM_BERRY, ITEM_REVIVE, ITEM_SCOPE_LENS, ITEM_FOCUS_BAND, ITEM_MAX_REVIVE, ITEM_SACRED_ASH},
    {ITEM_HYPER_POTION, ITEM_GUARD_SPEC, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LEPPA_BERRY, ITEM_REVIVE, ITEM_QUICK_CLAW, ITEM_KINGS_ROCK, ITEM_FULL_RESTORE, ITEM_MAX_ELIXIR},
    {ITEM_HYPER_POTION, ITEM_FLUFFY_TAIL, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LUM_BERRY, ITEM_REVIVE, ITEM_BRIGHT_POWDER, ITEM_SHELL_BELL, ITEM_MAX_REVIVE, ITEM_SACRED_ASH},
    {ITEM_HYPER_POTION, ITEM_DIRE_HIT, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LEPPA_BERRY, ITEM_REVIVE, ITEM_LEFTOVERS, ITEM_CHOICE_BAND, ITEM_FULL_RESTORE, ITEM_MAX_ELIXIR},
    {ITEM_HYPER_POTION, ITEM_X_ATTACK, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LUM_BERRY, ITEM_REVIVE, ITEM_SCOPE_LENS, ITEM_FOCUS_BAND, ITEM_MAX_REVIVE, ITEM_SACRED_ASH},
    {ITEM_HYPER_POTION, ITEM_X_DEFEND, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LEPPA_BERRY, ITEM_REVIVE, ITEM_QUICK_CLAW, ITEM_KINGS_ROCK, ITEM_FULL_RESTORE, ITEM_MAX_ELIXIR},
    {ITEM_HYPER_POTION, ITEM_X_SPEED, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LUM_BERRY, ITEM_REVIVE, ITEM_BRIGHT_POWDER, ITEM_SHELL_BELL, ITEM_MAX_REVIVE, ITEM_SACRED_ASH},
    {ITEM_HYPER_POTION, ITEM_X_ACCURACY, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LEPPA_BERRY, ITEM_REVIVE, ITEM_LEFTOVERS, ITEM_CHOICE_BAND, ITEM_FULL_RESTORE, ITEM_MAX_ELIXIR},
    {ITEM_HYPER_POTION, ITEM_X_SPECIAL, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LUM_BERRY, ITEM_REVIVE, ITEM_SCOPE_LENS, ITEM_FOCUS_BAND, ITEM_MAX_REVIVE, ITEM_SACRED_ASH},
    {ITEM_HYPER_POTION, ITEM_GUARD_SPEC, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LEPPA_BERRY, ITEM_REVIVE, ITEM_QUICK_CLAW, ITEM_KINGS_ROCK, ITEM_FULL_RESTORE, ITEM_MAX_ELIXIR},
    {ITEM_HYPER_POTION, ITEM_FLUFFY_TAIL, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LUM_BERRY, ITEM_REVIVE, ITEM_BRIGHT_POWDER, ITEM_SHELL_BELL, ITEM_MAX_REVIVE, ITEM_SACRED_ASH},
    {ITEM_HYPER_POTION, ITEM_DIRE_HIT, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LEPPA_BERRY, ITEM_REVIVE, ITEM_LEFTOVERS, ITEM_CHOICE_BAND, ITEM_FULL_RESTORE, ITEM_MAX_ELIXIR},
    {ITEM_HYPER_POTION, ITEM_X_ATTACK, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LUM_BERRY, ITEM_REVIVE, ITEM_SCOPE_LENS, ITEM_FOCUS_BAND, ITEM_MAX_REVIVE, ITEM_SACRED_ASH},
    {ITEM_HYPER_POTION, ITEM_X_DEFEND, ITEM_LUM_BERRY, ITEM_ETHER, ITEM_LEPPA_BERRY, ITEM_REVIVE, ITEM_QUICK_CLAW, ITEM_KINGS_ROCK, ITEM_FULL_RESTORE, ITEM_MAX_ELIXIR},
};

static const u8 sPickupItemSlots[][2] __attribute__((aligned(1), used)) =
{
    // Floor 0
    { 31, 0},
    { 46, 1},
    { 61, 2},
    { 71, 3},
    { 81, 4},
    { 91, 5},
    { 94, 6},
    { 97, 7},
    {100, 8},
    // Floor 1
    { 15, 0},
    { 46, 1},
    { 61, 2},
    { 71, 3},
    { 81, 4},
    { 91, 5},
    { 94, 6},
    { 97, 8},
    {100, 9},
    // Floor 2
    { 15, 0},
    { 30, 1},
    { 61, 2},
    { 71, 3},
    { 81, 4},
    { 91, 5},
    { 94, 6},
    { 97, 7},
    {100, 8},
    // Floor 3
    { 28, 0},
    { 43, 1},
    { 58, 2},
    { 68, 3},
    { 78, 4},
    { 88, 5},
    { 92, 7},
    { 96, 8},
    {100, 9},
    // Floor 4
    { 15, 0},
    { 43, 1},
    { 58, 2},
    { 68, 3},
    { 78, 4},
    { 88, 5},
    { 92, 6},
    { 96, 7},
    {100, 9},
    // Floor 5
    { 15, 0},
    { 30, 1},
    { 58, 2},
    { 68, 3},
    { 78, 4},
    { 88, 5},
    { 92, 6},
    { 96, 7},
    {100, 8},
    // Floor 6
    { 28, 0},
    { 43, 1},
    { 58, 2},
    { 68, 3},
    { 78, 4},
    { 88, 5},
    { 92, 6},
    { 96, 8},
    {100, 9},
};

static const u8 sPickupItemOffsets[FRONTIER_STAGES_PER_CHALLENGE] __attribute__((aligned(1), used)) = {0, 9, 18, 27, 36, 45, 54};

static const struct PyramidTrainerEncounterMusic sTrainerClassEncounterMusic[54] __attribute__((aligned(4), used)) =
{
    {TRAINER_CLASS_TEAM_AQUA, TRAINER_ENCOUNTER_MUSIC_AQUA},
    {TRAINER_CLASS_AQUA_ADMIN, TRAINER_ENCOUNTER_MUSIC_AQUA},
    {TRAINER_CLASS_AQUA_LEADER, TRAINER_ENCOUNTER_MUSIC_AQUA},
    {TRAINER_CLASS_AROMA_LADY, TRAINER_ENCOUNTER_MUSIC_FEMALE},
    {TRAINER_CLASS_BATTLE_GIRL, TRAINER_ENCOUNTER_MUSIC_INTENSE},
    {TRAINER_CLASS_SWIMMER_F, TRAINER_ENCOUNTER_MUSIC_FEMALE},
    {TRAINER_CLASS_POKEFAN, TRAINER_ENCOUNTER_MUSIC_TWINS},
    {TRAINER_CLASS_DRAGON_TAMER, TRAINER_ENCOUNTER_MUSIC_INTENSE},
    {TRAINER_CLASS_COOLTRAINER, TRAINER_ENCOUNTER_MUSIC_COOL},
    {TRAINER_CLASS_GUITARIST, TRAINER_ENCOUNTER_MUSIC_INTENSE},
    {TRAINER_CLASS_SAILOR, TRAINER_ENCOUNTER_MUSIC_MALE},
    {TRAINER_CLASS_TWINS, TRAINER_ENCOUNTER_MUSIC_TWINS},
    {TRAINER_CLASS_INTERVIEWER, TRAINER_ENCOUNTER_MUSIC_INTERVIEWER},
    {TRAINER_CLASS_RUIN_MANIAC, TRAINER_ENCOUNTER_MUSIC_HIKER},
    {TRAINER_CLASS_GENTLEMAN, TRAINER_ENCOUNTER_MUSIC_RICH},
    {TRAINER_CLASS_SWIMMER_M, TRAINER_ENCOUNTER_MUSIC_FEMALE},
    {TRAINER_CLASS_POKEMANIAC, TRAINER_ENCOUNTER_MUSIC_SUSPICIOUS},
    {TRAINER_CLASS_BLACK_BELT, TRAINER_ENCOUNTER_MUSIC_INTENSE},
    {TRAINER_CLASS_OLD_COUPLE, TRAINER_ENCOUNTER_MUSIC_INTENSE},
    {TRAINER_CLASS_BUG_MANIAC, TRAINER_ENCOUNTER_MUSIC_SUSPICIOUS},
    {TRAINER_CLASS_CAMPER, TRAINER_ENCOUNTER_MUSIC_MALE},
    {TRAINER_CLASS_KINDLER, TRAINER_ENCOUNTER_MUSIC_HIKER},
    {TRAINER_CLASS_TEAM_MAGMA, TRAINER_ENCOUNTER_MUSIC_MAGMA},
    {TRAINER_CLASS_MAGMA_ADMIN, TRAINER_ENCOUNTER_MUSIC_MAGMA},
    {TRAINER_CLASS_MAGMA_LEADER, TRAINER_ENCOUNTER_MUSIC_MAGMA},
    {TRAINER_CLASS_LASS, TRAINER_ENCOUNTER_MUSIC_FEMALE},
    {TRAINER_CLASS_BUG_CATCHER, TRAINER_ENCOUNTER_MUSIC_MALE},
    {TRAINER_CLASS_NINJA_BOY, TRAINER_ENCOUNTER_MUSIC_SUSPICIOUS},
    {TRAINER_CLASS_RICH_BOY, TRAINER_ENCOUNTER_MUSIC_RICH},
    {TRAINER_CLASS_HEX_MANIAC, TRAINER_ENCOUNTER_MUSIC_SUSPICIOUS},
    {TRAINER_CLASS_BEAUTY, TRAINER_ENCOUNTER_MUSIC_FEMALE},
    {TRAINER_CLASS_LADY, TRAINER_ENCOUNTER_MUSIC_FEMALE},
    {TRAINER_CLASS_PARASOL_LADY, TRAINER_ENCOUNTER_MUSIC_FEMALE},
    {TRAINER_CLASS_PICNICKER, TRAINER_ENCOUNTER_MUSIC_GIRL},
    {TRAINER_CLASS_PKMN_BREEDER, TRAINER_ENCOUNTER_MUSIC_FEMALE},
    {TRAINER_CLASS_COLLECTOR, TRAINER_ENCOUNTER_MUSIC_SUSPICIOUS},
    {TRAINER_CLASS_PKMN_RANGER, TRAINER_ENCOUNTER_MUSIC_COOL},
    {TRAINER_CLASS_RIVAL, TRAINER_ENCOUNTER_MUSIC_MALE},
    {TRAINER_CLASS_YOUNG_COUPLE, TRAINER_ENCOUNTER_MUSIC_GIRL},
    {TRAINER_CLASS_PSYCHIC, TRAINER_ENCOUNTER_MUSIC_INTENSE},
    {TRAINER_CLASS_SR_AND_JR, TRAINER_ENCOUNTER_MUSIC_TWINS},
    {TRAINER_CLASS_ELITE_FOUR, TRAINER_ENCOUNTER_MUSIC_FEMALE},
    {TRAINER_CLASS_YOUNGSTER, TRAINER_ENCOUNTER_MUSIC_MALE},
    {TRAINER_CLASS_EXPERT, TRAINER_ENCOUNTER_MUSIC_INTENSE},
    {TRAINER_CLASS_TRIATHLETE, TRAINER_ENCOUNTER_MUSIC_MALE},
    {TRAINER_CLASS_BIRD_KEEPER, TRAINER_ENCOUNTER_MUSIC_COOL},
    {TRAINER_CLASS_FISHERMAN, TRAINER_ENCOUNTER_MUSIC_HIKER},
    {TRAINER_CLASS_CHAMPION, TRAINER_ENCOUNTER_MUSIC_MALE},
    {TRAINER_CLASS_TUBER_M, TRAINER_ENCOUNTER_MUSIC_MALE},
    {TRAINER_CLASS_TUBER_F, TRAINER_ENCOUNTER_MUSIC_GIRL},
    {TRAINER_CLASS_SIS_AND_BRO, TRAINER_ENCOUNTER_MUSIC_SWIMMER},
    {TRAINER_CLASS_HIKER, TRAINER_ENCOUNTER_MUSIC_HIKER},
    {TRAINER_CLASS_LEADER, TRAINER_ENCOUNTER_MUSIC_FEMALE},
    {TRAINER_CLASS_SCHOOL_KID, TRAINER_ENCOUNTER_MUSIC_MALE},
};

static const u8 sTrainerTextGroups[50][2] __attribute__((aligned(1), used)) =
{
    {FACILITY_CLASS_AROMA_LADY, 3},
    {FACILITY_CLASS_RUIN_MANIAC, 4},
    {FACILITY_CLASS_TUBER_F, 1},
    {FACILITY_CLASS_TUBER_M, 0},
    {FACILITY_CLASS_COOLTRAINER_M, 2},
    {FACILITY_CLASS_COOLTRAINER_F, 3},
    {FACILITY_CLASS_HEX_MANIAC, 3},
    {FACILITY_CLASS_LADY, 3},
    {FACILITY_CLASS_BEAUTY, 3},
    {FACILITY_CLASS_RICH_BOY, 2},
    {FACILITY_CLASS_POKEMANIAC, 2},
    {FACILITY_CLASS_SWIMMER_M, 2},
    {FACILITY_CLASS_BLACK_BELT, 4},
    {FACILITY_CLASS_GUITARIST, 2},
    {FACILITY_CLASS_KINDLER, 2},
    {FACILITY_CLASS_CAMPER, 0},
    {FACILITY_CLASS_BUG_MANIAC, 2},
    {FACILITY_CLASS_PSYCHIC_M, 2},
    {FACILITY_CLASS_PSYCHIC_F, 3},
    {FACILITY_CLASS_GENTLEMAN, 4},
    {FACILITY_CLASS_SCHOOL_KID_M, 0},
    {FACILITY_CLASS_SCHOOL_KID_F, 1},
    {FACILITY_CLASS_POKEFAN_M, 4},
    {FACILITY_CLASS_POKEFAN_F, 5},
    {FACILITY_CLASS_EXPERT_M, 4},
    {FACILITY_CLASS_EXPERT_F, 5},
    {FACILITY_CLASS_YOUNGSTER, 0},
    {FACILITY_CLASS_FISHERMAN, 4},
    {FACILITY_CLASS_CYCLING_TRIATHLETE_M, 2},
    {FACILITY_CLASS_RUNNING_TRIATHLETE_M, 2},
    {FACILITY_CLASS_SWIMMING_TRIATHLETE_M, 2},
    {FACILITY_CLASS_RUNNING_TRIATHLETE_F, 3},
    {FACILITY_CLASS_CYCLING_TRIATHLETE_F, 3},
    {FACILITY_CLASS_SWIMMING_TRIATHLETE_F, 3},
    {FACILITY_CLASS_DRAGON_TAMER, 2},
    {FACILITY_CLASS_BIRD_KEEPER, 2},
    {FACILITY_CLASS_NINJA_BOY, 0},
    {FACILITY_CLASS_BATTLE_GIRL, 3},
    {FACILITY_CLASS_PARASOL_LADY, 3},
    {FACILITY_CLASS_SWIMMER_F, 3},
    {FACILITY_CLASS_PICNICKER, 1},
    {FACILITY_CLASS_SAILOR, 2},
    {FACILITY_CLASS_COLLECTOR, 2},
    {FACILITY_CLASS_PKMN_BREEDER_M, 2},
    {FACILITY_CLASS_PKMN_BREEDER_F, 3},
    {FACILITY_CLASS_PKMN_RANGER_M, 2},
    {FACILITY_CLASS_PKMN_RANGER_F, 3},
    {FACILITY_CLASS_LASS, 3},
    {FACILITY_CLASS_BUG_CATCHER, 0},
    {FACILITY_CLASS_HIKER, 4},
};

static const u8 *const sExitDirectionHintTexts1[] __attribute__((aligned(4), used)) =
{
    BattlePyramid_Text_ExitHintUp1,
    BattlePyramid_Text_ExitHintLeft1,
    BattlePyramid_Text_ExitHintRight1,
    BattlePyramid_Text_ExitHintDown1,
};

static const u8 *const sRemainingItemsHintTexts1[] __attribute__((aligned(4), used)) =
{
    BattlePyramid_Text_ZeroItemsRemaining1,
    BattlePyramid_Text_OneItemRemaining1,
    BattlePyramid_Text_TwoItemsRemaining1,
    BattlePyramid_Text_ThreeItemsRemaining1,
    BattlePyramid_Text_FourItemsRemaining1,
    BattlePyramid_Text_FiveItemsRemaining1,
    BattlePyramid_Text_SixItemsRemaining1,
    BattlePyramid_Text_SevenItemsRemaining1,
    BattlePyramid_Text_EightItemsRemaining1,
};

static const u8 *const sRemainingTrainersHintTexts1[] __attribute__((aligned(4), used)) =
{
    BattlePyramid_Text_ZeroTrainersRemaining1,
    BattlePyramid_Text_OneTrainersRemaining1,
    BattlePyramid_Text_TwoTrainersRemaining1,
    BattlePyramid_Text_ThreeTrainersRemaining1,
    BattlePyramid_Text_FourTrainersRemaining1,
    BattlePyramid_Text_FiveTrainersRemaining1,
    BattlePyramid_Text_SixTrainersRemaining1,
    BattlePyramid_Text_SevenTrainersRemaining1,
};

static const u8 *const sExitDirectionHintTexts2[] __attribute__((aligned(4), used)) =
{
    BattlePyramid_Text_ExitHintUp2,
    BattlePyramid_Text_ExitHintLeft2,
    BattlePyramid_Text_ExitHintRight2,
    BattlePyramid_Text_ExitHintDown2,
};

static const u8 *const sRemainingItemsHintTexts2[] __attribute__((aligned(4), used)) =
{
    BattlePyramid_Text_ZeroItemsRemaining2,
    BattlePyramid_Text_OneItemRemaining2,
    BattlePyramid_Text_TwoItemsRemaining2,
    BattlePyramid_Text_ThreeItemsRemaining2,
    BattlePyramid_Text_FourItemsRemaining2,
    BattlePyramid_Text_FiveItemsRemaining2,
    BattlePyramid_Text_SixItemsRemaining2,
    BattlePyramid_Text_SevenItemsRemaining2,
    BattlePyramid_Text_EightItemsRemaining2,
};

static const u8 *const sRemainingTrainersHintTexts2[] __attribute__((aligned(4), used)) =
{
    BattlePyramid_Text_ZeroTrainersRemaining2,
    BattlePyramid_Text_OneTrainersRemaining2,
    BattlePyramid_Text_TwoTrainersRemaining2,
    BattlePyramid_Text_ThreeTrainersRemaining2,
    BattlePyramid_Text_FourTrainersRemaining2,
    BattlePyramid_Text_FiveTrainersRemaining2,
    BattlePyramid_Text_SixTrainersRemaining2,
    BattlePyramid_Text_SevenTrainersRemaining2,
};

static const u8 *const sExitDirectionHintTexts3[] __attribute__((aligned(4), used)) =
{
    BattlePyramid_Text_ExitHintUp3,
    BattlePyramid_Text_ExitHintLeft3,
    BattlePyramid_Text_ExitHintRight3,
    BattlePyramid_Text_ExitHintDown3,
};

static const u8 *const sRemainingItemsHintTexts3[] __attribute__((aligned(4), used)) =
{
    BattlePyramid_Text_ZeroItemsRemaining3,
    BattlePyramid_Text_OneItemRemaining3,
    BattlePyramid_Text_TwoItemsRemaining3,
    BattlePyramid_Text_ThreeItemsRemaining3,
    BattlePyramid_Text_FourItemsRemaining3,
    BattlePyramid_Text_FiveItemsRemaining3,
    BattlePyramid_Text_SixItemsRemaining3,
    BattlePyramid_Text_SevenItemsRemaining3,
    BattlePyramid_Text_EightItemsRemaining3,
};

static const u8 *const sRemainingTrainersHintTexts3[] __attribute__((aligned(4), used)) =
{
    BattlePyramid_Text_ZeroTrainersRemaining3,
    BattlePyramid_Text_OneTrainersRemaining3,
    BattlePyramid_Text_TwoTrainersRemaining3,
    BattlePyramid_Text_ThreeTrainersRemaining3,
    BattlePyramid_Text_FourTrainersRemaining3,
    BattlePyramid_Text_FiveTrainersRemaining3,
    BattlePyramid_Text_SixTrainersRemaining3,
    BattlePyramid_Text_SevenTrainersRemaining3,
};

static const u8 *const sExitDirectionHintTexts4[] __attribute__((aligned(4), used)) =
{
    BattlePyramid_Text_ExitHintUp4,
    BattlePyramid_Text_ExitHintLeft4,
    BattlePyramid_Text_ExitHintRight4,
    BattlePyramid_Text_ExitHintDown4,
};

static const u8 *const sRemainingItemsHintTexts4[] __attribute__((aligned(4), used)) =
{
    BattlePyramid_Text_ZeroItemsRemaining4,
    BattlePyramid_Text_OneItemRemaining4,
    BattlePyramid_Text_TwoItemsRemaining4,
    BattlePyramid_Text_ThreeItemsRemaining4,
    BattlePyramid_Text_FourItemsRemaining4,
    BattlePyramid_Text_FiveItemsRemaining4,
    BattlePyramid_Text_SixItemsRemaining4,
    BattlePyramid_Text_SevenItemsRemaining4,
    BattlePyramid_Text_EightItemsRemaining4,
};

static const u8 *const sRemainingTrainersHintTexts4[] __attribute__((aligned(4), used)) =
{
    BattlePyramid_Text_ZeroTrainersRemaining4,
    BattlePyramid_Text_OneTrainersRemaining4,
    BattlePyramid_Text_TwoTrainersRemaining4,
    BattlePyramid_Text_ThreeTrainersRemaining4,
    BattlePyramid_Text_FourTrainersRemaining4,
    BattlePyramid_Text_FiveTrainersRemaining4,
    BattlePyramid_Text_SixTrainersRemaining4,
    BattlePyramid_Text_SevenTrainersRemaining4,
};

static const u8 *const sExitDirectionHintTexts5[] __attribute__((aligned(4), used)) =
{
    BattlePyramid_Text_ExitHintUp5,
    BattlePyramid_Text_ExitHintLeft5,
    BattlePyramid_Text_ExitHintRight5,
    BattlePyramid_Text_ExitHintDown5,
};

static const u8 *const sRemainingItemsHintTexts5[] __attribute__((aligned(4), used)) =
{
    BattlePyramid_Text_ZeroItemsRemaining5,
    BattlePyramid_Text_OneItemRemaining5,
    BattlePyramid_Text_TwoItemsRemaining5,
    BattlePyramid_Text_ThreeItemsRemaining5,
    BattlePyramid_Text_FourItemsRemaining5,
    BattlePyramid_Text_FiveItemsRemaining5,
    BattlePyramid_Text_SixItemsRemaining5,
    BattlePyramid_Text_SevenItemsRemaining5,
    BattlePyramid_Text_EightItemsRemaining5,
};

static const u8 *const sRemainingTrainersHintTexts5[] __attribute__((aligned(4), used)) =
{
    BattlePyramid_Text_ZeroTrainersRemaining5,
    BattlePyramid_Text_OneTrainersRemaining5,
    BattlePyramid_Text_TwoTrainersRemaining5,
    BattlePyramid_Text_ThreeTrainersRemaining5,
    BattlePyramid_Text_FourTrainersRemaining5,
    BattlePyramid_Text_FiveTrainersRemaining5,
    BattlePyramid_Text_SixTrainersRemaining5,
    BattlePyramid_Text_SevenTrainersRemaining5,
};

static const u8 *const sExitDirectionHintTexts6[] __attribute__((aligned(4), used)) =
{
    BattlePyramid_Text_ExitHintUp6,
    BattlePyramid_Text_ExitHintLeft6,
    BattlePyramid_Text_ExitHintRight6,
    BattlePyramid_Text_ExitHintDown6,
};

static const u8 *const sRemainingItemsHintTexts6[] __attribute__((aligned(4), used)) =
{
    BattlePyramid_Text_ZeroItemsRemaining6,
    BattlePyramid_Text_OneItemRemaining6,
    BattlePyramid_Text_TwoItemsRemaining6,
    BattlePyramid_Text_ThreeItemsRemaining6,
    BattlePyramid_Text_FourItemsRemaining6,
    BattlePyramid_Text_FiveItemsRemaining6,
    BattlePyramid_Text_SixItemsRemaining6,
    BattlePyramid_Text_SevenItemsRemaining6,
    BattlePyramid_Text_EightItemsRemaining6,
};

static const u8 *const sRemainingTrainersHintTexts6[] __attribute__((aligned(4), used)) =
{
    BattlePyramid_Text_ZeroTrainersRemaining6,
    BattlePyramid_Text_OneTrainersRemaining6,
    BattlePyramid_Text_TwoTrainersRemaining6,
    BattlePyramid_Text_ThreeTrainersRemaining6,
    BattlePyramid_Text_FourTrainersRemaining6,
    BattlePyramid_Text_FiveTrainersRemaining6,
    BattlePyramid_Text_SixTrainersRemaining6,
    BattlePyramid_Text_SevenTrainersRemaining6,
};

static const u8 *const *const sPostBattleHintTexts1[] __attribute__((aligned(4), used)) =
{
    sExitDirectionHintTexts1,
    sRemainingItemsHintTexts1,
    sRemainingTrainersHintTexts1,
};

static const u8 *const *const sPostBattleHintTexts2[] __attribute__((aligned(4), used)) =
{
    sExitDirectionHintTexts2,
    sRemainingItemsHintTexts2,
    sRemainingTrainersHintTexts2,
};

static const u8 *const *const sPostBattleHintTexts3[] __attribute__((aligned(4), used)) =
{
    sExitDirectionHintTexts3,
    sRemainingItemsHintTexts3,
    sRemainingTrainersHintTexts3,
};

static const u8 *const *const sPostBattleHintTexts4[] __attribute__((aligned(4), used)) =
{
    sExitDirectionHintTexts4,
    sRemainingItemsHintTexts4,
    sRemainingTrainersHintTexts4,
};

static const u8 *const *const sPostBattleHintTexts5[] __attribute__((aligned(4), used)) =
{
    sExitDirectionHintTexts5,
    sRemainingItemsHintTexts5,
    sRemainingTrainersHintTexts5,
};

static const u8 *const *const sPostBattleHintTexts6[] __attribute__((aligned(4), used)) =
{
    sExitDirectionHintTexts6,
    sRemainingItemsHintTexts6,
    sRemainingTrainersHintTexts6,
};

static const u8 *const *const *const sPostBattleTexts[] __attribute__((aligned(4), used)) =
{
    sPostBattleHintTexts1,
    sPostBattleHintTexts2,
    sPostBattleHintTexts3,
    sPostBattleHintTexts4,
    sPostBattleHintTexts5,
    sPostBattleHintTexts6,
};

static const u8 sHintTextTypes[] __attribute__((aligned(1), used)) =
{
    HINT_EXIT_SHORT_REMAINING_TRAINERS,
    HINT_EXIT_SHORT_REMAINING_ITEMS,
    HINT_EXIT_MEDIUM_REMAINING_TRAINERS,
    HINT_EXIT_MEDIUM_REMAINING_ITEMS,
    HINT_EXIT_FAR_REMAINING_TRAINERS,
    HINT_EXIT_FAR_REMAINING_ITEMS,
    HINT_EXIT_SHORT_REMAINING_TRAINERS,
    HINT_EXIT_SHORT_REMAINING_ITEMS,
};

static void (*const sBattlePyramidFunctions[])(void) __attribute__((aligned(4), used)) =
{
    [BATTLE_PYRAMID_FUNC_INIT] = InitPyramidChallenge,
    [BATTLE_PYRAMID_FUNC_GET_DATA] = GetBattlePyramidData,
    [BATTLE_PYRAMID_FUNC_SET_DATA] = SetBattlePyramidData,
    [BATTLE_PYRAMID_FUNC_SAVE] = sub_081A8EB4,
    [BATTLE_PYRAMID_FUNC_SET_PRIZE] = SetBattlePyramidRewardItem,
    [BATTLE_PYRAMID_FUNC_GIVE_PRIZE] = GiveBattlePyramidRewardItem,
    [BATTLE_PYRAMID_FUNC_SEED_FLOOR] = SeedPyramidFloor,
    [BATTLE_PYRAMID_FUNC_SET_ITEM] = SetPickupItem,
    [BATTLE_PYRAMID_FUNC_HIDE_ITEM] = HidePyramidItem,
    [BATTLE_PYRAMID_FUNC_SET_TRAINERS] = InitPyramidFacilityTrainers,
    [BATTLE_PYRAMID_FUNC_SHOW_HINT_TEXT] = ShowPostBattleHintText,
    [BATTLE_PYRAMID_FUNC_UPDATE_STREAK] = UpdatePyramidWinStreak,
    [BATTLE_PYRAMID_FUNC_CURRENT_LOCATION] = GetInBattlePyramid,
    [BATTLE_PYRAMID_FUNC_UPDATE_LIGHT] = UpdatePyramidLightRadius,
    [BATTLE_PYRAMID_FUNC_CLEAR_HELD_ITEMS] = ClearPyramidPartyHeldItems,
    [BATTLE_PYRAMID_FUNC_SET_FLOOR_PALETTE] = SetPyramidFloorPalette,
    [BATTLE_PYRAMID_FUNC_START_MENU] = sub_081A95A0,
    [BATTLE_PYRAMID_FUNC_RESTORE_PARTY] = RestorePyramidPlayerParty,
};

static const u16 sShortStreakRewardItems[] __attribute__((aligned(2), used)) = {ITEM_HP_UP, ITEM_PROTEIN, ITEM_IRON, ITEM_CALCIUM, ITEM_CARBOS, ITEM_ZINC};

static const u16 sLongStreakRewardItems[] __attribute__((aligned(2), used)) = {ITEM_BRIGHT_POWDER, ITEM_WHITE_HERB, ITEM_QUICK_CLAW, ITEM_LEFTOVERS, ITEM_MENTAL_HERB, ITEM_KINGS_ROCK, ITEM_FOCUS_BAND, ITEM_SCOPE_LENS, ITEM_CHOICE_BAND};

static const u8 sBorderedSquareIds[][4] __attribute__((aligned(1), used)) =
{
    {1,   4, -1, -1},
    {0,   2,  5, -1},
    {1,   3,  6, -1},
    {2,   7, -1, -1},
    {0,   5,  8, -1},
    {1,   4,  6,  9},
    {2,   5,  7, 10},
    {3,   6, 11, -1},
    {4,   9, 12, -1},
    {5,   8, 10, 13},
    {6,   9, 11, 14},
    {7,  10, 15, -1},
    {8,  13, -1, -1},
    {9,  12, 14, -1},
    {10, 13, 15, -1},
    {11, 14, -1, -1},
};

static const u8 sPickupPercentages[PICKUP_ITEMS_PER_ROUND] __attribute__((aligned(1), used)) = {30, 40, 50, 60, 70, 80, 85, 90, 95, 100};
