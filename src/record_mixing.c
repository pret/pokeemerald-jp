#include "global.h"
#include "malloc.h"
#include "random.h"
#include "constants/items.h"
#include "text.h"
#include "item.h"
#include "task.h"
#include "save.h"
#include "load_save.h"
#include "pokemon.h"
#include "cable_club.h"
#include "link.h"
#include "link_rfu.h"
#include "tv.h"
#include "battle_tower.h"
#include "window.h"
#include "mystery_event_script.h"
#include "secret_base.h"
#include "mauville_old_man.h"
#include "sound.h"
#include "constants/songs.h"
#include "menu.h"
#include "overworld.h"
#include "field_screen_effect.h"
#include "fldeff_misc.h"
#include "script.h"
#include "event_data.h"
#include "lilycove_lady.h"
#include "strings.h"
#include "string_util.h"
#include "record_mixing.h"
#include "new_game.h"
#include "daycare.h"
#include "international_string_util.h"
#include "constants/battle_frontier.h"
#include "dewford_trend.h"

// Number of bytes of the record transferred at a time
#define BUFFER_CHUNK_SIZE 200

#define NUM_SWAP_COMBOS 3

// Used by several tasks in this file
#define tState        data[0]

struct RecordMixingHallRecords
{
    struct RankingHall1P hallRecords1P[HALL_FACILITIES_COUNT][FRONTIER_LVL_MODE_COUNT][HALL_RECORDS_COUNT * 2];
    struct RankingHall2P hallRecords2P[FRONTIER_LVL_MODE_COUNT][HALL_RECORDS_COUNT * 2];
};

struct PlayerRecordRS
{
    struct SecretBase secretBases[SECRET_BASES_COUNT];
    TVShow tvShows[TV_SHOWS_COUNT];
    PokeNews pokeNews[POKE_NEWS_COUNT];
    OldMan oldMan;
    struct DewfordTrend dewfordTrends[SAVED_TRENDS_COUNT];
    struct RecordMixingDaycareMail daycareMail;
    struct RSBattleTowerRecord battleTowerRecord;
    u16 giftItem;
    u16 filler[50];
};

struct PlayerRecordEmerald
{
    /* 0x0000 */ struct SecretBase secretBases[SECRET_BASES_COUNT];
    /* 0x0C80 */ TVShow tvShows[TV_SHOWS_COUNT];
    /* 0x1004 */ PokeNews pokeNews[POKE_NEWS_COUNT];
    /* 0x1044 */ OldMan oldMan;
    /* 0x1084 */ struct DewfordTrend dewfordTrends[SAVED_TRENDS_COUNT];
    /* 0x10AC */ struct RecordMixingDaycareMail daycareMail;
    /* 0x1124 */ struct EmeraldBattleTowerRecord battleTowerRecord;
    /* 0x1210 */ u16 giftItem;
    /* 0x1214 */ LilycoveLady lilycoveLady;
    /* 0x1254 */ struct Apprentice apprentices[2];
    /* 0x12DC */ struct PlayerHallRecords hallRecords;
    /* 0x1434 */ u8 filler_1434[16];
}; // 0x1444

union PlayerRecord
{
    struct PlayerRecordRS ruby;
    struct PlayerRecordEmerald emerald;
};

static bool8 sReadyToReceive;
static struct SecretBase *sSecretBasesSave;
static TVShow *sTvShowsSave;
static PokeNews *sPokeNewsSave;
static OldMan *sOldManSave;
static struct DewfordTrend *sDewfordTrendsSave;
static struct RecordMixingDaycareMail *sRecordMixMailSave;
static void *sBattleTowerSave;
static LilycoveLady *sLilycoveLadySave;
static void *sApprenticesSave;
static void *sBattleTowerSave_Duplicate;
static u32 sRecordStructSize;
static u8 sDaycareMailRandSum;
static struct PlayerHallRecords *sPartnerHallRecords[HALL_RECORDS_COUNT];

static EWRAM_DATA struct RecordMixingDaycareMail sRecordMixMail = {0};
static EWRAM_DATA union PlayerRecord *sReceivedRecords = NULL;
static EWRAM_DATA union PlayerRecord *sSentRecord = NULL;

static void Task_RecordMixing_Main(u8);
static void Task_MixingRecordsRecv(u8);
static void Task_SendPacket(u8);
static void Task_CopyReceiveBuffer(u8);
static void Task_SendPacket_SwitchToReceive(u8);
static void *LoadPtrFromTaskData(const u16 *);
static void StorePtrInTaskData(void *, u16 *);
static u8 GetMultiplayerId_(void);
static void *GetPlayerRecvBuffer(u8);
static void ReceiveOldManData(OldMan *, size_t, u8);
static void ReceiveBattleTowerData(void *, size_t, u8);
static void ReceiveLilycoveLadyData(LilycoveLady *, size_t, u8);
static void CalculateDaycareMailRandSum(const u8 *);
static void ReceiveDaycareMailData(struct RecordMixingDaycareMail *, size_t, u8, TVShow *);
static void ReceiveGiftItem(u16 *, u8 );
static void Task_DoRecordMixing(u8);
static void GetSavedApprentices(struct Apprentice *, struct Apprentice *);
static void ReceiveApprenticeData(struct Apprentice *, size_t, u32);
static void ReceiveRankingHallRecords(struct PlayerHallRecords *, size_t, u32);
static void GetRecordMixingDaycareMail(struct RecordMixingDaycareMail *);
static void SanitizeDaycareMailForRuby(struct RecordMixingDaycareMail *);
static void SanitizeRubyBattleTowerRecord(struct RSBattleTowerRecord *);

const u8 gText_MixingRecords[] = _("レコードを　まぜています");

const u8 gText_RecordMixingComplete[] = _(
    "しゅうりょう　しました\n"
    "おつかれさまでした");

static const u8 sPlayerIdxOrders_2Player[] = {1, 0};

static const u8 sPlayerIdxOrders_3Player[][3] =
{
    {1, 2, 0},
    {2, 0, 1},
};

static const u8 sPlayerIdxOrders_4Player[][4] =
{
    {1, 0, 3, 2},
    {3, 0, 1, 2},
    {2, 0, 3, 1},
    {1, 3, 0, 2},
    {2, 3, 0, 1},
    {3, 2, 0, 1},
    {1, 2, 3, 0},
    {2, 3, 1, 0},
    {3, 2, 1, 0},
};

// When 3 players can swap mail 2 players are randomly selected and the 3rd is left out
static const u8 sDaycareMailSwapIds_3Player[NUM_SWAP_COMBOS][2] =
{
    {0, 1},
    {1, 2},
    {2, 0},
};

static const u8 sDaycareMailSwapIds_4Player[NUM_SWAP_COMBOS][4] =
{
    {0, 1,   2, 3}, // 0 swaps with 1, 2 swaps with 3
    {0, 2,   1, 3},
    {0, 3,   2, 1},
};

void RecordMixingPlayerSpotTriggered(void)
{
    CreateTask_EnterCableClubSeat(Task_RecordMixing_Main);
}

// these variables were const in R/S, but had to become changeable because of saveblocks changing RAM position
static void SetSrcLookupPointers(void)
{
    sSecretBasesSave = gSaveBlock1Ptr->secretBases;
    sTvShowsSave = gSaveBlock1Ptr->tvShows;
    sPokeNewsSave = gSaveBlock1Ptr->pokeNews;
    sOldManSave = &gSaveBlock1Ptr->oldMan;
    sDewfordTrendsSave = gSaveBlock1Ptr->dewfordTrends;
    sRecordMixMailSave = &sRecordMixMail;
    sBattleTowerSave = &gSaveBlock2Ptr->frontier.towerPlayer;
    sLilycoveLadySave = &gSaveBlock1Ptr->lilycoveLady;
    sApprenticesSave = gSaveBlock2Ptr->apprentices;
    sBattleTowerSave_Duplicate = &gSaveBlock2Ptr->frontier.towerPlayer;
}

static __attribute__((naked)) void PrepareUnknownExchangePacket(struct PlayerRecordRS *dest)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	adds r5, r0, #0\n\t"
        "	ldr r0, _080E6500\n\t"
        "	ldr r1, [r0]\n\t"
        "	movs r4, #0xc8\n\t"
        "	lsls r4, r4, #4\n\t"
        "	adds r0, r5, #0\n\t"
        "	adds r2, r4, #0\n\t"
        "	bl memcpy\n\t"
        "	adds r4, r5, r4\n\t"
        "	ldr r0, _080E6504\n\t"
        "	ldr r1, [r0]\n\t"
        "	movs r2, #0xe1\n\t"
        "	lsls r2, r2, #2\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl memcpy\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl SanitizeTVShowLocationsForRuby\n\t"
        "	ldr r1, _080E6508\n\t"
        "	adds r0, r5, r1\n\t"
        "	ldr r1, _080E650C\n\t"
        "	ldr r1, [r1]\n\t"
        "	movs r2, #0x40\n\t"
        "	bl memcpy\n\t"
        "	ldr r2, _080E6510\n\t"
        "	adds r0, r5, r2\n\t"
        "	ldr r1, _080E6514\n\t"
        "	ldr r1, [r1]\n\t"
        "	movs r2, #0x40\n\t"
        "	bl memcpy\n\t"
        "	ldr r1, _080E6518\n\t"
        "	adds r0, r5, r1\n\t"
        "	ldr r1, _080E651C\n\t"
        "	ldr r1, [r1]\n\t"
        "	movs r2, #0x28\n\t"
        "	bl memcpy\n\t"
        "	ldr r2, _080E6520\n\t"
        "	adds r0, r5, r2\n\t"
        "	bl GetRecordMixingDaycareMail\n\t"
        "	ldr r0, _080E6524\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldr r2, _080E6528\n\t"
        "	adds r1, r5, r2\n\t"
        "	bl EmeraldBattleTowerRecordToRuby\n\t"
        "	bl GetMultiplayerId\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080E64F8\n\t"
        "	bl GetRecordMixingGift\n\t"
        "	ldr r2, _080E652C\n\t"
        "	adds r1, r5, r2\n\t"
        "	strh r0, [r1]\n\t"
        "_080E64F8:\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080E6500: .4byte sSecretBasesSave\n\t"
        "_080E6504: .4byte sTvShowsSave\n\t"
        "_080E6508: .4byte 0x00001004\n\t"
        "_080E650C: .4byte sPokeNewsSave\n\t"
        "_080E6510: .4byte 0x00001044\n\t"
        "_080E6514: .4byte sOldManSave\n\t"
        "_080E6518: .4byte 0x00001084\n\t"
        "_080E651C: .4byte sDewfordTrendsSave\n\t"
        "_080E6520: .4byte 0x000010AC\n\t"
        "_080E6524: .4byte sBattleTowerSave\n\t"
        "_080E6528: .4byte 0x00001124\n\t"
        "_080E652C: .4byte 0x000011C8\n\t"
        ".syntax divided\n\t"
    );
}

static __attribute__((naked)) void PrepareExchangePacketForRubySapphire(struct PlayerRecordRS *dest)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	adds r5, r0, #0\n\t"
        "	ldr r0, _080E65D4\n\t"
        "	ldr r1, [r0]\n\t"
        "	movs r4, #0xc8\n\t"
        "	lsls r4, r4, #4\n\t"
        "	adds r0, r5, #0\n\t"
        "	adds r2, r4, #0\n\t"
        "	bl memcpy\n\t"
        "	adds r0, r5, #0\n\t"
        "	bl ClearNonJapaneseSecretBases\n\t"
        "	adds r4, r5, r4\n\t"
        "	ldr r0, _080E65D8\n\t"
        "	ldr r1, [r0]\n\t"
        "	movs r2, #0xe1\n\t"
        "	lsls r2, r2, #2\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl memcpy\n\t"
        "	adds r0, r4, #0\n\t"
        "	movs r1, #2\n\t"
        "	bl TranslateShowNames\n\t"
        "	ldr r1, _080E65DC\n\t"
        "	adds r0, r5, r1\n\t"
        "	ldr r1, _080E65E0\n\t"
        "	ldr r1, [r1]\n\t"
        "	movs r2, #0x40\n\t"
        "	bl memcpy\n\t"
        "	ldr r2, _080E65E4\n\t"
        "	adds r4, r5, r2\n\t"
        "	ldr r0, _080E65E8\n\t"
        "	ldr r1, [r0]\n\t"
        "	adds r0, r4, #0\n\t"
        "	movs r2, #0x40\n\t"
        "	bl memcpy\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl SanitizeMauvilleOldManForRuby\n\t"
        "	ldr r1, _080E65EC\n\t"
        "	adds r0, r5, r1\n\t"
        "	ldr r1, _080E65F0\n\t"
        "	ldr r1, [r1]\n\t"
        "	movs r2, #0x28\n\t"
        "	bl memcpy\n\t"
        "	ldr r2, _080E65F4\n\t"
        "	adds r4, r5, r2\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl GetRecordMixingDaycareMail\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl SanitizeDaycareMailForRuby\n\t"
        "	ldr r0, _080E65F8\n\t"
        "	adds r4, r5, r0\n\t"
        "	ldr r0, _080E65FC\n\t"
        "	ldr r1, [r0]\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl EmeraldBattleTowerRecordToRuby\n\t"
        "	adds r0, r4, #0\n\t"
        "	bl SanitizeRubyBattleTowerRecord\n\t"
        "	bl GetMultiplayerId\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080E65CC\n\t"
        "	bl GetRecordMixingGift\n\t"
        "	ldr r2, _080E6600\n\t"
        "	adds r1, r5, r2\n\t"
        "	strh r0, [r1]\n\t"
        "_080E65CC:\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080E65D4: .4byte sSecretBasesSave\n\t"
        "_080E65D8: .4byte sTvShowsSave\n\t"
        "_080E65DC: .4byte 0x00001004\n\t"
        "_080E65E0: .4byte sPokeNewsSave\n\t"
        "_080E65E4: .4byte 0x00001044\n\t"
        "_080E65E8: .4byte sOldManSave\n\t"
        "_080E65EC: .4byte 0x00001084\n\t"
        "_080E65F0: .4byte sDewfordTrendsSave\n\t"
        "_080E65F4: .4byte 0x000010AC\n\t"
        "_080E65F8: .4byte 0x00001124\n\t"
        "_080E65FC: .4byte sBattleTowerSave\n\t"
        "_080E6600: .4byte 0x000011C8\n\t"
        ".syntax divided\n\t"
    );
}

static __attribute__((naked)) void PrepareExchangePacket(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, lr}\n\t"
        "	bl SetPlayerSecretBaseParty\n\t"
        "	bl DeactivateAllNormalTVShows\n\t"
        "	bl SetSrcLookupPointers\n\t"
        "	bl Link_AnyPartnersPlayingRubyOrSapphire\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E6640\n\t"
        "	bl AreAnyLinkPlayersNotJapanese\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080E6630\n\t"
        "	ldr r0, _080E662C\n\t"
        "	ldr r0, [r0]\n\t"
        "	bl PrepareUnknownExchangePacket\n\t"
        "	b _080E66EA\n\t"
        "	.align 2, 0\n\t"
        "_080E662C: .4byte sSentRecord\n\t"
        "_080E6630:\n\t"
        "	ldr r0, _080E663C\n\t"
        "	ldr r0, [r0]\n\t"
        "	bl PrepareExchangePacketForRubySapphire\n\t"
        "	b _080E66EA\n\t"
        "	.align 2, 0\n\t"
        "_080E663C: .4byte sSentRecord\n\t"
        "_080E6640:\n\t"
        "	ldr r5, _080E66F0\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldr r1, _080E66F4\n\t"
        "	ldr r1, [r1]\n\t"
        "	movs r4, #0xc8\n\t"
        "	lsls r4, r4, #4\n\t"
        "	adds r2, r4, #0\n\t"
        "	bl memcpy\n\t"
        "	ldr r0, [r5]\n\t"
        "	adds r0, r0, r4\n\t"
        "	ldr r1, _080E66F8\n\t"
        "	ldr r1, [r1]\n\t"
        "	movs r2, #0xe1\n\t"
        "	lsls r2, r2, #2\n\t"
        "	bl memcpy\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldr r1, _080E66FC\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r1, _080E6700\n\t"
        "	ldr r1, [r1]\n\t"
        "	movs r2, #0x40\n\t"
        "	bl memcpy\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldr r2, _080E6704\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldr r1, _080E6708\n\t"
        "	ldr r1, [r1]\n\t"
        "	movs r2, #0x40\n\t"
        "	bl memcpy\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldr r1, _080E670C\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r1, _080E6710\n\t"
        "	ldr r1, [r1]\n\t"
        "	movs r2, #0x40\n\t"
        "	bl memcpy\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldr r2, _080E6714\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldr r1, _080E6718\n\t"
        "	ldr r1, [r1]\n\t"
        "	movs r2, #0x28\n\t"
        "	bl memcpy\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldr r1, _080E671C\n\t"
        "	adds r0, r0, r1\n\t"
        "	bl GetRecordMixingDaycareMail\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldr r2, _080E6720\n\t"
        "	adds r0, r0, r2\n\t"
        "	ldr r1, _080E6724\n\t"
        "	ldr r1, [r1]\n\t"
        "	movs r2, #0xec\n\t"
        "	bl memcpy\n\t"
        "	bl GetMultiplayerId\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080E66D2\n\t"
        "	bl GetRecordMixingGift\n\t"
        "	ldr r1, [r5]\n\t"
        "	ldr r2, _080E6728\n\t"
        "	adds r1, r1, r2\n\t"
        "	strh r0, [r1]\n\t"
        "_080E66D2:\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldr r1, _080E672C\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r1, _080E6730\n\t"
        "	ldr r1, [r1]\n\t"
        "	bl GetSavedApprentices\n\t"
        "	ldr r0, [r5]\n\t"
        "	ldr r2, _080E6734\n\t"
        "	adds r0, r0, r2\n\t"
        "	bl GetPlayerHallRecords\n\t"
        "_080E66EA:\n\t"
        "	pop {r4, r5}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080E66F0: .4byte sSentRecord\n\t"
        "_080E66F4: .4byte sSecretBasesSave\n\t"
        "_080E66F8: .4byte sTvShowsSave\n\t"
        "_080E66FC: .4byte 0x00001004\n\t"
        "_080E6700: .4byte sPokeNewsSave\n\t"
        "_080E6704: .4byte 0x00001044\n\t"
        "_080E6708: .4byte sOldManSave\n\t"
        "_080E670C: .4byte 0x00001214\n\t"
        "_080E6710: .4byte sLilycoveLadySave\n\t"
        "_080E6714: .4byte 0x00001084\n\t"
        "_080E6718: .4byte sDewfordTrendsSave\n\t"
        "_080E671C: .4byte 0x000010AC\n\t"
        "_080E6720: .4byte 0x00001124\n\t"
        "_080E6724: .4byte sBattleTowerSave\n\t"
        "_080E6728: .4byte 0x00001210\n\t"
        "_080E672C: .4byte 0x00001254\n\t"
        "_080E6730: .4byte sApprenticesSave\n\t"
        "_080E6734: .4byte 0x000012DC\n\t"
        ".syntax divided\n\t"
    );
}

static void ReceiveExchangePacket(u32 multiplayerId)
{
    if (Link_AnyPartnersPlayingRubyOrSapphire())
    {
        // Ruby/Sapphire
        CalculateDaycareMailRandSum((void *)sReceivedRecords->ruby.tvShows);
        ReceiveSecretBasesData(sReceivedRecords->ruby.secretBases, sizeof(sReceivedRecords->ruby), multiplayerId);
        ReceiveDaycareMailData(&sReceivedRecords->ruby.daycareMail, sizeof(sReceivedRecords->ruby), multiplayerId, sReceivedRecords->ruby.tvShows);
        ReceiveBattleTowerData(&sReceivedRecords->ruby.battleTowerRecord, sizeof(sReceivedRecords->ruby), multiplayerId);
        ReceiveTvShowsData(sReceivedRecords->ruby.tvShows, sizeof(sReceivedRecords->ruby), multiplayerId);
        ReceivePokeNewsData(sReceivedRecords->ruby.pokeNews, sizeof(sReceivedRecords->ruby), multiplayerId);
        ReceiveOldManData(&sReceivedRecords->ruby.oldMan, sizeof(sReceivedRecords->ruby), multiplayerId);
        ReceiveDewfordTrendData(sReceivedRecords->ruby.dewfordTrends, sizeof(sReceivedRecords->ruby), multiplayerId);
        ReceiveGiftItem(&sReceivedRecords->ruby.giftItem, multiplayerId);
    }
    else
    {
        // Emerald
        CalculateDaycareMailRandSum((void *)sReceivedRecords->emerald.tvShows);
        ReceiveSecretBasesData(sReceivedRecords->emerald.secretBases, sizeof(sReceivedRecords->emerald), multiplayerId);
        ReceiveTvShowsData(sReceivedRecords->emerald.tvShows, sizeof(sReceivedRecords->emerald), multiplayerId);
        ReceivePokeNewsData(sReceivedRecords->emerald.pokeNews, sizeof(sReceivedRecords->emerald), multiplayerId);
        ReceiveOldManData(&sReceivedRecords->emerald.oldMan, sizeof(sReceivedRecords->emerald), multiplayerId);
        ReceiveDewfordTrendData(sReceivedRecords->emerald.dewfordTrends, sizeof(sReceivedRecords->emerald), multiplayerId);
        ReceiveDaycareMailData(&sReceivedRecords->emerald.daycareMail, sizeof(sReceivedRecords->emerald), multiplayerId, sReceivedRecords->emerald.tvShows);
        ReceiveBattleTowerData(&sReceivedRecords->emerald.battleTowerRecord, sizeof(sReceivedRecords->emerald), multiplayerId);
        ReceiveGiftItem(&sReceivedRecords->emerald.giftItem, multiplayerId);
        ReceiveLilycoveLadyData(&sReceivedRecords->emerald.lilycoveLady, sizeof(sReceivedRecords->emerald), multiplayerId);
        ReceiveApprenticeData(sReceivedRecords->emerald.apprentices, sizeof(sReceivedRecords->emerald), (u8)multiplayerId);
        ReceiveRankingHallRecords(&sReceivedRecords->emerald.hallRecords, sizeof(sReceivedRecords->emerald), (u8)multiplayerId);
    }
}

static void PrintTextOnRecordMixing(const u8 *src)
{
    DrawDialogueFrame(0, FALSE);
    AddTextPrinterParameterized(0, FONT_NORMAL, src, 0, 2, 0, NULL);
    CopyWindowToVram(0, COPYWIN_FULL);
}

#define tCounter data[0]

static void Task_RecordMixing_SoundEffect(u8 taskId)
{
    if (++gTasks[taskId].tCounter == 50)
    {
        PlaySE(SE_M_ATTRACT);
        gTasks[taskId].tCounter = 0;
    }
}

#undef tCounter

#define tTimer       data[8]
#define tLinkTaskId  data[10]
#define tSoundTaskId data[15]

// Note: gSpecialVar_0x8005 here contains the player's spot id.
static void Task_RecordMixing_Main(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (tState)
    {
    case 0: // init
        sSentRecord = Alloc(sizeof(*sSentRecord));
        sReceivedRecords = Alloc(sizeof(*sReceivedRecords) * MAX_LINK_PLAYERS);
        SetLocalLinkPlayerId(gSpecialVar_0x8005);
        VarSet(VAR_TEMP_MIXED_RECORDS, 1);
        sReadyToReceive = FALSE;
        PrepareExchangePacket();
        CreateRecordMixingLights();
        tState = 1;
        tLinkTaskId = CreateTask(Task_MixingRecordsRecv, 80);
        tSoundTaskId = CreateTask(Task_RecordMixing_SoundEffect, 81);
        break;
    case 1: // wait for Task_MixingRecordsRecv
        if (!gTasks[tLinkTaskId].isActive)
        {
            tState = 2;
            FlagSet(FLAG_SYS_MIX_RECORD);
            DestroyRecordMixingLights();
            DestroyTask(tSoundTaskId);
        }
        break;
    case 2:
        tLinkTaskId = CreateTask(Task_DoRecordMixing, 10);
        tState = 3;
        PlaySE(SE_M_BATON_PASS);
        break;
    case 3: // wait for Task_DoRecordMixing
        if (!gTasks[tLinkTaskId].isActive)
        {
            tState = 4;
            if (gWirelessCommType == 0)
                tLinkTaskId = CreateTask_ReestablishCableClubLink();

            PrintTextOnRecordMixing(gText_RecordMixingComplete);
            tTimer = 0;
        }
        break;
    case 4: // wait 60 frames
        if (++tTimer > 60)
            tState = 5;
        break;
    case 5: // Wait for the task created by CreateTask_ReestablishCableClubLink
        if (!gTasks[tLinkTaskId].isActive)
        {
            Free(sReceivedRecords);
            Free(sSentRecord);
            SetLinkWaitingForScript();
            if (gWirelessCommType != 0)
                CreateTask(Task_ReturnToFieldRecordMixing, 10);
            ClearDialogWindowAndFrame(0, TRUE);
            DestroyTask(taskId);
            ScriptContext_Enable();
        }
        break;
    }
}

#undef tTimer
#undef tLinkTaskId
#undef tSoundTaskId

// Task data for Task_MixingRecordsRecv and subsequent tasks
#define tSentRecord    data[2] // Used to store a ptr, so data[2] and data[3]
#define tNumChunksSent data[4]
#define tMultiplayerId data[5]
#define tCopyTaskId    data[10]

// Task data for Task_CopyReceiveBuffer
#define tParentTaskId     data[0]
#define tNumChunksRecv(i) data[1 + (i)] // Number of chunks of the record received per player
#define tRecvRecords      data[5] // Used to store a ptr, so data[5] and data[6]

static void Task_MixingRecordsRecv(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    switch (task->tState)
    {
    case 0:
        PrintTextOnRecordMixing(gText_MixingRecords);
        task->data[8] = 0x708;
        task->tState = 400;
        ClearLinkCallback_2();
        break;
    case 100: // wait 20 frames
        if (++task->data[12] > 20)
        {
            task->data[12] = 0;
            task->tState = 101;
        }
        break;
    case 101:
        {
            u8 players = GetLinkPlayerCount_2();
            if (IsLinkMaster() == TRUE)
            {
                if (players == GetSavedPlayerCount())
                {
                    PlaySE(SE_PIN);
                    task->tState = 201;
                    task->data[12] = 0;
                }
            }
            else
            {
                PlaySE(SE_BOO);
                task->tState = 301;
            }
        }
        break;
    case 201:
        // We're the link master. Delay for 30 frames per connected player.
        if (GetSavedPlayerCount() == GetLinkPlayerCount_2() && ++task->data[12] > (GetLinkPlayerCount_2() * 30))
        {
            CheckShouldAdvanceLinkState();
            task->tState = 1;
        }
        break;
    case 301:
        if (GetSavedPlayerCount() == GetLinkPlayerCount_2())
            task->tState = 1;
        break;
    case 400: // wait 20 frames
        if (++task->data[12] > 20)
        {
            task->tState = 1;
            task->data[12] = 0;
        }
        break;
    case 1: // wait for handshake
        if (gReceivedRemoteLinkPlayers)
        {
            ConvertIntToDecimalStringN(gStringVar1, GetMultiplayerId_(), STR_CONV_MODE_LEADING_ZEROS, 2);
            task->tState = 5;
        }
        break;
    case 2:
        {
            u8 subTaskId;

            task->data[6] = GetLinkPlayerCount_2();
            task->tState = 0;
            task->tMultiplayerId = GetMultiplayerId_();
            task->func = Task_SendPacket;
            if (Link_AnyPartnersPlayingRubyOrSapphire())
            {
                StorePtrInTaskData(sSentRecord, &task->tSentRecord);
                subTaskId = CreateTask(Task_CopyReceiveBuffer, 80);
                task->tCopyTaskId = subTaskId;
                gTasks[subTaskId].tParentTaskId = taskId;
                StorePtrInTaskData(sReceivedRecords, &gTasks[subTaskId].tRecvRecords);
                sRecordStructSize = sizeof(struct PlayerRecordRS);
            }
            else
            {
                StorePtrInTaskData(sSentRecord, &task->tSentRecord);
                subTaskId = CreateTask(Task_CopyReceiveBuffer, 80);
                task->tCopyTaskId = subTaskId;
                gTasks[subTaskId].tParentTaskId = taskId;
                StorePtrInTaskData(sReceivedRecords, &gTasks[subTaskId].tRecvRecords);
                sRecordStructSize = sizeof(struct PlayerRecordEmerald);
            }
        }
        break;
    case 5: // wait 60 frames
        if (++task->data[10] > 60)
        {
            task->data[10] = 0;
            task->tState = 2;
        }
        break;
    }
}

static void Task_SendPacket(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    switch (task->tState)
    {
    case 0: // Copy record data chunk to send buffer
        {
            void *recordData = LoadPtrFromTaskData(&task->tSentRecord) + task->tNumChunksSent * BUFFER_CHUNK_SIZE;

            memcpy(gBlockSendBuffer, recordData, BUFFER_CHUNK_SIZE);
            task->tState++;
        }
        break;
    case 1:
        if (GetMultiplayerId() == 0)
            SendBlockRequest(BLOCK_REQ_SIZE_200);
        task->tState++;
        break;
    case 2:
        break;
    case 3:
        // If sent final chunk of record, move on to next state.
        // Otherwise return to first state and send next chunk.
        task->tNumChunksSent++;
        if (task->tNumChunksSent == sRecordStructSize / BUFFER_CHUNK_SIZE + 1)
            task->tState++;
        else
            task->tState = 0;
        break;
    case 4:
        if (!gTasks[task->tCopyTaskId].isActive)
            task->func = Task_SendPacket_SwitchToReceive;
        break;
    }
}

static void Task_CopyReceiveBuffer(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    u8 status = GetBlockReceivedStatus();
    u8 handledPlayers = 0;

    if (status == GetLinkPlayerCountAsBitFlags())
    {
        u8 i;
        for (i = 0; i < GetLinkPlayerCount(); i++)
        {
            if ((status >> i) & 1)
            {
                void *dest = LoadPtrFromTaskData(&task->tRecvRecords) + task->tNumChunksRecv(i) * BUFFER_CHUNK_SIZE + sRecordStructSize * i;
                void *src = GetPlayerRecvBuffer(i);
                if ((task->tNumChunksRecv(i) + 1) * BUFFER_CHUNK_SIZE > sRecordStructSize)
                    memcpy(dest, src, sRecordStructSize - task->tNumChunksRecv(i) * BUFFER_CHUNK_SIZE);
                else
                    memcpy(dest, src, BUFFER_CHUNK_SIZE);
                ResetBlockReceivedFlag(i);
                task->tNumChunksRecv(i)++;
                if (task->tNumChunksRecv(i) == sRecordStructSize / BUFFER_CHUNK_SIZE + 1)
                    handledPlayers++;
            }
        }
        gTasks[task->tParentTaskId].tState++;
    }

    if (handledPlayers == GetLinkPlayerCount())
        DestroyTask(taskId);
}

static void Task_WaitReceivePacket(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    // Wait for Task_CopyReceiveBuffer to finish
    if (!gTasks[task->tCopyTaskId].isActive)
        DestroyTask(taskId);
}

static void Task_ReceivePacket(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    task->func = Task_WaitReceivePacket;
    if (sReadyToReceive == TRUE)
        ReceiveExchangePacket(task->tMultiplayerId);
}

static void Task_SendPacket_SwitchToReceive(u8 taskId)
{
    gTasks[taskId].func = Task_ReceivePacket;
    sReadyToReceive = TRUE;
}

static void *LoadPtrFromTaskData(const u16 *asShort)
{
    return (void *)(asShort[0] | (asShort[1] << 16));
}

static void StorePtrInTaskData(void *records, u16 *asShort)
{
    asShort[0] = (u32)records;
    asShort[1] = ((u32)records >> 16);
}

static u8 GetMultiplayerId_(void)
{
    return GetMultiplayerId();
}

static void *GetPlayerRecvBuffer(u8 id)
{
    return gBlockRecvBuffer[id];
}

static void ShufflePlayerIndices(u32 *data)
{
    u32 i;
    u32 linkTrainerId;
    u32 players = GetLinkPlayerCount();

    switch (players)
    {
    case 2:
        for (i = 0; i < ARRAY_COUNT(sPlayerIdxOrders_2Player); i++)
            data[i] = sPlayerIdxOrders_2Player[i];
        break;
    case 3:
        linkTrainerId = GetLinkPlayerTrainerId(0) % ARRAY_COUNT(sPlayerIdxOrders_3Player);
        for (i = 0; i < ARRAY_COUNT(sPlayerIdxOrders_3Player[0]); i++)
            data[i] = sPlayerIdxOrders_3Player[linkTrainerId][i];
        break;
    case 4:
        linkTrainerId = GetLinkPlayerTrainerId(0) % ARRAY_COUNT(sPlayerIdxOrders_4Player);
        for (i = 0; i < ARRAY_COUNT(sPlayerIdxOrders_4Player[0]); i++)
            data[i] = sPlayerIdxOrders_4Player[linkTrainerId][i];
        break;
    }
}

static __attribute__((naked)) void ReceiveOldManData(OldMan *records, size_t recordSize, u8 multiplayerId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	sub sp, #0x10\n\t"
        "	adds r5, r0, #0\n\t"
        "	adds r4, r1, #0\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	lsrs r6, r2, #0x18\n\t"
        "	mov r0, sp\n\t"
        "	bl ShufflePlayerIndices\n\t"
        "	ldr r1, _080E70E4\n\t"
        "	lsls r0, r6, #2\n\t"
        "	add r0, sp\n\t"
        "	ldr r2, [r0]\n\t"
        "	lsls r0, r2, #3\n\t"
        "	subs r0, r0, r2\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r1, r0, r1\n\t"
        "	ldrb r0, [r1]\n\t"
        "	subs r0, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	cmp r0, #1\n\t"
        "	bhi _080E70F8\n\t"
        "	ldrh r0, [r1, #0x1a]\n\t"
        "	cmp r0, #1\n\t"
        "	bne _080E70E8\n\t"
        "	adds r0, r4, #0\n\t"
        "	muls r0, r2, r0\n\t"
        "	adds r0, r5, r0\n\t"
        "	ldrh r3, [r1, #0x1a]\n\t"
        "	movs r1, #1\n\t"
        "	movs r2, #2\n\t"
        "	bl SetMauvilleOldManLanguage\n\t"
        "	b _080E70F8\n\t"
        "	.align 2, 0\n\t"
        "_080E70E4: .4byte gLinkPlayers\n\t"
        "_080E70E8:\n\t"
        "	adds r0, r4, #0\n\t"
        "	muls r0, r2, r0\n\t"
        "	adds r0, r5, r0\n\t"
        "	ldrh r3, [r1, #0x1a]\n\t"
        "	movs r1, #1\n\t"
        "	adds r2, r3, #0\n\t"
        "	bl SetMauvilleOldManLanguage\n\t"
        "_080E70F8:\n\t"
        "	ldr r0, _080E7118\n\t"
        "	ldr r0, [r0]\n\t"
        "	lsls r1, r6, #2\n\t"
        "	add r1, sp\n\t"
        "	ldr r1, [r1]\n\t"
        "	muls r1, r4, r1\n\t"
        "	adds r1, r5, r1\n\t"
        "	movs r2, #0x40\n\t"
        "	bl memcpy\n\t"
        "	bl ResetMauvilleOldManFlag\n\t"
        "	add sp, #0x10\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080E7118: .4byte sOldManSave\n\t"
        ".syntax divided\n\t"
    );
}

static __attribute__((naked)) void ReceiveBattleTowerData(void *records, size_t recordSize, u8 multiplayerId)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sb\n\t"
        "	mov r6, r8\n\t"
        "	push {r6, r7}\n\t"
        "	sub sp, #0x10\n\t"
        "	mov r8, r0\n\t"
        "	adds r6, r1, #0\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	lsrs r5, r2, #0x18\n\t"
        "	mov r0, sp\n\t"
        "	bl ShufflePlayerIndices\n\t"
        "	bl Link_AnyPartnersPlayingRubyOrSapphire\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E71B4\n\t"
        "	lsls r0, r5, #2\n\t"
        "	mov r1, sp\n\t"
        "	adds r7, r1, r0\n\t"
        "	ldr r0, [r7]\n\t"
        "	muls r0, r6, r0\n\t"
        "	add r0, r8\n\t"
        "	adds r4, r6, #0\n\t"
        "	muls r4, r5, r4\n\t"
        "	mov r1, r8\n\t"
        "	adds r5, r1, r4\n\t"
        "	adds r1, r5, #0\n\t"
        "	bl RubyBattleTowerRecordToEmerald\n\t"
        "	adds r6, r0, #0\n\t"
        "	mov sb, r4\n\t"
        "	cmp r6, #1\n\t"
        "	bne _080E71CE\n\t"
        "	ldr r4, _080E7184\n\t"
        "	ldr r0, [r7]\n\t"
        "	lsls r1, r0, #3\n\t"
        "	subs r1, r1, r0\n\t"
        "	lsls r1, r1, #2\n\t"
        "	adds r1, r1, r4\n\t"
        "	ldrh r0, [r1, #0x1a]\n\t"
        "	cmp r0, #1\n\t"
        "	bne _080E7188\n\t"
        "	adds r0, r5, #4\n\t"
        "	bl IsStringJapanese\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080E7192\n\t"
        "	adds r1, r5, #0\n\t"
        "	adds r1, #0xe4\n\t"
        "	movs r0, #2\n\t"
        "	strb r0, [r1]\n\t"
        "	b _080E71AC\n\t"
        "	.align 2, 0\n\t"
        "_080E7184: .4byte gLinkPlayers\n\t"
        "_080E7188:\n\t"
        "	adds r0, r5, #4\n\t"
        "	bl IsStringJapanese\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E719A\n\t"
        "_080E7192:\n\t"
        "	adds r0, r5, #0\n\t"
        "	adds r0, #0xe4\n\t"
        "	strb r6, [r0]\n\t"
        "	b _080E71AC\n\t"
        "_080E719A:\n\t"
        "	ldr r1, [r7]\n\t"
        "	lsls r0, r1, #3\n\t"
        "	subs r0, r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r0, r4\n\t"
        "	ldrh r1, [r0, #0x1a]\n\t"
        "	adds r0, r5, #0\n\t"
        "	adds r0, #0xe4\n\t"
        "	strb r1, [r0]\n\t"
        "_080E71AC:\n\t"
        "	adds r0, r5, #0\n\t"
        "	bl CalcEmeraldBattleTowerChecksum\n\t"
        "	b _080E71CE\n\t"
        "_080E71B4:\n\t"
        "	adds r4, r6, #0\n\t"
        "	muls r4, r5, r4\n\t"
        "	mov r1, r8\n\t"
        "	adds r0, r1, r4\n\t"
        "	lsls r1, r5, #2\n\t"
        "	add r1, sp\n\t"
        "	ldr r1, [r1]\n\t"
        "	muls r1, r6, r1\n\t"
        "	add r1, r8\n\t"
        "	movs r2, #0xec\n\t"
        "	bl memcpy\n\t"
        "	mov sb, r4\n\t"
        "_080E71CE:\n\t"
        "	mov r0, r8\n\t"
        "	add r0, sb\n\t"
        "	bl PutNewBattleTowerRecord\n\t"
        "	add sp, #0x10\n\t"
        "	pop {r3, r4}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        ".syntax divided\n\t"
    );
}

static void ReceiveLilycoveLadyData(LilycoveLady *records, size_t recordSize, u8 multiplayerId)
{
    LilycoveLady *lilycoveLady;
    u32 mixIndices[MAX_LINK_PLAYERS];

    ShufflePlayerIndices(mixIndices);
    memcpy((void *)records + recordSize * multiplayerId, sLilycoveLadySave, sizeof(LilycoveLady));

    if (GetLilycoveLadyId() == 0)
    {
        lilycoveLady = Alloc(sizeof(*lilycoveLady));
        if (lilycoveLady == NULL)
            return;

        memcpy(lilycoveLady, sLilycoveLadySave, sizeof(LilycoveLady));
    }
    else
    {
        lilycoveLady = NULL;
    }

    memcpy(sLilycoveLadySave, (void *)records + recordSize * mixIndices[multiplayerId], sizeof(LilycoveLady));
    ResetLilycoveLadyForRecordMix();
    if (lilycoveLady != NULL)
    {
        QuizLadyClearQuestionForRecordMix(lilycoveLady);
        Free(lilycoveLady);
    }
}

static u8 GetDaycareMailItemId(struct DaycareMail *mail)
{
    return mail->message.itemId;
}

// Indexes for a 2 element array used to store the multiplayer id and daycare
// slot that correspond to a daycare Pokémon that can hold an item.
enum {
    MULTIPLAYER_ID,
    DAYCARE_SLOT,
};

static __attribute__((naked)) void SwapDaycareMail(struct RecordMixingDaycareMail *records, size_t recordSize, u8 (*idxs)[2], u8 playerSlot1, u8 playerSlot2)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, lr}\n\t"
        "	mov r6, sl\n\t"
        "	mov r5, sb\n\t"
        "	mov r4, r8\n\t"
        "	push {r4, r5, r6}\n\t"
        "	sub sp, #0x38\n\t"
        "	mov r8, r0\n\t"
        "	mov sl, r1\n\t"
        "	mov sb, r2\n\t"
        "	adds r4, r3, #0\n\t"
        "	ldr r5, [sp, #0x54]\n\t"
        "	lsls r4, r4, #0x18\n\t"
        "	lsls r5, r5, #0x18\n\t"
        "	lsrs r5, r5, #0x18\n\t"
        "	lsrs r4, r4, #0x17\n\t"
        "	add r4, sb\n\t"
        "	ldrb r0, [r4]\n\t"
        "	mov r6, sl\n\t"
        "	muls r6, r0, r6\n\t"
        "	add r6, r8\n\t"
        "	ldrb r0, [r4, #1]\n\t"
        "	lsls r1, r0, #3\n\t"
        "	subs r1, r1, r0\n\t"
        "	lsls r1, r1, #3\n\t"
        "	adds r1, r6, r1\n\t"
        "	mov r0, sp\n\t"
        "	movs r2, #0x38\n\t"
        "	bl memcpy\n\t"
        "	lsls r5, r5, #1\n\t"
        "	add r5, sb\n\t"
        "	ldrb r0, [r5]\n\t"
        "	mov r1, sl\n\t"
        "	muls r1, r0, r1\n\t"
        "	adds r0, r1, #0\n\t"
        "	add r8, r0\n\t"
        "	ldrb r1, [r4, #1]\n\t"
        "	lsls r0, r1, #3\n\t"
        "	subs r0, r0, r1\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r6, r6, r0\n\t"
        "	ldrb r0, [r5, #1]\n\t"
        "	lsls r1, r0, #3\n\t"
        "	subs r1, r1, r0\n\t"
        "	lsls r1, r1, #3\n\t"
        "	add r1, r8\n\t"
        "	adds r0, r6, #0\n\t"
        "	movs r2, #0x38\n\t"
        "	bl memcpy\n\t"
        "	ldrb r1, [r5, #1]\n\t"
        "	lsls r0, r1, #3\n\t"
        "	subs r0, r0, r1\n\t"
        "	lsls r0, r0, #3\n\t"
        "	add r8, r0\n\t"
        "	mov r0, r8\n\t"
        "	mov r1, sp\n\t"
        "	movs r2, #0x38\n\t"
        "	bl memcpy\n\t"
        "	add sp, #0x38\n\t"
        "	pop {r3, r4, r5}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	mov sl, r5\n\t"
        "	pop {r4, r5, r6}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        ".syntax divided\n\t"
    );
}

// This sum is used to determine which players will swap daycare mail if there are more than 2 players who can.
// The TV show data is used to calculate this sum.
static void CalculateDaycareMailRandSum(const u8 *src)
{
    u8 sum;
    s32 i;

    sum = 0;
    for (i = 0; i < 256; i++)
        sum += src[i];

    sDaycareMailRandSum = sum;
}

static u8 GetDaycareMailRandSum(void)
{
    return sDaycareMailRandSum;
}

static __attribute__((naked)) void ReceiveDaycareMailData(struct RecordMixingDaycareMail *records, size_t recordSize, u8 multiplayerId, TVShow *shows)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sl\n\t"
        "	mov r6, sb\n\t"
        "	mov r5, r8\n\t"
        "	push {r5, r6, r7}\n\t"
        "	sub sp, #0x50\n\t"
        "	str r0, [sp, #0x2c]\n\t"
        "	str r1, [sp, #0x30]\n\t"
        "	lsls r2, r2, #0x18\n\t"
        "	lsrs r2, r2, #0x18\n\t"
        "	mov sb, r2\n\t"
        "	bl Random2\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	str r0, [sp, #0x38]\n\t"
        "	ldr r0, _080E73BC\n\t"
        "	ldrh r0, [r0, #4]\n\t"
        "	bl SeedRng2\n\t"
        "	bl GetLinkPlayerCount\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r4, r0, #0x18\n\t"
        "	movs r0, #0\n\t"
        "	mov r8, r0\n\t"
        "	mov r1, sp\n\t"
        "	adds r1, #0x1c\n\t"
        "	str r1, [sp, #0x48]\n\t"
        "	mov r2, sp\n\t"
        "	adds r2, #0x1d\n\t"
        "	str r2, [sp, #0x4c]\n\t"
        "	mov r3, sp\n\t"
        "	adds r3, #0xc\n\t"
        "	str r3, [sp, #0x44]\n\t"
        "	movs r7, #0xff\n\t"
        "	add r3, sp, #8\n\t"
        "	movs r2, #0\n\t"
        "	adds r6, r1, #0\n\t"
        "	ldr r5, [sp, #0x4c]\n\t"
        "_080E7380:\n\t"
        "	mov r1, sp\n\t"
        "	add r1, r8\n\t"
        "	adds r1, #4\n\t"
        "	ldrb r0, [r1]\n\t"
        "	orrs r0, r7\n\t"
        "	strb r0, [r1]\n\t"
        "	mov r1, r8\n\t"
        "	adds r0, r3, r1\n\t"
        "	strb r2, [r0]\n\t"
        "	lsls r1, r1, #1\n\t"
        "	adds r0, r6, r1\n\t"
        "	strb r2, [r0]\n\t"
        "	adds r1, r5, r1\n\t"
        "	strb r2, [r1]\n\t"
        "	mov r0, r8\n\t"
        "	adds r0, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	mov r8, r0\n\t"
        "	cmp r0, #3\n\t"
        "	bls _080E7380\n\t"
        "	movs r2, #0\n\t"
        "	mov r8, r2\n\t"
        "	lsls r4, r4, #0x10\n\t"
        "	str r4, [sp, #0x3c]\n\t"
        "	ldr r0, [sp, #0x30]\n\t"
        "	mov r3, sb\n\t"
        "	muls r3, r0, r3\n\t"
        "	str r3, [sp, #0x40]\n\t"
        "	b _080E74EC\n\t"
        "	.align 2, 0\n\t"
        "_080E73BC: .4byte gLinkPlayers\n\t"
        "_080E73C0:\n\t"
        "	ldr r1, [sp, #0x30]\n\t"
        "	mov r0, r8\n\t"
        "	muls r0, r1, r0\n\t"
        "	ldr r2, [sp, #0x2c]\n\t"
        "	adds r7, r2, r0\n\t"
        "	ldr r1, _080E7408\n\t"
        "	mov r3, r8\n\t"
        "	lsls r0, r3, #3\n\t"
        "	subs r0, r0, r3\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r1, r0, r1\n\t"
        "	ldrh r0, [r1, #0x1a]\n\t"
        "	cmp r0, #1\n\t"
        "	bne _080E7458\n\t"
        "	movs r6, #0\n\t"
        "	movs r0, #0x10\n\t"
        "	rsbs r0, r0, #0\n\t"
        "	mov sb, r0\n\t"
        "_080E73E4:\n\t"
        "	lsls r4, r6, #3\n\t"
        "	subs r0, r4, r6\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r5, r7, r0\n\t"
        "	adds r0, r5, #0\n\t"
        "	adds r0, #0x24\n\t"
        "	bl IsStringJapanese\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E740C\n\t"
        "	adds r0, r5, #0\n\t"
        "	adds r0, #0x37\n\t"
        "	ldrb r1, [r0]\n\t"
        "	mov r2, sb\n\t"
        "	ands r1, r2\n\t"
        "	movs r2, #1\n\t"
        "	b _080E7418\n\t"
        "	.align 2, 0\n\t"
        "_080E7408: .4byte gLinkPlayers\n\t"
        "_080E740C:\n\t"
        "	adds r0, r5, #0\n\t"
        "	adds r0, #0x37\n\t"
        "	ldrb r1, [r0]\n\t"
        "	mov r3, sb\n\t"
        "	ands r1, r3\n\t"
        "	movs r2, #2\n\t"
        "_080E7418:\n\t"
        "	orrs r1, r2\n\t"
        "	strb r1, [r0]\n\t"
        "	subs r0, r4, r6\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r4, r7, r0\n\t"
        "	adds r0, r4, #0\n\t"
        "	adds r0, #0x2c\n\t"
        "	bl IsStringJapanese\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E743C\n\t"
        "	adds r2, r4, #0\n\t"
        "	adds r2, #0x37\n\t"
        "	ldrb r1, [r2]\n\t"
        "	movs r0, #0xf\n\t"
        "	ands r0, r1\n\t"
        "	movs r1, #0x10\n\t"
        "	b _080E7448\n\t"
        "_080E743C:\n\t"
        "	adds r2, r4, #0\n\t"
        "	adds r2, #0x37\n\t"
        "	ldrb r1, [r2]\n\t"
        "	movs r0, #0xf\n\t"
        "	ands r0, r1\n\t"
        "	movs r1, #0x20\n\t"
        "_080E7448:\n\t"
        "	orrs r0, r1\n\t"
        "	strb r0, [r2]\n\t"
        "	adds r0, r6, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r6, r0, #0x10\n\t"
        "	cmp r6, #1\n\t"
        "	bls _080E73E4\n\t"
        "	b _080E74E2\n\t"
        "_080E7458:\n\t"
        "	movs r6, #0\n\t"
        "	mov sb, r1\n\t"
        "	movs r0, #0xf\n\t"
        "	mov sl, r0\n\t"
        "_080E7460:\n\t"
        "	lsls r4, r6, #3\n\t"
        "	subs r0, r4, r6\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r5, r7, r0\n\t"
        "	adds r0, r5, #0\n\t"
        "	adds r0, #0x24\n\t"
        "	bl IsStringJapanese\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E7488\n\t"
        "	adds r0, r5, #0\n\t"
        "	adds r0, #0x37\n\t"
        "	ldrb r1, [r0]\n\t"
        "	movs r2, #0x10\n\t"
        "	rsbs r2, r2, #0\n\t"
        "	ands r1, r2\n\t"
        "	movs r2, #1\n\t"
        "	orrs r1, r2\n\t"
        "	strb r1, [r0]\n\t"
        "	b _080E74A0\n\t"
        "_080E7488:\n\t"
        "	mov r3, sb\n\t"
        "	ldrb r0, [r3, #0x1a]\n\t"
        "	adds r2, r5, #0\n\t"
        "	adds r2, #0x37\n\t"
        "	mov r1, sl\n\t"
        "	ands r1, r0\n\t"
        "	ldrb r0, [r2]\n\t"
        "	movs r3, #0x10\n\t"
        "	rsbs r3, r3, #0\n\t"
        "	ands r0, r3\n\t"
        "	orrs r0, r1\n\t"
        "	strb r0, [r2]\n\t"
        "_080E74A0:\n\t"
        "	subs r0, r4, r6\n\t"
        "	lsls r0, r0, #3\n\t"
        "	adds r4, r7, r0\n\t"
        "	adds r0, r4, #0\n\t"
        "	adds r0, #0x2c\n\t"
        "	bl IsStringJapanese\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E74C4\n\t"
        "	adds r2, r4, #0\n\t"
        "	adds r2, #0x37\n\t"
        "	ldrb r1, [r2]\n\t"
        "	mov r0, sl\n\t"
        "	ands r0, r1\n\t"
        "	movs r1, #0x10\n\t"
        "	orrs r0, r1\n\t"
        "	strb r0, [r2]\n\t"
        "	b _080E74D8\n\t"
        "_080E74C4:\n\t"
        "	mov r0, sb\n\t"
        "	ldrb r1, [r0, #0x1a]\n\t"
        "	adds r3, r4, #0\n\t"
        "	adds r3, #0x37\n\t"
        "	lsls r1, r1, #4\n\t"
        "	ldrb r2, [r3]\n\t"
        "	mov r0, sl\n\t"
        "	ands r0, r2\n\t"
        "	orrs r0, r1\n\t"
        "	strb r0, [r3]\n\t"
        "_080E74D8:\n\t"
        "	adds r0, r6, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r6, r0, #0x10\n\t"
        "	cmp r6, #1\n\t"
        "	bls _080E7460\n\t"
        "_080E74E2:\n\t"
        "	mov r0, r8\n\t"
        "	adds r0, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	mov r8, r0\n\t"
        "_080E74EC:\n\t"
        "	bl GetLinkPlayerCount\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	cmp r8, r0\n\t"
        "	bhs _080E74FA\n\t"
        "	b _080E73C0\n\t"
        "_080E74FA:\n\t"
        "	movs r1, #0\n\t"
        "	str r1, [sp, #0x34]\n\t"
        "	mov r8, r1\n\t"
        "	ldr r2, [sp, #0x3c]\n\t"
        "	lsrs r0, r2, #0x10\n\t"
        "	cmp r1, r0\n\t"
        "	bhs _080E7556\n\t"
        "	adds r5, r0, #0\n\t"
        "_080E750A:\n\t"
        "	ldr r3, [sp, #0x30]\n\t"
        "	mov r0, r8\n\t"
        "	muls r0, r3, r0\n\t"
        "	ldr r1, [sp, #0x2c]\n\t"
        "	adds r7, r1, r0\n\t"
        "	ldr r0, [r7, #0x70]\n\t"
        "	cmp r0, #0\n\t"
        "	beq _080E7548\n\t"
        "	movs r6, #0\n\t"
        "	cmp r6, r0\n\t"
        "	bhs _080E7548\n\t"
        "	adds r3, r7, #0\n\t"
        "	adds r3, #0x74\n\t"
        "	ldr r2, [sp, #0x48]\n\t"
        "	mov r0, r8\n\t"
        "	lsls r1, r0, #1\n\t"
        "	movs r4, #1\n\t"
        "_080E752C:\n\t"
        "	lsls r0, r6, #1\n\t"
        "	adds r0, r3, r0\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080E753C\n\t"
        "	adds r0, r6, r1\n\t"
        "	adds r0, r2, r0\n\t"
        "	strb r4, [r0]\n\t"
        "_080E753C:\n\t"
        "	adds r0, r6, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r6, r0, #0x10\n\t"
        "	ldr r0, [r7, #0x70]\n\t"
        "	cmp r6, r0\n\t"
        "	blo _080E752C\n\t"
        "_080E7548:\n\t"
        "	mov r0, r8\n\t"
        "	adds r0, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	mov r8, r0\n\t"
        "	cmp r8, r5\n\t"
        "	blo _080E750A\n\t"
        "_080E7556:\n\t"
        "	movs r6, #0\n\t"
        "	mov r8, r6\n\t"
        "	ldr r1, [sp, #0x3c]\n\t"
        "	cmp r1, #0\n\t"
        "	beq _080E764A\n\t"
        "	add r2, sp, #0x24\n\t"
        "	mov sl, r2\n\t"
        "	movs r3, #0x25\n\t"
        "	add r3, sp\n\t"
        "	mov sb, r3\n\t"
        "_080E756A:\n\t"
        "	ldr r1, [sp, #0x30]\n\t"
        "	mov r0, r8\n\t"
        "	muls r0, r1, r0\n\t"
        "	ldr r2, [sp, #0x2c]\n\t"
        "	adds r7, r2, r0\n\t"
        "	mov r3, r8\n\t"
        "	lsls r1, r3, #1\n\t"
        "	ldr r2, [sp, #0x48]\n\t"
        "	adds r0, r2, r1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, #1\n\t"
        "	beq _080E758C\n\t"
        "	ldr r3, [sp, #0x4c]\n\t"
        "	adds r0, r3, r1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, #1\n\t"
        "	bne _080E7596\n\t"
        "_080E758C:\n\t"
        "	ldr r0, [sp, #0x34]\n\t"
        "	adds r0, #1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	str r0, [sp, #0x34]\n\t"
        "_080E7596:\n\t"
        "	ldr r2, [sp, #0x48]\n\t"
        "	adds r0, r2, r1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, #1\n\t"
        "	bne _080E75BA\n\t"
        "	ldr r3, [sp, #0x4c]\n\t"
        "	adds r0, r3, r1\n\t"
        "	ldrb r2, [r0]\n\t"
        "	cmp r2, #0\n\t"
        "	bne _080E75BA\n\t"
        "_080E75AA:\n\t"
        "	lsls r1, r6, #1\n\t"
        "	mov r3, sl\n\t"
        "	adds r0, r3, r1\n\t"
        "	mov r3, r8\n\t"
        "	strb r3, [r0]\n\t"
        "	add r1, sb\n\t"
        "	strb r2, [r1]\n\t"
        "	b _080E7634\n\t"
        "_080E75BA:\n\t"
        "	ldr r2, [sp, #0x48]\n\t"
        "	adds r0, r2, r1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, #0\n\t"
        "	bne _080E75CE\n\t"
        "	ldr r3, [sp, #0x4c]\n\t"
        "	adds r0, r3, r1\n\t"
        "	ldrb r2, [r0]\n\t"
        "	cmp r2, #1\n\t"
        "	beq _080E75AA\n\t"
        "_080E75CE:\n\t"
        "	ldr r2, [sp, #0x48]\n\t"
        "	adds r0, r2, r1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, #1\n\t"
        "	bne _080E763A\n\t"
        "	ldr r3, [sp, #0x4c]\n\t"
        "	adds r0, r3, r1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	cmp r0, #1\n\t"
        "	bne _080E763A\n\t"
        "	lsls r5, r6, #1\n\t"
        "	mov r1, sl\n\t"
        "	adds r0, r1, r5\n\t"
        "	mov r2, r8\n\t"
        "	strb r2, [r0]\n\t"
        "	adds r0, r7, #0\n\t"
        "	bl GetDaycareMailItemId\n\t"
        "	adds r4, r0, #0\n\t"
        "	lsls r4, r4, #0x18\n\t"
        "	lsrs r4, r4, #0x18\n\t"
        "	adds r0, r7, #0\n\t"
        "	adds r0, #0x38\n\t"
        "	bl GetDaycareMailItemId\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r1, r0, #0x18\n\t"
        "	cmp r4, #0\n\t"
        "	bne _080E7616\n\t"
        "	cmp r1, #0\n\t"
        "	beq _080E761A\n\t"
        "	mov r3, sb\n\t"
        "	adds r1, r3, r5\n\t"
        "	movs r0, #1\n\t"
        "	strb r0, [r1]\n\t"
        "	b _080E7634\n\t"
        "_080E7616:\n\t"
        "	cmp r1, #0\n\t"
        "	beq _080E762E\n\t"
        "_080E761A:\n\t"
        "	bl Random2\n\t"
        "	mov r1, sb\n\t"
        "	adds r2, r1, r5\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	movs r1, #1\n\t"
        "	ands r0, r1\n\t"
        "	strb r0, [r2]\n\t"
        "	b _080E7634\n\t"
        "_080E762E:\n\t"
        "	mov r2, sb\n\t"
        "	adds r0, r2, r5\n\t"
        "	strb r1, [r0]\n\t"
        "_080E7634:\n\t"
        "	adds r0, r6, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r6, r0, #0x10\n\t"
        "_080E763A:\n\t"
        "	mov r0, r8\n\t"
        "	adds r0, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r3, r0, #0x10\n\t"
        "	mov r8, r3\n\t"
        "	ldr r1, [sp, #0x3c]\n\t"
        "	cmp r0, r1\n\t"
        "	blo _080E756A\n\t"
        "_080E764A:\n\t"
        "	movs r2, #0\n\t"
        "	mov r8, r2\n\t"
        "	ldr r3, [sp, #0x40]\n\t"
        "	lsls r0, r3, #4\n\t"
        "	subs r0, r0, r3\n\t"
        "	lsls r0, r0, #3\n\t"
        "	ldr r1, [sp, #0x2c]\n\t"
        "	adds r7, r1, r0\n\t"
        "	ldr r1, [sp, #0x44]\n\t"
        "_080E765C:\n\t"
        "	mov r2, r8\n\t"
        "	lsls r0, r2, #2\n\t"
        "	adds r0, r1, r0\n\t"
        "	str r7, [r0]\n\t"
        "	mov r0, r8\n\t"
        "	adds r0, #1\n\t"
        "	lsls r0, r0, #0x10\n\t"
        "	lsrs r0, r0, #0x10\n\t"
        "	mov r8, r0\n\t"
        "	cmp r0, #3\n\t"
        "	bls _080E765C\n\t"
        "	bl GetDaycareMailRandSum\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r0, r0, #0x18\n\t"
        "	movs r1, #3\n\t"
        "	bl __umodsi3\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r1, r0, #0x18\n\t"
        "	ldr r3, [sp, #0x34]\n\t"
        "	cmp r3, #3\n\t"
        "	beq _080E76AE\n\t"
        "	cmp r3, #3\n\t"
        "	bgt _080E7694\n\t"
        "	cmp r3, #2\n\t"
        "	beq _080E769C\n\t"
        "	b _080E7704\n\t"
        "_080E7694:\n\t"
        "	ldr r0, [sp, #0x34]\n\t"
        "	cmp r0, #4\n\t"
        "	beq _080E76D0\n\t"
        "	b _080E7704\n\t"
        "_080E769C:\n\t"
        "	add r2, sp, #0x24\n\t"
        "	movs r0, #1\n\t"
        "	str r0, [sp]\n\t"
        "	ldr r0, [sp, #0x2c]\n\t"
        "	ldr r1, [sp, #0x30]\n\t"
        "	movs r3, #0\n\t"
        "	bl SwapDaycareMail\n\t"
        "	b _080E7704\n\t"
        "_080E76AE:\n\t"
        "	ldr r0, _080E76CC\n\t"
        "	lsls r1, r1, #1\n\t"
        "	adds r2, r1, r0\n\t"
        "	ldrb r3, [r2]\n\t"
        "	adds r0, #1\n\t"
        "	adds r1, r1, r0\n\t"
        "	ldrb r0, [r1]\n\t"
        "	add r2, sp, #0x24\n\t"
        "	str r0, [sp]\n\t"
        "	ldr r0, [sp, #0x2c]\n\t"
        "	ldr r1, [sp, #0x30]\n\t"
        "	bl SwapDaycareMail\n\t"
        "	b _080E7704\n\t"
        "	.align 2, 0\n\t"
        "_080E76CC: .4byte sDaycareMailSwapIds_3Player\n\t"
        "_080E76D0:\n\t"
        "	add r6, sp, #0x24\n\t"
        "	ldr r4, _080E7744\n\t"
        "	lsls r5, r1, #2\n\t"
        "	adds r0, r5, r4\n\t"
        "	ldrb r3, [r0]\n\t"
        "	adds r0, r4, #1\n\t"
        "	adds r0, r5, r0\n\t"
        "	ldrb r0, [r0]\n\t"
        "	str r0, [sp]\n\t"
        "	ldr r0, [sp, #0x2c]\n\t"
        "	ldr r1, [sp, #0x30]\n\t"
        "	adds r2, r6, #0\n\t"
        "	bl SwapDaycareMail\n\t"
        "	adds r0, r4, #2\n\t"
        "	adds r0, r5, r0\n\t"
        "	ldrb r3, [r0]\n\t"
        "	adds r4, #3\n\t"
        "	adds r5, r5, r4\n\t"
        "	ldrb r0, [r5]\n\t"
        "	str r0, [sp]\n\t"
        "	ldr r0, [sp, #0x2c]\n\t"
        "	ldr r1, [sp, #0x30]\n\t"
        "	adds r2, r6, #0\n\t"
        "	bl SwapDaycareMail\n\t"
        "_080E7704:\n\t"
        "	ldr r1, [sp, #0x2c]\n\t"
        "	ldr r2, [sp, #0x40]\n\t"
        "	adds r7, r1, r2\n\t"
        "	ldr r4, _080E7748\n\t"
        "	ldr r0, [r4]\n\t"
        "	movs r3, #0xc2\n\t"
        "	lsls r3, r3, #6\n\t"
        "	adds r0, r0, r3\n\t"
        "	adds r1, r7, #0\n\t"
        "	movs r2, #0x38\n\t"
        "	bl memcpy\n\t"
        "	ldr r0, [r4]\n\t"
        "	ldr r1, _080E774C\n\t"
        "	adds r0, r0, r1\n\t"
        "	adds r1, r7, #0\n\t"
        "	adds r1, #0x38\n\t"
        "	movs r2, #0x38\n\t"
        "	bl memcpy\n\t"
        "	ldr r0, [sp, #0x38]\n\t"
        "	bl SeedRng\n\t"
        "	add sp, #0x50\n\t"
        "	pop {r3, r4, r5}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	mov sl, r5\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_080E7744: .4byte sDaycareMailSwapIds_4Player\n\t"
        "_080E7748: .4byte gSaveBlock1Ptr\n\t"
        "_080E774C: .4byte 0x0000310C\n\t"
        ".syntax divided\n\t"
    );
}


static void ReceiveGiftItem(u16 *item, u8 multiplayerId)
{
    if (multiplayerId != 0 && *item != ITEM_NONE && GetPocketByItemId(*item) == POCKET_KEY_ITEMS)
    {
        if (!CheckBagHasItem(*item, 1) && !CheckPCHasItem(*item, 1) && AddBagItem(*item, 1))
        {
            VarSet(VAR_TEMP_RECORD_MIX_GIFT_ITEM, *item);
            StringCopy(gStringVar1, gLinkPlayers[0].name);
            if (*item == ITEM_EON_TICKET)
                FlagSet(FLAG_ENABLE_SHIP_SOUTHERN_ISLAND);
        }
        else
        {
            VarSet(VAR_TEMP_RECORD_MIX_GIFT_ITEM, ITEM_NONE);
        }
    }
}

static void Task_DoRecordMixing(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    switch (task->tState)
    {
    case 0:
        task->tState++;
        break;
    case 1:
        if (Link_AnyPartnersPlayingRubyOrSapphire())
            task->tState++;
        else
            task->tState = 6;
        break;
    case 2:
        // Mixing Ruby/Sapphire records.
        SetContinueGameWarpStatusToDynamicWarp();
        WriteSaveBlock2();
        task->tState++;
        break;
    case 3:
        if (WriteSaveBlock1Sector())
        {
            ClearContinueGameWarpStatus2();
            task->tState = 4;
            task->data[1] = 0;
        }
        break;
    case 4: // Wait 10 frames
        if (++task->data[1] > 10)
        {
            SetCloseLinkCallback();
            task->tState++;
        }
        break;
    case 5:
        // Finish mixing Ruby/Sapphire records
        if (gReceivedRemoteLinkPlayers == FALSE)
            DestroyTask(taskId);
        break;

    // Mixing Emerald records.
    case 6:
        if (!Rfu_SetLinkRecovery(FALSE))
        {
            CreateTask(Task_LinkFullSave, 5);
            task->tState++;
        }
        break;
    case 7: // wait for Task_LinkFullSave to finish.
        if (!FuncIsActiveTask(Task_LinkFullSave))
        {
            if (gWirelessCommType)
            {
                Rfu_SetLinkRecovery(TRUE);
                task->tState = 8;
            }
            else
            {
                task->tState = 4;
            }
        }
        break;
    case 8:
        SetLinkStandbyCallback();
        task->tState++;
        break;
    case 9:
        if (IsLinkTaskFinished())
            DestroyTask(taskId);
        break;
    }
}

static void GetSavedApprentices(struct Apprentice *dst, struct Apprentice *src)
{
    s32 i, id;
    s32 apprenticeSaveId, oldPlayerApprenticeSaveId;
    s32 numOldPlayerApprentices, numMixApprentices;

    dst[0].playerName[0] = EOS;
    dst[1].playerName[0] = EOS;

    dst[0] = src[0];

    oldPlayerApprenticeSaveId = 0;
    numOldPlayerApprentices = 0;
    apprenticeSaveId = 0;
    numMixApprentices = 0;
    for (i = 0; i < 2; i++)
    {
        id = (i + gSaveBlock2Ptr->playerApprentice.saveId) % (APPRENTICE_COUNT - 1) + 1;
        if (src[id].playerName[0] != EOS)
        {
            if (GetTrainerId(src[id].playerId) != GetTrainerId(gSaveBlock2Ptr->playerTrainerId))
            {
                numMixApprentices++;
                apprenticeSaveId = id;
            }
            if (GetTrainerId(src[id].playerId) == GetTrainerId(gSaveBlock2Ptr->playerTrainerId))
            {
                numOldPlayerApprentices++;
                oldPlayerApprenticeSaveId = id;
            }
        }
    }

    // Prefer passing on other mixed Apprentices rather than old player's Apprentices
    if (numMixApprentices == 0 && numOldPlayerApprentices != 0)
    {
        numMixApprentices = numOldPlayerApprentices;
        apprenticeSaveId = oldPlayerApprenticeSaveId;
    }

    switch (numMixApprentices)
    {
    case 1:
        dst[1] = src[apprenticeSaveId];
        break;
    case 2:
        if (Random2() > 0x3333)
            dst[1] = src[gSaveBlock2Ptr->playerApprentice.saveId + 1];
        else
            dst[1] = src[((gSaveBlock2Ptr->playerApprentice.saveId + 1) % (APPRENTICE_COUNT - 1) + 1)];
        break;
    }
}

void GetPlayerHallRecords(struct PlayerHallRecords *dst)
{
    s32 i, j;

    for (i = 0; i < HALL_FACILITIES_COUNT; i++)
    {
        for (j = 0; j < FRONTIER_LVL_MODE_COUNT; j++)
        {
            CopyTrainerId(dst->onePlayer[i][j].id, gSaveBlock2Ptr->playerTrainerId);
            dst->onePlayer[i][j].language = GAME_LANGUAGE;
            StringCopy(dst->onePlayer[i][j].name, gSaveBlock2Ptr->playerName);
        }
    }

    for (j = 0; j < FRONTIER_LVL_MODE_COUNT; j++)
    {
        dst->twoPlayers[j].language = GAME_LANGUAGE;
        CopyTrainerId(dst->twoPlayers[j].id1, gSaveBlock2Ptr->playerTrainerId);
        CopyTrainerId(dst->twoPlayers[j].id2, gSaveBlock2Ptr->frontier.opponentTrainerIds[j]);
        StringCopy(dst->twoPlayers[j].name1, gSaveBlock2Ptr->playerName);
        StringCopy(dst->twoPlayers[j].name2, gSaveBlock2Ptr->frontier.opponentNames[j]);
    }

    for (i = 0; i < FRONTIER_LVL_MODE_COUNT; i++)
    {
        dst->onePlayer[RANKING_HALL_TOWER_SINGLES][i].winStreak = gSaveBlock2Ptr->frontier.towerRecordWinStreaks[FRONTIER_MODE_SINGLES][i];
        dst->onePlayer[RANKING_HALL_TOWER_DOUBLES][i].winStreak = gSaveBlock2Ptr->frontier.towerRecordWinStreaks[FRONTIER_MODE_DOUBLES][i];
        dst->onePlayer[RANKING_HALL_TOWER_MULTIS][i].winStreak = gSaveBlock2Ptr->frontier.towerRecordWinStreaks[FRONTIER_MODE_MULTIS][i];
        dst->onePlayer[RANKING_HALL_DOME][i].winStreak = gSaveBlock2Ptr->frontier.domeRecordWinStreaks[FRONTIER_MODE_SINGLES][i];
        dst->onePlayer[RANKING_HALL_PALACE][i].winStreak = gSaveBlock2Ptr->frontier.palaceRecordWinStreaks[FRONTIER_MODE_SINGLES][i];
        dst->onePlayer[RANKING_HALL_ARENA][i].winStreak = gSaveBlock2Ptr->frontier.arenaRecordStreaks[i];
        dst->onePlayer[RANKING_HALL_FACTORY][i].winStreak = gSaveBlock2Ptr->frontier.factoryRecordWinStreaks[FRONTIER_MODE_SINGLES][i];
        dst->onePlayer[RANKING_HALL_PIKE][i].winStreak = gSaveBlock2Ptr->frontier.pikeRecordStreaks[i];
        dst->onePlayer[RANKING_HALL_PYRAMID][i].winStreak = gSaveBlock2Ptr->frontier.pyramidRecordStreaks[i];

        dst->twoPlayers[i].winStreak = gSaveBlock2Ptr->frontier.towerRecordWinStreaks[FRONTIER_MODE_LINK_MULTIS][i];
    }
}

static bool32 IsApprenticeAlreadySaved(struct Apprentice *mixApprentice, struct Apprentice *apprentices)
{
    s32 i;

    for (i = 0; i < APPRENTICE_COUNT; i++)
    {
        if (GetTrainerId(mixApprentice->playerId) == GetTrainerId(apprentices[i].playerId)
            && mixApprentice->number == apprentices[i].number)
            return TRUE;
    }

    return FALSE;
}

static void ReceiveApprenticeData(struct Apprentice *records, size_t recordSize, u32 multiplayerId)
{
    s32 i, numApprentices, apprenticeId;
    struct Apprentice *mixApprentice;
    u32 mixIndices[MAX_LINK_PLAYERS];
    u32 apprenticeSaveId;

    ShufflePlayerIndices(mixIndices);
    mixApprentice = (void *)records + (recordSize * mixIndices[multiplayerId]);
    numApprentices = 0;
    apprenticeId = 0;
    for (i = 0; i < 2; i++)
    {
        if (mixApprentice[i].playerName[0] != EOS && !IsApprenticeAlreadySaved(&mixApprentice[i], &gSaveBlock2Ptr->apprentices[0]))
        {
            numApprentices++;
            apprenticeId = i;
        }
    }

    switch (numApprentices)
    {
    case 1:
        apprenticeSaveId = gSaveBlock2Ptr->playerApprentice.saveId + 1;
        gSaveBlock2Ptr->apprentices[apprenticeSaveId] = mixApprentice[apprenticeId];
        gSaveBlock2Ptr->playerApprentice.saveId = (gSaveBlock2Ptr->playerApprentice.saveId + 1) % (APPRENTICE_COUNT - 1);
        break;
    case 2:
        for (i = 0; i < 2; i++)
        {
            apprenticeSaveId = ((i ^ 1) + gSaveBlock2Ptr->playerApprentice.saveId) % (APPRENTICE_COUNT - 1) + 1;
            gSaveBlock2Ptr->apprentices[apprenticeSaveId] = mixApprentice[i];
        }
        gSaveBlock2Ptr->playerApprentice.saveId = (gSaveBlock2Ptr->playerApprentice.saveId + 2) % (APPRENTICE_COUNT - 1);
        break;
    }
}

static void GetNewHallRecords(struct RecordMixingHallRecords *dst, void *records, size_t recordSize, u32 multiplayerId, s32 linkPlayerCount)
{
    s32 i, j, k, l;
    s32 repeatTrainers;

    // Load sPartnerHallRecords with link partners' hall records
    k = 0;
    for (i = 0; i < linkPlayerCount; i++)
    {
        if (i != multiplayerId)
            sPartnerHallRecords[k++] = records;
        if (k == HALL_RECORDS_COUNT)
            break;
        records += recordSize;
    }

    // Get improved 1P hall records
    for (i = 0; i < HALL_FACILITIES_COUNT; i++)
    {
        for (j = 0; j < FRONTIER_LVL_MODE_COUNT; j++)
        {
            // First get the existing saved records
            for (k = 0; k < HALL_RECORDS_COUNT; k++)
                dst->hallRecords1P[i][j][k] = gSaveBlock2Ptr->hallRecords1P[i][j][k];

            // Then read the new mixed records
            for (k = 0; k < linkPlayerCount - 1; k++)
            {
                repeatTrainers = 0;
                for (l = 0; l < HALL_RECORDS_COUNT; l++)
                {
                    // If the new trainer is already in the existing saved records, only
                    // use the new one if the win streak is better
                    if (GetTrainerId(dst->hallRecords1P[i][j][l].id) == GetTrainerId(sPartnerHallRecords[k]->onePlayer[i][j].id))
                    {
                        repeatTrainers++;
                        if (dst->hallRecords1P[i][j][l].winStreak < sPartnerHallRecords[k]->onePlayer[i][j].winStreak)
                            dst->hallRecords1P[i][j][l] = sPartnerHallRecords[k]->onePlayer[i][j];
                    }
                }

                // If all of the mixed records are new trainers, just save them
                if (repeatTrainers == 0)
                    dst->hallRecords1P[i][j][k + HALL_RECORDS_COUNT] = sPartnerHallRecords[k]->onePlayer[i][j];
            }
        }
    }

    // Get improved 2P hall records
    for (j = 0; j < FRONTIER_LVL_MODE_COUNT; j++)
    {
        // First get the existing saved records
        for (k = 0; k < HALL_RECORDS_COUNT; k++)
            dst->hallRecords2P[j][k] = gSaveBlock2Ptr->hallRecords2P[j][k];

        // Then read the new mixed records
        for (k = 0; k < linkPlayerCount - 1; k++)
        {
            repeatTrainers = 0;
            for (l = 0; l < HALL_RECORDS_COUNT; l++)
            {
                // If the new trainer pair is already in the existing saved records, only
                // use the new pair if the win streak is better
                if (GetTrainerId(dst->hallRecords2P[j][l].id1) == GetTrainerId(sPartnerHallRecords[k]->twoPlayers[j].id1)
                 && GetTrainerId(dst->hallRecords2P[j][l].id2) == GetTrainerId(sPartnerHallRecords[k]->twoPlayers[j].id2))
                {
                    repeatTrainers++;
                    if (dst->hallRecords2P[j][l].winStreak < sPartnerHallRecords[k]->twoPlayers[j].winStreak)
                        dst->hallRecords2P[j][l] = sPartnerHallRecords[k]->twoPlayers[j];
                }
            }

            // If all of the mixed records are new trainer pairs, just save them
            if (repeatTrainers == 0)
                dst->hallRecords2P[j][k + HALL_RECORDS_COUNT] = sPartnerHallRecords[k]->twoPlayers[j];
        }
    }
}

static void FillWinStreakRecords1P(struct RankingHall1P *playerRecords, struct RankingHall1P *mixRecords)
{
    s32 i, j;

    // Fill the player's 1P records with the highest win streaks from the mixed records
    for (i = 0; i < HALL_RECORDS_COUNT; i++)
    {
        // Get the highest remaining win streak in the mixed hall records
        s32 highestWinStreak = 0;
        s32 highestId = -1;
        for (j = 0; j < HALL_RECORDS_COUNT * 2; j++)
        {
            if (mixRecords[j].winStreak > highestWinStreak)
            {
                highestId = j;
                highestWinStreak = mixRecords[j].winStreak;
            }
        }

        // Save the win streak to the player's records, then clear it from the mixed records
        if (highestId >= 0)
        {
            playerRecords[i] = mixRecords[highestId];
            mixRecords[highestId].winStreak = 0;
        }
    }
}

static void FillWinStreakRecords2P(struct RankingHall2P *playerRecords, struct RankingHall2P *mixRecords)
{
    s32 i, j;

    // Fill the player's 2P records with the highest win streaks from the mixed records
    for (i = 0; i < HALL_RECORDS_COUNT; i++)
    {
        // Get the highest remaining win streak in the mixed hall records
        s32 highestWinStreak = 0;
        s32 highestId = -1;
        for (j = 0; j < HALL_RECORDS_COUNT * 2; j++)
        {
            if (mixRecords[j].winStreak > highestWinStreak)
            {
                highestId = j;
                highestWinStreak = mixRecords[j].winStreak;
            }
        }

        // Save the win streak to the player's records, then clear it from the mixed records
        if (highestId >= 0)
        {
            playerRecords[i] = mixRecords[highestId];
            mixRecords[highestId].winStreak = 0;
        }
    }
}

static void SaveHighestWinStreakRecords(struct RecordMixingHallRecords *mixHallRecords)
{
    s32 i, j;

    for (i = 0; i < HALL_FACILITIES_COUNT; i++)
    {
        for (j = 0; j < FRONTIER_LVL_MODE_COUNT; j++)
            FillWinStreakRecords1P(gSaveBlock2Ptr->hallRecords1P[i][j], mixHallRecords->hallRecords1P[i][j]);
    }
    for (j = 0; j < FRONTIER_LVL_MODE_COUNT; j++)
        FillWinStreakRecords2P(gSaveBlock2Ptr->hallRecords2P[j], mixHallRecords->hallRecords2P[j]);
}

static void ReceiveRankingHallRecords(struct PlayerHallRecords *records, size_t recordSize, u32 multiplayerId)
{
    u8 linkPlayerCount = GetLinkPlayerCount();
    struct RecordMixingHallRecords *mixHallRecords = AllocZeroed(sizeof(*mixHallRecords));

    GetNewHallRecords(mixHallRecords, records, recordSize, multiplayerId, linkPlayerCount);
    SaveHighestWinStreakRecords(mixHallRecords);

    Free(mixHallRecords);
}

static void GetRecordMixingDaycareMail(struct RecordMixingDaycareMail *dst)
{
    sRecordMixMail.mail[0] = gSaveBlock1Ptr->daycare.mons[0].mail;
    sRecordMixMail.mail[1] = gSaveBlock1Ptr->daycare.mons[1].mail;
    InitDaycareMailRecordMixing(&gSaveBlock1Ptr->daycare, &sRecordMixMail);
    *dst = *sRecordMixMailSave;
}

static void SanitizeDaycareMailForRuby(struct RecordMixingDaycareMail *src)
{
    u32 i;

    for (i = 0; i < src->numDaycareMons; i++)
    {
        struct DaycareMail *mail = &src->mail[i];

        if (IsStringJapanese(mail->otName))
            StringCopy(mail->otName, gText_Friend);
        // JP writes both replacements to otName.
        if (IsStringJapanese(mail->monName))
            StringCopy(mail->otName, gText_Pokemon3);
    }
}

static void SanitizeRubyBattleTowerRecord(struct RSBattleTowerRecord *src)
{
    s32 i;
    bool32 clear;

    if (src->winStreak != 0)
    {
        clear = 0;
        if (IsStringJapanese(src->name))
            clear++;
        if (!clear)
        {
            for (i = 0; i < FRONTIER_PARTY_SIZE; i++)
            {
                if (IsStringJapanese(src->party[i].nickname))
                {
                    clear++;
                    break;
                }
            }
        }
        if (clear)
            memset(src, 0, sizeof(*src));
    }
}
