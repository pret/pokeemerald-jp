#include "global.h"
#include "apprentice.h"
#include "battle.h"
#include "battle_tower.h"
#include "data.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "international_string_util.h"
#include "item.h"
#include "item_menu.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "new_game.h"
#include "party_menu.h"
#include "random.h"
#include "script.h"
#include "script_menu.h"
#include "sound.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "constants/battle_frontier.h"
#include "constants/items.h"
#include "constants/songs.h"
#include "constants/trainers.h"
#include "constants/moves.h"

/* Summary of Apprentice, because (as of writing at least) it's not very well documented online
 *
 * ## Basic info
 * In the Battle Tower lobby there is an NPC which asks to be taught by the player
 * They can be any 1 of 16 NPC trainers, each with their own name, class, and set of possible party species
 * They ask the player a series of questions once per day, and eventually depart the lobby to be replaced by a new Apprentice
 *
 * ## Initial Questions
 * The first question they always ask is a request to be taught, which cannot be rejected
 * The second question (which follows immediately after) is whether they should participate in Battle Tower Lv 50 or Open Lv
 * After these opening questions they always ask the player to choose between 2 mons, which they repeat 3 times
 *
 * ## Random Questions
 * After choosing 3 mons for them, the Apprentice will randomly ask between 1 and 8 questions of 4 different types, as follows
 * - Asking which mon to lead with, which they will only ask at most once
 * - Asking which move a mon should use, which they will ask at most 5 times
 * - Asking what held item to give to a mon, which they will ask at most 3 times (once for each mon)
 * - Asking what they should say when they win a battle, which will always be their final question before departing
 *
 * ## After departing
 * After telling them what they should say when they win a battle they will leave the lobby for a final time
 * They will then be replaced by a new random Apprentice (they can repeat)
 * Up to 4 old Apprentices are saved and can be encountered (or partnered with) during challenges of the mode they were told to battle in
 * They can also be record mixed to and from other Emerald games
 * Old/record mixed Apprentices are stored in struct Apprentice apprentices of SaveBlock2
 *   and the current Apprentice is stored in struct PlayersApprentice playerApprentice of SaveBlock2
 */

#define PLAYER_APPRENTICE gSaveBlock2Ptr->playerApprentice
#define CURRENT_QUESTION_NUM  PLAYER_APPRENTICE.questionsAnswered - NUM_WHICH_MON_QUESTIONS

struct ApprenticePartyMovesData
{
    u8 moveCounter;
    u16 moves[MULTI_PARTY_SIZE][NUM_WHICH_MOVE_QUESTIONS];
    u8 moveSlots[MULTI_PARTY_SIZE][NUM_WHICH_MOVE_QUESTIONS];
};

struct ApprenticeQuestionData
{
    u16 speciesId;
    u16 altSpeciesId;
    u16 move1;
    u16 move2;
};

// IWRAM common
COMMON_DATA struct ApprenticePartyMovesData *gApprenticePartyMovesData = NULL;
COMMON_DATA struct ApprenticeQuestionData *gApprenticeQuestionData = NULL;
COMMON_DATA void (*gApprenticeFunc)(void) = NULL;

// This file's functions.
static u16 GetRandomAlternateMove(u8 monId);
static bool8 TrySetMove(u8 monId, u16 move);
static void CreateChooseAnswerTask(bool8 noBButton, u8 itemsCount, u8 windowId);
static u8 CreateAndShowWindow(u8 left, u8 top, u8 width, u8 height);
static void RemoveAndHideWindow(u8 windowId);
static void ExecuteFuncAfterButtonPress(void (*func)(void));

static void Script_GivenApprenticeLvlMode(void);
static void Script_SetApprenticeLvlMode(void);
static void Script_SetApprenticeId(void);
static void ShuffleApprenticeSpecies(void);
static void Script_SetRandomQuestionData(void);
static void IncrementQuestionsAnswered(void);
static void IsFinalQuestion(void);
static void Script_CreateApprenticeMenu(void);
static void Script_PrintApprenticeMessage(void);
static void Script_ResetPlayerApprentice(void);
static void GetShouldCheckApprenticeGone(void);
static void ApprenticeGetQuestion(void);
static void GetNumApprenticePartyMonsAssigned(void);
static void SetApprenticePartyMon(void);
static void InitQuestionData(void);
static void FreeQuestionData(void);
static void ApprenticeBufferString(void);
static void SetApprenticeMonMove(void);
static void SetLeadApprenticeMon(void);
static void Script_ApprenticeOpenBagMenu(void);
static void TrySetApprenticeHeldItem(void);
static void SaveApprentice(void);
static void SetSavedApprenticeTrainerGfxId(void);
static void SetPlayerApprenticeTrainerGfxId(void);
static void GetShouldApprenticeLeave(void);
static void ShiftSavedApprentices(void);

#include "data/battle_frontier/apprentice.h"

void BufferApprenticeChallengeText(u8 saveApprenticeId)
{
    u8 i, num;
    const u8 *challengeText;

    num = gSaveBlock2Ptr->apprentices[saveApprenticeId].number;
    for (i = 0; num != 0 && i < APPRENTICE_COUNT; num /= 10, i++)
        ;

    StringCopy_PlayerName(gStringVar1, gSaveBlock2Ptr->apprentices[saveApprenticeId].playerName);
    ConvertIntToDecimalStringN(gStringVar2, gSaveBlock2Ptr->apprentices[saveApprenticeId].number, STR_CONV_MODE_RIGHT_ALIGN, i);
    challengeText = sApprenticeChallengeTexts[gSaveBlock2Ptr->apprentices[saveApprenticeId].id];
    StringExpandPlaceholders(gStringVar4, challengeText);
}

void Apprentice_ScriptContext_Enable(void)
{
    ScriptContext_Enable();
}

void ResetApprenticeStruct(struct Apprentice *apprentice)
{
    u8 i;

    for (i = 0; i < ARRAY_COUNT(apprentice->speechWon); i++)
        apprentice->speechWon[i] = EC_EMPTY_WORD;

    apprentice->playerName[0] = EOS;
    apprentice->id = NUM_APPRENTICES;
}

void ResetAllApprenticeData(void)
{
    u8 i, j;

    PLAYER_APPRENTICE.saveId = 0;
    for (i = 0; i < APPRENTICE_COUNT; i++)
    {
        for (j = 0; j < ARRAY_COUNT(gSaveBlock2Ptr->apprentices[i].speechWon); j++)
            gSaveBlock2Ptr->apprentices[i].speechWon[j] = EC_EMPTY_WORD;
        gSaveBlock2Ptr->apprentices[i].id = NUM_APPRENTICES;
        gSaveBlock2Ptr->apprentices[i].playerName[0] = EOS;
        gSaveBlock2Ptr->apprentices[i].lvlMode = 0;
        gSaveBlock2Ptr->apprentices[i].number = 0;
        gSaveBlock2Ptr->apprentices[i].numQuestions = 0;
        for (j = 0; j < TRAINER_ID_LENGTH; j++)
            gSaveBlock2Ptr->apprentices[i].playerId[j] = 0;
        gSaveBlock2Ptr->apprentices[i].language = gGameLanguage;
        gSaveBlock2Ptr->apprentices[i].checksum = 0;
    }

    Script_ResetPlayerApprentice();
}

static bool8 GivenApprenticeLvlMode(void)
{
    return (PLAYER_APPRENTICE.lvlMode != 0);
}

static void SetApprenticeId(void)
{
    if (gSaveBlock2Ptr->apprentices[0].number == 0)
    {
        do
        {
            PLAYER_APPRENTICE.id = sInitialApprenticeIds[Random() % ARRAY_COUNT(sInitialApprenticeIds)];
        } while (PLAYER_APPRENTICE.id == gSaveBlock2Ptr->apprentices[0].id);
    }
    else
    {
        do
        {
            PLAYER_APPRENTICE.id = Random() % (NUM_APPRENTICES);
        } while (PLAYER_APPRENTICE.id == gSaveBlock2Ptr->apprentices[0].id);
    }
}

static void SetPlayersApprenticeLvlMode(u8 mode)
{
    PLAYER_APPRENTICE.lvlMode = mode;
}

static void ShuffleApprenticeSpecies(void)
{
    u8 species[APPRENTICE_SPECIES_COUNT];
    u8 i;

    for (i = 0; i < ARRAY_COUNT(species); i++)
        species[i] = i;

    // Shuffle the possible species an arbitrary 50 times
    for (i = 0; i < 50; i++)
    {
        u8 temp;
        u8 rand1 = Random() % ARRAY_COUNT(species);
        u8 rand2 = Random() % ARRAY_COUNT(species);
        SWAP(species[rand1], species[rand2], temp);
    }

    for (i = 0; i < MULTI_PARTY_SIZE; i++)
        PLAYER_APPRENTICE.speciesIds[i] = ((species[i * 2] & 0xF) << 4) | ((species[i * 2 + 1]) & 0xF);
}

// Pick one of the Apprentice's mons to ask the question about
// Picking a move chooses a random mon, picking a held item is sequential (so that none are repeated)
static u8 GetMonIdForQuestion(u8 questionId, u8 *party, u8 *partySlot)
{
    u8 i, count;
    u8 monId = 0;

    if (questionId == QUESTION_ID_WHICH_MOVE)
    {
        do
        {
            monId = Random() % (MULTI_PARTY_SIZE);
            for (count = 0, i = 0; i < NUM_WHICH_MOVE_QUESTIONS; i++)
            {
                if (gApprenticePartyMovesData->moves[monId][i] != MOVE_NONE)
                    count++;
            }
        } while (count > MULTI_PARTY_SIZE);
    }
    else if (questionId == QUESTION_ID_WHAT_ITEM)
    {
        monId = party[*partySlot];
        (*partySlot)++;
    }

    return monId;
}

// Sets the random order and data for the remaining questions after the initial "choose mon" questions
static void SetRandomQuestionData(void)
{
    u8 questionOrder[APPRENTICE_MAX_QUESTIONS + 1];
    u8 partyOrder[MULTI_PARTY_SIZE];
    u8 partySlot;
    u8 i, j;
    u8 rand1, rand2;
    u8 id;

    for (i = 0; i < ARRAY_COUNT(partyOrder); i++)
        partyOrder[i] = i;

    // Shuffle the party an arbitrary 10 times
    for (i = 0; i < 10; i++)
    {
        u8 temp;
        rand1 = Random() % ARRAY_COUNT(partyOrder);
        rand2 = Random() % ARRAY_COUNT(partyOrder);
        SWAP(partyOrder[rand1], partyOrder[rand2], temp);
    }

    for (i = 0; i < ARRAY_COUNT(questionOrder); i++)
        questionOrder[i] = sQuestionPossibilities[i];

    // Shuffle the questions an arbitrary 50 times
    for (i = 0; i < 50; i++)
    {
        u8 temp;
        rand1 = Random() % ARRAY_COUNT(questionOrder);
        rand2 = Random() % ARRAY_COUNT(questionOrder);
        SWAP(questionOrder[rand1], questionOrder[rand2], temp);
    }

    gApprenticePartyMovesData = AllocZeroed(sizeof(*gApprenticePartyMovesData));
    gApprenticePartyMovesData->moveCounter = 0;
    for (i = 0; i < NUM_WHICH_MOVE_QUESTIONS; i++)
    {
        for (j = 0; j < MULTI_PARTY_SIZE; j++)
            gApprenticePartyMovesData->moveSlots[j][i] = MAX_MON_MOVES;
    }

    partySlot = 0;
    for (i = 0; i < APPRENTICE_MAX_QUESTIONS; i++)
    {
        PLAYER_APPRENTICE.questions[i].questionId = questionOrder[i];
        if (questionOrder[i] != QUESTION_ID_WHICH_FIRST)
        {
            PLAYER_APPRENTICE.questions[i].monId = GetMonIdForQuestion(questionOrder[i], partyOrder, &partySlot);
            id = PLAYER_APPRENTICE.questions[i].monId;
            if (questionOrder[i] == QUESTION_ID_WHICH_MOVE)
            {
                do
                {
                    rand1 = Random() % MAX_MON_MOVES;
                    for (j = 0; j < gApprenticePartyMovesData->moveCounter + 1; j++)
                    {
                        if (gApprenticePartyMovesData->moveSlots[id][j] == rand1)
                            break;
                    }
                } while (j != gApprenticePartyMovesData->moveCounter + 1);

                gApprenticePartyMovesData->moveSlots[id][gApprenticePartyMovesData->moveCounter] = rand1;
                PLAYER_APPRENTICE.questions[i].moveSlot = rand1;
                PLAYER_APPRENTICE.questions[i].data = GetRandomAlternateMove(PLAYER_APPRENTICE.questions[i].monId);
            }
        }
    }

    FREE_AND_SET_NULL(gApprenticePartyMovesData);
}

#define APPRENTICE_SPECIES_ID(monId) \
    ((monId < MULTI_PARTY_SIZE) ? (PLAYER_APPRENTICE.speciesIds[monId] >> (((PLAYER_APPRENTICE.party >> monId) & 1) << 2) & 0xF) : 0)

#define APPRENTICE_SPECIES_ID_NO_COND(monId, count) \
    monId = ((PLAYER_APPRENTICE.party >> count) & 1); \
    monId = ((PLAYER_APPRENTICE.speciesIds[count]) >> (monId << 2)) & 0xF; \

// Get the second move choice for the "Which move" question
// Unlike the first move choice, this can be either a level up move or a TM/HM move
static u16 GetRandomAlternateMove(u8 monId)
{
    u8 i, j;
    u8 id;
    u8 numLearnsetMoves;
    u16 species;
    const u16 *learnset;
    bool32 needTMs = FALSE;
    u16 move = MOVE_NONE;
    bool32 shouldUseMove;
    u8 level;

    id = APPRENTICE_SPECIES_ID(monId);
    species = gApprentices[PLAYER_APPRENTICE.id].species[id];
    learnset = gLevelUpLearnsets[species];
    j = 0;

    if (PLAYER_APPRENTICE.lvlMode == APPRENTICE_LVL_MODE_50)
        level = FRONTIER_MAX_LEVEL_50;
    else // == APPRENTICE_LVL_MODE_OPEN
        level = 60; // Despite being open level, level up moves are only read up to level 60

    for (j = 0; learnset[j] != LEVEL_UP_END; j++)
    {
        if ((learnset[j] & LEVEL_UP_MOVE_LV) > (level << 9))
            break;
    }

    numLearnsetMoves = j;
    i = 0;

    // i < 5 here is arbitrary, i isnt used and is only incremented when the selected move isnt in sValidApprenticeMoves
    // This while loop contains 3 potential infinite loops, though none of them would occur in the base game
    while (i < 5)
    {
        if (Random() % 2 == 0 || needTMs == TRUE)
        {
            // Get TM move
            // NOTE: Below is an infinite loop if a species that only learns TMs for moves
            //       that are also in its level up learnset is assigned to an Apprentice
            do
            {
                // NOTE: Below is an infinite loop if a species which cannot learn TMs is assigned to an Apprentice
                do
                {
                    id = Random() % (NUM_TECHNICAL_MACHINES + NUM_HIDDEN_MACHINES);
                    shouldUseMove = CanSpeciesLearnTMHM(species, id);
                }
                while (!shouldUseMove);

                move = ItemIdToBattleMoveId(ITEM_TM01 + id);
                shouldUseMove = TRUE;

                if (numLearnsetMoves <= MAX_MON_MOVES)
                    j = 0;
                else
                    j = numLearnsetMoves - MAX_MON_MOVES;

                for (; j < numLearnsetMoves; j++)
                {
                    // Keep looking for TMs until one not in the level up learnset is found
                    if ((learnset[j] & LEVEL_UP_MOVE_ID) == move)
                    {
                        shouldUseMove = FALSE;
                        break;
                    }
                }
            } while (shouldUseMove != TRUE);
        }
        else
        {
            if (numLearnsetMoves <= MAX_MON_MOVES)
            {
                needTMs = TRUE;
                continue;
            }
            else
            {
                // Get level up move
                // NOTE: Below is an infinite loop if a mon whose last 4 moves contain
                //       all the moves in the rest of its learnset is assigned to an Apprentice
                do
                {
                    // Get a random move excluding the 4 it would know at max level
                    u8 learnsetId = Random() % (numLearnsetMoves - MAX_MON_MOVES);
                    move = learnset[learnsetId] & LEVEL_UP_MOVE_ID;
                    shouldUseMove = TRUE;

                    for (j = numLearnsetMoves - MAX_MON_MOVES; j < numLearnsetMoves; j++)
                    {
                        // Keep looking for moves until one not in the last 4 is found
                        if ((learnset[j] & LEVEL_UP_MOVE_ID) == move)
                        {
                            shouldUseMove = FALSE;
                            break;
                        }
                    }
                } while (shouldUseMove != TRUE);
            }
        }

        if (TrySetMove(monId, move))
        {
            if (sValidApprenticeMoves[move])
                break;
            i++;
        }
    }

    gApprenticePartyMovesData->moveCounter++;
    return move;
}

static bool8 TrySetMove(u8 monId, u16 move)
{
    u8 i;

    for (i = 0; i < NUM_WHICH_MOVE_QUESTIONS; i++)
    {
        if (gApprenticePartyMovesData->moves[monId][i] == move)
            return FALSE;
    }

    gApprenticePartyMovesData->moves[monId][gApprenticePartyMovesData->moveCounter] = move;
    return TRUE;
}

static void GetLatestLearnedMoves(u16 species, u16 *moves)
{
    u8 i, j;
    u8 level, numLearnsetMoves;
    const u16 *learnset;

    if (PLAYER_APPRENTICE.lvlMode == APPRENTICE_LVL_MODE_50)
        level = FRONTIER_MAX_LEVEL_50;
    else // == APPRENTICE_LVL_MODE_OPEN
        level = 60;

    learnset = gLevelUpLearnsets[species];
    for (i = 0; learnset[i] != LEVEL_UP_END; i++)
    {
        if ((learnset[i] & LEVEL_UP_MOVE_LV) > (level << 9))
            break;
    }

    numLearnsetMoves = i;
    if (numLearnsetMoves > MAX_MON_MOVES)
        numLearnsetMoves = MAX_MON_MOVES;

    for (j = 0; j < numLearnsetMoves; j++)
        moves[j] = learnset[(i - 1) - j] & LEVEL_UP_MOVE_ID;
}

// Get the level up move or previously suggested move to be the first move choice
// Compare to GetRandomAlternateMove, which gets the move that will be the second choice
static u16 GetDefaultMove(u8 monId, u8 speciesArrayId, u8 moveSlot)
{
    u16 moves[MAX_MON_MOVES];
    u8 i, numQuestions;

    if (PLAYER_APPRENTICE.questionsAnswered < NUM_WHICH_MON_QUESTIONS)
        return MOVE_NONE;

    numQuestions = 0;
    for (i = 0; i < APPRENTICE_MAX_QUESTIONS && PLAYER_APPRENTICE.questions[i].questionId != QUESTION_ID_WIN_SPEECH; i++)
        numQuestions++;

    GetLatestLearnedMoves(gApprentices[PLAYER_APPRENTICE.id].species[speciesArrayId], moves);
    for (i = 0; i < numQuestions && i < CURRENT_QUESTION_NUM; i++)
    {
        if (PLAYER_APPRENTICE.questions[i].questionId == QUESTION_ID_WHICH_MOVE
            && PLAYER_APPRENTICE.questions[i].monId == monId
            && PLAYER_APPRENTICE.questions[i].suggestedChange)
        {
            moves[PLAYER_APPRENTICE.questions[i].moveSlot] = PLAYER_APPRENTICE.questions[i].data;
        }
    }

    return moves[moveSlot];
}

static void SaveApprenticeParty(u8 numQuestions)
{
    struct ApprenticeMon *apprenticeMons[MULTI_PARTY_SIZE];
    u8 i, j;
    u32 speciesTableId;

    for (i = 0; i < MULTI_PARTY_SIZE; i++)
    {
        gSaveBlock2Ptr->apprentices[0].party[i].species = SPECIES_NONE;
        gSaveBlock2Ptr->apprentices[0].party[i].item = ITEM_NONE;
        for (j = 0; j < MAX_MON_MOVES; j++)
            gSaveBlock2Ptr->apprentices[0].party[i].moves[j] = MOVE_NONE;
    }

    // Save party order
    j = PLAYER_APPRENTICE.leadMonId;
    for (i = 0; i < MULTI_PARTY_SIZE; i++)
    {
        apprenticeMons[j] = &gSaveBlock2Ptr->apprentices[0].party[i];
        j = (j + 1) % (MULTI_PARTY_SIZE);
    }

    // Save party species
    for (i = 0; i < MULTI_PARTY_SIZE; i++)
    {
        speciesTableId = APPRENTICE_SPECIES_ID(i);
        apprenticeMons[i]->species = gApprentices[PLAYER_APPRENTICE.id].species[speciesTableId];
        GetLatestLearnedMoves(apprenticeMons[i]->species, apprenticeMons[i]->moves);
    }

    // Update party based on response to held item / move choice questions
    for (i = 0; i < numQuestions; i++)
    {
        u8 questionId = PLAYER_APPRENTICE.questions[i].questionId;
        u8 monId = PLAYER_APPRENTICE.questions[i].monId;
        if (questionId == QUESTION_ID_WHAT_ITEM)
        {
            if (PLAYER_APPRENTICE.questions[i].suggestedChange)
                apprenticeMons[monId]->item = PLAYER_APPRENTICE.questions[i].data;
        }
        else if (questionId == QUESTION_ID_WHICH_MOVE)
        {
            if (PLAYER_APPRENTICE.questions[i].suggestedChange)
            {
                u32 moveSlot = PLAYER_APPRENTICE.questions[i].moveSlot;
                apprenticeMons[monId]->moves[moveSlot] = PLAYER_APPRENTICE.questions[i].data;
            }
        }
    }
}

static void CreateApprenticeMenu(u8 menu)
{
    u8 i;
    u8 windowId;
    const u8 *strings[3];
    u8 count = 2;
    u8 width;
    u8 left;
    u8 top;

    switch (menu)
    {
    case APPRENTICE_ASK_WHICH_LEVEL:
        left = 18;
        top = 8;
        width = 8;
        strings[0] = gText_Lv50;
        strings[1] = gText_OpenLevel;
        break;
    case APPRENTICE_ASK_3SPECIES:
        count = MULTI_PARTY_SIZE;
        left = 18;
        top = 6;
        width = 8;
        for (i = 0; i < MULTI_PARTY_SIZE; i++)
        {
            u16 species;
            u32 speciesTableId;

            speciesTableId = APPRENTICE_SPECIES_ID(i);
            species =  gApprentices[PLAYER_APPRENTICE.id].species[speciesTableId];
            strings[i] = gSpeciesNames[species];
        }
        break;
    case APPRENTICE_ASK_2SPECIES:
        left = 18;
        top = 8;
        width = 8;
        if (PLAYER_APPRENTICE.questionsAnswered >= NUM_WHICH_MON_QUESTIONS)
            return;
        strings[1] = gSpeciesNames[gApprenticeQuestionData->altSpeciesId];
        strings[0] = gSpeciesNames[gApprenticeQuestionData->speciesId];
        break;
    case APPRENTICE_ASK_MOVES:
        left = 17;
        top = 8;
        width = 8;
        strings[0] = gMoveNames[gApprenticeQuestionData->move1];
        strings[1] = gMoveNames[gApprenticeQuestionData->move2];
        break;
    case APPRENTICE_ASK_GIVE:
        left = 18;
        top = 8;
        width = 8;
        strings[0] = gText_Give;
        strings[1] = gText_NoNeed;
        break;
    case APPRENTICE_ASK_YES_NO:
        left = 20;
        top = 8;
        width = 4;
        strings[0] = gText_Yes;
        strings[1] = gText_No;
        break;
    default:
        left = 0;
        top = 0;
        width = 8;
#ifdef UBFIX
        return;
#endif
        break;
    }

    windowId = CreateAndShowWindow(left, top, width, count * 2);
    SetStandardWindowBorderStyle(windowId, FALSE);

    for (i = 0; i < count; i++)
        AddTextPrinterParameterized(windowId, FONT_NORMAL, strings[i], 8, (i * 16) + 2, TEXT_SKIP_DRAW, NULL);

    InitMenuNormal(windowId, FONT_NORMAL, 0, 2, 16, count, 0);
    CreateChooseAnswerTask(TRUE, count, windowId);
}

#define tNoBButton data[4]
#define tWrapAround data[5]
#define tWindowId data[6]

static void Task_ChooseAnswer(u8 taskId)
{
    s8 input;
    s16 *data = gTasks[taskId].data;

    if (!tWrapAround)
        input = Menu_ProcessInputNoWrap();
    else
        input = Menu_ProcessInput();

    switch (input)
    {
    case MENU_NOTHING_CHOSEN:
        return;
    case MENU_B_PRESSED:
        // Only ever true. Answering Apprentice questions is required.
        if (tNoBButton)
            return;

        PlaySE(SE_SELECT);
        gSpecialVar_Result = MULTI_B_PRESSED;
        break;
    default:
        gSpecialVar_Result = input;
        break;
    }

    RemoveAndHideWindow(tWindowId);
    DestroyTask(taskId);
    ScriptContext_Enable();
}

static u8 CreateAndShowWindow(u8 left, u8 top, u8 width, u8 height)
{
    u8 windowId;
    struct WindowTemplate winTemplate = CreateWindowTemplate(0, left + 1, top + 1, width, height, 15, 92);

    windowId = AddWindow(&winTemplate);
    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
    return windowId;
}

static void RemoveAndHideWindow(u8 windowId)
{
    ClearStdWindowAndFrameToTransparent(windowId, TRUE);
    RemoveWindow(windowId);
}

static void CreateChooseAnswerTask(bool8 noBButton, u8 answers, u8 windowId)
{
    u8 taskId = CreateTask(Task_ChooseAnswer, 80);
    gTasks[taskId].tNoBButton = noBButton;

    if (answers > 3)
        gTasks[taskId].tWrapAround = TRUE;
    else
        gTasks[taskId].tWrapAround = FALSE;

    gTasks[taskId].tWindowId = windowId;
}

#undef tNoBButton
#undef tWrapAround
#undef tWindowId

void CallApprenticeFunction(void)
{
    sApprenticeFunctions[gSpecialVar_0x8004]();
}

static void Script_ResetPlayerApprentice(void)
{
    u8 i;

    SetApprenticeId();
    PLAYER_APPRENTICE.lvlMode = 0;
    PLAYER_APPRENTICE.questionsAnswered = 0;
    PLAYER_APPRENTICE.leadMonId = 0;
    PLAYER_APPRENTICE.party = 0;

    for (i = 0; i < MULTI_PARTY_SIZE; i++)
        PLAYER_APPRENTICE.speciesIds[i] = 0;

    for (i = 0; i < APPRENTICE_MAX_QUESTIONS; i++)
    {
        PLAYER_APPRENTICE.questions[i].questionId = 0;
        PLAYER_APPRENTICE.questions[i].monId = 0;
        PLAYER_APPRENTICE.questions[i].moveSlot = 0;
        PLAYER_APPRENTICE.questions[i].suggestedChange = 0;
        PLAYER_APPRENTICE.questions[i].data = 0;
    }
}

static void Script_GivenApprenticeLvlMode(void)
{
    if (!GivenApprenticeLvlMode())
        gSpecialVar_Result = FALSE;
    else
        gSpecialVar_Result = TRUE;
}

// VAR_0x8005 is 1 + the selection value from the multichoice APPRENTICE_ASK_WHICH_LEVEL
// i.e. APPRENTICE_LVL_MODE_50 or APPRENTICE_LVL_MODE_OPEN
static void Script_SetApprenticeLvlMode(void)
{
    SetPlayersApprenticeLvlMode(gSpecialVar_0x8005);
}

// Never called, APPRENTICE_FUNC_SET_ID is unused
static void Script_SetApprenticeId(void)
{
    SetApprenticeId();
}

static void Script_SetRandomQuestionData(void)
{
    SetRandomQuestionData();
}

static void IncrementQuestionsAnswered(void)
{
    PLAYER_APPRENTICE.questionsAnswered++;
}

// The first 3 questions answered after meeting the Apprentice are always selecting party mons
//  after which this is never called
static void GetNumApprenticePartyMonsAssigned(void)
{
    gSpecialVar_Result = PLAYER_APPRENTICE.questionsAnswered;
}

// Never called, APPRENTICE_FUNC_IS_FINAL_QUESTION is unused
static void IsFinalQuestion(void)
{
    s32 questionNum = CURRENT_QUESTION_NUM;

    if (questionNum < 0)
    {
        // Not finished asking initial questions
        gSpecialVar_Result = FALSE;
    }
    else
    {
        if (questionNum > APPRENTICE_MAX_QUESTIONS - 1)
            gSpecialVar_Result = TRUE;

        if (PLAYER_APPRENTICE.questions[questionNum].questionId == QUESTION_ID_WIN_SPEECH)
            gSpecialVar_Result = TRUE;
        else
            gSpecialVar_Result = FALSE;
    }
}

static void Script_CreateApprenticeMenu(void)
{
    CreateApprenticeMenu(gSpecialVar_0x8005);
}

static void Task_WaitForPrintingMessage(u8 taskId)
{
    if (!RunTextPrintersAndIsPrinter0Active())
    {
        DestroyTask(taskId);
        if (gSpecialVar_0x8005)
            ExecuteFuncAfterButtonPress(ScriptContext_Enable);
        else
            ScriptContext_Enable();
    }
}

static void PrintApprenticeMessage(void)
{
    const u8 *string;

    if (gSpecialVar_0x8006 == APPRENTICE_MSG_WHICH_MON)
    {
        string = sApprenticeWhichMonTexts[PLAYER_APPRENTICE.id][0];
    }
    else if (gSpecialVar_0x8006 == APPRENTICE_MSG_THANKS_MON)
    {
        string = sApprenticeWhichMonTexts[PLAYER_APPRENTICE.id][1];
    }
    else if (gSpecialVar_0x8006 == APPRENTICE_MSG_WHICH_MOVE)
    {
        string = sApprenticeWhichMoveTexts[PLAYER_APPRENTICE.id][0];
    }
    else if (gSpecialVar_0x8006 == APPRENTICE_MSG_THANKS_MOVE)
    {
        string = sApprenticeWhichMoveTexts[PLAYER_APPRENTICE.id][1];
    }
    else if (gSpecialVar_0x8006 == APPRENTICE_MSG_WHICH_MON_FIRST)
    {
        string = sApprenticeWhichMonFirstTexts[PLAYER_APPRENTICE.id][0];
    }
    else if (gSpecialVar_0x8006 == APPRENTICE_MSG_THANKS_MON_FIRST)
    {
        string = sApprenticeWhichMonFirstTexts[PLAYER_APPRENTICE.id][1];
    }
    else if (gSpecialVar_0x8006 == APPRENTICE_MSG_WHAT_HELD_ITEM)
    {
        string = sApprenticeHeldItemTexts[PLAYER_APPRENTICE.id][0];
    }
    else if (gSpecialVar_0x8006 == APPRENTICE_MSG_PICK_WIN_SPEECH)
    {
        string = sApprenticePickWinSpeechTexts[PLAYER_APPRENTICE.id][0];
    }
    else if (gSpecialVar_0x8006 == APPRENTICE_MSG_THANKS_HELD_ITEM)
    {
        string = sApprenticeHeldItemTexts[PLAYER_APPRENTICE.id][3];
    }
    else if (gSpecialVar_0x8006 == APPRENTICE_MSG_HOLD_NOTHING)
    {
        string = sApprenticeHeldItemTexts[PLAYER_APPRENTICE.id][1];
    }
    else if (gSpecialVar_0x8006 == APPRENTICE_MSG_ITEM_ALREADY_SUGGESTED)
    {
        string = sApprenticeHeldItemTexts[PLAYER_APPRENTICE.id][4];
    }
    else if (gSpecialVar_0x8006 == APPRENTICE_MSG_THANKS_NO_HELD_ITEM)
    {
        string = sApprenticeHeldItemTexts[PLAYER_APPRENTICE.id][2];
    }
    else if (gSpecialVar_0x8006 == APPRENTICE_MSG_THANKS_WIN_SPEECH)
    {
        string = sApprenticePickWinSpeechTexts[PLAYER_APPRENTICE.id][1];
    }
    else if (gSpecialVar_0x8006 == APPRENTICE_MSG_PLEASE_TEACH)
    {
        string = sApprenticeFirstMeetingTexts[PLAYER_APPRENTICE.id][0];
    }
    else if (gSpecialVar_0x8006 == APPRENTICE_MSG_REJECT)
    {
        string = sApprenticeFirstMeetingTexts[PLAYER_APPRENTICE.id][1];
    }
    else if (gSpecialVar_0x8006 == APPRENTICE_MSG_WHICH_LVL_MODE)
    {
        string = sApprenticeFirstMeetingTexts[PLAYER_APPRENTICE.id][2];
    }
    else if (gSpecialVar_0x8006 == APPRENTICE_MSG_THANKS_LVL_MODE)
    {
        string = sApprenticeFirstMeetingTexts[PLAYER_APPRENTICE.id][3];
    }
    else
    {
        ScriptContext_Enable();
        return;
    }

    StringExpandPlaceholders(gStringVar4, string);
    AddTextPrinterForMessage(TRUE);
    CreateTask(Task_WaitForPrintingMessage, 1);
}

static void Script_PrintApprenticeMessage(void)
{
    LockPlayerFieldControls();
    FreezeObjectEvents();
    PlayerFreeze();
    StopPlayerAvatar();
    DrawDialogueFrame(0, TRUE);
    PrintApprenticeMessage();
}

static void ApprenticeGetQuestion(void)
{
    if (PLAYER_APPRENTICE.questionsAnswered < NUM_WHICH_MON_QUESTIONS)
    {
        gSpecialVar_Result = APPRENTICE_QUESTION_WHICH_MON;
    }
    else if (PLAYER_APPRENTICE.questionsAnswered > (APPRENTICE_MAX_QUESTIONS + NUM_WHICH_MON_QUESTIONS - 1))
    {
        gSpecialVar_Result = APPRENTICE_QUESTION_WIN_SPEECH;
    }
    else
    {
        s32 id = CURRENT_QUESTION_NUM;
        switch (PLAYER_APPRENTICE.questions[id].questionId)
        {
        case QUESTION_ID_WHAT_ITEM:
            gSpecialVar_Result = APPRENTICE_QUESTION_WHAT_ITEM;
            break;
        case QUESTION_ID_WHICH_MOVE:
            gSpecialVar_Result = APPRENTICE_QUESTION_WHICH_MOVE;
            break;
        case QUESTION_ID_WHICH_FIRST:
            gSpecialVar_Result = APPRENTICE_QUESTION_WHICH_FIRST;
            break;
        default:
      //case QUESTION_ID_WIN_SPEECH:
            gSpecialVar_Result = APPRENTICE_QUESTION_WIN_SPEECH;
            break;
        }
    }
}

// gSpecialVar_0x8005 is 0 or 1 for the mon selection (0 is already on the team)
// gSpecialVar_0x8006 is 0-2 for the number of party mons selected so far
static void SetApprenticePartyMon(void)
{
    if (gSpecialVar_0x8005)
    {
        u8 partySlot = gSpecialVar_0x8006;
        PLAYER_APPRENTICE.party |= 1 << partySlot;
    }
}

// gSpecialVar_0x8005 is 0 or 1 for the move selection
// Selection 0 is implicitly the default move assigned
static void SetApprenticeMonMove(void)
{
    if (PLAYER_APPRENTICE.questionsAnswered >= NUM_WHICH_MON_QUESTIONS)
    {
        u8 id = CURRENT_QUESTION_NUM;
        if (gSpecialVar_0x8005)
            PLAYER_APPRENTICE.questions[id].suggestedChange = TRUE;
        else
            PLAYER_APPRENTICE.questions[id].suggestedChange = FALSE;
    }
}

__attribute__((naked)) static void InitQuestionData(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sb\n\t"
        "	mov r6, r8\n\t"
        "	push {r6, r7}\n\t"
        "	movs r5, #0\n\t"
        "	movs r2, #0\n\t"
        "	ldr r1, _081A0D4C\n\t"
        "	ldr r0, [r1]\n\t"
        "	adds r0, #0xb8\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1e\n\t"
        "	ldr r3, _081A0D50\n\t"
        "	mov sb, r3\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081A0CDC\n\t"
        "	adds r3, r1, #0\n\t"
        "_081A0CBC:\n\t"
        "	adds r0, r5, #1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r5, r0, #0x18\n\t"
        "	adds r0, r2, #1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r2, r0, #0x18\n\t"
        "	cmp r2, #8\n\t"
        "	bhi _081A0CDC\n\t"
        "	ldr r0, [r3]\n\t"
        "	lsls r1, r2, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	adds r0, #0xb8\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1e\n\t"
        "	cmp r0, #0\n\t"
        "	bne _081A0CBC\n\t"
        "_081A0CDC:\n\t"
        "	mov r4, sb\n\t"
        "	movs r0, #8\n\t"
        "	bl AllocZeroed\n\t"
        "	adds r7, r0, #0\n\t"
        "	str r7, [r4]\n\t"
        "	ldr r0, _081A0D54\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r0, #2\n\t"
        "	bne _081A0D5C\n\t"
        "	ldr r0, _081A0D4C\n\t"
        "	ldr r0, [r0]\n\t"
        "	mov ip, r0\n\t"
        "	mov r6, ip\n\t"
        "	adds r6, #0xb1\n\t"
        "	ldrb r0, [r6]\n\t"
        "	lsls r1, r0, #0x1a\n\t"
        "	lsrs r0, r1, #0x1c\n\t"
        "	cmp r0, #2\n\t"
        "	bls _081A0D06\n\t"
        "	b _081A0EA8\n\t"
        "_081A0D06:\n\t"
        "	mov r3, ip\n\t"
        "	adds r3, #0xb4\n\t"
        "	adds r0, r3, r0\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsrs r5, r0, #4\n\t"
        "	ldr r4, _081A0D58\n\t"
        "	lsls r2, r5, #1\n\t"
        "	mov r5, ip\n\t"
        "	adds r5, #0xb0\n\t"
        "	ldrb r1, [r5]\n\t"
        "	lsls r0, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #4\n\t"
        "	adds r2, r2, r0\n\t"
        "	adds r4, #0xc\n\t"
        "	adds r2, r2, r4\n\t"
        "	ldrh r0, [r2]\n\t"
        "	strh r0, [r7, #2]\n\t"
        "	ldrb r0, [r6]\n\t"
        "	lsls r0, r0, #0x1a\n\t"
        "	lsrs r0, r0, #0x1c\n\t"
        "	adds r3, r3, r0\n\t"
        "	ldrb r0, [r3]\n\t"
        "	movs r1, #0xf\n\t"
        "	ands r1, r0\n\t"
        "	lsls r1, r1, #1\n\t"
        "	ldrb r2, [r5]\n\t"
        "	lsls r0, r2, #1\n\t"
        "	adds r0, r0, r2\n\t"
        "	lsls r0, r0, #4\n\t"
        "	adds r1, r1, r0\n\t"
        "	adds r1, r1, r4\n\t"
        "	ldrh r0, [r1]\n\t"
        "	b _081A0EA6\n\t"
        "	.align 2, 0\n\t"
        "_081A0D4C: .4byte gSaveBlock2Ptr\n\t"
        "_081A0D50: .4byte gApprenticeQuestionData\n\t"
        "_081A0D54: .4byte gSpecialVar_0x8005\n\t"
        "_081A0D58: .4byte gApprentices\n\t"
        "_081A0D5C:\n\t"
        "	cmp r0, #3\n\t"
        "	bne _081A0E2C\n\t"
        "	ldr r0, _081A0E24\n\t"
        "	mov r8, r0\n\t"
        "	ldr r4, [r0]\n\t"
        "	movs r1, #0xb1\n\t"
        "	adds r1, r1, r4\n\t"
        "	mov ip, r1\n\t"
        "	ldrb r0, [r1]\n\t"
        "	lsls r2, r0, #0x1a\n\t"
        "	lsrs r0, r2, #0x1c\n\t"
        "	cmp r0, #2\n\t"
        "	bhi _081A0D78\n\t"
        "	b _081A0EA8\n\t"
        "_081A0D78:\n\t"
        "	adds r1, r0, #0\n\t"
        "	adds r0, r5, #3\n\t"
        "	cmp r1, r0\n\t"
        "	blt _081A0D82\n\t"
        "	b _081A0EA8\n\t"
        "_081A0D82:\n\t"
        "	adds r0, r1, #0\n\t"
        "	subs r0, #3\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r4, r0\n\t"
        "	adds r0, #0xb8\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1e\n\t"
        "	lsrs r0, r0, #0x1e\n\t"
        "	cmp r0, #2\n\t"
        "	beq _081A0D98\n\t"
        "	b _081A0EA8\n\t"
        "_081A0D98:\n\t"
        "	adds r0, r1, #0\n\t"
        "	subs r0, #3\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r4, r0\n\t"
        "	adds r0, #0xb8\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1c\n\t"
        "	lsrs r6, r0, #0x1e\n\t"
        "	adds r0, r4, #0\n\t"
        "	adds r0, #0xb2\n\t"
        "	ldrb r1, [r0]\n\t"
        "	lsls r1, r1, #0x1d\n\t"
        "	lsrs r1, r1, #0x1d\n\t"
        "	asrs r1, r6\n\t"
        "	movs r0, #1\n\t"
        "	ands r1, r0\n\t"
        "	adds r0, r4, #0\n\t"
        "	adds r0, #0xb4\n\t"
        "	adds r0, r0, r6\n\t"
        "	ldrb r5, [r0]\n\t"
        "	lsls r1, r1, #2\n\t"
        "	asrs r5, r1\n\t"
        "	movs r0, #0xf\n\t"
        "	ands r5, r0\n\t"
        "	ldr r3, _081A0E28\n\t"
        "	lsls r2, r5, #1\n\t"
        "	adds r0, r4, #0\n\t"
        "	adds r0, #0xb0\n\t"
        "	ldrb r1, [r0]\n\t"
        "	lsls r0, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #4\n\t"
        "	adds r2, r2, r0\n\t"
        "	adds r3, #0xc\n\t"
        "	adds r2, r2, r3\n\t"
        "	ldrh r0, [r2]\n\t"
        "	strh r0, [r7]\n\t"
        "	mov r3, ip\n\t"
        "	ldrb r0, [r3]\n\t"
        "	lsls r0, r0, #0x1a\n\t"
        "	lsrs r0, r0, #0x1c\n\t"
        "	subs r0, #3\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r4, r0\n\t"
        "	adds r0, #0xb8\n\t"
        "	ldrb r2, [r0]\n\t"
        "	lsls r2, r2, #0x1a\n\t"
        "	lsrs r2, r2, #0x1e\n\t"
        "	adds r0, r6, #0\n\t"
        "	adds r1, r5, #0\n\t"
        "	bl GetDefaultMove\n\t"
        "	mov r1, sb\n\t"
        "	ldr r2, [r1]\n\t"
        "	strh r0, [r2, #4]\n\t"
        "	mov r3, r8\n\t"
        "	ldr r1, [r3]\n\t"
        "	adds r0, r1, #0\n\t"
        "	adds r0, #0xb1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1a\n\t"
        "	lsrs r0, r0, #0x1c\n\t"
        "	subs r0, #3\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r1, r1, r0\n\t"
        "	adds r1, #0xba\n\t"
        "	ldrh r0, [r1]\n\t"
        "	strh r0, [r2, #6]\n\t"
        "	b _081A0EA8\n\t"
        "	.align 2, 0\n\t"
        "_081A0E24: .4byte gSaveBlock2Ptr\n\t"
        "_081A0E28: .4byte gApprentices\n\t"
        "_081A0E2C:\n\t"
        "	cmp r0, #4\n\t"
        "	bne _081A0EA8\n\t"
        "	ldr r0, _081A0EB4\n\t"
        "	ldr r4, [r0]\n\t"
        "	adds r0, r4, #0\n\t"
        "	adds r0, #0xb1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r2, r0, #0x1a\n\t"
        "	lsrs r0, r2, #0x1c\n\t"
        "	cmp r0, #2\n\t"
        "	bls _081A0EA8\n\t"
        "	adds r1, r0, #0\n\t"
        "	adds r0, r5, #3\n\t"
        "	cmp r1, r0\n\t"
        "	bge _081A0EA8\n\t"
        "	adds r0, r1, #0\n\t"
        "	subs r0, #3\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r4, r0\n\t"
        "	adds r0, #0xb8\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1e\n\t"
        "	lsrs r0, r0, #0x1e\n\t"
        "	cmp r0, #1\n\t"
        "	bne _081A0EA8\n\t"
        "	adds r0, r1, #0\n\t"
        "	subs r0, #3\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r4, r0\n\t"
        "	adds r0, #0xb8\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1c\n\t"
        "	lsrs r6, r0, #0x1e\n\t"
        "	adds r0, r4, #0\n\t"
        "	adds r0, #0xb2\n\t"
        "	ldrb r1, [r0]\n\t"
        "	lsls r1, r1, #0x1d\n\t"
        "	lsrs r1, r1, #0x1d\n\t"
        "	asrs r1, r6\n\t"
        "	movs r0, #1\n\t"
        "	ands r1, r0\n\t"
        "	adds r0, r4, #0\n\t"
        "	adds r0, #0xb4\n\t"
        "	adds r0, r0, r6\n\t"
        "	ldrb r2, [r0]\n\t"
        "	lsls r1, r1, #2\n\t"
        "	asrs r2, r1\n\t"
        "	movs r0, #0xf\n\t"
        "	ands r2, r0\n\t"
        "	ldr r3, _081A0EB8\n\t"
        "	lsls r2, r2, #1\n\t"
        "	adds r0, r4, #0\n\t"
        "	adds r0, #0xb0\n\t"
        "	ldrb r1, [r0]\n\t"
        "	lsls r0, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #4\n\t"
        "	adds r2, r2, r0\n\t"
        "	adds r3, #0xc\n\t"
        "	adds r2, r2, r3\n\t"
        "	ldrh r0, [r2]\n\t"
        "_081A0EA6:\n\t"
        "	strh r0, [r7]\n\t"
        "_081A0EA8:\n\t"
        "	pop {r3, r4}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A0EB4: .4byte gSaveBlock2Ptr\n\t"
        "_081A0EB8: .4byte gApprentices\n\t"
        ".syntax divided\n\t"
    );
}

static void FreeQuestionData(void)
{
    FREE_AND_SET_NULL(gApprenticeQuestionData);
}

__attribute__((naked)) static void ApprenticeBufferString(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	sub sp, #0x10\n\t"
        "	ldr r0, _081A0EEC\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r0, #1\n\t"
        "	beq _081A0F00\n\t"
        "	cmp r0, #1\n\t"
        "	bgt _081A0EF0\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081A0EF6\n\t"
        "	b _081A10F2\n\t"
        "	.align 2, 0\n\t"
        "_081A0EEC: .4byte gSpecialVar_0x8005\n\t"
        "_081A0EF0:\n\t"
        "	cmp r0, #2\n\t"
        "	beq _081A0F08\n\t"
        "	b _081A10F2\n\t"
        "_081A0EF6:\n\t"
        "	ldr r5, _081A0EFC\n\t"
        "	b _081A0F0A\n\t"
        "	.align 2, 0\n\t"
        "_081A0EFC: .4byte gStringVar1\n\t"
        "_081A0F00:\n\t"
        "	ldr r5, _081A0F04\n\t"
        "	b _081A0F0A\n\t"
        "	.align 2, 0\n\t"
        "_081A0F04: .4byte gStringVar2\n\t"
        "_081A0F08:\n\t"
        "	ldr r5, _081A0F20\n\t"
        "_081A0F0A:\n\t"
        "	ldr r0, _081A0F24\n\t"
        "	ldrh r0, [r0]\n\t"
        "	cmp r0, #9\n\t"
        "	bls _081A0F14\n\t"
        "	b _081A10F2\n\t"
        "_081A0F14:\n\t"
        "	lsls r0, r0, #2\n\t"
        "	ldr r1, _081A0F28\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldr r0, [r0]\n\t"
        "	mov pc, r0\n\t"
        "	.align 2, 0\n\t"
        "_081A0F20: .4byte gStringVar3\n\t"
        "_081A0F24: .4byte gSpecialVar_0x8006\n\t"
        "_081A0F28: .4byte _081A0F2C\n\t"
        "_081A0F2C:\n\t"
        "	.4byte _081A0F54\n\t"
        "	.4byte _081A0F70\n\t"
        "	.4byte _081A0F8C\n\t"
        "	.4byte _081A0FA8\n\t"
        "	.4byte _081A0FC0\n\t"
        "	.4byte _081A0FD8\n\t"
        "	.4byte _081A0FFC\n\t"
        "	.4byte _081A106C\n\t"
        "	.4byte _081A1048\n\t"
        "	.4byte _081A108C\n\t"
        "_081A0F54:\n\t"
        "	ldr r0, _081A0F68\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrh r0, [r0]\n\t"
        "	lsls r1, r0, #1\n\t"
        "	adds r1, r1, r0\n\t"
        "	lsls r1, r1, #1\n\t"
        "	ldr r0, _081A0F6C\n\t"
        "	adds r1, r1, r0\n\t"
        "	b _081A107C\n\t"
        "	.align 2, 0\n\t"
        "_081A0F68: .4byte gApprenticeQuestionData\n\t"
        "_081A0F6C: .4byte gSpeciesNames\n\t"
        "_081A0F70:\n\t"
        "	ldr r0, _081A0F84\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrh r0, [r0, #2]\n\t"
        "	lsls r1, r0, #1\n\t"
        "	adds r1, r1, r0\n\t"
        "	lsls r1, r1, #1\n\t"
        "	ldr r0, _081A0F88\n\t"
        "	adds r1, r1, r0\n\t"
        "	b _081A107C\n\t"
        "	.align 2, 0\n\t"
        "_081A0F84: .4byte gApprenticeQuestionData\n\t"
        "_081A0F88: .4byte gSpeciesNames\n\t"
        "_081A0F8C:\n\t"
        "	ldr r0, _081A0FA0\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrh r0, [r0]\n\t"
        "	lsls r1, r0, #1\n\t"
        "	adds r1, r1, r0\n\t"
        "	lsls r1, r1, #1\n\t"
        "	ldr r0, _081A0FA4\n\t"
        "	adds r1, r1, r0\n\t"
        "	b _081A107C\n\t"
        "	.align 2, 0\n\t"
        "_081A0FA0: .4byte gApprenticeQuestionData\n\t"
        "_081A0FA4: .4byte gSpeciesNames\n\t"
        "_081A0FA8:\n\t"
        "	ldr r0, _081A0FB8\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrh r1, [r0, #4]\n\t"
        "	lsls r1, r1, #3\n\t"
        "	ldr r0, _081A0FBC\n\t"
        "	adds r1, r1, r0\n\t"
        "	b _081A107C\n\t"
        "	.align 2, 0\n\t"
        "_081A0FB8: .4byte gApprenticeQuestionData\n\t"
        "_081A0FBC: .4byte gMoveNames\n\t"
        "_081A0FC0:\n\t"
        "	ldr r0, _081A0FD0\n\t"
        "	ldr r0, [r0]\n\t"
        "	ldrh r1, [r0, #6]\n\t"
        "	lsls r1, r1, #3\n\t"
        "	ldr r0, _081A0FD4\n\t"
        "	adds r1, r1, r0\n\t"
        "	b _081A107C\n\t"
        "	.align 2, 0\n\t"
        "_081A0FD0: .4byte gApprenticeQuestionData\n\t"
        "_081A0FD4: .4byte gMoveNames\n\t"
        "_081A0FD8:\n\t"
        "	ldr r0, _081A0FF8\n\t"
        "	ldr r1, [r0]\n\t"
        "	adds r0, r1, #0\n\t"
        "	adds r0, #0xb1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1a\n\t"
        "	lsrs r0, r0, #0x1c\n\t"
        "	subs r0, #3\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r1, r1, r0\n\t"
        "	adds r1, #0xba\n\t"
        "	ldrh r0, [r1]\n\t"
        "	bl GetItemName\n\t"
        "	adds r1, r0, #0\n\t"
        "	b _081A107C\n\t"
        "	.align 2, 0\n\t"
        "_081A0FF8: .4byte gSaveBlock2Ptr\n\t"
        "_081A0FFC:\n\t"
        "	movs r3, #0\n\t"
        "	ldr r7, _081A1040\n\t"
        "	ldr r6, _081A1044\n\t"
        "	ldr r0, [r7]\n\t"
        "	adds r4, r0, #0\n\t"
        "	adds r4, #0xb0\n\t"
        "_081A1008:\n\t"
        "	mov r0, sp\n\t"
        "	adds r2, r0, r3\n\t"
        "	ldrb r1, [r4]\n\t"
        "	lsls r0, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #4\n\t"
        "	adds r0, r3, r0\n\t"
        "	adds r0, r0, r6\n\t"
        "	ldrb r0, [r0]\n\t"
        "	strb r0, [r2]\n\t"
        "	cmp r0, #0xff\n\t"
        "	beq _081A102A\n\t"
        "	adds r0, r3, #1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r3, r0, #0x18\n\t"
        "	cmp r3, #6\n\t"
        "	bls _081A1008\n\t"
        "_081A102A:\n\t"
        "	cmp r3, #3\n\t"
        "	bne _081A1034\n\t"
        "	mov r1, sp\n\t"
        "	movs r0, #0xff\n\t"
        "	strb r0, [r1, #3]\n\t"
        "_081A1034:\n\t"
        "	adds r0, r5, #0\n\t"
        "	mov r1, sp\n\t"
        "	bl StringCopy\n\t"
        "	b _081A10F2\n\t"
        "	.align 2, 0\n\t"
        "_081A1040: .4byte gSaveBlock2Ptr\n\t"
        "_081A1044: .4byte gApprentices\n\t"
        "_081A1048:\n\t"
        "	ldr r0, _081A105C\n\t"
        "	ldr r0, [r0]\n\t"
        "	adds r0, #0xb1\n\t"
        "	ldrb r1, [r0]\n\t"
        "	movs r0, #3\n\t"
        "	ands r0, r1\n\t"
        "	cmp r0, #1\n\t"
        "	bne _081A1064\n\t"
        "	ldr r1, _081A1060\n\t"
        "	b _081A107C\n\t"
        "	.align 2, 0\n\t"
        "_081A105C: .4byte gSaveBlock2Ptr\n\t"
        "_081A1060: .4byte gText_Lv50\n\t"
        "_081A1064:\n\t"
        "	ldr r1, _081A1068\n\t"
        "	b _081A107C\n\t"
        "	.align 2, 0\n\t"
        "_081A1068: .4byte gText_OpenLevel\n\t"
        "_081A106C:\n\t"
        "	ldr r0, _081A1084\n\t"
        "	ldr r0, [r0]\n\t"
        "	movs r1, #0x82\n\t"
        "	lsls r1, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	bl FrontierSpeechToString\n\t"
        "	ldr r1, _081A1088\n\t"
        "_081A107C:\n\t"
        "	adds r0, r5, #0\n\t"
        "	bl StringCopy\n\t"
        "	b _081A10F2\n\t"
        "	.align 2, 0\n\t"
        "_081A1084: .4byte gSaveBlock2Ptr\n\t"
        "_081A1088: .4byte gStringVar4\n\t"
        "_081A108C:\n\t"
        "	ldr r0, _081A10C4\n\t"
        "	ldr r3, [r0]\n\t"
        "	adds r1, r3, #0\n\t"
        "	adds r1, #0xb1\n\t"
        "	ldrb r1, [r1]\n\t"
        "	lsls r4, r1, #0x18\n\t"
        "	lsrs r1, r4, #0x1e\n\t"
        "	adds r7, r0, #0\n\t"
        "	cmp r1, #2\n\t"
        "	bhi _081A10C8\n\t"
        "	adds r0, r3, #0\n\t"
        "	adds r0, #0xb4\n\t"
        "	adds r0, r0, r1\n\t"
        "	ldrb r2, [r0]\n\t"
        "	adds r0, r3, #0\n\t"
        "	adds r0, #0xb2\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1d\n\t"
        "	lsrs r0, r0, #0x1d\n\t"
        "	asrs r0, r1\n\t"
        "	movs r1, #1\n\t"
        "	ands r0, r1\n\t"
        "	lsls r0, r0, #2\n\t"
        "	asrs r2, r0\n\t"
        "	movs r0, #0xf\n\t"
        "	ands r2, r0\n\t"
        "	b _081A10CA\n\t"
        "	.align 2, 0\n\t"
        "_081A10C4: .4byte gSaveBlock2Ptr\n\t"
        "_081A10C8:\n\t"
        "	movs r2, #0\n\t"
        "_081A10CA:\n\t"
        "	ldr r3, _081A10FC\n\t"
        "	lsls r2, r2, #1\n\t"
        "	ldr r0, [r7]\n\t"
        "	adds r0, #0xb0\n\t"
        "	ldrb r1, [r0]\n\t"
        "	lsls r0, r1, #1\n\t"
        "	adds r0, r0, r1\n\t"
        "	lsls r0, r0, #4\n\t"
        "	adds r2, r2, r0\n\t"
        "	adds r3, #0xc\n\t"
        "	adds r2, r2, r3\n\t"
        "	ldrh r0, [r2]\n\t"
        "	lsls r1, r0, #1\n\t"
        "	adds r1, r1, r0\n\t"
        "	lsls r1, r1, #1\n\t"
        "	ldr r0, _081A1100\n\t"
        "	adds r1, r1, r0\n\t"
        "	adds r0, r5, #0\n\t"
        "	bl StringCopy\n\t"
        "_081A10F2:\n\t"
        "	add sp, #0x10\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        "_081A10FC: .4byte gApprentices\n\t"
        "_081A1100: .4byte gSpeciesNames\n\t"
        ".syntax divided\n\t"
    );
}

static void SetLeadApprenticeMon(void)
{
    PLAYER_APPRENTICE.leadMonId = gSpecialVar_0x8005;
}

static void Script_ApprenticeOpenBagMenu(void)
{
    ApprenticeOpenBagMenu();
}

__attribute__((naked)) static void TrySetApprenticeHeldItem(void)
{
    __asm__(".syntax unified\n\t"
        ".code 16\n\t"
        "	push {r4, r5, r6, r7, lr}\n\t"
        "	mov r7, sb\n\t"
        "	mov r6, r8\n\t"
        "	push {r6, r7}\n\t"
        "	ldr r1, _081A1208\n\t"
        "	ldr r3, [r1]\n\t"
        "	adds r0, r3, #0\n\t"
        "	adds r0, #0xb1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1a\n\t"
        "	lsrs r0, r0, #0x1c\n\t"
        "	adds r7, r1, #0\n\t"
        "	cmp r0, #2\n\t"
        "	bhi _081A114E\n\t"
        "	b _081A126E\n\t"
        "_081A114E:\n\t"
        "	movs r5, #0\n\t"
        "	movs r2, #0\n\t"
        "	adds r0, r3, #0\n\t"
        "	adds r0, #0xb8\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1e\n\t"
        "	ldr r1, _081A120C\n\t"
        "	mov ip, r1\n\t"
        "	ldr r1, _081A1210\n\t"
        "	mov r8, r1\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081A1188\n\t"
        "	adds r3, r7, #0\n\t"
        "_081A1168:\n\t"
        "	adds r0, r5, #1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r5, r0, #0x18\n\t"
        "	adds r0, r2, #1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r2, r0, #0x18\n\t"
        "	cmp r2, #8\n\t"
        "	bhi _081A1188\n\t"
        "	ldr r0, [r3]\n\t"
        "	lsls r1, r2, #2\n\t"
        "	adds r0, r0, r1\n\t"
        "	adds r0, #0xb8\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1e\n\t"
        "	cmp r0, #0\n\t"
        "	bne _081A1168\n\t"
        "_081A1188:\n\t"
        "	movs r4, #0\n\t"
        "	cmp r4, r5\n\t"
        "	bhs _081A122E\n\t"
        "	ldr r0, [r7]\n\t"
        "	adds r0, #0xb1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1a\n\t"
        "	lsrs r0, r0, #0x1c\n\t"
        "	subs r0, #3\n\t"
        "	cmp r4, r0\n\t"
        "	bge _081A122E\n\t"
        "	adds r6, r7, #0\n\t"
        "	mov sb, r4\n\t"
        "_081A11A2:\n\t"
        "	ldr r3, [r6]\n\t"
        "	lsls r0, r4, #2\n\t"
        "	adds r2, r3, r0\n\t"
        "	adds r0, r2, #0\n\t"
        "	adds r0, #0xb8\n\t"
        "	ldrb r1, [r0]\n\t"
        "	lsls r0, r1, #0x1e\n\t"
        "	lsrs r0, r0, #0x1e\n\t"
        "	cmp r0, #1\n\t"
        "	bne _081A1214\n\t"
        "	lsrs r0, r1, #6\n\t"
        "	cmp r0, #0\n\t"
        "	beq _081A1214\n\t"
        "	adds r0, r2, #0\n\t"
        "	adds r0, #0xba\n\t"
        "	ldrh r0, [r0]\n\t"
        "	mov r2, ip\n\t"
        "	ldrh r2, [r2]\n\t"
        "	cmp r0, r2\n\t"
        "	bne _081A1214\n\t"
        "	adds r0, r3, #0\n\t"
        "	adds r0, #0xb1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1a\n\t"
        "	lsrs r0, r0, #0x1c\n\t"
        "	subs r0, #3\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r0, r3, r0\n\t"
        "	adds r0, #0xb8\n\t"
        "	ldrb r2, [r0]\n\t"
        "	movs r1, #0x3f\n\t"
        "	ands r1, r2\n\t"
        "	strb r1, [r0]\n\t"
        "	ldr r1, [r6]\n\t"
        "	adds r0, r1, #0\n\t"
        "	adds r0, #0xb1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1a\n\t"
        "	lsrs r0, r0, #0x1c\n\t"
        "	subs r0, #3\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r1, r1, r0\n\t"
        "	mov r2, ip\n\t"
        "	ldrh r0, [r2]\n\t"
        "	adds r1, #0xba\n\t"
        "	strh r0, [r1]\n\t"
        "	mov r1, sb\n\t"
        "	mov r0, r8\n\t"
        "	strh r1, [r0]\n\t"
        "	b _081A126E\n\t"
        "	.align 2, 0\n\t"
        "_081A1208: .4byte gSaveBlock2Ptr\n\t"
        "_081A120C: .4byte gSpecialVar_0x8005\n\t"
        "_081A1210: .4byte gSpecialVar_Result\n\t"
        "_081A1214:\n\t"
        "	adds r0, r4, #1\n\t"
        "	lsls r0, r0, #0x18\n\t"
        "	lsrs r4, r0, #0x18\n\t"
        "	cmp r4, r5\n\t"
        "	bhs _081A122E\n\t"
        "	ldr r0, [r6]\n\t"
        "	adds r0, #0xb1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1a\n\t"
        "	lsrs r0, r0, #0x1c\n\t"
        "	subs r0, #3\n\t"
        "	cmp r4, r0\n\t"
        "	blt _081A11A2\n\t"
        "_081A122E:\n\t"
        "	ldr r2, [r7]\n\t"
        "	adds r0, r2, #0\n\t"
        "	adds r0, #0xb1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1a\n\t"
        "	lsrs r0, r0, #0x1c\n\t"
        "	subs r0, #3\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r2, r2, r0\n\t"
        "	adds r2, #0xb8\n\t"
        "	ldrb r1, [r2]\n\t"
        "	movs r0, #0x3f\n\t"
        "	ands r0, r1\n\t"
        "	movs r1, #0x40\n\t"
        "	orrs r0, r1\n\t"
        "	strb r0, [r2]\n\t"
        "	ldr r1, [r7]\n\t"
        "	adds r0, r1, #0\n\t"
        "	adds r0, #0xb1\n\t"
        "	ldrb r0, [r0]\n\t"
        "	lsls r0, r0, #0x1a\n\t"
        "	lsrs r0, r0, #0x1c\n\t"
        "	subs r0, #3\n\t"
        "	lsls r0, r0, #2\n\t"
        "	adds r1, r1, r0\n\t"
        "	mov r2, ip\n\t"
        "	ldrh r0, [r2]\n\t"
        "	adds r1, #0xba\n\t"
        "	strh r0, [r1]\n\t"
        "	movs r0, #1\n\t"
        "	mov r1, r8\n\t"
        "	strh r0, [r1]\n\t"
        "_081A126E:\n\t"
        "	pop {r3, r4}\n\t"
        "	mov r8, r3\n\t"
        "	mov sb, r4\n\t"
        "	pop {r4, r5, r6, r7}\n\t"
        "	pop {r0}\n\t"
        "	bx r0\n\t"
        "	.align 2, 0\n\t"
        ".syntax divided\n\t"
    );
}

static void ShiftSavedApprentices(void)
{
    s32 i;
    s32 apprenticeNum;
    s32 apprenticeIdx;

    if (gSaveBlock2Ptr->apprentices[0].playerName[0] == EOS)
        return;

    for (i = 0; i < APPRENTICE_COUNT - 1; i++)
    {
        if (gSaveBlock2Ptr->apprentices[i + 1].playerName[0] == EOS)
        {
            gSaveBlock2Ptr->apprentices[i + 1] = gSaveBlock2Ptr->apprentices[0];
            return;
        }
    }

    apprenticeNum = 0xFFFF;
    apprenticeIdx = -1;
    for (i = 1; i < APPRENTICE_COUNT; i++)
    {
        if (GetTrainerId(gSaveBlock2Ptr->apprentices[i].playerId) == GetTrainerId(gSaveBlock2Ptr->playerTrainerId)
            && gSaveBlock2Ptr->apprentices[i].number < apprenticeNum)
        {
            apprenticeNum = gSaveBlock2Ptr->apprentices[i].number;
            apprenticeIdx = i;
        }
    }

    if (apprenticeIdx > 0)
        gSaveBlock2Ptr->apprentices[apprenticeIdx] = gSaveBlock2Ptr->apprentices[0];
}

// Apprentice is always saved in the first slot. Pre-existing Apprentices are moved by ShiftSavedApprentices
static void SaveApprentice(void)
{
    u8 i;

    gSaveBlock2Ptr->apprentices[0].id = PLAYER_APPRENTICE.id;
    gSaveBlock2Ptr->apprentices[0].lvlMode = PLAYER_APPRENTICE.lvlMode;

    // Count questions asked until the final (win speech) question was reached
    for (i = 0; i < APPRENTICE_MAX_QUESTIONS && (PLAYER_APPRENTICE.questions[i].questionId != QUESTION_ID_WIN_SPEECH); i++)
        ;

    gSaveBlock2Ptr->apprentices[0].numQuestions = i;
    if (gSaveBlock2Ptr->apprentices[0].number < 255)
        gSaveBlock2Ptr->apprentices[0].number++;

    SaveApprenticeParty(gSaveBlock2Ptr->apprentices[0].numQuestions);
    for (i = 0; i < TRAINER_ID_LENGTH; i++)
        gSaveBlock2Ptr->apprentices[0].playerId[i] = gSaveBlock2Ptr->playerTrainerId[i];

    StringCopy(gSaveBlock2Ptr->apprentices[0].playerName, gSaveBlock2Ptr->playerName);
    gSaveBlock2Ptr->apprentices[0].language = gGameLanguage;
    CalcApprenticeChecksum(&gSaveBlock2Ptr->apprentices[0]);
}

// Never called, APPRENTICE_FUNC_SET_GFX_SAVED is unused
static void SetSavedApprenticeTrainerGfxId(void)
{
    u8 i;
    u8 objectEventGfxId;
    u8 class = gApprentices[gSaveBlock2Ptr->apprentices[0].id].facilityClass;

    for (i = 0; i < ARRAY_COUNT(gTowerMaleFacilityClasses) && gTowerMaleFacilityClasses[i] != class; i++)
        ;
    if (i != ARRAY_COUNT(gTowerMaleFacilityClasses))
    {
        objectEventGfxId = gTowerMaleTrainerGfxIds[i];
        VarSet(VAR_OBJ_GFX_ID_0, objectEventGfxId);
        return;
    }

    for (i = 0; i < ARRAY_COUNT(gTowerFemaleFacilityClasses) && gTowerFemaleFacilityClasses[i] != class; i++)
        ;
    if (i != ARRAY_COUNT(gTowerFemaleFacilityClasses))
    {
        objectEventGfxId = gTowerFemaleTrainerGfxIds[i];
        VarSet(VAR_OBJ_GFX_ID_0, objectEventGfxId);
    }
}

static void SetPlayerApprenticeTrainerGfxId(void)
{
    u8 i;
    u8 objectEventGfxId;
    u8 class = gApprentices[PLAYER_APPRENTICE.id].facilityClass;

    for (i = 0; i < ARRAY_COUNT(gTowerMaleFacilityClasses) && gTowerMaleFacilityClasses[i] != class; i++)
        ;
    if (i != ARRAY_COUNT(gTowerMaleFacilityClasses))
    {
        objectEventGfxId = gTowerMaleTrainerGfxIds[i];
        VarSet(VAR_OBJ_GFX_ID_0, objectEventGfxId);
        return;
    }

    for (i = 0; i < ARRAY_COUNT(gTowerFemaleFacilityClasses) && gTowerFemaleFacilityClasses[i] != class; i++)
        ;
    if (i != ARRAY_COUNT(gTowerFemaleFacilityClasses))
    {
        objectEventGfxId = gTowerFemaleTrainerGfxIds[i];
        VarSet(VAR_OBJ_GFX_ID_0, objectEventGfxId);
    }
}

// Both of the below functions may have been dummied / used for debug
// In all cases theres a conditional for VAR_0x8004 right after the call to these functions
static void GetShouldCheckApprenticeGone(void)
{
    gSpecialVar_0x8004 = TRUE;
}

static void GetShouldApprenticeLeave(void)
{
    gSpecialVar_0x8004 = TRUE;
}

static void UNUSED Task_SwitchToFollowupFuncAfterButtonPress(u8 taskId)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
        SwitchTaskToFollowupFunc(taskId);
}

static void Task_ExecuteFuncAfterButtonPress(u8 taskId)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        gApprenticeFunc = (void *)(u32)(((u16)gTasks[taskId].data[0] | (gTasks[taskId].data[1] << 16)));
        gApprenticeFunc();
        DestroyTask(taskId);
    }
}

static void ExecuteFuncAfterButtonPress(void (*func)(void))
{
    u8 taskId = CreateTask(Task_ExecuteFuncAfterButtonPress, 1);
    gTasks[taskId].data[0] = (u32)(func);
    gTasks[taskId].data[1] = (u32)(func) >> 16;
}

static void UNUSED ExecuteFollowupFuncAfterButtonPress(TaskFunc task)
{
    u8 taskId = CreateTask(Task_SwitchToFollowupFuncAfterButtonPress, 1);
    SetTaskFuncWithFollowupFunc(taskId, Task_SwitchToFollowupFuncAfterButtonPress, task);
}
