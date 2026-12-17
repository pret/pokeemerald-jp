#ifndef GUARD_EGG_HATCH_H
#define GUARD_EGG_HATCH_H

extern const u16 gEggPalette[];
extern const u8 gEggHatchTiles[0x800];
extern const u8 gEggShardTiles[0x80];

void ScriptHatchMon(void);
bool8 CheckDaycareMonReceivedMail(void);
void EggHatch(void);
u8 GetEggCyclesToSubtract(void);
u16 CountPartyAliveNonEggMons(void);

#endif // GUARD_EGG_HATCH_H
