#include "global.h"
#include "strings.h"
#include "event_scripts.h"
#include "mauville_old_man.h"
#include "constants/easy_chat.h"
#include "constants/game_stat.h"
#include "constants/moves.h"

static EWRAM_DATA u16 sUnusedPitchTableIndex = 0;
static EWRAM_DATA struct MauvilleManStoryteller *sStorytellerPtr = NULL;
static EWRAM_DATA u8 sStorytellerWindowId = 0;

static u8 sSelectedStory;

struct Story
{
    u8 stat;
    u8 minVal;
    const u8 *title;
    const u8 *action;
    const u8 *fullText;
};

// JP keeps these tables in their original order next to the mail-reader data.

// The Japanese default song uses a different set of Easy Chat words.
static const u16 sDefaultBardSongLyrics[NUM_BARD_SONG_WORDS] =
{
    EC_WORD_YET,
    EC_WORD_DIET,
    EC_WORD_SISTER,
    EC_WORD_SHAKY,
    EC_MOVE2(SPLASH),
    EC_MOVE2(STRUGGLE)
};

static const u8 *const sGiddyAdjectives[8] = {
    GiddyText_SoPretty,
    GiddyText_SoDarling,
    GiddyText_SoRelaxed,
    GiddyText_SoSunny,
    GiddyText_SoDesirable,
    GiddyText_SoExciting,
    GiddyText_SoAmusing,
    GiddyText_SoMagical
};

static const u8 *const sGiddyQuestions[8] = {
    GiddyText_ISoWantToGoOnAVacation,
    GiddyText_IBoughtCrayonsWith120Colors,
    GiddyText_WouldntItBeNiceIfWeCouldFloat,
    GiddyText_WhenYouWriteOnASandyBeach,
    GiddyText_WhatsTheBottomOfTheSeaLike,
    GiddyText_WhenYouSeeTheSettingSunDoesIt,
    GiddyText_LyingBackInTheGreenGrass,
    GiddyText_SecretBasesAreSoWonderful
};

// JP copies these Easy Chat groups from ROM rather than initializing them on the stack.
static const u32 sGiddyEasyChatGroups[6] =
{
    EC_GROUP_POKEMON,
    EC_GROUP_LIFESTYLE,
    EC_GROUP_HOBBIES,
    EC_GROUP_MOVE_1,
    EC_GROUP_MOVE_2,
    EC_GROUP_POKEMON_NATIONAL
};

static const struct Story sStorytellerStories[] = {
    // The 50 below is replaced with GAME_STAT_SAVED_GAME
    {
        50, 1,
        MauvilleCity_PokemonCenter_1F_Text_SavedGameTitle,
        MauvilleCity_PokemonCenter_1F_Text_SavedGameAction,
        MauvilleCity_PokemonCenter_1F_Text_SavedGameStory
    },
    {
        GAME_STAT_STARTED_TRENDS, 1,
        MauvilleCity_PokemonCenter_1F_Text_TrendsStartedTitle,
        MauvilleCity_PokemonCenter_1F_Text_TrendsStartedAction,
        MauvilleCity_PokemonCenter_1F_Text_TrendsStartedStory
    },
    {
        GAME_STAT_PLANTED_BERRIES, 1,
        MauvilleCity_PokemonCenter_1F_Text_BerriesPlantedTitle,
        MauvilleCity_PokemonCenter_1F_Text_BerriesPlantedAction,
        MauvilleCity_PokemonCenter_1F_Text_BerriesPlantedStory
    },
    {
        GAME_STAT_TRADED_BIKES, 1,
        MauvilleCity_PokemonCenter_1F_Text_BikeTradesTitle,
        MauvilleCity_PokemonCenter_1F_Text_BikeTradesAction,
        MauvilleCity_PokemonCenter_1F_Text_BikeTradesStory
    },
    {
        GAME_STAT_GOT_INTERVIEWED, 1,
        MauvilleCity_PokemonCenter_1F_Text_InterviewsTitle,
        MauvilleCity_PokemonCenter_1F_Text_InterviewsAction,
        MauvilleCity_PokemonCenter_1F_Text_InterviewsStory
    },
    {
        GAME_STAT_TRAINER_BATTLES, 1,
        MauvilleCity_PokemonCenter_1F_Text_TrainerBattlesTitle,
        MauvilleCity_PokemonCenter_1F_Text_TrainerBattlesAction,
        MauvilleCity_PokemonCenter_1F_Text_TrainerBattlesStory
    },
    {
        GAME_STAT_POKEMON_CAPTURES, 1,
        MauvilleCity_PokemonCenter_1F_Text_PokemonCaughtTitle,
        MauvilleCity_PokemonCenter_1F_Text_PokemonCaughtAction,
        MauvilleCity_PokemonCenter_1F_Text_PokemonCaughtStory
    },
    {
        GAME_STAT_FISHING_ENCOUNTERS, 1,
        MauvilleCity_PokemonCenter_1F_Text_FishingPokemonCaughtTitle,
        MauvilleCity_PokemonCenter_1F_Text_FishingPokemonCaughtAction,
        MauvilleCity_PokemonCenter_1F_Text_FishingPokemonCaughtStory
    },
    {
        GAME_STAT_HATCHED_EGGS, 1,
        MauvilleCity_PokemonCenter_1F_Text_EggsHatchedTitle,
        MauvilleCity_PokemonCenter_1F_Text_EggsHatchedAction,
        MauvilleCity_PokemonCenter_1F_Text_EggsHatchedStory
    },
    {
        GAME_STAT_EVOLVED_POKEMON, 1,
        MauvilleCity_PokemonCenter_1F_Text_PokemonEvolvedTitle,
        MauvilleCity_PokemonCenter_1F_Text_PokemonEvolvedAction,
        MauvilleCity_PokemonCenter_1F_Text_PokemonEvolvedStory
    },
    {
        GAME_STAT_USED_POKECENTER, 1,
        MauvilleCity_PokemonCenter_1F_Text_UsedPokemonCenterTitle,
        MauvilleCity_PokemonCenter_1F_Text_UsedPokemonCenterAction,
        MauvilleCity_PokemonCenter_1F_Text_UsedPokemonCenterStory
    },
    {
        GAME_STAT_RESTED_AT_HOME, 1,
        MauvilleCity_PokemonCenter_1F_Text_RestedAtHomeTitle,
        MauvilleCity_PokemonCenter_1F_Text_RestedAtHomeAction,
        MauvilleCity_PokemonCenter_1F_Text_RestedAtHomeStory
    },
    {
        GAME_STAT_ENTERED_SAFARI_ZONE, 1,
        MauvilleCity_PokemonCenter_1F_Text_SafariGamesTitle,
        MauvilleCity_PokemonCenter_1F_Text_SafariGamesAction,
        MauvilleCity_PokemonCenter_1F_Text_SafariGamesStory
    },
    {
        GAME_STAT_USED_CUT, 1,
        MauvilleCity_PokemonCenter_1F_Text_UsedCutTitle,
        MauvilleCity_PokemonCenter_1F_Text_UsedCutAction,
        MauvilleCity_PokemonCenter_1F_Text_UsedCutStory
    },
    {
        GAME_STAT_USED_ROCK_SMASH, 1,
        MauvilleCity_PokemonCenter_1F_Text_UsedRockSmashTitle,
        MauvilleCity_PokemonCenter_1F_Text_UsedRockSmashAction,
        MauvilleCity_PokemonCenter_1F_Text_UsedRockSmashStory
    },
    {
        GAME_STAT_MOVED_SECRET_BASE, 1,
        MauvilleCity_PokemonCenter_1F_Text_MovedBasesTitle,
        MauvilleCity_PokemonCenter_1F_Text_MovedBasesAction,
        MauvilleCity_PokemonCenter_1F_Text_MovedBasesStory
    },
    {
        GAME_STAT_USED_SPLASH, 1,
        MauvilleCity_PokemonCenter_1F_Text_UsedSplashTitle,
        MauvilleCity_PokemonCenter_1F_Text_UsedSplashAction,
        MauvilleCity_PokemonCenter_1F_Text_UsedSplashStory
    },
    {
        GAME_STAT_USED_STRUGGLE, 1,
        MauvilleCity_PokemonCenter_1F_Text_UsedStruggleTitle,
        MauvilleCity_PokemonCenter_1F_Text_UsedStruggleAction,
        MauvilleCity_PokemonCenter_1F_Text_UsedStruggleStory
    },
    {
        GAME_STAT_SLOT_JACKPOTS, 1,
        MauvilleCity_PokemonCenter_1F_Text_SlotJackpotsTitle,
        MauvilleCity_PokemonCenter_1F_Text_SlotJackpotsAction,
        MauvilleCity_PokemonCenter_1F_Text_SlotJackpotsStory
    },
    {
        GAME_STAT_CONSECUTIVE_ROULETTE_WINS, 2,
        MauvilleCity_PokemonCenter_1F_Text_RouletteWinsTitle,
        MauvilleCity_PokemonCenter_1F_Text_RouletteWinsAction,
        MauvilleCity_PokemonCenter_1F_Text_RouletteWinsStory
    },
    {
        GAME_STAT_ENTERED_BATTLE_TOWER, 1,
        MauvilleCity_PokemonCenter_1F_Text_BattleTowerChallengesTitle,
        MauvilleCity_PokemonCenter_1F_Text_BattleTowerChallengesAction,
        MauvilleCity_PokemonCenter_1F_Text_BattleTowerChallengesStory
    },
    {
        GAME_STAT_POKEBLOCKS, 1,
        MauvilleCity_PokemonCenter_1F_Text_MadePokeblocksTitle,
        MauvilleCity_PokemonCenter_1F_Text_MadePokeblocksAction,
        MauvilleCity_PokemonCenter_1F_Text_MadePokeblocksStory
    },
    {
        GAME_STAT_ENTERED_CONTEST, 1,
        MauvilleCity_PokemonCenter_1F_Text_EnteredContestsTitle,
        MauvilleCity_PokemonCenter_1F_Text_EnteredContestsAction,
        MauvilleCity_PokemonCenter_1F_Text_EnteredContestsStory
    },
    {
        GAME_STAT_WON_CONTEST, 1,
        MauvilleCity_PokemonCenter_1F_Text_WonContestsTitle,
        MauvilleCity_PokemonCenter_1F_Text_WonContestsAction,
        MauvilleCity_PokemonCenter_1F_Text_WonContestsStory
    },
    {
        GAME_STAT_SHOPPED, 1,
        MauvilleCity_PokemonCenter_1F_Text_TimesShoppedTitle,
        MauvilleCity_PokemonCenter_1F_Text_TimesShoppedAction,
        MauvilleCity_PokemonCenter_1F_Text_TimesShoppedStory
    },
    {
        GAME_STAT_USED_ITEMFINDER, 1,
        MauvilleCity_PokemonCenter_1F_Text_UsedItemFinderTitle,
        MauvilleCity_PokemonCenter_1F_Text_UsedItemFinderAction,
        MauvilleCity_PokemonCenter_1F_Text_UsedItemFinderStory
    },
    {
        GAME_STAT_GOT_RAINED_ON, 1,
        MauvilleCity_PokemonCenter_1F_Text_TimesRainedTitle,
        MauvilleCity_PokemonCenter_1F_Text_TimesRainedAction,
        MauvilleCity_PokemonCenter_1F_Text_TimesRainedStory
    },
    {
        GAME_STAT_CHECKED_POKEDEX, 1,
        MauvilleCity_PokemonCenter_1F_Text_CheckedPokedexTitle,
        MauvilleCity_PokemonCenter_1F_Text_CheckedPokedexAction,
        MauvilleCity_PokemonCenter_1F_Text_CheckedPokedexStory
    },
    {
        GAME_STAT_RECEIVED_RIBBONS, 1,
        MauvilleCity_PokemonCenter_1F_Text_ReceivedRibbonsTitle,
        MauvilleCity_PokemonCenter_1F_Text_ReceivedRibbonsAction,
        MauvilleCity_PokemonCenter_1F_Text_ReceivedRibbonsStory
    },
    {
        GAME_STAT_JUMPED_DOWN_LEDGES, 1,
        MauvilleCity_PokemonCenter_1F_Text_LedgesJumpedTitle,
        MauvilleCity_PokemonCenter_1F_Text_LedgesJumpedAction,
        MauvilleCity_PokemonCenter_1F_Text_LedgesJumpedStory
    },
    {
        GAME_STAT_WATCHED_TV, 1,
        MauvilleCity_PokemonCenter_1F_Text_TVWatchedTitle,
        MauvilleCity_PokemonCenter_1F_Text_TVWatchedAction,
        MauvilleCity_PokemonCenter_1F_Text_TVWatchedStory
    },
    {
        GAME_STAT_CHECKED_CLOCK, 1,
        MauvilleCity_PokemonCenter_1F_Text_CheckedClockTitle,
        MauvilleCity_PokemonCenter_1F_Text_CheckedClockAction,
        MauvilleCity_PokemonCenter_1F_Text_CheckedClockStory
    },
    {
        GAME_STAT_WON_POKEMON_LOTTERY, 1,
        MauvilleCity_PokemonCenter_1F_Text_WonLotteryTitle,
        MauvilleCity_PokemonCenter_1F_Text_WonLotteryAction,
        MauvilleCity_PokemonCenter_1F_Text_WonLotteryStory
    },
    {
        GAME_STAT_USED_DAYCARE, 1,
        MauvilleCity_PokemonCenter_1F_Text_UsedDaycareTitle,
        MauvilleCity_PokemonCenter_1F_Text_UsedDaycareAction,
        MauvilleCity_PokemonCenter_1F_Text_UsedDaycareStory
    },
    {
        GAME_STAT_RODE_CABLE_CAR, 1,
        MauvilleCity_PokemonCenter_1F_Text_RodeCableCarTitle,
        MauvilleCity_PokemonCenter_1F_Text_RodeCableCarAction,
        MauvilleCity_PokemonCenter_1F_Text_RodeCableCarStory
    },
    {
        GAME_STAT_ENTERED_HOT_SPRINGS, 1,
        MauvilleCity_PokemonCenter_1F_Text_HotSpringsTitle,
        MauvilleCity_PokemonCenter_1F_Text_HotSpringsAction,
        MauvilleCity_PokemonCenter_1F_Text_HotSpringsStory
    }
};

static const s32 sNumStories = ARRAY_COUNT(sStorytellerStories);
static const u32 sUnused = 8;

__attribute__((naked)) void SetupBard(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, lr}\n\t"
        "	ldr r0, _08120600\n\t"
        "	ldr r2, [r0]\n\t"
        "	ldr r1, _08120604\n\t"
        "	adds r0, r2, r1\n\t"
        "	movs r1, #0\n\t"
        "	strb r1, [r0]\n\t"
        "	ldr r3, _08120608\n\t"
        "	adds r0, r2, r3\n\t"
        "	strb r1, [r0]\n\t"
        "	ldr r0, _0812060C\n\t"
        "	ldrb r1, [r0]\n\t"
        "	adds r3, #1\n\t"
        "	adds r0, r2, r3\n\t"
        "	strb r1, [r0]\n\t"
        "	movs r3, #0\n\t"
        "	ldr r0, _08120610\n\t"
        "	adds r2, r2, r0\n\t"
        "	ldr r4, _08120614\n\t"
        "_081205E6:\n\t"
        "	lsls r0, r3, #1\n\t"
        "	adds r1, r2, r0\n\t"
        "	adds r0, r0, r4\n\t"
        "	ldrh r0, [r0]\n\t"
        "	strh r0, [r1]\n\t"
        "	adds r0, r3, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r3, r0, #0x10\n\t"
        "	cmp r3, #5\n\t"
        "	bls _081205E6\n\t"
        "	pop {r4}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_08120600: .4byte gSaveBlock1Ptr\n\t"
        "_08120604: .4byte 0x00002E28\n\t"
        "_08120608: .4byte 0x00002E51\n\t"
        "_0812060C: .4byte gGameLanguage\n\t"
        "_08120610: .4byte 0x00002E2A\n\t"
        "_08120614: .4byte sDefaultBardSongLyrics\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void SetupHipster(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	ldr r0, _08120630\n\t"
        "	ldr r1, [r0]\n\t"
        "	ldr r0, _08120634\n\t"
        "	adds r1, r1, r0\n\t"
        "	movs r2, #0\n\t"
        "	movs r0, #1\n\t"
        "	strb r0, [r1]\n\t"
        "	strb r2, [r1, #1]\n\t"
        "	ldr r0, _08120638\n\t"
        "	ldrb r0, [r0]\n\t"
        "	strb r0, [r1, #2]\n\t"
        "	bx lr\n\t"
        "	.align 2, 0\n\t"
        "_08120630: .4byte gSaveBlock1Ptr\n\t"
        "_08120634: .4byte 0x00002E28\n\t"
        "_08120638: .4byte gGameLanguage\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void ResetStorytellerFlag(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	bl StorytellerSetup\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void SetupGiddy(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	ldr r0, _08120664\n\t"
        "	ldr r1, [r0]\n\t"
        "	ldr r0, _08120668\n\t"
        "	adds r2, r1, r0\n\t"
        "	movs r3, #0\n\t"
        "	movs r0, #4\n\t"
        "	strb r0, [r2]\n\t"
        "	strb r3, [r2, #1]\n\t"
        "	ldr r0, _0812066C\n\t"
        "	ldrb r0, [r0]\n\t"
        "	ldr r2, _08120670\n\t"
        "	adds r1, r1, r2\n\t"
        "	strb r0, [r1]\n\t"
        "	bx lr\n\t"
        "	.align 2, 0\n\t"
        "_08120664: .4byte gSaveBlock1Ptr\n\t"
        "_08120668: .4byte 0x00002E28\n\t"
        "_0812066C: .4byte gGameLanguage\n\t"
        "_08120670: .4byte 0x00002E48\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void ResetTraderFlag(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	bl TraderSetup\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void SetMauvilleOldMan()
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	ldr r0, _081206A8\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrb r1, [r0, #0xb]\n\t"
        "	lsls r1, r1, #8\n\t"
        "	ldrb r0, [r0, #0xa]\n\t"
        "	orrs r0, r1\n\t"
        "	movs r1, #0xa\n\t"
        "	bl __umodsi3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x11\n\t"
        "	cmp r0, #4\n\t"
        "	bhi _081206E0\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _081206AC\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	mov pc, r0\n\t"
        "	.align 2, 0\n\t"
        "_081206A8: .4byte gSaveBlock2Ptr\n\t"
        "_081206AC: .4byte _081206B0\n\t"
        "_081206B0:\n\t"
        "	.4byte _081206C4\n\t"
        "	.4byte _081206CA\n\t"
        "	.4byte _081206D0\n\t"
        "	.4byte _081206D6\n\t"
        "	.4byte _081206DC\n\t"
        "_081206C4:\n\t"
        "	bl SetupBard\n\t"
        "	b _081206E0\n\t"
        "_081206CA:\n\t"
        "	bl SetupHipster\n\t"
        "	b _081206E0\n\t"
        "_081206D0:\n\t"
        "	bl ResetTraderFlag\n\t"
        "	b _081206E0\n\t"
        "_081206D6:\n\t"
        "	bl ResetStorytellerFlag\n\t"
        "	b _081206E0\n\t"
        "_081206DC:\n\t"
        "	bl SetupGiddy\n\t"
        "_081206E0:\n\t"
        "	bl SetMauvilleOldManObjEventGfx\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) u8 GetCurrentMauvilleOldMan()
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	ldr r0, _081206F4\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _081206F8\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	bx lr\n\t"
        "	.align 2, 0\n\t"
        "_081206F4: .4byte gSaveBlock1Ptr\n\t"
        "_081206F8: .4byte 0x00002E28\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void Script_GetCurrentMauvilleMan(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, lr}\n\t"
        "	ldr r4, _08120710\n\t"
        "	bl GetCurrentMauvilleOldMan\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	strh r0, [r4]\n\t"
        "	pop {r4}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_08120710: .4byte gSpecialVar_Result\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void HasBardSongBeenChanged(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	ldr r1, _08120724\n\t"
        "	ldr r0, _08120728\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r2, _0812072C\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrb r0, [r0]\n\t"
        "	strh r0, [r1]\n\t"
        "	bx lr\n\t"
        "	.align 2, 0\n\t"
        "_08120724: .4byte gSpecialVar_Result\n\t"
        "_08120728: .4byte gSaveBlock1Ptr\n\t"
        "_0812072C: .4byte 0x00002E51\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void SaveBardSongLyrics(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	ldr r0, _0812078C\n\t"
        "	ldr r4, [r0]\n\t"
        "	ldr r0, _08120790\n\t"
        "	adds r6, r4, r0\n\t"
        "	ldr r1, _08120794\n\t"
        "	adds r0, r4, r1\n\t"
        "	ldr r5, _08120798\n\t"
        "	ldr r1, [r5]\n\t"
        "	bl StringCopy\n\t"
        "	movs r2, #0\n\t"
        "	ldr r0, _0812079C\n\t"
        "	adds r4, r4, r0\n\t"
        "_0812074C:\n\t"
        "	adds r1, r4, r2\n\t"
        "	ldr r0, [r5]\n\t"
        "	adds r0, #0xa\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrb r0, [r0]\n\t"
        "	strb r0, [r1]\n\t"
        "	adds r0, r2, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r2, r0, #0x10\n\t"
        "	cmp r2, #3\n\t"
        "	bls _0812074C\n\t"
        "	movs r2, #0\n\t"
        "	adds r5, r6, #0\n\t"
        "	adds r5, #0x29\n\t"
        "	adds r3, r6, #2\n\t"
        "	adds r4, r6, #0\n\t"
        "	adds r4, #0xe\n\t"
        "_0812076E:\n\t"
        "	lsls r0, r2, #1\n\t"
        "	adds r1, r3, r0\n\t"
        "	adds r0, r4, r0\n\t"
        "	ldrh r0, [r0]\n\t"
        "	strh r0, [r1]\n\t"
        "	adds r0, r2, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r2, r0, #0x10\n\t"
        "	cmp r2, #5\n\t"
        "	bls _0812076E\n\t"
        "	movs r0, #1\n\t"
        "	strb r0, [r5]\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_0812078C: .4byte gSaveBlock1Ptr\n\t"
        "_08120790: .4byte 0x00002E28\n\t"
        "_08120794: .4byte 0x00002E42\n\t"
        "_08120798: .4byte gSaveBlock2Ptr\n\t"
        "_0812079C: .4byte 0x00002E4D\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void PrepareSongText(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	ldr r0, _0812080C\n\t"
        "	ldr r1, [r0]\n\t"
        "	ldr r0, _08120810\n\t"
        "	ldrh r0, [r0]\n\t"
        "	ldr r2, _08120814\n\t"
        "	adds r4, r1, r2\n\t"
        "	cmp r0, #0\n\t"
        "	bne _081207B6\n\t"
        "	ldr r0, _08120818\n\t"
        "	adds r4, r1, r0\n\t"
        "_081207B6:\n\t"
        "	ldr r2, _0812081C\n\t"
        "	movs r5, #0\n\t"
        "_081207BA:\n\t"
        "	ldrh r1, [r4]\n\t"
        "	adds r4, #2\n\t"
        "	adds r0, r2, #0\n\t"
        "	bl CopyEasyChatWord\n\t"
        "	adds r2, r0, #0\n\t"
        "	movs r0, #0\n\t"
        "	strb r0, [r2]\n\t"
        "	adds r2, #1\n\t"
        "	ldrh r1, [r4]\n\t"
        "	adds r4, #2\n\t"
        "	adds r0, r2, #0\n\t"
        "	bl CopyEasyChatWord\n\t"
        "	adds r2, r0, #0\n\t"
        "	movs r0, #0xfe\n\t"
        "	strb r0, [r2]\n\t"
        "	adds r2, #1\n\t"
        "	ldrh r1, [r4]\n\t"
        "	adds r4, #2\n\t"
        "	adds r0, r2, #0\n\t"
        "	bl CopyEasyChatWord\n\t"
        "	adds r2, r0, #0\n\t"
        "	cmp r5, #0\n\t"
        "	bne _081207FA\n\t"
        "	movs r0, #0xfc\n\t"
        "	strb r0, [r2]\n\t"
        "	adds r2, #1\n\t"
        "	movs r0, #0xf\n\t"
        "	strb r0, [r2]\n\t"
        "	adds r2, #1\n\t"
        "_081207FA:\n\t"
        "	adds r0, r5, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r5, r0, #0x10\n\t"
        "	cmp r5, #1\n\t"
        "	bls _081207BA\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_0812080C: .4byte gSaveBlock1Ptr\n\t"
        "_08120810: .4byte gSpecialVar_0x8004\n\t"
        "_08120814: .4byte 0x00002E36\n\t"
        "_08120818: .4byte 0x00002E2A\n\t"
        "_0812081C: .4byte gStringVar4\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void PlayBardSong(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	ldr r0, _08120834\n\t"
        "	ldrb r0, [r0]\n\t"
        "	bl StartBardSong\n\t"
        "	bl ScriptContext_Stop\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_08120834: .4byte gSpecialVar_0x8004\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void HasHipsterTaughtWord(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	ldr r1, _08120848\n\t"
        "	ldr r0, _0812084C\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r2, _08120850\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldrb r0, [r0, #1]\n\t"
        "	strh r0, [r1]\n\t"
        "	bx lr\n\t"
        "	.align 2, 0\n\t"
        "_08120848: .4byte gSpecialVar_Result\n\t"
        "_0812084C: .4byte gSaveBlock1Ptr\n\t"
        "_08120850: .4byte 0x00002E28\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void SetHipsterTaughtWord(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	ldr r0, _08120864\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _08120868\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #1\n\t"
        "	strb r1, [r0, #1]\n\t"
        "	bx lr\n\t"
        "	.align 2, 0\n\t"
        "_08120864: .4byte gSaveBlock1Ptr\n\t"
        "_08120868: .4byte 0x00002E28\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void HipsterTryTeachWord(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	bl UnlockRandomTrendySaying\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r1, r0, #0x10\n\t"
        "	ldr r0, _08120884\n\t"
        "	cmp r1, r0\n\t"
        "	bne _0812088C\n\t"
        "	ldr r1, _08120888\n\t"
        "	movs r0, #0\n\t"
        "	b _08120896\n\t"
        "	.align 2, 0\n\t"
        "_08120884: .4byte 0x0000FFFF\n\t"
        "_08120888: .4byte gSpecialVar_Result\n\t"
        "_0812088C:\n\t"
        "	ldr r0, _0812089C\n\t"
        "	bl CopyEasyChatWord\n\t"
        "	ldr r1, _081208A0\n\t"
        "	movs r0, #1\n\t"
        "_08120896:\n\t"
        "	strh r0, [r1]\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_0812089C: .4byte gStringVar1\n\t"
        "_081208A0: .4byte gSpecialVar_Result\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void GiddyShouldTellAnotherTale(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	ldr r0, _081208C0\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _081208C4\n\t"
        "	adds r2, r0, r1\n\t"
        "	ldrb r0, [r2, #1]\n\t"
        "	cmp r0, #0xa\n\t"
        "	bne _081208CC\n\t"
        "	ldr r1, _081208C8\n\t"
        "	movs r0, #0\n\t"
        "	strh r0, [r1]\n\t"
        "	strb r0, [r2, #1]\n\t"
        "	b _081208D2\n\t"
        "	.align 2, 0\n\t"
        "_081208C0: .4byte gSaveBlock1Ptr\n\t"
        "_081208C4: .4byte 0x00002E28\n\t"
        "_081208C8: .4byte gSpecialVar_Result\n\t"
        "_081208CC:\n\t"
        "	ldr r1, _081208D8\n\t"
        "	movs r0, #1\n\t"
        "	strh r0, [r1]\n\t"
        "_081208D2:\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081208D8: .4byte gSpecialVar_Result\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void GenerateGiddyLine(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	ldr r0, _08120940\n\t"
        "	ldr r4, [r0]\n\t"
        "	ldr r0, _08120944\n\t"
        "	adds r5, r4, r0\n\t"
        "	ldrb r0, [r5, #1]\n\t"
        "	cmp r0, #0\n\t"
        "	bne _081208F0\n\t"
        "	bl InitGiddyTaleList\n\t"
        "_081208F0:\n\t"
        "	ldrb r0, [r5, #1]\n\t"
        "	lsls r0, r0, #1\n\t"
        "	ldr r1, _08120948\n\t"
        "	adds r6, r4, r1\n\t"
        "	adds r0, r6, r0\n\t"
        "	ldrh r1, [r0]\n\t"
        "	ldr r0, _0812094C\n\t"
        "	cmp r1, r0\n\t"
        "	beq _08120960\n\t"
        "	bl Random\n\t"
        "	adds r4, r0, #0\n\t"
        "	lsls r4, r4, #0x10\n\t"
        "	lsrs r4, r4, #0x10\n\t"
        "	movs r0, #7\n\t"
        "	ands r4, r0\n\t"
        "	ldr r0, _08120950\n\t"
        "	ldrb r1, [r5, #1]\n\t"
        "	lsls r1, r1, #1\n\t"
        "	adds r1, r6, r1\n\t"
        "	ldrh r1, [r1]\n\t"
        "	bl CopyEasyChatWord\n\t"
        "	adds r2, r0, #0\n\t"
        "	ldr r1, _08120954\n\t"
        "	bl StringCopy\n\t"
        "	adds r2, r0, #0\n\t"
        "	ldr r0, _08120958\n\t"
        "	lsls r4, r4, #2\n\t"
        "	adds r4, r4, r0\n\t"
        "	ldr r1, [r4]\n\t"
        "	adds r0, r2, #0\n\t"
        "	bl StringCopy\n\t"
        "	adds r2, r0, #0\n\t"
        "	ldr r1, _0812095C\n\t"
        "	bl StringCopy\n\t"
        "	b _08120982\n\t"
        "	.align 2, 0\n\t"
        "_08120940: .4byte gSaveBlock1Ptr\n\t"
        "_08120944: .4byte 0x00002E28\n\t"
        "_08120948: .4byte 0x00002E2C\n\t"
        "_0812094C: .4byte 0x0000FFFF\n\t"
        "_08120950: .4byte gStringVar4\n\t"
        "_08120954: .4byte GiddyText_Is\n\t"
        "_08120958: .4byte sGiddyAdjectives\n\t"
        "_0812095C: .4byte GiddyText_DontYouAgree\n\t"
        "_08120960:\n\t"
        "	ldr r0, _0812099C\n\t"
        "	ldr r3, _081209A0\n\t"
        "	ldrb r2, [r5, #2]\n\t"
        "	adds r1, r2, #1\n\t"
        "	strb r1, [r5, #2]\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	lsrs r2, r2, #0x18\n\t"
        "	movs r6, #0xb9\n\t"
        "	lsls r6, r6, #6\n\t"
        "	adds r1, r4, r6\n\t"
        "	adds r1, r1, r2\n\t"
        "	ldrb r1, [r1]\n\t"
        "	lsls r1, r1, #2\n\t"
        "	adds r1, r1, r3\n\t"
        "	ldr r1, [r1]\n\t"
        "	bl StringCopy\n\t"
        "_08120982:\n\t"
        "	bl Random\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	movs r1, #0xa\n\t"
        "	bl __umodsi3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	bne _081209A4\n\t"
        "	movs r0, #0xa\n\t"
        "	b _081209A8\n\t"
        "	.align 2, 0\n\t"
        "_0812099C: .4byte gStringVar4\n\t"
        "_081209A0: .4byte sGiddyQuestions\n\t"
        "_081209A4:\n\t"
        "	ldrb r0, [r5, #1]\n\t"
        "	adds r0, #1\n\t"
        "_081209A8:\n\t"
        "	strb r0, [r5, #1]\n\t"
        "	ldr r1, _081209B8\n\t"
        "	movs r0, #1\n\t"
        "	strh r0, [r1]\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081209B8: .4byte gSpecialVar_Result\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void InitGiddyTaleList(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sl\n\t"
        "	mov r6, sb\n\t"
        "	mov r5, r8\n\t"
        "	push {r5, r6, r7}\n\t"
        "	sub sp, #0x1c\n\t"
        "	ldr r0, _08120A8C\n\t"
        "	ldr r4, [r0]\n\t"
        "	ldr r0, _08120A90\n\t"
        "	adds r0, r4, r0\n\t"
        "	str r0, [sp, #0x18]\n\t"
        "	ldr r1, _08120A94\n\t"
        "	mov r0, sp\n\t"
        "	movs r2, #0x18\n\t"
        "	bl memcpy\n\t"
        "	movs r5, #0\n\t"
        "	movs r1, #2\n\t"
        "	add r1, sp\n\t"
        "	mov r8, r1\n\t"
        "	movs r2, #0xb9\n\t"
        "	lsls r2, r2, #6\n\t"
        "	adds r3, r4, r2\n\t"
        "	adds r1, r3, #0\n\t"
        "_081209EC:\n\t"
        "	adds r0, r3, r5\n\t"
        "	strb r5, [r0]\n\t"
        "	adds r0, r5, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r5, r0, #0x10\n\t"
        "	cmp r5, #7\n\t"
        "	bls _081209EC\n\t"
        "	movs r5, #0\n\t"
        "	ldr r3, [sp, #0x18]\n\t"
        "	adds r3, #4\n\t"
        "	mov sb, r3\n\t"
        "	adds r6, r1, #0\n\t"
        "_08120A04:\n\t"
        "	bl Random\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	adds r4, r5, #1\n\t"
        "	adds r1, r4, #0\n\t"
        "	bl __modsi3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r1, r0, #0x10\n\t"
        "	adds r2, r6, r5\n\t"
        "	ldrb r7, [r2]\n\t"
        "	adds r1, r6, r1\n\t"
        "	ldrb r0, [r1]\n\t"
        "	strb r0, [r2]\n\t"
        "	strb r7, [r1]\n\t"
        "	lsls r4, r4, #0x10\n\t"
        "	lsrs r5, r4, #0x10\n\t"
        "	cmp r5, #7\n\t"
        "	bls _08120A04\n\t"
        "	movs r0, #0\n\t"
        "	mov sl, r0\n\t"
        "	movs r5, #0\n\t"
        "_08120A32:\n\t"
        "	lsls r4, r5, #2\n\t"
        "	mov r1, sp\n\t"
        "	adds r0, r1, r4\n\t"
        "	ldrb r0, [r0]\n\t"
        "	bl EasyChat_GetNumWordsInGroup\n\t"
        "	add r4, r8\n\t"
        "	strh r0, [r4]\n\t"
        "	add r0, sl\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	mov sl, r0\n\t"
        "	adds r0, r5, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r5, r0, #0x10\n\t"
        "	cmp r5, #5\n\t"
        "	bls _08120A32\n\t"
        "	movs r0, #0\n\t"
        "	ldr r2, [sp, #0x18]\n\t"
        "	strb r0, [r2, #2]\n\t"
        "	movs r7, #0\n\t"
        "	movs r5, #0\n\t"
        "_08120A5E:\n\t"
        "	bl Random\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	movs r1, #0xa\n\t"
        "	bl __umodsi3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r1, r0, #0x10\n\t"
        "	cmp r1, #2\n\t"
        "	bhi _08120A9C\n\t"
        "	cmp r7, #7\n\t"
        "	bhi _08120A9C\n\t"
        "	lsls r0, r5, #1\n\t"
        "	add r0, sb\n\t"
        "	ldr r1, _08120A98\n\t"
        "	strh r1, [r0]\n\t"
        "	adds r0, r7, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r7, r0, #0x10\n\t"
        "	adds r4, r5, #1\n\t"
        "	b _08120AEE\n\t"
        "	.align 2, 0\n\t"
        "_08120A8C: .4byte gSaveBlock1Ptr\n\t"
        "_08120A90: .4byte 0x00002E28\n\t"
        "_08120A94: .4byte sGiddyEasyChatGroups\n\t"
        "_08120A98: .4byte 0x0000FFFF\n\t"
        "_08120A9C:\n\t"
        "	bl Random\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	mov r1, sl\n\t"
        "	bl __umodsi3\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r2, r0, #0x10\n\t"
        "	movs r1, #0\n\t"
        "	adds r4, r5, #1\n\t"
        "	lsls r6, r5, #1\n\t"
        "	cmp r5, #5\n\t"
        "	bhi _08120AD8\n\t"
        "	mov r3, r8\n\t"
        "	ldrh r0, [r3]\n\t"
        "	b _08120ACE\n\t"
        "_08120ABE:\n\t"
        "	adds r0, r1, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r1, r0, #0x10\n\t"
        "	cmp r5, #5\n\t"
        "	bhi _08120AD8\n\t"
        "	lsls r0, r1, #2\n\t"
        "	adds r0, r3, r0\n\t"
        "	ldrh r0, [r0]\n\t"
        "_08120ACE:\n\t"
        "	subs r0, r2, r0\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r2, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	bgt _08120ABE\n\t"
        "_08120AD8:\n\t"
        "	cmp r1, #6\n\t"
        "	bne _08120ADE\n\t"
        "	movs r1, #0\n\t"
        "_08120ADE:\n\t"
        "	lsls r0, r1, #2\n\t"
        "	add r0, sp\n\t"
        "	ldrh r0, [r0]\n\t"
        "	bl GetRandomEasyChatWordFromUnlockedGroup\n\t"
        "	mov r2, sb\n\t"
        "	adds r1, r2, r6\n\t"
        "	strh r0, [r1]\n\t"
        "_08120AEE:\n\t"
        "	lsls r0, r4, #0x10\n\t"
        "	lsrs r5, r0, #0x10\n\t"
        "	cmp r5, #9\n\t"
        "	bls _08120A5E\n\t"
        "	add sp, #0x1c\n\t"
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

__attribute__((naked)) void ResetBardFlag(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	ldr r0, _08120B18\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _08120B1C\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #0\n\t"
        "	strb r1, [r0]\n\t"
        "	bx lr\n\t"
        "	.align 2, 0\n\t"
        "_08120B18: .4byte gSaveBlock1Ptr\n\t"
        "_08120B1C: .4byte 0x00002E51\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void ResetHipsterFlag(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	ldr r0, _08120B30\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _08120B34\n\t"
        "	adds r0, r0, r1\n\t"
        "	movs r1, #0\n\t"
        "	strb r1, [r0, #1]\n\t"
        "	bx lr\n\t"
        "	.align 2, 0\n\t"
        "_08120B30: .4byte gSaveBlock1Ptr\n\t"
        "_08120B34: .4byte 0x00002E28\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void SetupStoryteller(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	bl Trader_ResetFlag\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void SetupTrader(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	bl Storyteller_ResetFlag\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void ResetMauvilleOldManFlag()
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	bl GetCurrentMauvilleOldMan\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bhi _08120B96\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _08120B68\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	mov pc, r0\n\t"
        "	.align 2, 0\n\t"
        "_08120B68: .4byte _08120B6C\n\t"
        "_08120B6C:\n\t"
        "	.4byte _08120B80\n\t"
        "	.4byte _08120B86\n\t"
        "	.4byte _08120B92\n\t"
        "	.4byte _08120B8C\n\t"
        "	.4byte _08120B96\n\t"
        "_08120B80:\n\t"
        "	bl ResetBardFlag\n\t"
        "	b _08120B96\n\t"
        "_08120B86:\n\t"
        "	bl ResetHipsterFlag\n\t"
        "	b _08120B96\n\t"
        "_08120B8C:\n\t"
        "	bl SetupTrader\n\t"
        "	b _08120B96\n\t"
        "_08120B92:\n\t"
        "	bl SetupStoryteller\n\t"
        "_08120B96:\n\t"
        "	bl SetMauvilleOldManObjEventGfx\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void StartBardSong(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, lr}\n\t"
        "	adds r4, r0, #0\n\t"
        "	lsls r4, r4, #0x18\n\t"
        "	lsrs r4, r4, #0x18\n\t"
        "	ldr r0, _08120BC8\n\t"
        "	movs r1, #0x50\n\t"
        "	bl CreateTask\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	ldr r2, _08120BCC\n\t"
        "	lsls r1, r0, #2\n\t"
        "	adds r1, r1, r0\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r1, r2\n\t"
        "	strh r4, [r1, #0x12]\n\t"
        "	pop {r4}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_08120BC8: .4byte Task_BardSong + 1\n\t"
        "_08120BCC: .4byte gTasks\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void sub_08120BD0(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	ldr r1, _08120BD8\n\t"
        "	movs r0, #0\n\t"
        "	strb r0, [r1]\n\t"
        "	bx lr\n\t"
        "	.align 2, 0\n\t"
        "_08120BD8: .4byte gDisableTextPrinters\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void BardSong_TextSubPrinter(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	ldr r1, _08120BE4\n\t"
        "	movs r0, #1\n\t"
        "	strb r0, [r1]\n\t"
        "	bx lr\n\t"
        "	.align 2, 0\n\t"
        "_08120BE4: .4byte gDisableTextPrinters\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void DrawSongTextWindow(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	sub sp, #0xc\n\t"
        "	adds r5, r0, #0\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #0\n\t"
        "	bl DrawDialogueFrame\n\t"
        "	movs r0, #2\n\t"
        "	str r0, [sp]\n\t"
        "	movs r4, #1\n\t"
        "	str r4, [sp, #4]\n\t"
        "	ldr r0, _08120C24\n\t"
        "	str r0, [sp, #8]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #1\n\t"
        "	adds r2, r5, #0\n\t"
        "	movs r3, #0\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	ldr r0, _08120C28\n\t"
        "	strb r4, [r0]\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #3\n\t"
        "	bl CopyWindowToVram\n\t"
        "	add sp, #0xc\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_08120C24: .4byte BardSong_TextSubPrinter + 1\n\t"
        "_08120C28: .4byte gDisableTextPrinters\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void Task_BardSong(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r6, r0, #0x18\n\t"
        "	lsls r0, r6, #2\n\t"
        "	adds r0, r0, r6\n\t"
        "	lsls r0, r0, #3\n\t"
        "	ldr r1, _08120C50\n\t"
        "	adds r4, r0, r1\n\t"
        "	movs r1, #8\n\t"
        "	ldrsh r0, [r4, r1]\n\t"
        "	cmp r0, #5\n\t"
        "	bls _08120C46\n\t"
        "	b _08120E0C\n\t"
        "_08120C46:\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _08120C54\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	mov pc, r0\n\t"
        "	.align 2, 0\n\t"
        "_08120C50: .4byte gTasks\n\t"
        "_08120C54: .4byte _08120C58\n\t"
        "_08120C58:\n\t"
        "	.4byte _08120C70\n\t"
        "	.4byte _08120C94\n\t"
        "	.4byte _08120CA4\n\t"
        "	.4byte _08120D4E\n\t"
        "	.4byte _08120DFC\n\t"
        "	.4byte _08120D3E\n\t"
        "_08120C70:\n\t"
        "	bl PrepareSongText\n\t"
        "	ldr r0, _08120C90\n\t"
        "	bl DrawSongTextWindow\n\t"
        "	movs r0, #0\n\t"
        "	strh r0, [r4, #0xa]\n\t"
        "	strh r0, [r4, #0xc]\n\t"
        "	strh r0, [r4, #0xe]\n\t"
        "	strh r0, [r4, #0x10]\n\t"
        "	movs r0, #4\n\t"
        "	bl FadeOutBGMTemporarily\n\t"
        "	movs r0, #1\n\t"
        "	b _08120E0A\n\t"
        "	.align 2, 0\n\t"
        "_08120C90: .4byte gStringVar4\n\t"
        "_08120C94:\n\t"
        "	bl IsBGMPausedOrStopped\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bne _08120CA0\n\t"
        "	b _08120E0C\n\t"
        "_08120CA0:\n\t"
        "	movs r0, #2\n\t"
        "	b _08120E0A\n\t"
        "_08120CA4:\n\t"
        "	ldr r0, _08120CC4\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r2, _08120CC8\n\t"
        "	adds r5, r0, r2\n\t"
        "	movs r0, #0xe\n\t"
        "	ldrsh r1, [r4, r0]\n\t"
        "	ldr r0, _08120CCC\n\t"
        "	adds r1, r1, r0\n\t"
        "	movs r3, #0\n\t"
        "	ldrb r0, [r1]\n\t"
        "	ldrh r2, [r4, #0x12]\n\t"
        "	ldr r7, _08120CD0\n\t"
        "	adds r6, r4, #0\n\t"
        "	adds r6, #8\n\t"
        "	b _08120CDE\n\t"
        "	.align 2, 0\n\t"
        "_08120CC4: .4byte gSaveBlock1Ptr\n\t"
        "_08120CC8: .4byte 0x00002E28\n\t"
        "_08120CCC: .4byte gStringVar4\n\t"
        "_08120CD0: .4byte sUnusedPitchTableIndex\n\t"
        "_08120CD4:\n\t"
        "	adds r1, #1\n\t"
        "	adds r0, r3, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r3, r0, #0x10\n\t"
        "	ldrb r0, [r1]\n\t"
        "_08120CDE:\n\t"
        "	cmp r0, #0\n\t"
        "	beq _08120CEE\n\t"
        "	cmp r0, #0xfe\n\t"
        "	beq _08120CEE\n\t"
        "	cmp r0, #0xfc\n\t"
        "	beq _08120CEE\n\t"
        "	cmp r0, #0xff\n\t"
        "	bne _08120CD4\n\t"
        "_08120CEE:\n\t"
        "	cmp r2, #0\n\t"
        "	bne _08120CFC\n\t"
        "	movs r2, #0x10\n\t"
        "	ldrsh r1, [r4, r2]\n\t"
        "	lsls r1, r1, #1\n\t"
        "	adds r0, r5, #2\n\t"
        "	b _08120D06\n\t"
        "_08120CFC:\n\t"
        "	movs r0, #0x10\n\t"
        "	ldrsh r1, [r4, r0]\n\t"
        "	lsls r1, r1, #1\n\t"
        "	adds r0, r5, #0\n\t"
        "	adds r0, #0xe\n\t"
        "_08120D06:\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrh r0, [r0]\n\t"
        "	movs r1, #3\n\t"
        "	ands r1, r0\n\t"
        "	lsrs r0, r0, #3\n\t"
        "	movs r2, #1\n\t"
        "	ands r0, r2\n\t"
        "	adds r1, r1, r0\n\t"
        "	strh r1, [r7]\n\t"
        "	ldrh r2, [r7]\n\t"
        "	adds r0, r6, #0\n\t"
        "	adds r1, r3, #0\n\t"
        "	bl CalcWordPitch\n\t"
        "	ldrh r0, [r4, #0x10]\n\t"
        "	adds r0, #1\n\t"
        "	movs r1, #0\n\t"
        "	strh r0, [r4, #0x10]\n\t"
        "	movs r2, #0xc\n\t"
        "	ldrsh r0, [r4, r2]\n\t"
        "	cmp r0, #0\n\t"
        "	bne _08120D36\n\t"
        "	movs r0, #3\n\t"
        "	b _08120D38\n\t"
        "_08120D36:\n\t"
        "	movs r0, #5\n\t"
        "_08120D38:\n\t"
        "	strh r0, [r4, #8]\n\t"
        "	strh r1, [r4, #0xa]\n\t"
        "	b _08120E0C\n\t"
        "_08120D3E:\n\t"
        "	ldrh r1, [r4, #0xc]\n\t"
        "	movs r2, #0xc\n\t"
        "	ldrsh r0, [r4, r2]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _08120E08\n\t"
        "	subs r0, r1, #1\n\t"
        "	strh r0, [r4, #0xc]\n\t"
        "	b _08120E0C\n\t"
        "_08120D4E:\n\t"
        "	ldr r1, _08120D70\n\t"
        "	movs r2, #0xe\n\t"
        "	ldrsh r0, [r4, r2]\n\t"
        "	adds r1, r0, r1\n\t"
        "	ldrb r5, [r1]\n\t"
        "	cmp r5, #0xff\n\t"
        "	bne _08120D74\n\t"
        "	movs r0, #6\n\t"
        "	bl FadeInBGM\n\t"
        "	bl ScriptContext_Enable\n\t"
        "	adds r0, r6, #0\n\t"
        "	bl DestroyTask\n\t"
        "	b _08120E0C\n\t"
        "	.align 2, 0\n\t"
        "_08120D70: .4byte gStringVar4\n\t"
        "_08120D74:\n\t"
        "	cmp r5, #0\n\t"
        "	bne _08120D8A\n\t"
        "	bl sub_08120BD0\n\t"
        "	ldrh r0, [r4, #0xe]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r4, #0xe]\n\t"
        "	movs r0, #2\n\t"
        "	strh r0, [r4, #8]\n\t"
        "	strh r5, [r4, #0xc]\n\t"
        "	b _08120E0C\n\t"
        "_08120D8A:\n\t"
        "	cmp r5, #0xfe\n\t"
        "	bne _08120D9E\n\t"
        "	ldrh r0, [r4, #0xe]\n\t"
        "	adds r0, #1\n\t"
        "	movs r1, #0\n\t"
        "	strh r0, [r4, #0xe]\n\t"
        "	movs r0, #2\n\t"
        "	strh r0, [r4, #8]\n\t"
        "	strh r1, [r4, #0xc]\n\t"
        "	b _08120E0C\n\t"
        "_08120D9E:\n\t"
        "	cmp r5, #0xfc\n\t"
        "	bne _08120DB2\n\t"
        "	ldrh r0, [r4, #0xe]\n\t"
        "	adds r0, #2\n\t"
        "	strh r0, [r4, #0xe]\n\t"
        "	movs r0, #2\n\t"
        "	strh r0, [r4, #8]\n\t"
        "	movs r0, #8\n\t"
        "	strh r0, [r4, #0xc]\n\t"
        "	b _08120E0C\n\t"
        "_08120DB2:\n\t"
        "	movs r2, #0xa\n\t"
        "	ldrsh r0, [r4, r2]\n\t"
        "	cmp r0, #1\n\t"
        "	beq _08120DD0\n\t"
        "	cmp r0, #1\n\t"
        "	bgt _08120DC4\n\t"
        "	cmp r0, #0\n\t"
        "	beq _08120DCA\n\t"
        "	b _08120E0C\n\t"
        "_08120DC4:\n\t"
        "	cmp r0, #2\n\t"
        "	beq _08120DE2\n\t"
        "	b _08120E0C\n\t"
        "_08120DCA:\n\t"
        "	bl sub_08120BD0\n\t"
        "	b _08120DDA\n\t"
        "_08120DD0:\n\t"
        "	adds r0, r4, #0\n\t"
        "	adds r0, #8\n\t"
        "	ldrb r1, [r1]\n\t"
        "	bl GetWordPhonemes\n\t"
        "_08120DDA:\n\t"
        "	ldrh r0, [r4, #0xa]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r4, #0xa]\n\t"
        "	b _08120E0C\n\t"
        "_08120DE2:\n\t"
        "	adds r0, r4, #0\n\t"
        "	adds r0, #8\n\t"
        "	bl GetWordSounds\n\t"
        "	ldrh r0, [r4, #0xe]\n\t"
        "	adds r0, #1\n\t"
        "	movs r1, #0\n\t"
        "	strh r0, [r4, #0xe]\n\t"
        "	strh r1, [r4, #0xa]\n\t"
        "	movs r0, #0x10\n\t"
        "	strh r0, [r4, #0xc]\n\t"
        "	movs r0, #4\n\t"
        "	b _08120E0A\n\t"
        "_08120DFC:\n\t"
        "	ldrh r0, [r4, #0xc]\n\t"
        "	subs r0, #1\n\t"
        "	strh r0, [r4, #0xc]\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	cmp r0, #0\n\t"
        "	bne _08120E0C\n\t"
        "_08120E08:\n\t"
        "	movs r0, #3\n\t"
        "_08120E0A:\n\t"
        "	strh r0, [r4, #8]\n\t"
        "_08120E0C:\n\t"
        "	bl RunTextPrintersAndIsPrinter0Active\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void SetMauvilleOldManObjEventGfx(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	ldr r0, _08120E28\n\t"
        "	movs r1, #0x45\n\t"
        "	bl VarSet\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_08120E28: .4byte 0x00004010\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void SanitizeMauvilleOldManForRuby(union OldMan *oldMan)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	ldrb r1, [r0]\n\t"
        "	cmp r1, #2\n\t"
        "	beq _08120E3A\n\t"
        "	cmp r1, #3\n\t"
        "	beq _08120E64\n\t"
        "	b _08120E86\n\t"
        "_08120E3A:\n\t"
        "	adds r6, r0, #0\n\t"
        "	movs r5, #0\n\t"
        "_08120E3E:\n\t"
        "	movs r0, #0xb\n\t"
        "	muls r0, r5, r0\n\t"
        "	adds r0, #5\n\t"
        "	adds r4, r6, r0\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl IsStringJapanese\n\t"
        "	cmp r0, #0\n\t"
        "	beq _08120E58\n\t"
        "	adds r0, r4, #0\n\t"
        "	ldr r1, _08120E60\n\t"
        "	bl StringCopy\n\t"
        "_08120E58:\n\t"
        "	adds r5, #1\n\t"
        "	cmp r5, #3\n\t"
        "	ble _08120E3E\n\t"
        "	b _08120E86\n\t"
        "	.align 2, 0\n\t"
        "_08120E60: .4byte gText_Friend\n\t"
        "_08120E64:\n\t"
        "	adds r4, r0, #0\n\t"
        "	adds r4, #8\n\t"
        "	movs r5, #3\n\t"
        "_08120E6A:\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl IsStringJapanese\n\t"
        "	cmp r0, #0\n\t"
        "	beq _08120E7E\n\t"
        "	adds r0, r4, #0\n\t"
        "	ldr r1, _08120E8C\n\t"
        "	movs r2, #7\n\t"
        "	bl StringCopyN\n\t"
        "_08120E7E:\n\t"
        "	adds r4, #7\n\t"
        "	subs r5, #1\n\t"
        "	cmp r5, #0\n\t"
        "	bge _08120E6A\n\t"
        "_08120E86:\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_08120E8C: .4byte gText_Friend\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void SetMauvilleOldManLanguage(union OldMan *oldMan, u32 language1, u32 language2, u32 language3)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, r8\n\t"
        "	push {r7}\n\t"
        "	adds r5, r0, #0\n\t"
        "	mov r8, r1\n\t"
        "	adds r7, r2, #0\n\t"
        "	ldrb r0, [r5]\n\t"
        "	cmp r0, #4\n\t"
        "	bhi _08120F48\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _08120EAC\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	mov pc, r0\n\t"
        "	.align 2, 0\n\t"
        "_08120EAC: .4byte _08120EB0\n\t"
        "_08120EB0:\n\t"
        "	.4byte _08120F16\n\t"
        "	.4byte _08120F26\n\t"
        "	.4byte _08120EC4\n\t"
        "	.4byte _08120EEE\n\t"
        "	.4byte _08120F34\n\t"
        "_08120EC4:\n\t"
        "	adds r6, r5, #0\n\t"
        "	movs r5, #0\n\t"
        "	adds r4, r6, #0\n\t"
        "	adds r4, #0x32\n\t"
        "_08120ECC:\n\t"
        "	movs r0, #0xb\n\t"
        "	muls r0, r5, r0\n\t"
        "	adds r0, #5\n\t"
        "	adds r0, r6, r0\n\t"
        "	bl IsStringJapanese\n\t"
        "	cmp r0, #0\n\t"
        "	beq _08120EE2\n\t"
        "	mov r0, r8\n\t"
        "	strb r0, [r4]\n\t"
        "	b _08120EE4\n\t"
        "_08120EE2:\n\t"
        "	strb r7, [r4]\n\t"
        "_08120EE4:\n\t"
        "	adds r4, #1\n\t"
        "	adds r5, #1\n\t"
        "	cmp r5, #3\n\t"
        "	ble _08120ECC\n\t"
        "	b _08120F48\n\t"
        "_08120EEE:\n\t"
        "	adds r4, r5, #0\n\t"
        "	adds r4, #0x34\n\t"
        "	adds r6, r5, #0\n\t"
        "	adds r6, #8\n\t"
        "	movs r5, #3\n\t"
        "_08120EF8:\n\t"
        "	adds r0, r6, #0\n\t"
        "	bl IsStringJapanese\n\t"
        "	cmp r0, #0\n\t"
        "	beq _08120F08\n\t"
        "	mov r1, r8\n\t"
        "	strb r1, [r4]\n\t"
        "	b _08120F0A\n\t"
        "_08120F08:\n\t"
        "	strb r7, [r4]\n\t"
        "_08120F0A:\n\t"
        "	adds r4, #1\n\t"
        "	adds r6, #7\n\t"
        "	subs r5, #1\n\t"
        "	cmp r5, #0\n\t"
        "	bge _08120EF8\n\t"
        "	b _08120F48\n\t"
        "_08120F16:\n\t"
        "	cmp r3, #1\n\t"
        "	bne _08120F20\n\t"
        "	adds r0, r5, #0\n\t"
        "	adds r0, #0x2a\n\t"
        "	b _08120F3C\n\t"
        "_08120F20:\n\t"
        "	adds r0, r5, #0\n\t"
        "	adds r0, #0x2a\n\t"
        "	b _08120F46\n\t"
        "_08120F26:\n\t"
        "	cmp r3, #1\n\t"
        "	bne _08120F30\n\t"
        "	mov r0, r8\n\t"
        "	strb r0, [r5, #2]\n\t"
        "	b _08120F48\n\t"
        "_08120F30:\n\t"
        "	strb r7, [r5, #2]\n\t"
        "	b _08120F48\n\t"
        "_08120F34:\n\t"
        "	cmp r3, #1\n\t"
        "	bne _08120F42\n\t"
        "	adds r0, r5, #0\n\t"
        "	adds r0, #0x20\n\t"
        "_08120F3C:\n\t"
        "	mov r1, r8\n\t"
        "	strb r1, [r0]\n\t"
        "	b _08120F48\n\t"
        "_08120F42:\n\t"
        "	adds r0, r5, #0\n\t"
        "	adds r0, #0x20\n\t"
        "_08120F46:\n\t"
        "	strb r7, [r0]\n\t"
        "_08120F48:\n\t"
        "	pop {r3}\n\t"
        "	mov r8, r3\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void StorytellerSetup(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	ldr r2, _08120F90\n\t"
        "	ldr r0, _08120F94\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _08120F98\n\t"
        "	adds r0, r0, r1\n\t"
        "	str r0, [r2]\n\t"
        "	movs r3, #0\n\t"
        "	movs r1, #3\n\t"
        "	strb r1, [r0]\n\t"
        "	ldr r0, [r2]\n\t"
        "	strb r3, [r0, #1]\n\t"
        "	movs r5, #0\n\t"
        "	movs r4, #0xff\n\t"
        "_08120F70:\n\t"
        "	ldr r0, [r2]\n\t"
        "	adds r0, #4\n\t"
        "	adds r0, r0, r3\n\t"
        "	strb r5, [r0]\n\t"
        "	ldr r1, [r2]\n\t"
        "	adds r1, #8\n\t"
        "	adds r1, r1, r3\n\t"
        "	ldrb r0, [r1]\n\t"
        "	orrs r0, r4\n\t"
        "	strb r0, [r1]\n\t"
        "	adds r3, #1\n\t"
        "	cmp r3, #3\n\t"
        "	ble _08120F70\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_08120F90: .4byte sStorytellerPtr\n\t"
        "_08120F94: .4byte gSaveBlock1Ptr\n\t"
        "_08120F98: .4byte 0x00002E28\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void Storyteller_ResetFlag(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	ldr r3, _08120FB4\n\t"
        "	ldr r0, _08120FB8\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r1, _08120FBC\n\t"
        "	adds r0, r0, r1\n\t"
        "	str r0, [r3]\n\t"
        "	movs r2, #0\n\t"
        "	movs r1, #3\n\t"
        "	strb r1, [r0]\n\t"
        "	ldr r0, [r3]\n\t"
        "	strb r2, [r0, #1]\n\t"
        "	bx lr\n\t"
        "	.align 2, 0\n\t"
        "_08120FB4: .4byte sStorytellerPtr\n\t"
        "_08120FB8: .4byte gSaveBlock1Ptr\n\t"
        "_08120FBC: .4byte 0x00002E28\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void StorytellerGetGameStat(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #0x32\n\t"
        "	bne _08120FCC\n\t"
        "	movs r0, #0\n\t"
        "_08120FCC:\n\t"
        "	bl GetGameStat\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        ".syntax divided\n\t"
    );
}

static const struct Story *GetStoryByStat(u32 stat)
{
    s32 i;

    for (i = 0; i < 36; i++)
    {
        if (sStorytellerStories[i].stat == stat)
            return &sStorytellerStories[i];
    }
    return &sStorytellerStories[35];
}

const u8 *GetStoryTitleByStat(u32 stat)
{
    return GetStoryByStat(stat)->title;
}


const u8 *GetStoryTextByStat(u32 stat)
{
    return GetStoryByStat(stat)->fullText;
}


const u8 *GetStoryActionByStat(u32 stat)
{
    return GetStoryByStat(stat)->action;
}


__attribute__((naked)) void GetFreeStorySlot(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	movs r1, #0\n\t"
        "	ldr r2, _08121050\n\t"
        "	ldr r0, [r2]\n\t"
        "	ldrb r0, [r0, #4]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _08121048\n\t"
        "_08121032:\n\t"
        "	adds r0, r1, #1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r1, r0, #0x18\n\t"
        "	cmp r1, #3\n\t"
        "	bhi _08121048\n\t"
        "	ldr r0, [r2]\n\t"
        "	adds r0, #4\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, #0\n\t"
        "	bne _08121032\n\t"
        "_08121048:\n\t"
        "	adds r0, r1, #0\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        "	.align 2, 0\n\t"
        "_08121050: .4byte sStorytellerPtr\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void StorytellerGetRecordedTrainerStat(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	ldr r1, _08121074\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, #0x24\n\t"
        "	ldr r2, [r1]\n\t"
        "	adds r2, r2, r0\n\t"
        "	ldrb r0, [r2]\n\t"
        "	ldrb r1, [r2, #1]\n\t"
        "	lsls r1, r1, #8\n\t"
        "	orrs r0, r1\n\t"
        "	ldrb r1, [r2, #2]\n\t"
        "	lsls r1, r1, #0x10\n\t"
        "	orrs r0, r1\n\t"
        "	ldrb r1, [r2, #3]\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	orrs r0, r1\n\t"
        "	bx lr\n\t"
        "	.align 2, 0\n\t"
        "_08121074: .4byte sStorytellerPtr\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void StorytellerSetRecordedTrainerStat(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	ldr r2, _08121094\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, #0x24\n\t"
        "	ldr r2, [r2]\n\t"
        "	adds r2, r2, r0\n\t"
        "	strb r1, [r2]\n\t"
        "	lsrs r0, r1, #8\n\t"
        "	strb r0, [r2, #1]\n\t"
        "	lsrs r0, r1, #0x10\n\t"
        "	strb r0, [r2, #2]\n\t"
        "	lsrs r1, r1, #0x18\n\t"
        "	strb r1, [r2, #3]\n\t"
        "	bx lr\n\t"
        "	.align 2, 0\n\t"
        "_08121094: .4byte sStorytellerPtr\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void HasTrainerStatIncreased(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	adds r5, r0, #0\n\t"
        "	ldr r0, _081210BC\n\t"
        "	ldr r0, [r0]\n\t"
        "	adds r0, #4\n\t"
        "	adds r0, r0, r5\n\t"
        "	ldrb r0, [r0]\n\t"
        "	bl StorytellerGetGameStat\n\t"
        "	adds r4, r0, #0\n\t"
        "	adds r0, r5, #0\n\t"
        "	bl StorytellerGetRecordedTrainerStat\n\t"
        "	cmp r4, r0\n\t"
        "	bhi _081210C0\n\t"
        "	movs r0, #0\n\t"
        "	b _081210C2\n\t"
        "	.align 2, 0\n\t"
        "_081210BC: .4byte sStorytellerPtr\n\t"
        "_081210C0:\n\t"
        "	movs r0, #1\n\t"
        "_081210C2:\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void GetStoryByStattellerPlayerName(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	adds r5, r1, #0\n\t"
        "	ldr r2, _081210F4\n\t"
        "	lsls r1, r0, #3\n\t"
        "	subs r1, r1, r0\n\t"
        "	adds r1, #8\n\t"
        "	ldr r4, [r2]\n\t"
        "	adds r4, r4, r1\n\t"
        "	adds r0, r5, #0\n\t"
        "	movs r1, #0xff\n\t"
        "	movs r2, #8\n\t"
        "	bl memset\n\t"
        "	adds r0, r5, #0\n\t"
        "	adds r1, r4, #0\n\t"
        "	movs r2, #7\n\t"
        "	bl memcpy\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081210F4: .4byte sStorytellerPtr\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void StorytellerSetPlayerName(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	adds r5, r1, #0\n\t"
        "	ldr r2, _08121124\n\t"
        "	lsls r1, r0, #3\n\t"
        "	subs r1, r1, r0\n\t"
        "	adds r1, #8\n\t"
        "	ldr r4, [r2]\n\t"
        "	adds r4, r4, r1\n\t"
        "	adds r0, r4, #0\n\t"
        "	movs r1, #0xff\n\t"
        "	movs r2, #7\n\t"
        "	bl memset\n\t"
        "	adds r0, r4, #0\n\t"
        "	adds r1, r5, #0\n\t"
        "	movs r2, #7\n\t"
        "	bl memcpy\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_08121124: .4byte sStorytellerPtr\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void StorytellerRecordNewStat(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	mov r6, sb\n\t"
        "	mov r5, r8\n\t"
        "	push {r5, r6}\n\t"
        "	mov r8, r0\n\t"
        "	adds r6, r1, #0\n\t"
        "	ldr r0, _0812119C\n\t"
        "	mov sb, r0\n\t"
        "	ldr r0, [r0]\n\t"
        "	adds r0, #4\n\t"
        "	add r0, r8\n\t"
        "	strb r6, [r0]\n\t"
        "	ldr r0, _081211A0\n\t"
        "	ldr r1, [r0]\n\t"
        "	mov r0, r8\n\t"
        "	bl StorytellerSetPlayerName\n\t"
        "	lsls r4, r6, #0x18\n\t"
        "	lsrs r4, r4, #0x18\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl StorytellerGetGameStat\n\t"
        "	adds r1, r0, #0\n\t"
        "	mov r0, r8\n\t"
        "	bl StorytellerSetRecordedTrainerStat\n\t"
        "	ldr r5, _081211A4\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl StorytellerGetGameStat\n\t"
        "	adds r1, r0, #0\n\t"
        "	adds r0, r5, #0\n\t"
        "	movs r2, #0\n\t"
        "	movs r3, #0xa\n\t"
        "	bl ConvertIntToDecimalStringN\n\t"
        "	ldr r4, _081211A8\n\t"
        "	adds r0, r6, #0\n\t"
        "	bl GetStoryActionByStat\n\t"
        "	adds r1, r0, #0\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl StringCopy\n\t"
        "	mov r1, sb\n\t"
        "	ldr r0, [r1]\n\t"
        "	adds r0, #0x34\n\t"
        "	add r0, r8\n\t"
        "	ldr r1, _081211AC\n\t"
        "	ldrb r1, [r1]\n\t"
        "	strb r1, [r0]\n\t"
        "	pop {r3, r4}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_0812119C: .4byte sStorytellerPtr\n\t"
        "_081211A0: .4byte gSaveBlock2Ptr\n\t"
        "_081211A4: .4byte gStringVar1\n\t"
        "_081211A8: .4byte gStringVar2\n\t"
        "_081211AC: .4byte gGameLanguage\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void ScrambleStatList(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	adds r7, r0, #0\n\t"
        "	adds r6, r1, #0\n\t"
        "	movs r5, #0\n\t"
        "	cmp r5, r6\n\t"
        "	bge _081211C6\n\t"
        "_081211BC:\n\t"
        "	adds r0, r7, r5\n\t"
        "	strb r5, [r0]\n\t"
        "	adds r5, #1\n\t"
        "	cmp r5, r6\n\t"
        "	blt _081211BC\n\t"
        "_081211C6:\n\t"
        "	cmp r6, #0\n\t"
        "	ble _081211FC\n\t"
        "	adds r5, r6, #0\n\t"
        "_081211CC:\n\t"
        "	bl Random\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	adds r1, r6, #0\n\t"
        "	bl __modsi3\n\t"
        "	adds r4, r0, #0\n\t"
        "	bl Random\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	adds r1, r6, #0\n\t"
        "	bl __modsi3\n\t"
        "	adds r4, r7, r4\n\t"
        "	ldrb r2, [r4]\n\t"
        "	adds r0, r7, r0\n\t"
        "	ldrb r1, [r0]\n\t"
        "	strb r1, [r4]\n\t"
        "	strb r2, [r0]\n\t"
        "	subs r5, #1\n\t"
        "	cmp r5, #0\n\t"
        "	bne _081211CC\n\t"
        "_081211FC:\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void StorytellerInitializeRandomStat(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sb\n\t"
        "	mov r6, r8\n\t"
        "	push {r6, r7}\n\t"
        "	mov r7, sp\n\t"
        "	mov r8, sp\n\t"
        "	ldr r0, _0812128C\n\t"
        "	ldr r0, [r0]\n\t"
        "	lsls r0, r0, #3\n\t"
        "	lsrs r0, r0, #3\n\t"
        "	adds r0, #3\n\t"
        "	lsrs r0, r0, #2\n\t"
        "	lsls r0, r0, #2\n\t"
        "	mov r1, sp\n\t"
        "	subs r1, r1, r0\n\t"
        "	mov sp, r1\n\t"
        "	mov sb, sp\n\t"
        "	mov r0, sp\n\t"
        "	movs r1, #0x24\n\t"
        "	bl ScrambleStatList\n\t"
        "	movs r5, #0\n\t"
        "_08121230:\n\t"
        "	ldr r1, _08121290\n\t"
        "	mov r2, sb\n\t"
        "	adds r0, r2, r5\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #4\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r4, [r0]\n\t"
        "	ldrb r6, [r0, #1]\n\t"
        "	movs r1, #0\n\t"
        "	ldr r2, _08121294\n\t"
        "	ldr r0, [r2]\n\t"
        "	ldrb r0, [r0, #4]\n\t"
        "	cmp r0, r4\n\t"
        "	beq _0812125E\n\t"
        "_0812124C:\n\t"
        "	adds r1, #1\n\t"
        "	cmp r1, #3\n\t"
        "	bgt _0812125E\n\t"
        "	ldr r0, [r2]\n\t"
        "	adds r0, #4\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, r4\n\t"
        "	bne _0812124C\n\t"
        "_0812125E:\n\t"
        "	cmp r1, #4\n\t"
        "	bne _081212AE\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl StorytellerGetGameStat\n\t"
        "	cmp r0, r6\n\t"
        "	blo _081212AE\n\t"
        "	ldr r0, _08121294\n\t"
        "	ldr r1, [r0]\n\t"
        "	movs r0, #1\n\t"
        "	strb r0, [r1, #1]\n\t"
        "	bl GetFreeStorySlot\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r0, #4\n\t"
        "	bne _0812129C\n\t"
        "	ldr r0, _08121298\n\t"
        "	ldrb r0, [r0]\n\t"
        "	adds r1, r4, #0\n\t"
        "	bl StorytellerRecordNewStat\n\t"
        "	b _081212AA\n\t"
        "	.align 2, 0\n\t"
        "_0812128C: .4byte sNumStories\n\t"
        "_08121290: .4byte sStorytellerStories\n\t"
        "_08121294: .4byte sStorytellerPtr\n\t"
        "_08121298: .4byte sSelectedStory\n\t"
        "_0812129C:\n\t"
        "	bl GetFreeStorySlot\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	adds r1, r4, #0\n\t"
        "	bl StorytellerRecordNewStat\n\t"
        "_081212AA:\n\t"
        "	movs r0, #1\n\t"
        "	b _081212B6\n\t"
        "_081212AE:\n\t"
        "	adds r5, #1\n\t"
        "	cmp r5, #0x23\n\t"
        "	ble _08121230\n\t"
        "	movs r0, #0\n\t"
        "_081212B6:\n\t"
        "	mov sp, r8\n\t"
        "	pop {r3, r4}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void StorytellerDisplayStory(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	adds r5, r0, #0\n\t"
        "	ldr r0, _08121310\n\t"
        "	ldr r0, [r0]\n\t"
        "	adds r0, #4\n\t"
        "	adds r0, r0, r5\n\t"
        "	ldrb r6, [r0]\n\t"
        "	ldr r4, _08121314\n\t"
        "	adds r0, r5, #0\n\t"
        "	bl StorytellerGetRecordedTrainerStat\n\t"
        "	adds r1, r0, #0\n\t"
        "	adds r0, r4, #0\n\t"
        "	movs r2, #0\n\t"
        "	movs r3, #0xa\n\t"
        "	bl ConvertIntToDecimalStringN\n\t"
        "	ldr r4, _08121318\n\t"
        "	adds r0, r6, #0\n\t"
        "	bl GetStoryActionByStat\n\t"
        "	adds r1, r0, #0\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl StringCopy\n\t"
        "	ldr r1, _0812131C\n\t"
        "	adds r0, r5, #0\n\t"
        "	bl GetStoryByStattellerPlayerName\n\t"
        "	adds r0, r6, #0\n\t"
        "	bl GetStoryTextByStat\n\t"
        "	bl ShowFieldMessage\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_08121310: .4byte sStorytellerPtr\n\t"
        "_08121314: .4byte gStringVar1\n\t"
        "_08121318: .4byte gStringVar2\n\t"
        "_0812131C: .4byte gStringVar3\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void PrintStoryList(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	sub sp, #0xc\n\t"
        "	bl GetFreeStorySlot\n\t"
        "	adds r3, r0, #0\n\t"
        "	lsls r3, r3, #0x19\n\t"
        "	movs r0, #0x80\n\t"
        "	lsls r0, r0, #0x12\n\t"
        "	adds r3, r3, r0\n\t"
        "	lsrs r3, r3, #0x18\n\t"
        "	movs r0, #0\n\t"
        "	movs r1, #0\n\t"
        "	movs r2, #0x17\n\t"
        "	bl CreateWindowFromRect\n\t"
        "	ldr r1, _081213E0\n\t"
        "	strb r0, [r1]\n\t"
        "	ldrb r0, [r1]\n\t"
        "	movs r1, #0\n\t"
        "	bl SetStandardWindowBorderStyle\n\t"
        "	movs r5, #0\n\t"
        "	ldr r0, _081213E4\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrb r0, [r0, #4]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _08121392\n\t"
        "	movs r4, #0x80\n\t"
        "	lsls r4, r4, #0x12\n\t"
        "_0812135A:\n\t"
        "	bl GetStoryTitleByStat\n\t"
        "	adds r2, r0, #0\n\t"
        "	ldr r0, _081213E0\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsrs r1, r4, #0x18\n\t"
        "	str r1, [sp]\n\t"
        "	movs r1, #0xff\n\t"
        "	str r1, [sp, #4]\n\t"
        "	movs r1, #0\n\t"
        "	str r1, [sp, #8]\n\t"
        "	movs r1, #1\n\t"
        "	movs r3, #0xa\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	movs r0, #0x80\n\t"
        "	lsls r0, r0, #0x15\n\t"
        "	adds r4, r4, r0\n\t"
        "	adds r5, #1\n\t"
        "	cmp r5, #3\n\t"
        "	bgt _08121392\n\t"
        "	ldr r0, _081213E4\n\t"
        "	ldr r0, [r0]\n\t"
        "	adds r0, #4\n\t"
        "	adds r0, r0, r5\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, #0\n\t"
        "	bne _0812135A\n\t"
        "_08121392:\n\t"
        "	ldr r4, _081213E0\n\t"
        "	ldrb r0, [r4]\n\t"
        "	ldr r2, _081213E8\n\t"
        "	lsls r1, r5, #4\n\t"
        "	adds r1, #2\n\t"
        "	lsls r1, r1, #0x18\n\t"
        "	lsrs r1, r1, #0x18\n\t"
        "	str r1, [sp]\n\t"
        "	movs r1, #0xff\n\t"
        "	str r1, [sp, #4]\n\t"
        "	movs r5, #0\n\t"
        "	str r5, [sp, #8]\n\t"
        "	movs r1, #1\n\t"
        "	movs r3, #0xa\n\t"
        "	bl AddTextPrinterParameterized\n\t"
        "	bl GetFreeStorySlot\n\t"
        "	adds r0, #1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	ldrb r1, [r4]\n\t"
        "	str r0, [sp]\n\t"
        "	str r5, [sp, #4]\n\t"
        "	adds r0, r1, #0\n\t"
        "	movs r1, #1\n\t"
        "	movs r2, #0\n\t"
        "	movs r3, #2\n\t"
        "	bl InitMenuDefaultCursorHeight\n\t"
        "	ldrb r0, [r4]\n\t"
        "	movs r1, #3\n\t"
        "	bl CopyWindowToVram\n\t"
        "	add sp, #0xc\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081213E0: .4byte sStorytellerWindowId\n\t"
        "_081213E4: .4byte sStorytellerPtr\n\t"
        "_081213E8: .4byte gText_Exit\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void Task_StoryListMenu(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r6, r0, #0x18\n\t"
        "	lsls r0, r6, #2\n\t"
        "	adds r0, r0, r6\n\t"
        "	lsls r0, r0, #3\n\t"
        "	ldr r1, _0812140C\n\t"
        "	adds r4, r0, r1\n\t"
        "	movs r0, #8\n\t"
        "	ldrsh r5, [r4, r0]\n\t"
        "	cmp r5, #0\n\t"
        "	beq _08121410\n\t"
        "	cmp r5, #1\n\t"
        "	beq _0812141C\n\t"
        "	b _08121466\n\t"
        "	.align 2, 0\n\t"
        "_0812140C: .4byte gTasks\n\t"
        "_08121410:\n\t"
        "	bl PrintStoryList\n\t"
        "	ldrh r0, [r4, #8]\n\t"
        "	adds r0, #1\n\t"
        "	strh r0, [r4, #8]\n\t"
        "	b _08121466\n\t"
        "_0812141C:\n\t"
        "	bl Menu_ProcessInput\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	asrs r4, r0, #0x18\n\t"
        "	movs r0, #2\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	cmp r4, r0\n\t"
        "	beq _08121466\n\t"
        "	adds r0, #1\n\t"
        "	cmp r4, r0\n\t"
        "	beq _0812143E\n\t"
        "	bl GetFreeStorySlot\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r4, r0\n\t"
        "	bne _0812144C\n\t"
        "_0812143E:\n\t"
        "	ldr r1, _08121448\n\t"
        "	movs r0, #0\n\t"
        "	strh r0, [r1]\n\t"
        "	b _08121454\n\t"
        "	.align 2, 0\n\t"
        "_08121448: .4byte gSpecialVar_Result\n\t"
        "_0812144C:\n\t"
        "	ldr r0, _0812146C\n\t"
        "	strh r5, [r0]\n\t"
        "	ldr r0, _08121470\n\t"
        "	strb r4, [r0]\n\t"
        "_08121454:\n\t"
        "	ldr r0, _08121474\n\t"
        "	ldrb r0, [r0]\n\t"
        "	bl ClearToTransparentAndRemoveWindow\n\t"
        "	adds r0, r6, #0\n\t"
        "	bl DestroyTask\n\t"
        "	bl ScriptContext_Enable\n\t"
        "_08121466:\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_0812146C: .4byte gSpecialVar_Result\n\t"
        "_08121470: .4byte sSelectedStory\n\t"
        "_08121474: .4byte sStorytellerWindowId\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void StorytellerStoryListMenu(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	ldr r0, _08121488\n\t"
        "	movs r1, #0x50\n\t"
        "	bl CreateTask\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_08121488: .4byte Task_StoryListMenu + 1\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void Script_StorytellerDisplayStory(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	ldr r0, _0812149C\n\t"
        "	ldrb r0, [r0]\n\t"
        "	bl StorytellerDisplayStory\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_0812149C: .4byte sSelectedStory\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void StorytellerGetFreeStorySlot(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	ldr r1, _081214BC\n\t"
        "	ldr r0, _081214C0\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r2, _081214C4\n\t"
        "	adds r0, r0, r2\n\t"
        "	str r0, [r1]\n\t"
        "	bl GetFreeStorySlot\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        "	.align 2, 0\n\t"
        "_081214BC: .4byte sStorytellerPtr\n\t"
        "_081214C0: .4byte gSaveBlock1Ptr\n\t"
        "_081214C4: .4byte 0x00002E28\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void StorytellerUpdateStat(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	ldr r2, _081214F0\n\t"
        "	ldr r0, _081214F4\n\t"
        "	ldr r1, [r0]\n\t"
        "	ldr r3, _081214F8\n\t"
        "	adds r0, r1, r3\n\t"
        "	str r0, [r2]\n\t"
        "	ldr r5, _081214FC\n\t"
        "	ldrb r0, [r5]\n\t"
        "	ldr r2, _08121500\n\t"
        "	adds r1, r1, r2\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrb r4, [r1]\n\t"
        "	bl HasTrainerStatIncreased\n\t"
        "	cmp r0, #1\n\t"
        "	beq _08121504\n\t"
        "	movs r0, #0\n\t"
        "	b _0812150E\n\t"
        "	.align 2, 0\n\t"
        "_081214F0: .4byte sStorytellerPtr\n\t"
        "_081214F4: .4byte gSaveBlock1Ptr\n\t"
        "_081214F8: .4byte 0x00002E28\n\t"
        "_081214FC: .4byte sSelectedStory\n\t"
        "_08121500: .4byte 0x00002E2C\n\t"
        "_08121504:\n\t"
        "	ldrb r0, [r5]\n\t"
        "	adds r1, r4, #0\n\t"
        "	bl StorytellerRecordNewStat\n\t"
        "	movs r0, #1\n\t"
        "_0812150E:\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void HasStorytellerAlreadyRecorded(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	ldr r1, _0812152C\n\t"
        "	ldr r0, _08121530\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r2, _08121534\n\t"
        "	adds r0, r0, r2\n\t"
        "	str r0, [r1]\n\t"
        "	ldrb r0, [r0, #1]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _08121538\n\t"
        "	movs r0, #1\n\t"
        "	b _0812153A\n\t"
        "	.align 2, 0\n\t"
        "_0812152C: .4byte sStorytellerPtr\n\t"
        "_08121530: .4byte gSaveBlock1Ptr\n\t"
        "_08121534: .4byte 0x00002E28\n\t"
        "_08121538:\n\t"
        "	movs r0, #0\n\t"
        "_0812153A:\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

__attribute__((naked)) void Script_StorytellerInitializeRandomStat(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {lr}\n\t"
        "	ldr r1, _0812155C\n\t"
        "	ldr r0, _08121560\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r2, _08121564\n\t"
        "	adds r0, r0, r2\n\t"
        "	str r0, [r1]\n\t"
        "	bl StorytellerInitializeRandomStat\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	pop {r1}\n\t"
        "	bx r1\n\t"
        "	.align 2, 0\n\t"
        "_0812155C: .4byte sStorytellerPtr\n\t"
        "_08121560: .4byte gSaveBlock1Ptr\n\t"
        "_08121564: .4byte 0x00002E28\n\t"
        ".syntax divided\n\t"
    );
}
