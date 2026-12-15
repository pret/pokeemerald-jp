#ifndef GUARD_POKEDEX_H
#define GUARD_POKEDEX_H

extern u8 gUnusedPokedexU8;
extern void (*gPokedexVBlankCB)(void);

enum
{
    DEX_MODE_HOENN,
    DEX_MODE_NATIONAL
};

enum
{
    FLAG_GET_SEEN,
    FLAG_GET_CAUGHT,
    FLAG_SET_SEEN,
    FLAG_SET_CAUGHT
};

struct PokedexEntry
{
    // JP category names occupy six bytes without EOS and use zero padding.
    // The description pointer precedes the display-scale fields.
    /*0x00*/ u8 categoryName[6];
    /*0x06*/ u16 height; // in decimeters
    /*0x08*/ u16 weight; // in hectograms
              // 0x0A: compiler alignment padding
    /*0x0C*/ const u8 *description;
    /*0x10*/ u16 unused;
    /*0x12*/ u16 pokemonScale;
    /*0x14*/ s16 pokemonOffset;
    /*0x16*/ u16 trainerScale;
    /*0x18*/ s16 trainerOffset;
};  /*size = 0x1C*/

extern const struct PokedexEntry gPokedexEntries[];

void ResetPokedex(void);
const u8 *GetPokedexCategoryName(u16 dexNum);
u16 GetPokedexHeightWeight(u16 dexNum, u8 data);
u16 GetNationalPokedexCount(u8 caseID);
u16 GetHoennPokedexCount(u8 caseID);
u8 DisplayCaughtMonDexPage(u16 dexNum, u32 otId, u32 personality);
s8 GetSetPokedexFlag(u16 nationalDexNo, u8 caseID);
u16 CreateMonSpriteFromNationalDexNumber(u16 nationalNum, s16 x, s16 y, u16 paletteSlot);
bool16 HasAllHoennMons(void);
void ResetPokedexScrollPositions(void);
bool16 HasAllMons(void);
void CB2_OpenPokedex(void);

#endif // GUARD_POKEDEX_H
