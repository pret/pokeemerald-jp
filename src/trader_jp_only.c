#include "global.h"
#include "battle.h"

extern const u8 *gAIScriptPtr;

// This ROM-resident helper is the separate-owner form of US AIStackPop.
bool8 BattleAIStackPop(void)
{
    if (gBattleResources->AI_ScriptsStack->size != 0)
    {
        gBattleResources->AI_ScriptsStack->size--;
        gAIScriptPtr = gBattleResources->AI_ScriptsStack->ptr[gBattleResources->AI_ScriptsStack->size];
        return TRUE;
    }

    return FALSE;
}
