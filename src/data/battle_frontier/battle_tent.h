// Battle Tower Steven/Battle Tent data generated from verified JP ROM fields.
// Trainer names and Easy Chat values remain JP-localized; non-text tables match pret bytes.

struct
{
    u16 species;
    u8 fixedIV;
    u8 level;
    u8 nature;
    u8 evs[NUM_STATS];
    u16 moves[MAX_MON_MOVES];
} static const sStevenMons[MULTI_PARTY_SIZE] =
{
    {
        .species = SPECIES_METANG,
        .fixedIV = MAX_PER_STAT_IVS,
        .level = 42,
        .nature = NATURE_BRAVE,
        .evs = {0, 252, 252, 0, 6, 0},
        .moves = {MOVE_LIGHT_SCREEN, MOVE_PSYCHIC, MOVE_REFLECT, MOVE_METAL_CLAW}
    },
    {
        .species = SPECIES_SKARMORY,
        .fixedIV = MAX_PER_STAT_IVS,
        .level = 43,
        .nature = NATURE_IMPISH,
        .evs = {252, 0, 0, 0, 6, 252},
        .moves = {MOVE_TOXIC, MOVE_AERIAL_ACE, MOVE_PROTECT, MOVE_STEEL_WING}
    },
    {
        .species = SPECIES_AGGRON,
        .fixedIV = MAX_PER_STAT_IVS,
        .level = 44,
        .nature = NATURE_ADAMANT,
        .evs = {0, 252, 0, 0, 252, 6},
        .moves = {MOVE_THUNDER, MOVE_PROTECT, MOVE_SOLAR_BEAM, MOVE_DRAGON_CLAW}
    }
};

// Slateport Battle Tent.
const u16 gSlateportBattleTentTrainerMons_Jolie[] =
{
    SLATEPORT_TENT_MON_CACNEA_1,
    SLATEPORT_TENT_MON_LOMBRE_1,
    SLATEPORT_TENT_MON_NUZLEAF,
    SLATEPORT_TENT_MON_CACNEA_2,
    SLATEPORT_TENT_MON_MAKUHITA,
    SLATEPORT_TENT_MON_BARBOACH,
    SLATEPORT_TENT_MON_SOLROCK,
    SLATEPORT_TENT_MON_KECLEON_2,
    SLATEPORT_TENT_MON_SHROOMISH_1,
    SLATEPORT_TENT_MON_SHROOMISH_2,
    SLATEPORT_TENT_MON_BRELOOM,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Malachi[] =
{
    SLATEPORT_TENT_MON_CACNEA_1,
    SLATEPORT_TENT_MON_GRAVELER,
    SLATEPORT_TENT_MON_BALTOY,
    SLATEPORT_TENT_MON_CACNEA_2,
    SLATEPORT_TENT_MON_NUMEL_1,
    SLATEPORT_TENT_MON_VIGOROTH,
    SLATEPORT_TENT_MON_SOLROCK,
    SLATEPORT_TENT_MON_SHROOMISH_1,
    SLATEPORT_TENT_MON_NUMEL_2,
    SLATEPORT_TENT_MON_TRAPINCH_2,
    SLATEPORT_TENT_MON_SKITTY,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Kelsie[] =
{
    SLATEPORT_TENT_MON_WAILMER_1,
    SLATEPORT_TENT_MON_WAILMER_2,
    SLATEPORT_TENT_MON_MARILL_1,
    SLATEPORT_TENT_MON_LOTAD,
    SLATEPORT_TENT_MON_TAILLOW,
    SLATEPORT_TENT_MON_WHISMUR,
    SLATEPORT_TENT_MON_MAKUHITA,
    SLATEPORT_TENT_MON_BARBOACH,
    SLATEPORT_TENT_MON_KECLEON_1,
    SLATEPORT_TENT_MON_WINGULL_2,
    SLATEPORT_TENT_MON_SKITTY,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Davon[] =
{
    SLATEPORT_TENT_MON_WAILMER_1,
    SLATEPORT_TENT_MON_WAILMER_2,
    SLATEPORT_TENT_MON_MARILL_1,
    SLATEPORT_TENT_MON_SEEDOT,
    SLATEPORT_TENT_MON_TRAPINCH_1,
    SLATEPORT_TENT_MON_NUMEL_1,
    SLATEPORT_TENT_MON_BARBOACH,
    SLATEPORT_TENT_MON_TENTACOOL,
    SLATEPORT_TENT_MON_MAGIKARP,
    SLATEPORT_TENT_MON_KECLEON_2,
    SLATEPORT_TENT_MON_SHROOMISH_2,
    SLATEPORT_TENT_MON_PELIPPER_2,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Glenda[] =
{
    SLATEPORT_TENT_MON_ZIGZAGOON_1,
    SLATEPORT_TENT_MON_ZIGZAGOON_2,
    SLATEPORT_TENT_MON_BALTOY,
    SLATEPORT_TENT_MON_MIGHTYENA_1,
    SLATEPORT_TENT_MON_MIGHTYENA_2,
    SLATEPORT_TENT_MON_ELECTRIKE_1,
    SLATEPORT_TENT_MON_VOLTORB,
    SLATEPORT_TENT_MON_MAGNEMITE,
    SLATEPORT_TENT_MON_SOLROCK,
    SLATEPORT_TENT_MON_KADABRA,
    SLATEPORT_TENT_MON_PLUSLE_1,
    SLATEPORT_TENT_MON_PLUSLE_2,
    SLATEPORT_TENT_MON_ELECTRIKE_2,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Helena[] =
{
    SLATEPORT_TENT_MON_MIGHTYENA_1,
    SLATEPORT_TENT_MON_MIGHTYENA_2,
    SLATEPORT_TENT_MON_GOLDEEN,
    SLATEPORT_TENT_MON_TENTACOOL,
    SLATEPORT_TENT_MON_VIGOROTH,
    SLATEPORT_TENT_MON_SEVIPER_1,
    SLATEPORT_TENT_MON_SOLROCK,
    SLATEPORT_TENT_MON_MARILL_2,
    SLATEPORT_TENT_MON_SEVIPER_2,
    SLATEPORT_TENT_MON_SWALOT,
    SLATEPORT_TENT_MON_BRELOOM,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Rodolfo[] =
{
    SLATEPORT_TENT_MON_ZIGZAGOON_1,
    SLATEPORT_TENT_MON_ZIGZAGOON_2,
    SLATEPORT_TENT_MON_WAILMER_1,
    SLATEPORT_TENT_MON_WAILMER_2,
    SLATEPORT_TENT_MON_WINGULL_1,
    SLATEPORT_TENT_MON_PELIPPER_1,
    SLATEPORT_TENT_MON_MIGHTYENA_1,
    SLATEPORT_TENT_MON_LINOONE,
    SLATEPORT_TENT_MON_GOLDEEN,
    SLATEPORT_TENT_MON_BARBOACH,
    SLATEPORT_TENT_MON_TENTACOOL,
    SLATEPORT_TENT_MON_MAGIKARP,
    SLATEPORT_TENT_MON_KIRLIA,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Davion[] =
{
    SLATEPORT_TENT_MON_BALTOY,
    SLATEPORT_TENT_MON_VOLTORB,
    SLATEPORT_TENT_MON_ARON_1,
    SLATEPORT_TENT_MON_ARON_2,
    SLATEPORT_TENT_MON_LOUDRED,
    SLATEPORT_TENT_MON_SPINDA,
    SLATEPORT_TENT_MON_MAGNEMITE,
    SLATEPORT_TENT_MON_WHISMUR,
    SLATEPORT_TENT_MON_VIGOROTH,
    SLATEPORT_TENT_MON_KECLEON_1,
    SLATEPORT_TENT_MON_KECLEON_2,
    SLATEPORT_TENT_MON_TRAPINCH_2,
    SLATEPORT_TENT_MON_SANDSHREW,
    SLATEPORT_TENT_MON_MACHOKE,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Kendall[] =
{
    SLATEPORT_TENT_MON_WAILMER_1,
    SLATEPORT_TENT_MON_WINGULL_1,
    SLATEPORT_TENT_MON_PELIPPER_1,
    SLATEPORT_TENT_MON_CACNEA_1,
    SLATEPORT_TENT_MON_LOTAD,
    SLATEPORT_TENT_MON_SEEDOT,
    SLATEPORT_TENT_MON_NUZLEAF,
    SLATEPORT_TENT_MON_CACNEA_2,
    SLATEPORT_TENT_MON_TENTACOOL,
    SLATEPORT_TENT_MON_MAGIKARP,
    SLATEPORT_TENT_MON_SHROOMISH_1,
    SLATEPORT_TENT_MON_SHROOMISH_2,
    SLATEPORT_TENT_MON_LOMBRE_2,
    SLATEPORT_TENT_MON_BRELOOM,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Colten[] =
{
    SLATEPORT_TENT_MON_ZIGZAGOON_1,
    SLATEPORT_TENT_MON_BEAUTIFLY,
    SLATEPORT_TENT_MON_SEEDOT,
    SLATEPORT_TENT_MON_ELECTRIKE_1,
    SLATEPORT_TENT_MON_TAILLOW,
    SLATEPORT_TENT_MON_GOLBAT_1,
    SLATEPORT_TENT_MON_MAKUHITA,
    SLATEPORT_TENT_MON_TENTACOOL,
    SLATEPORT_TENT_MON_KECLEON_1,
    SLATEPORT_TENT_MON_KECLEON_2,
    SLATEPORT_TENT_MON_RALTS,
    SLATEPORT_TENT_MON_SANDSHREW,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Irvin[] =
{
    SLATEPORT_TENT_MON_ZIGZAGOON_1,
    SLATEPORT_TENT_MON_ZIGZAGOON_2,
    SLATEPORT_TENT_MON_BEAUTIFLY,
    SLATEPORT_TENT_MON_DUSTOX,
    SLATEPORT_TENT_MON_NINJASK_1,
    SLATEPORT_TENT_MON_NINJASK_2,
    SLATEPORT_TENT_MON_ARON_1,
    SLATEPORT_TENT_MON_ARON_2,
    SLATEPORT_TENT_MON_SPINDA,
    SLATEPORT_TENT_MON_WHISMUR,
    SLATEPORT_TENT_MON_VIGOROTH,
    SLATEPORT_TENT_MON_VOLBEAT,
    SLATEPORT_TENT_MON_ILLUMISE,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Shaun[] =
{
    SLATEPORT_TENT_MON_BALTOY,
    SLATEPORT_TENT_MON_MIGHTYENA_1,
    SLATEPORT_TENT_MON_MIGHTYENA_2,
    SLATEPORT_TENT_MON_ELECTRIKE_1,
    SLATEPORT_TENT_MON_SWELLOW,
    SLATEPORT_TENT_MON_NUMEL_1,
    SLATEPORT_TENT_MON_SOLROCK,
    SLATEPORT_TENT_MON_NUMEL_2,
    SLATEPORT_TENT_MON_KADABRA,
    SLATEPORT_TENT_MON_KIRLIA,
    SLATEPORT_TENT_MON_ELECTRIKE_2,
    SLATEPORT_TENT_MON_MACHOP,
    SLATEPORT_TENT_MON_MACHOKE,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Kyler[] =
{
    SLATEPORT_TENT_MON_ELECTRIKE_1,
    SLATEPORT_TENT_MON_VOLTORB,
    SLATEPORT_TENT_MON_TAILLOW,
    SLATEPORT_TENT_MON_SWELLOW,
    SLATEPORT_TENT_MON_LOUDRED,
    SLATEPORT_TENT_MON_SPINDA,
    SLATEPORT_TENT_MON_WHISMUR,
    SLATEPORT_TENT_MON_VIGOROTH,
    SLATEPORT_TENT_MON_GOLBAT_2,
    SLATEPORT_TENT_MON_PLUSLE_1,
    SLATEPORT_TENT_MON_PLUSLE_2,
    SLATEPORT_TENT_MON_SWABLU,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Maggie[] =
{
    SLATEPORT_TENT_MON_LOMBRE_1,
    SLATEPORT_TENT_MON_NUZLEAF,
    SLATEPORT_TENT_MON_BALTOY,
    SLATEPORT_TENT_MON_CACNEA_2,
    SLATEPORT_TENT_MON_SHROOMISH_1,
    SLATEPORT_TENT_MON_SHROOMISH_2,
    SLATEPORT_TENT_MON_SKITTY,
    SLATEPORT_TENT_MON_RALTS,
    SLATEPORT_TENT_MON_KADABRA,
    SLATEPORT_TENT_MON_KIRLIA,
    SLATEPORT_TENT_MON_BRELOOM,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Stephon[] =
{
    SLATEPORT_TENT_MON_PELIPPER_1,
    SLATEPORT_TENT_MON_LOMBRE_1,
    SLATEPORT_TENT_MON_GRAVELER,
    SLATEPORT_TENT_MON_VOLTORB,
    SLATEPORT_TENT_MON_SWELLOW,
    SLATEPORT_TENT_MON_KECLEON_1,
    SLATEPORT_TENT_MON_KECLEON_2,
    SLATEPORT_TENT_MON_ILLUMISE,
    SLATEPORT_TENT_MON_KIRLIA,
    SLATEPORT_TENT_MON_BRELOOM,
    SLATEPORT_TENT_MON_MACHOP,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Rebecca[] =
{
    SLATEPORT_TENT_MON_PELIPPER_1,
    SLATEPORT_TENT_MON_NUZLEAF,
    SLATEPORT_TENT_MON_GOLDEEN,
    SLATEPORT_TENT_MON_SWELLOW,
    SLATEPORT_TENT_MON_MAGNEMITE,
    SLATEPORT_TENT_MON_SEVIPER_1,
    SLATEPORT_TENT_MON_NUMEL_2,
    SLATEPORT_TENT_MON_SEVIPER_2,
    SLATEPORT_TENT_MON_VOLBEAT,
    SLATEPORT_TENT_MON_KADABRA,
    SLATEPORT_TENT_MON_MACHOP,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Reggie[] =
{
    SLATEPORT_TENT_MON_MARILL_1,
    SLATEPORT_TENT_MON_WINGULL_1,
    SLATEPORT_TENT_MON_BALTOY,
    SLATEPORT_TENT_MON_VOLTORB,
    SLATEPORT_TENT_MON_ARON_1,
    SLATEPORT_TENT_MON_TRAPINCH_1,
    SLATEPORT_TENT_MON_SPINDA,
    SLATEPORT_TENT_MON_NUMEL_1,
    SLATEPORT_TENT_MON_MARILL_2,
    SLATEPORT_TENT_MON_SKITTY,
    SLATEPORT_TENT_MON_SANDSHREW,
    SLATEPORT_TENT_MON_PLUSLE_2,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Janae[] =
{
    SLATEPORT_TENT_MON_ZIGZAGOON_1,
    SLATEPORT_TENT_MON_ZIGZAGOON_2,
    SLATEPORT_TENT_MON_CACNEA_2,
    SLATEPORT_TENT_MON_TAILLOW,
    SLATEPORT_TENT_MON_SPINDA,
    SLATEPORT_TENT_MON_WHISMUR,
    SLATEPORT_TENT_MON_NUMEL_1,
    SLATEPORT_TENT_MON_BARBOACH,
    SLATEPORT_TENT_MON_MARILL_2,
    SLATEPORT_TENT_MON_SKITTY,
    SLATEPORT_TENT_MON_SANDSHREW,
    SLATEPORT_TENT_MON_PLUSLE_2,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Caiden[] =
{
    SLATEPORT_TENT_MON_LOMBRE_1,
    SLATEPORT_TENT_MON_NINJASK_1,
    SLATEPORT_TENT_MON_NINJASK_2,
    SLATEPORT_TENT_MON_GRAVELER,
    SLATEPORT_TENT_MON_LINOONE,
    SLATEPORT_TENT_MON_GOLDEEN,
    SLATEPORT_TENT_MON_ARON_2,
    SLATEPORT_TENT_MON_GOLBAT_1,
    SLATEPORT_TENT_MON_MAKUHITA,
    SLATEPORT_TENT_MON_LOMBRE_2,
    SLATEPORT_TENT_MON_NUMEL_2,
    SLATEPORT_TENT_MON_PELIPPER_2,
    SLATEPORT_TENT_MON_MACHOKE,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Kirsten[] =
{
    SLATEPORT_TENT_MON_LOMBRE_1,
    SLATEPORT_TENT_MON_GRAVELER,
    SLATEPORT_TENT_MON_MIGHTYENA_1,
    SLATEPORT_TENT_MON_MIGHTYENA_2,
    SLATEPORT_TENT_MON_LINOONE,
    SLATEPORT_TENT_MON_GOLDEEN,
    SLATEPORT_TENT_MON_ARON_2,
    SLATEPORT_TENT_MON_GOLBAT_1,
    SLATEPORT_TENT_MON_MAKUHITA,
    SLATEPORT_TENT_MON_VIGOROTH,
    SLATEPORT_TENT_MON_SEVIPER_1,
    SLATEPORT_TENT_MON_NUMEL_2,
    SLATEPORT_TENT_MON_MACHOKE,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Kurtis[] =
{
    SLATEPORT_TENT_MON_ZIGZAGOON_1,
    SLATEPORT_TENT_MON_ZIGZAGOON_2,
    SLATEPORT_TENT_MON_NUMEL_1,
    SLATEPORT_TENT_MON_BARBOACH,
    SLATEPORT_TENT_MON_MAGIKARP,
    SLATEPORT_TENT_MON_SHROOMISH_2,
    SLATEPORT_TENT_MON_TRAPINCH_2,
    SLATEPORT_TENT_MON_WINGULL_2,
    SLATEPORT_TENT_MON_PLUSLE_1,
    SLATEPORT_TENT_MON_SWABLU,
    SLATEPORT_TENT_MON_MACHOP,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Stefan[] =
{
    SLATEPORT_TENT_MON_WAILMER_1,
    SLATEPORT_TENT_MON_WAILMER_2,
    SLATEPORT_TENT_MON_GOLDEEN,
    SLATEPORT_TENT_MON_MAGNEMITE,
    SLATEPORT_TENT_MON_BARBOACH,
    SLATEPORT_TENT_MON_TENTACOOL,
    SLATEPORT_TENT_MON_MAGIKARP,
    SLATEPORT_TENT_MON_WINGULL_2,
    SLATEPORT_TENT_MON_MARILL_2,
    SLATEPORT_TENT_MON_PLUSLE_1,
    SLATEPORT_TENT_MON_PLUSLE_2,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Avery[] =
{
    SLATEPORT_TENT_MON_BEAUTIFLY,
    SLATEPORT_TENT_MON_DUSTOX,
    SLATEPORT_TENT_MON_WINGULL_1,
    SLATEPORT_TENT_MON_PELIPPER_1,
    SLATEPORT_TENT_MON_ELECTRIKE_1,
    SLATEPORT_TENT_MON_VOLTORB,
    SLATEPORT_TENT_MON_TAILLOW,
    SLATEPORT_TENT_MON_SWELLOW,
    SLATEPORT_TENT_MON_GOLBAT_1,
    SLATEPORT_TENT_MON_WINGULL_2,
    SLATEPORT_TENT_MON_SWABLU,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Dwane[] =
{
    SLATEPORT_TENT_MON_NINJASK_1,
    SLATEPORT_TENT_MON_NINJASK_2,
    SLATEPORT_TENT_MON_GOLBAT_1,
    SLATEPORT_TENT_MON_KECLEON_1,
    SLATEPORT_TENT_MON_KECLEON_2,
    SLATEPORT_TENT_MON_SHROOMISH_1,
    SLATEPORT_TENT_MON_SHROOMISH_2,
    SLATEPORT_TENT_MON_GOLBAT_2,
    SLATEPORT_TENT_MON_SWALOT,
    SLATEPORT_TENT_MON_VOLBEAT,
    SLATEPORT_TENT_MON_BRELOOM,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Mckenna[] =
{
    SLATEPORT_TENT_MON_CACNEA_2,
    SLATEPORT_TENT_MON_SWELLOW,
    SLATEPORT_TENT_MON_GOLBAT_1,
    SLATEPORT_TENT_MON_SPINDA,
    SLATEPORT_TENT_MON_NUMEL_1,
    SLATEPORT_TENT_MON_NUMEL_2,
    SLATEPORT_TENT_MON_WINGULL_2,
    SLATEPORT_TENT_MON_MARILL_2,
    SLATEPORT_TENT_MON_SKITTY,
    SLATEPORT_TENT_MON_SANDSHREW,
    SLATEPORT_TENT_MON_SWABLU,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Camryn[] =
{
    SLATEPORT_TENT_MON_WAILMER_2,
    SLATEPORT_TENT_MON_MARILL_1,
    SLATEPORT_TENT_MON_WINGULL_1,
    SLATEPORT_TENT_MON_PELIPPER_1,
    SLATEPORT_TENT_MON_LOMBRE_1,
    SLATEPORT_TENT_MON_GRAVELER,
    SLATEPORT_TENT_MON_BALTOY,
    SLATEPORT_TENT_MON_LINOONE,
    SLATEPORT_TENT_MON_GOLDEEN,
    SLATEPORT_TENT_MON_BARBOACH,
    SLATEPORT_TENT_MON_KECLEON_1,
    SLATEPORT_TENT_MON_KECLEON_2,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Natasha[] =
{
    SLATEPORT_TENT_MON_ZIGZAGOON_2,
    SLATEPORT_TENT_MON_DUSTOX,
    SLATEPORT_TENT_MON_WAILMER_1,
    SLATEPORT_TENT_MON_WAILMER_2,
    SLATEPORT_TENT_MON_CACNEA_1,
    SLATEPORT_TENT_MON_LOTAD,
    SLATEPORT_TENT_MON_SEEDOT,
    SLATEPORT_TENT_MON_LINOONE,
    SLATEPORT_TENT_MON_GOLDEEN,
    SLATEPORT_TENT_MON_ELECTRIKE_1,
    SLATEPORT_TENT_MON_WINGULL_2,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Austyn[] =
{
    SLATEPORT_TENT_MON_ARON_2,
    SLATEPORT_TENT_MON_LOUDRED,
    SLATEPORT_TENT_MON_MAKUHITA,
    SLATEPORT_TENT_MON_BARBOACH,
    SLATEPORT_TENT_MON_TENTACOOL,
    SLATEPORT_TENT_MON_VIGOROTH,
    SLATEPORT_TENT_MON_PELIPPER_2,
    SLATEPORT_TENT_MON_WINGULL_2,
    SLATEPORT_TENT_MON_MARILL_2,
    SLATEPORT_TENT_MON_SWALOT,
    SLATEPORT_TENT_MON_MACHOP,
    SLATEPORT_TENT_MON_MACHOKE,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Donovan[] =
{
    SLATEPORT_TENT_MON_LOMBRE_1,
    SLATEPORT_TENT_MON_GRAVELER,
    SLATEPORT_TENT_MON_BALTOY,
    SLATEPORT_TENT_MON_ARON_1,
    SLATEPORT_TENT_MON_ARON_2,
    SLATEPORT_TENT_MON_KECLEON_1,
    SLATEPORT_TENT_MON_KECLEON_2,
    SLATEPORT_TENT_MON_LOMBRE_2,
    SLATEPORT_TENT_MON_TRAPINCH_2,
    SLATEPORT_TENT_MON_SKITTY,
    SLATEPORT_TENT_MON_VOLBEAT,
    SLATEPORT_TENT_MON_ILLUMISE,
    SLATEPORT_TENT_MON_PLUSLE_1,
    SLATEPORT_TENT_MON_PLUSLE_2,
    -1
};

const u16 gSlateportBattleTentTrainerMons_Tamia[] =
{
    SLATEPORT_TENT_MON_BEAUTIFLY,
    SLATEPORT_TENT_MON_MARILL_1,
    SLATEPORT_TENT_MON_CACNEA_1,
    SLATEPORT_TENT_MON_NUZLEAF,
    SLATEPORT_TENT_MON_BALTOY,
    SLATEPORT_TENT_MON_MIGHTYENA_2,
    SLATEPORT_TENT_MON_LINOONE,
    SLATEPORT_TENT_MON_ARON_1,
    SLATEPORT_TENT_MON_CACNEA_2,
    SLATEPORT_TENT_MON_SWELLOW,
    SLATEPORT_TENT_MON_GOLBAT_1,
    -1
};

const struct BattleFrontierTrainer gSlateportBattleTentTrainers[NUM_BATTLE_TENT_TRAINERS] =
{
    [SLATEPORT_TENT_TRAINER_JOLIE] = {
        .facilityClass = FACILITY_CLASS_AROMA_LADY,
        .trainerName = __("アイリーン$$$"),
        .speechBefore = { EC_WORD(15, 0), EC_WORD(6, 4), EC_EMPTY_WORD, EC_WORD(14, 2), EC_WORD(8, 52), EC_WORD(5, 1) },
        .speechWin = { EC_WORD(16, 5), EC_WORD(6, 4), EC_EMPTY_WORD, EC_WORD(14, 14), EC_WORD(8, 11), EC_WORD(10, 47) },
        .speechLose = { EC_WORD(10, 54), EC_WORD(6, 4), EC_EMPTY_WORD, EC_WORD(14, 15), EC_WORD(7, 23), EC_WORD(6, 4) },
        .monSet = gSlateportBattleTentTrainerMons_Jolie,
    },
    [SLATEPORT_TENT_TRAINER_MALACHI] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = __("カンショウ$$$"),
        .speechBefore = { EC_WORD(9, 31), EC_WORD(6, 2), EC_EMPTY_WORD, EC_WORD(2, 5), EC_WORD(8, 11), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(9, 60), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(9, 39), EC_WORD(8, 11), EC_WORD(6, 1) },
        .speechLose = { EC_WORD(10, 39), EC_WORD(8, 2), EC_WORD(6, 4), EC_WORD(6, 4), EC_WORD(16, 10), EC_WORD(6, 4) },
        .monSet = gSlateportBattleTentTrainerMons_Malachi,
    },
    [SLATEPORT_TENT_TRAINER_KELSIE] = {
        .facilityClass = FACILITY_CLASS_TUBER_F,
        .trainerName = __("アタミ$$$$$"),
        .speechBefore = { EC_WORD(3, 1), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(12, 4), EC_WORD(1, 14), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(4, 38), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(12, 4), EC_WORD(1, 14), EC_WORD(6, 1) },
        .speechLose = { EC_WORD(16, 4), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(12, 4), EC_WORD(1, 14), EC_WORD(6, 1) },
        .monSet = gSlateportBattleTentTrainerMons_Kelsie,
    },
    [SLATEPORT_TENT_TRAINER_DAVON] = {
        .facilityClass = FACILITY_CLASS_TUBER_M,
        .trainerName = __("アカシ$$$$$"),
        .speechBefore = { EC_WORD(6, 18), EC_WORD(6, 8), EC_WORD(6, 1), EC_WORD(10, 5), EC_WORD(18, 250), EC_WORD(8, 21) },
        .speechWin = { EC_WORD(7, 49), EC_WORD(18, 250), EC_WORD(9, 57), EC_WORD(8, 20), EC_WORD(4, 37), EC_WORD(6, 1) },
        .speechLose = { EC_WORD(18, 250), EC_WORD(9, 15), EC_WORD(6, 1), EC_WORD(3, 46), EC_WORD(10, 47), EC_WORD(8, 65) },
        .monSet = gSlateportBattleTentTrainerMons_Davon,
    },
    [SLATEPORT_TENT_TRAINER_GLENDA] = {
        .facilityClass = FACILITY_CLASS_LADY,
        .trainerName = __("ケビン$$$$$"),
        .speechBefore = { EC_WORD(12, 5), EC_WORD(6, 3), EC_EMPTY_WORD, EC_WORD(3, 8), EC_WORD(8, 0), EC_WORD(6, 61) },
        .speechWin = { EC_WORD(10, 28), EC_WORD(6, 4), EC_EMPTY_WORD, EC_WORD(14, 2), EC_WORD(18, 37), EC_WORD(8, 6) },
        .speechLose = { EC_WORD(16, 13), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(3, 44), EC_WORD(8, 11), EC_WORD(10, 48) },
        .monSet = gSlateportBattleTentTrainerMons_Glenda,
    },
    [SLATEPORT_TENT_TRAINER_HELENA] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = __("アスミ$$$$$"),
        .speechBefore = { EC_WORD(15, 37), EC_WORD(11, 3), EC_WORD(8, 53), EC_WORD(2, 11), EC_WORD(7, 8), EC_WORD(6, 3) },
        .speechWin = { EC_WORD(4, 13), EC_WORD(6, 7), EC_EMPTY_WORD, EC_WORD(5, 2), EC_WORD(9, 36), EC_WORD(8, 62) },
        .speechLose = { EC_WORD(9, 34), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(9, 40), EC_WORD(8, 43), EC_WORD(6, 1) },
        .monSet = gSlateportBattleTentTrainerMons_Helena,
    },
    [SLATEPORT_TENT_TRAINER_RODOLFO] = {
        .facilityClass = FACILITY_CLASS_RICH_BOY,
        .trainerName = __("マルヒト$$$$"),
        .speechBefore = { EC_WORD(0, 324), EC_WORD(11, 29), EC_WORD(8, 42), EC_WORD(5, 57), EC_WORD(4, 10), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(0, 324), EC_WORD(11, 70), EC_WORD(10, 47), EC_WORD(8, 11), EC_WORD(10, 47), EC_WORD(8, 2) },
        .speechLose = { EC_WORD(5, 44), EC_WORD(6, 6), EC_EMPTY_WORD, EC_WORD(0, 324), EC_WORD(10, 20), EC_WORD(6, 4) },
        .monSet = gSlateportBattleTentTrainerMons_Rodolfo,
    },
    [SLATEPORT_TENT_TRAINER_DAVION] = {
        .facilityClass = FACILITY_CLASS_POKEMANIAC,
        .trainerName = __("キンペイ$$$$"),
        .speechBefore = { EC_WORD(6, 33), EC_WORD(6, 33), EC_WORD(6, 1), EC_WORD(6, 33), EC_WORD(6, 33), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(21, 194), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(21, 194), EC_WORD(6, 1), EC_EMPTY_WORD },
        .speechLose = { EC_WORD(21, 240), EC_WORD(6, 1), EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD },
        .monSet = gSlateportBattleTentTrainerMons_Davion,
    },
    [SLATEPORT_TENT_TRAINER_KENDALL] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_M,
        .trainerName = __("ゼンジロウ$$$"),
        .speechBefore = { EC_WORD(12, 12), EC_WORD(11, 40), EC_WORD(8, 14), EC_WORD(19, 80), EC_WORD(8, 19), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(12, 12), EC_WORD(14, 10), EC_WORD(6, 1), EC_WORD(12, 0), EC_WORD(8, 32), EC_WORD(6, 1) },
        .speechLose = { EC_WORD(11, 0), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(19, 1), EC_WORD(7, 36), EC_WORD(6, 1) },
        .monSet = gSlateportBattleTentTrainerMons_Kendall,
    },
    [SLATEPORT_TENT_TRAINER_COLTEN] = {
        .facilityClass = FACILITY_CLASS_CAMPER,
        .trainerName = __("トマル$$$$$"),
        .speechBefore = { EC_WORD(6, 9), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(2, 17), EC_WORD(9, 29), EC_WORD(8, 14) },
        .speechWin = { EC_WORD(9, 60), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(2, 17), EC_WORD(11, 34), EC_WORD(6, 3) },
        .speechLose = { EC_WORD(19, 291), EC_WORD(7, 31), EC_EMPTY_WORD, EC_WORD(10, 5), EC_WORD(4, 26), EC_WORD(6, 4) },
        .monSet = gSlateportBattleTentTrainerMons_Colten,
    },
    [SLATEPORT_TENT_TRAINER_IRVIN] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = __("チュウイチ$$$"),
        .speechBefore = { EC_WORD(3, 16), EC_WORD(6, 1), EC_WORD(5, 58), EC_WORD(18, 109), EC_WORD(6, 8), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(4, 38), EC_WORD(6, 1), EC_WORD(5, 58), EC_WORD(18, 109), EC_WORD(10, 28), EC_WORD(6, 1) },
        .speechLose = { EC_WORD(6, 35), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(4, 12), EC_WORD(6, 1), EC_EMPTY_WORD },
        .monSet = gSlateportBattleTentTrainerMons_Irvin,
    },
    [SLATEPORT_TENT_TRAINER_SHAUN] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = __("ホフマン$$$$"),
        .speechBefore = { EC_WORD(7, 0), EC_WORD(6, 4), EC_EMPTY_WORD, EC_WORD(5, 6), EC_WORD(10, 39), EC_WORD(8, 17) },
        .speechWin = { EC_WORD(6, 50), EC_WORD(6, 4), EC_EMPTY_WORD, EC_WORD(7, 57), EC_WORD(4, 28), EC_WORD(6, 4) },
        .speechLose = { EC_WORD(4, 31), EC_WORD(6, 4), EC_EMPTY_WORD, EC_WORD(10, 35), EC_WORD(10, 35), EC_WORD(6, 6) },
        .monSet = gSlateportBattleTentTrainerMons_Shaun,
    },
    [SLATEPORT_TENT_TRAINER_KYLER] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = __("ゲイリー$$$$"),
        .speechBefore = { EC_WORD(6, 6), EC_WORD(6, 6), EC_WORD(6, 6), EC_WORD(6, 6), EC_WORD(6, 6), EC_WORD(6, 3) },
        .speechWin = { EC_WORD(6, 6), EC_WORD(6, 6), EC_WORD(6, 6), EC_WORD(6, 6), EC_WORD(20, 5), EC_WORD(6, 6) },
        .speechLose = { EC_WORD(6, 6), EC_WORD(6, 6), EC_WORD(6, 6), EC_WORD(6, 6), EC_WORD(6, 60), EC_WORD(6, 6) },
        .monSet = gSlateportBattleTentTrainerMons_Kyler,
    },
    [SLATEPORT_TENT_TRAINER_MAGGIE] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_F,
        .trainerName = __("アソビ$$$$$"),
        .speechBefore = { EC_WORD(21, 185), EC_WORD(0, 306), EC_WORD(21, 19), EC_WORD(6, 4), EC_WORD(8, 16), EC_WORD(6, 4) },
        .speechWin = { EC_WORD(6, 5), EC_WORD(0, 300), EC_WORD(6, 1), EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD },
        .speechLose = { EC_WORD(6, 5), EC_WORD(19, 331), EC_WORD(6, 1), EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD },
        .monSet = gSlateportBattleTentTrainerMons_Maggie,
    },
    [SLATEPORT_TENT_TRAINER_STEPHON] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = __("カメジロウ$$$"),
        .speechBefore = { EC_WORD(11, 41), EC_WORD(8, 14), EC_EMPTY_WORD, EC_WORD(10, 28), EC_WORD(1, 8), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(15, 15), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(18, 132), EC_WORD(8, 62), EC_EMPTY_WORD },
        .speechLose = { EC_WORD(6, 41), EC_WORD(6, 7), EC_WORD(6, 1), EC_WORD(15, 36), EC_WORD(15, 12), EC_WORD(6, 1) },
        .monSet = gSlateportBattleTentTrainerMons_Stephon,
    },
    [SLATEPORT_TENT_TRAINER_REBECCA] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = __("シャルル$$$$"),
        .speechBefore = { EC_WORD(11, 41), EC_WORD(6, 61), EC_EMPTY_WORD, EC_WORD(2, 74), EC_WORD(1, 8), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(7, 57), EC_WORD(10, 39), EC_WORD(6, 1), EC_WORD(15, 35), EC_WORD(2, 28), EC_WORD(10, 14) },
        .speechLose = { EC_WORD(6, 51), EC_WORD(10, 33), EC_WORD(6, 4), EC_WORD(5, 69), EC_WORD(10, 45), EC_WORD(6, 6) },
        .monSet = gSlateportBattleTentTrainerMons_Rebecca,
    },
    [SLATEPORT_TENT_TRAINER_REGGIE] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_M,
        .trainerName = __("パブロフ$$$$"),
        .speechBefore = { EC_WORD(12, 2), EC_WORD(7, 58), EC_WORD(1, 14), EC_WORD(5, 23), EC_WORD(7, 58), EC_WORD(1, 14) },
        .speechWin = { EC_WORD(6, 4), EC_WORD(8, 18), EC_EMPTY_WORD, EC_WORD(5, 73), EC_WORD(3, 32), EC_WORD(6, 1) },
        .speechLose = { EC_WORD(6, 6), EC_WORD(8, 18), EC_EMPTY_WORD, EC_WORD(5, 73), EC_WORD(2, 64), EC_WORD(6, 4) },
        .monSet = gSlateportBattleTentTrainerMons_Reggie,
    },
    [SLATEPORT_TENT_TRAINER_JANAE] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_F,
        .trainerName = __("コシノ$$$$$"),
        .speechBefore = { EC_WORD(6, 12), EC_WORD(2, 51), EC_WORD(6, 1), EC_WORD(10, 35), EC_WORD(4, 28), EC_WORD(6, 4) },
        .speechWin = { EC_WORD(6, 19), EC_WORD(6, 4), EC_EMPTY_WORD, EC_WORD(2, 24), EC_WORD(19, 165), EC_WORD(6, 4) },
        .speechLose = { EC_WORD(6, 46), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(21, 57), EC_WORD(1, 11), EC_WORD(6, 1) },
        .monSet = gSlateportBattleTentTrainerMons_Janae,
    },
    [SLATEPORT_TENT_TRAINER_CAIDEN] = {
        .facilityClass = FACILITY_CLASS_EXPERT_M,
        .trainerName = __("メイゲツ$$$$"),
        .speechBefore = { EC_WORD(5, 67), EC_WORD(8, 52), EC_WORD(18, 288), EC_WORD(7, 14), EC_WORD(3, 16), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(18, 288), EC_WORD(6, 3), EC_EMPTY_WORD, EC_WORD(15, 0), EC_WORD(7, 3), EC_WORD(8, 11) },
        .speechLose = { EC_WORD(18, 180), EC_WORD(18, 288), EC_WORD(6, 4), EC_WORD(11, 73), EC_WORD(10, 47), EC_WORD(6, 4) },
        .monSet = gSlateportBattleTentTrainerMons_Caiden,
    },
    [SLATEPORT_TENT_TRAINER_KIRSTEN] = {
        .facilityClass = FACILITY_CLASS_EXPERT_F,
        .trainerName = __("カク$$$$$$"),
        .speechBefore = { EC_WORD(6, 6), EC_WORD(6, 38), EC_WORD(6, 3), EC_WORD(3, 40), EC_WORD(8, 3), EC_WORD(6, 3) },
        .speechWin = { EC_WORD(6, 6), EC_WORD(6, 38), EC_WORD(6, 7), EC_WORD(3, 32), EC_WORD(8, 52), EC_WORD(6, 7) },
        .speechLose = { EC_WORD(6, 6), EC_WORD(6, 38), EC_WORD(6, 7), EC_WORD(3, 45), EC_WORD(8, 52), EC_WORD(6, 7) },
        .monSet = gSlateportBattleTentTrainerMons_Kirsten,
    },
    [SLATEPORT_TENT_TRAINER_KURTIS] = {
        .facilityClass = FACILITY_CLASS_YOUNGSTER,
        .trainerName = __("イチ$$$$$$"),
        .speechBefore = { EC_WORD(5, 26), EC_WORD(4, 11), EC_WORD(6, 1), EC_WORD(19, 251), EC_WORD(8, 18), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(9, 60), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(16, 28), EC_WORD(8, 21), EC_WORD(6, 1) },
        .speechLose = { EC_WORD(15, 37), EC_WORD(5, 56), EC_EMPTY_WORD, EC_WORD(19, 251), EC_WORD(15, 36), EC_WORD(8, 62) },
        .monSet = gSlateportBattleTentTrainerMons_Kurtis,
    },
    [SLATEPORT_TENT_TRAINER_STEFAN] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = __("ハナウマ$$$$"),
        .speechBefore = { EC_WORD(5, 21), EC_WORD(1, 14), EC_WORD(7, 22), EC_WORD(9, 54), EC_WORD(4, 26), EC_EMPTY_WORD },
        .speechWin = { EC_WORD(5, 19), EC_WORD(8, 17), EC_WORD(6, 1), EC_WORD(10, 68), EC_WORD(8, 2), EC_WORD(6, 1) },
        .speechLose = { EC_WORD(5, 2), EC_WORD(2, 24), EC_WORD(6, 4), EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD },
        .monSet = gSlateportBattleTentTrainerMons_Stefan,
    },
    [SLATEPORT_TENT_TRAINER_AVERY] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = __("サダハル$$$$"),
        .speechBefore = { EC_WORD(10, 19), EC_WORD(13, 7), EC_WORD(6, 1), EC_WORD(10, 40), EC_WORD(13, 7), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(12, 3), EC_WORD(9, 45), EC_WORD(6, 1), EC_WORD(19, 273), EC_WORD(11, 40), EC_WORD(8, 15) },
        .speechLose = { EC_WORD(12, 3), EC_WORD(9, 45), EC_WORD(6, 1), EC_WORD(12, 0), EC_WORD(11, 40), EC_WORD(8, 15) },
        .monSet = gSlateportBattleTentTrainerMons_Avery,
    },
    [SLATEPORT_TENT_TRAINER_DWANE] = {
        .facilityClass = FACILITY_CLASS_NINJA_BOY,
        .trainerName = __("クーロン$$$$"),
        .speechBefore = { EC_WORD(16, 21), EC_WORD(16, 21), EC_WORD(6, 4), EC_WORD(9, 20), EC_WORD(6, 3), EC_EMPTY_WORD },
        .speechWin = { EC_WORD(16, 21), EC_WORD(16, 21), EC_WORD(6, 4), EC_WORD(11, 15), EC_WORD(10, 47), EC_WORD(8, 63) },
        .speechLose = { EC_WORD(16, 21), EC_WORD(6, 4), EC_EMPTY_WORD, EC_WORD(15, 0), EC_WORD(10, 28), EC_WORD(6, 0) },
        .monSet = gSlateportBattleTentTrainerMons_Dwane,
    },
    [SLATEPORT_TENT_TRAINER_MCKENNA] = {
        .facilityClass = FACILITY_CLASS_PARASOL_LADY,
        .trainerName = __("チヨジ$$$$$"),
        .speechBefore = { EC_WORD(13, 5), EC_WORD(9, 22), EC_WORD(6, 1), EC_WORD(7, 14), EC_WORD(4, 24), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(7, 57), EC_WORD(8, 50), EC_WORD(6, 1), EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD },
        .speechLose = { EC_WORD(4, 23), EC_WORD(4, 32), EC_WORD(6, 1), EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD },
        .monSet = gSlateportBattleTentTrainerMons_Mckenna,
    },
    [SLATEPORT_TENT_TRAINER_CAMRYN] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_F,
        .trainerName = __("ミーヤ$$$$$"),
        .speechBefore = { EC_WORD(17, 6), EC_WORD(5, 36), EC_WORD(6, 1), EC_WORD(4, 41), EC_WORD(11, 17), EC_WORD(8, 10) },
        .speechWin = { EC_WORD(9, 60), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(17, 4), EC_WORD(3, 2), EC_WORD(8, 17) },
        .speechLose = { EC_WORD(13, 0), EC_WORD(8, 52), EC_WORD(12, 39), EC_WORD(6, 4), EC_WORD(3, 46), EC_WORD(10, 47) },
        .monSet = gSlateportBattleTentTrainerMons_Camryn,
    },
    [SLATEPORT_TENT_TRAINER_NATASHA] = {
        .facilityClass = FACILITY_CLASS_PICNICKER,
        .trainerName = __("ベイツ$$$$$"),
        .speechBefore = { EC_WORD(6, 47), EC_WORD(6, 7), EC_WORD(6, 1), EC_WORD(12, 1), EC_WORD(11, 27), EC_WORD(6, 2) },
        .speechWin = { EC_WORD(4, 6), EC_WORD(8, 62), EC_EMPTY_WORD, EC_WORD(9, 42), EC_WORD(7, 8), EC_WORD(6, 1) },
        .speechLose = { EC_WORD(11, 28), EC_WORD(8, 53), EC_EMPTY_WORD, EC_WORD(6, 6), EC_WORD(6, 6), EC_WORD(6, 6) },
        .monSet = gSlateportBattleTentTrainerMons_Natasha,
    },
    [SLATEPORT_TENT_TRAINER_AUSTYN] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = __("カンサク$$$$"),
        .speechBefore = { EC_WORD(3, 0), EC_WORD(6, 3), EC_EMPTY_WORD, EC_WORD(11, 37), EC_WORD(8, 50), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(3, 45), EC_WORD(8, 2), EC_WORD(6, 1), EC_WORD(3, 48), EC_WORD(12, 34), EC_WORD(8, 17) },
        .speechLose = { EC_WORD(16, 19), EC_WORD(6, 4), EC_EMPTY_WORD, EC_WORD(12, 34), EC_WORD(11, 40), EC_WORD(6, 4) },
        .monSet = gSlateportBattleTentTrainerMons_Austyn,
    },
    [SLATEPORT_TENT_TRAINER_DONOVAN] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = __("シン$$$$$$"),
        .speechBefore = { EC_WORD(16, 18), EC_WORD(11, 40), EC_WORD(4, 26), EC_WORD(15, 37), EC_WORD(8, 17), EC_WORD(6, 3) },
        .speechWin = { EC_WORD(19, 151), EC_WORD(19, 151), EC_WORD(6, 1), EC_WORD(10, 45), EC_WORD(6, 1), EC_EMPTY_WORD },
        .speechLose = { EC_WORD(5, 56), EC_WORD(2, 67), EC_WORD(8, 18), EC_WORD(10, 32), EC_WORD(8, 2), EC_WORD(6, 4) },
        .monSet = gSlateportBattleTentTrainerMons_Donovan,
    },
    [SLATEPORT_TENT_TRAINER_TAMIA] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = __("ポリーヌ$$$$"),
        .speechBefore = { EC_WORD(6, 4), EC_WORD(5, 11), EC_WORD(6, 4), EC_WORD(6, 4), EC_WORD(15, 37), EC_WORD(6, 3) },
        .speechWin = { EC_WORD(5, 11), EC_WORD(7, 36), EC_EMPTY_WORD, EC_WORD(9, 35), EC_WORD(6, 1), EC_EMPTY_WORD },
        .speechLose = { EC_WORD(5, 11), EC_WORD(8, 52), EC_WORD(7, 12), EC_WORD(9, 40), EC_WORD(6, 1), EC_EMPTY_WORD },
        .monSet = gSlateportBattleTentTrainerMons_Tamia,
    },
};

const struct FacilityMon gSlateportBattleTentMons[NUM_SLATEPORT_TENT_MONS] =
{
    [SLATEPORT_TENT_MON_ZIGZAGOON_1] = {
        .species = SPECIES_ZIGZAGOON,
        .moves = {MOVE_TACKLE, MOVE_CHARM, MOVE_ODOR_SLEUTH, MOVE_PIN_MISSILE},
        .itemTableId = BATTLE_FRONTIER_ITEM_CHOICE_BAND,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_JOLLY
    },
    [SLATEPORT_TENT_MON_ZIGZAGOON_2] = {
        .species = SPECIES_ZIGZAGOON,
        .moves = {MOVE_DIG, MOVE_MUD_SPORT, MOVE_TAIL_WHIP, MOVE_REST},
        .itemTableId = BATTLE_FRONTIER_ITEM_LUM_BERRY,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_JOLLY
    },
    [SLATEPORT_TENT_MON_BEAUTIFLY] = {
        .species = SPECIES_BEAUTIFLY,
        .moves = {MOVE_STUN_SPORE, MOVE_MEGA_DRAIN, MOVE_GUST, MOVE_HARDEN},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED,
        .nature = NATURE_MODEST
    },
    [SLATEPORT_TENT_MON_DUSTOX] = {
        .species = SPECIES_DUSTOX,
        .moves = {MOVE_POISON_STING, MOVE_MOONLIGHT, MOVE_PROTECT, MOVE_GUST},
        .itemTableId = BATTLE_FRONTIER_ITEM_ORAN_BERRY,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_MODEST
    },
    [SLATEPORT_TENT_MON_WAILMER_1] = {
        .species = SPECIES_WAILMER,
        .moves = {MOVE_ROLLOUT, MOVE_CURSE, MOVE_GROWL, MOVE_WHIRLPOOL},
        .itemTableId = BATTLE_FRONTIER_ITEM_RAWST_BERRY,
        .evSpread = F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_ADAMANT
    },
    [SLATEPORT_TENT_MON_WAILMER_2] = {
        .species = SPECIES_WAILMER,
        .moves = {MOVE_ROLLOUT, MOVE_GROWL, MOVE_WHIRLPOOL, MOVE_WATER_PULSE},
        .itemTableId = BATTLE_FRONTIER_ITEM_SITRUS_BERRY,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_MODEST
    },
    [SLATEPORT_TENT_MON_MARILL_1] = {
        .species = SPECIES_MARILL,
        .moves = {MOVE_ROLLOUT, MOVE_DEFENSE_CURL, MOVE_TAIL_WHIP, MOVE_BUBBLE_BEAM},
        .itemTableId = BATTLE_FRONTIER_ITEM_WHITE_HERB,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_IMPISH
    },
    [SLATEPORT_TENT_MON_WINGULL_1] = {
        .species = SPECIES_WINGULL,
        .moves = {MOVE_SUPERSONIC, MOVE_GROWL, MOVE_WING_ATTACK, MOVE_STEEL_WING},
        .itemTableId = BATTLE_FRONTIER_ITEM_METAL_COAT,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_NAIVE
    },
    [SLATEPORT_TENT_MON_PELIPPER_1] = {
        .species = SPECIES_PELIPPER,
        .moves = {MOVE_TWISTER, MOVE_WATER_SPORT, MOVE_GROWL, MOVE_WING_ATTACK},
        .itemTableId = BATTLE_FRONTIER_ITEM_DRAGON_FANG,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_DEFENSE,
        .nature = NATURE_MODEST
    },
    [SLATEPORT_TENT_MON_CACNEA_1] = {
        .species = SPECIES_CACNEA,
        .moves = {MOVE_SANDSTORM, MOVE_LEER, MOVE_LEECH_SEED, MOVE_PIN_MISSILE},
        .itemTableId = BATTLE_FRONTIER_ITEM_LAX_INCENSE,
        .evSpread = F_EV_SPREAD_SPEED,
        .nature = NATURE_JOLLY
    },
    [SLATEPORT_TENT_MON_LOMBRE_1] = {
        .species = SPECIES_LOMBRE,
        .moves = {MOVE_ASTONISH, MOVE_WATER_GUN, MOVE_FAKE_OUT, MOVE_ABSORB},
        .itemTableId = BATTLE_FRONTIER_ITEM_MIRACLE_SEED,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_MODEST
    },
    [SLATEPORT_TENT_MON_LOTAD] = {
        .species = SPECIES_LOTAD,
        .moves = {MOVE_SYNTHESIS, MOVE_NATURE_POWER, MOVE_RAIN_DANCE, MOVE_MEGA_DRAIN},
        .itemTableId = BATTLE_FRONTIER_ITEM_MYSTIC_WATER,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_DOCILE
    },
    [SLATEPORT_TENT_MON_SEEDOT] = {
        .species = SPECIES_SEEDOT,
        .moves = {MOVE_SUNNY_DAY, MOVE_SYNTHESIS, MOVE_LEECH_SEED, MOVE_BIDE},
        .itemTableId = BATTLE_FRONTIER_ITEM_SALAC_BERRY,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_TIMID
    },
    [SLATEPORT_TENT_MON_NUZLEAF] = {
        .species = SPECIES_NUZLEAF,
        .moves = {MOVE_FAKE_OUT, MOVE_NATURE_POWER, MOVE_HARDEN, MOVE_ATTRACT},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_LONELY
    },
    [SLATEPORT_TENT_MON_NINJASK_1] = {
        .species = SPECIES_NINJASK,
        .moves = {MOVE_FURY_CUTTER, MOVE_SCREECH, MOVE_SWORDS_DANCE, MOVE_DOUBLE_TEAM},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_QUIRKY
    },
    [SLATEPORT_TENT_MON_NINJASK_2] = {
        .species = SPECIES_NINJASK,
        .moves = {MOVE_FURY_CUTTER, MOVE_DOUBLE_TEAM, MOVE_SCREECH, MOVE_SAND_ATTACK},
        .itemTableId = BATTLE_FRONTIER_ITEM_SILVER_POWDER,
        .evSpread = F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK,
        .nature = NATURE_NAUGHTY
    },
    [SLATEPORT_TENT_MON_GRAVELER] = {
        .species = SPECIES_GRAVELER,
        .moves = {MOVE_MUD_SPORT, MOVE_BLOCK, MOVE_ROCK_TOMB, MOVE_MAGNITUDE},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_BRAVE
    },
    [SLATEPORT_TENT_MON_BALTOY] = {
        .species = SPECIES_BALTOY,
        .moves = {MOVE_SELF_DESTRUCT, MOVE_ANCIENT_POWER, MOVE_PSYBEAM, MOVE_REFLECT},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_ATTACK,
        .nature = NATURE_NAIVE
    },
    [SLATEPORT_TENT_MON_MIGHTYENA_1] = {
        .species = SPECIES_MIGHTYENA,
        .moves = {MOVE_BITE, MOVE_ROAR, MOVE_SWAGGER, MOVE_TACKLE},
        .itemTableId = BATTLE_FRONTIER_ITEM_BLACK_GLASSES,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED | F_EV_SPREAD_HP,
        .nature = NATURE_CALM
    },
    [SLATEPORT_TENT_MON_MIGHTYENA_2] = {
        .species = SPECIES_MIGHTYENA,
        .moves = {MOVE_ODOR_SLEUTH, MOVE_HOWL, MOVE_SAND_ATTACK, MOVE_POISON_FANG},
        .itemTableId = BATTLE_FRONTIER_ITEM_SHELL_BELL,
        .evSpread = F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_LONELY
    },
    [SLATEPORT_TENT_MON_LINOONE] = {
        .species = SPECIES_LINOONE,
        .moves = {MOVE_HEADBUTT, MOVE_TICKLE, MOVE_TAIL_WHIP, MOVE_REST},
        .itemTableId = BATTLE_FRONTIER_ITEM_MENTAL_HERB,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_JOLLY
    },
    [SLATEPORT_TENT_MON_GOLDEEN] = {
        .species = SPECIES_GOLDEEN,
        .moves = {MOVE_WATER_SPORT, MOVE_HORN_ATTACK, MOVE_WATERFALL, MOVE_SUPERSONIC},
        .itemTableId = BATTLE_FRONTIER_ITEM_SCOPE_LENS,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_DEFENSE,
        .nature = NATURE_CALM
    },
    [SLATEPORT_TENT_MON_ELECTRIKE_1] = {
        .species = SPECIES_ELECTRIKE,
        .moves = {MOVE_BITE, MOVE_SPARK, MOVE_ROAR, MOVE_FLASH},
        .itemTableId = BATTLE_FRONTIER_ITEM_MAGNET,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK,
        .nature = NATURE_MODEST
    },
    [SLATEPORT_TENT_MON_VOLTORB] = {
        .species = SPECIES_VOLTORB,
        .moves = {MOVE_SPARK, MOVE_ROLLOUT, MOVE_CHARGE, MOVE_SCREECH},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_SP_ATTACK,
        .nature = NATURE_MILD
    },
    [SLATEPORT_TENT_MON_ARON_1] = {
        .species = SPECIES_ARON,
        .moves = {MOVE_DIG, MOVE_METAL_CLAW, MOVE_IRON_DEFENSE, MOVE_ENDEAVOR},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_NAUGHTY
    },
    [SLATEPORT_TENT_MON_ARON_2] = {
        .species = SPECIES_ARON,
        .moves = {MOVE_MUD_SLAP, MOVE_IRON_TAIL, MOVE_HARDEN, MOVE_ROAR},
        .itemTableId = BATTLE_FRONTIER_ITEM_LEPPA_BERRY,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_MODEST
    },
    [SLATEPORT_TENT_MON_TRAPINCH_1] = {
        .species = SPECIES_TRAPINCH,
        .moves = {MOVE_BODY_SLAM, MOVE_FOCUS_ENERGY, MOVE_SAND_TOMB, MOVE_SAND_ATTACK},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_BRAVE
    },
    [SLATEPORT_TENT_MON_CACNEA_2] = {
        .species = SPECIES_CACNEA,
        .moves = {MOVE_INGRAIN, MOVE_SANDSTORM, MOVE_POISON_STING, MOVE_DESTINY_BOND},
        .itemTableId = BATTLE_FRONTIER_ITEM_BRIGHT_POWDER,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_HP,
        .nature = NATURE_TIMID
    },
    [SLATEPORT_TENT_MON_TAILLOW] = {
        .species = SPECIES_TAILLOW,
        .moves = {MOVE_GROWL, MOVE_AERIAL_ACE, MOVE_AGILITY, MOVE_ENDEAVOR},
        .itemTableId = BATTLE_FRONTIER_ITEM_SHARP_BEAK,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_ADAMANT
    },
    [SLATEPORT_TENT_MON_SWELLOW] = {
        .species = SPECIES_SWELLOW,
        .moves = {MOVE_SUPERSONIC, MOVE_GROWL, MOVE_FOCUS_ENERGY, MOVE_PECK},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_IMPISH
    },
    [SLATEPORT_TENT_MON_GOLBAT_1] = {
        .species = SPECIES_GOLBAT,
        .moves = {MOVE_ASTONISH, MOVE_GUST, MOVE_MEAN_LOOK, MOVE_CONFUSE_RAY},
        .itemTableId = BATTLE_FRONTIER_ITEM_SPELL_TAG,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_SPEED | F_EV_SPREAD_DEFENSE,
        .nature = NATURE_TIMID
    },
    [SLATEPORT_TENT_MON_LOUDRED] = {
        .species = SPECIES_LOUDRED,
        .moves = {MOVE_ASTONISH, MOVE_SCREECH, MOVE_UPROAR, MOVE_SUPERSONIC},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_ADAMANT
    },
    [SLATEPORT_TENT_MON_SPINDA] = {
        .species = SPECIES_SPINDA,
        .moves = {MOVE_DIZZY_PUNCH, MOVE_FAINT_ATTACK, MOVE_HYPNOSIS, MOVE_REST},
        .itemTableId = BATTLE_FRONTIER_ITEM_CHESTO_BERRY,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK,
        .nature = NATURE_ADAMANT
    },
    [SLATEPORT_TENT_MON_MAGNEMITE] = {
        .species = SPECIES_MAGNEMITE,
        .moves = {MOVE_METAL_SOUND, MOVE_SUPERSONIC, MOVE_THUNDER_WAVE, MOVE_SPARK},
        .itemTableId = BATTLE_FRONTIER_ITEM_QUICK_CLAW,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED,
        .nature = NATURE_SERIOUS
    },
    [SLATEPORT_TENT_MON_WHISMUR] = {
        .species = SPECIES_WHISMUR,
        .moves = {MOVE_REST, MOVE_SLEEP_TALK, MOVE_HOWL, MOVE_BODY_SLAM},
        .itemTableId = BATTLE_FRONTIER_ITEM_SILK_SCARF,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_ADAMANT
    },
    [SLATEPORT_TENT_MON_MAKUHITA] = {
        .species = SPECIES_MAKUHITA,
        .moves = {MOVE_SAND_ATTACK, MOVE_KNOCK_OFF, MOVE_ARM_THRUST, MOVE_BELLY_DRUM},
        .itemTableId = BATTLE_FRONTIER_ITEM_FOCUS_BAND,
        .evSpread = F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_ADAMANT
    },
    [SLATEPORT_TENT_MON_NUMEL_1] = {
        .species = SPECIES_NUMEL,
        .moves = {MOVE_EMBER, MOVE_TAKE_DOWN, MOVE_GROWL, MOVE_FOCUS_ENERGY},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_ATTACK,
        .nature = NATURE_MODEST
    },
    [SLATEPORT_TENT_MON_BARBOACH] = {
        .species = SPECIES_BARBOACH,
        .moves = {MOVE_MAGNITUDE, MOVE_MUD_SPORT, MOVE_WATER_SPORT, MOVE_WATER_GUN},
        .itemTableId = BATTLE_FRONTIER_ITEM_SEA_INCENSE,
        .evSpread = F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_JOLLY
    },
    [SLATEPORT_TENT_MON_TENTACOOL] = {
        .species = SPECIES_TENTACOOL,
        .moves = {MOVE_SCREECH, MOVE_BUBBLE_BEAM, MOVE_ACID, MOVE_BARRIER},
        .itemTableId = BATTLE_FRONTIER_ITEM_POISON_BARB,
        .evSpread = F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_ADAMANT
    },
    [SLATEPORT_TENT_MON_VIGOROTH] = {
        .species = SPECIES_VIGOROTH,
        .moves = {MOVE_FOCUS_ENERGY, MOVE_FURY_SWIPES, MOVE_ENDURE, MOVE_YAWN},
        .itemTableId = BATTLE_FRONTIER_ITEM_AGUAV_BERRY,
        .evSpread = F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_ADAMANT
    },
    [SLATEPORT_TENT_MON_MAGIKARP] = {
        .species = SPECIES_MAGIKARP,
        .moves = {MOVE_TACKLE, MOVE_FLAIL, MOVE_SPLASH, MOVE_NONE},
        .itemTableId = BATTLE_FRONTIER_ITEM_DRAGON_SCALE,
        .evSpread = F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_ADAMANT
    },
    [SLATEPORT_TENT_MON_SEVIPER_1] = {
        .species = SPECIES_SEVIPER,
        .moves = {MOVE_LICK, MOVE_POISON_FANG, MOVE_GLARE, MOVE_WRAP},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_ADAMANT
    },
    [SLATEPORT_TENT_MON_SOLROCK] = {
        .species = SPECIES_SOLROCK,
        .moves = {MOVE_ROCK_THROW, MOVE_HARDEN, MOVE_PSYWAVE, MOVE_TACKLE},
        .itemTableId = BATTLE_FRONTIER_ITEM_HARD_STONE,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK,
        .nature = NATURE_ADAMANT
    },
    [SLATEPORT_TENT_MON_KECLEON_1] = {
        .species = SPECIES_KECLEON,
        .moves = {MOVE_PSYBEAM, MOVE_SUBSTITUTE, MOVE_THIEF, MOVE_TAIL_WHIP},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED | F_EV_SPREAD_HP,
        .nature = NATURE_MODEST
    },
    [SLATEPORT_TENT_MON_KECLEON_2] = {
        .species = SPECIES_KECLEON,
        .moves = {MOVE_FAINT_ATTACK, MOVE_ASTONISH, MOVE_LICK, MOVE_SCREECH},
        .itemTableId = BATTLE_FRONTIER_ITEM_IAPAPA_BERRY,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_CALM
    },
    [SLATEPORT_TENT_MON_SHROOMISH_1] = {
        .species = SPECIES_SHROOMISH,
        .moves = {MOVE_STUN_SPORE, MOVE_TACKLE, MOVE_LEECH_SEED, MOVE_MEGA_DRAIN},
        .itemTableId = BATTLE_FRONTIER_ITEM_PERSIM_BERRY,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED,
        .nature = NATURE_MODEST
    },
    [SLATEPORT_TENT_MON_SHROOMISH_2] = {
        .species = SPECIES_SHROOMISH,
        .moves = {MOVE_ABSORB, MOVE_STUN_SPORE, MOVE_SPORE, MOVE_LEECH_SEED},
        .itemTableId = BATTLE_FRONTIER_ITEM_FIGY_BERRY,
        .evSpread = F_EV_SPREAD_ATTACK,
        .nature = NATURE_BRAVE
    },
    [SLATEPORT_TENT_MON_LOMBRE_2] = {
        .species = SPECIES_LOMBRE,
        .moves = {MOVE_NATURE_POWER, MOVE_ASTONISH, MOVE_GROWL, MOVE_ABSORB},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_LONELY
    },
    [SLATEPORT_TENT_MON_NUMEL_2] = {
        .species = SPECIES_NUMEL,
        .moves = {MOVE_EMBER, MOVE_GROWL, MOVE_EARTHQUAKE, MOVE_SUNNY_DAY},
        .itemTableId = BATTLE_FRONTIER_ITEM_CHARCOAL,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_DEFENSE,
        .nature = NATURE_MODEST
    },
    [SLATEPORT_TENT_MON_TRAPINCH_2] = {
        .species = SPECIES_TRAPINCH,
        .moves = {MOVE_FAINT_ATTACK, MOVE_DIG, MOVE_BITE, MOVE_QUICK_ATTACK},
        .itemTableId = BATTLE_FRONTIER_ITEM_ASPEAR_BERRY,
        .evSpread = F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_BRAVE
    },
    [SLATEPORT_TENT_MON_PELIPPER_2] = {
        .species = SPECIES_PELIPPER,
        .moves = {MOVE_WING_ATTACK, MOVE_SUPERSONIC, MOVE_MIST, MOVE_AGILITY},
        .itemTableId = BATTLE_FRONTIER_ITEM_WIKI_BERRY,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_SPEED | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_ADAMANT
    },
    [SLATEPORT_TENT_MON_WINGULL_2] = {
        .species = SPECIES_WINGULL,
        .moves = {MOVE_WATER_GUN, MOVE_SUPERSONIC, MOVE_GROWL, MOVE_ICY_WIND},
        .itemTableId = BATTLE_FRONTIER_ITEM_NEVER_MELT_ICE,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_ADAMANT
    },
    [SLATEPORT_TENT_MON_MARILL_2] = {
        .species = SPECIES_MARILL,
        .moves = {MOVE_DOUBLE_EDGE, MOVE_RAIN_DANCE, MOVE_TAIL_WHIP, MOVE_WATER_GUN},
        .itemTableId = BATTLE_FRONTIER_ITEM_GANLON_BERRY,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_MODEST
    },
    [SLATEPORT_TENT_MON_SKITTY] = {
        .species = SPECIES_SKITTY,
        .moves = {MOVE_ASSIST, MOVE_ATTRACT, MOVE_SING, MOVE_CHARM},
        .itemTableId = BATTLE_FRONTIER_ITEM_PETAYA_BERRY,
        .evSpread = F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_CAREFUL
    },
    [SLATEPORT_TENT_MON_SEVIPER_2] = {
        .species = SPECIES_SEVIPER,
        .moves = {MOVE_SWAGGER, MOVE_WRAP, MOVE_POISON_TAIL, MOVE_HAZE},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_DEFENSE,
        .nature = NATURE_BRAVE
    },
    [SLATEPORT_TENT_MON_GOLBAT_2] = {
        .species = SPECIES_GOLBAT,
        .moves = {MOVE_BITE, MOVE_TORMENT, MOVE_SCREECH, MOVE_POISON_FANG},
        .itemTableId = BATTLE_FRONTIER_ITEM_LEFTOVERS,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_HP,
        .nature = NATURE_HARDY
    },
    [SLATEPORT_TENT_MON_RALTS] = {
        .species = SPECIES_RALTS,
        .moves = {MOVE_HYPNOSIS, MOVE_IMPRISON, MOVE_PSYCHIC, MOVE_DREAM_EATER},
        .itemTableId = BATTLE_FRONTIER_ITEM_MAGO_BERRY,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED,
        .nature = NATURE_TIMID
    },
    [SLATEPORT_TENT_MON_SANDSHREW] = {
        .species = SPECIES_SANDSHREW,
        .moves = {MOVE_SLASH, MOVE_SAND_ATTACK, MOVE_SAND_TOMB, MOVE_DEFENSE_CURL},
        .itemTableId = BATTLE_FRONTIER_ITEM_SOFT_SAND,
        .evSpread = 0,
        .nature = NATURE_HARDY
    },
    [SLATEPORT_TENT_MON_SWALOT] = {
        .species = SPECIES_SWALOT,
        .moves = {MOVE_YAWN, MOVE_SLUDGE, MOVE_ENCORE, MOVE_POUND},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK,
        .nature = NATURE_IMPISH
    },
    [SLATEPORT_TENT_MON_VOLBEAT] = {
        .species = SPECIES_VOLBEAT,
        .moves = {MOVE_TACKLE, MOVE_CONFUSE_RAY, MOVE_QUICK_ATTACK, MOVE_DOUBLE_TEAM},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_ATTACK,
        .nature = NATURE_HARDY
    },
    [SLATEPORT_TENT_MON_ILLUMISE] = {
        .species = SPECIES_ILLUMISE,
        .moves = {MOVE_CHARM, MOVE_TACKLE, MOVE_ENCORE, MOVE_MOONLIGHT},
        .itemTableId = BATTLE_FRONTIER_ITEM_CHERI_BERRY,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_ADAMANT
    },
    [SLATEPORT_TENT_MON_KADABRA] = {
        .species = SPECIES_KADABRA,
        .moves = {MOVE_DISABLE, MOVE_CONFUSION, MOVE_REFLECT, MOVE_RECOVER},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED,
        .nature = NATURE_QUIRKY
    },
    [SLATEPORT_TENT_MON_KIRLIA] = {
        .species = SPECIES_KIRLIA,
        .moves = {MOVE_CALM_MIND, MOVE_CONFUSION, MOVE_DOUBLE_TEAM, MOVE_GROWL},
        .itemTableId = BATTLE_FRONTIER_ITEM_TWISTED_SPOON,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_CAREFUL
    },
    [SLATEPORT_TENT_MON_BRELOOM] = {
        .species = SPECIES_BRELOOM,
        .moves = {MOVE_ABSORB, MOVE_TACKLE, MOVE_STUN_SPORE, MOVE_MEGA_DRAIN},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_NAIVE
    },
    [SLATEPORT_TENT_MON_PLUSLE_1] = {
        .species = SPECIES_PLUSLE,
        .moves = {MOVE_SPARK, MOVE_ENCORE, MOVE_THUNDER_WAVE, MOVE_GROWL},
        .itemTableId = BATTLE_FRONTIER_ITEM_LIECHI_BERRY,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_LONELY
    },
    [SLATEPORT_TENT_MON_PLUSLE_2] = {
        .species = SPECIES_PLUSLE,
        .moves = {MOVE_SPARK, MOVE_FAKE_TEARS, MOVE_SUBSTITUTE, MOVE_QUICK_ATTACK},
        .itemTableId = BATTLE_FRONTIER_ITEM_PECHA_BERRY,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_MILD
    },
    [SLATEPORT_TENT_MON_ELECTRIKE_2] = {
        .species = SPECIES_ELECTRIKE,
        .moves = {MOVE_SPARK, MOVE_CHARGE, MOVE_ROAR, MOVE_THUNDER_WAVE},
        .itemTableId = BATTLE_FRONTIER_ITEM_APICOT_BERRY,
        .evSpread = F_EV_SPREAD_SPEED,
        .nature = NATURE_TIMID
    },
    [SLATEPORT_TENT_MON_SWABLU] = {
        .species = SPECIES_SWABLU,
        .moves = {MOVE_SING, MOVE_PECK, MOVE_STEEL_WING, MOVE_SAFEGUARD},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_JOLLY
    },
    [SLATEPORT_TENT_MON_MACHOP] = {
        .species = SPECIES_MACHOP,
        .moves = {MOVE_FOCUS_ENERGY, MOVE_VITAL_THROW, MOVE_SEISMIC_TOSS, MOVE_FORESIGHT},
        .itemTableId = BATTLE_FRONTIER_ITEM_BLACK_BELT,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_ADAMANT
    },
    [SLATEPORT_TENT_MON_MACHOKE] = {
        .species = SPECIES_MACHOKE,
        .moves = {MOVE_FOCUS_ENERGY, MOVE_LEER, MOVE_KARATE_CHOP, MOVE_FORESIGHT},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_MODEST
    }
};

// Verdanturf Battle Tent.
const u16 gVerdanturfBattleTentTrainerMons_Brenna[] =
{
    VERDANTURF_TENT_MON_SHROOMISH,
    VERDANTURF_TENT_MON_SWALOT,
    VERDANTURF_TENT_MON_BALTOY,
    VERDANTURF_TENT_MON_LOTAD,
    VERDANTURF_TENT_MON_NUZLEAF,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Dilan[] =
{
    VERDANTURF_TENT_MON_GRAVELER,
    VERDANTURF_TENT_MON_TRAPINCH,
    VERDANTURF_TENT_MON_BALTOY,
    VERDANTURF_TENT_MON_SOLROCK,
    VERDANTURF_TENT_MON_MACHOKE,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Eliana[] =
{
    VERDANTURF_TENT_MON_MAGIKARP,
    VERDANTURF_TENT_MON_BARBOACH,
    VERDANTURF_TENT_MON_GOLDEEN_1,
    VERDANTURF_TENT_MON_LOTAD,
    VERDANTURF_TENT_MON_WAILMER,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Markus[] =
{
    VERDANTURF_TENT_MON_MAGIKARP,
    VERDANTURF_TENT_MON_BARBOACH,
    VERDANTURF_TENT_MON_LOTAD,
    VERDANTURF_TENT_MON_GOLDEEN_2,
    VERDANTURF_TENT_MON_TENTACOOL,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Caitlyn[] =
{
    VERDANTURF_TENT_MON_POOCHYENA,
    VERDANTURF_TENT_MON_KECLEON,
    VERDANTURF_TENT_MON_ELECTRIKE,
    VERDANTURF_TENT_MON_MIGHTYENA,
    VERDANTURF_TENT_MON_SKARMORY,
    VERDANTURF_TENT_MON_CACNEA,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Desiree[] =
{
    VERDANTURF_TENT_MON_WINGULL,
    VERDANTURF_TENT_MON_KECLEON,
    VERDANTURF_TENT_MON_SEVIPER,
    VERDANTURF_TENT_MON_SKARMORY,
    VERDANTURF_TENT_MON_KADABRA,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Ronald[] =
{
    VERDANTURF_TENT_MON_ZIGZAGOON,
    VERDANTURF_TENT_MON_LINOONE,
    VERDANTURF_TENT_MON_SWELLOW,
    VERDANTURF_TENT_MON_ELECTRIKE,
    VERDANTURF_TENT_MON_VOLTORB,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Ashten[] =
{
    VERDANTURF_TENT_MON_ARON_1,
    VERDANTURF_TENT_MON_KECLEON,
    VERDANTURF_TENT_MON_ARON_2,
    VERDANTURF_TENT_MON_TRAPINCH,
    VERDANTURF_TENT_MON_WHISMUR,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Gerard[] =
{
    VERDANTURF_TENT_MON_MARILL,
    VERDANTURF_TENT_MON_BARBOACH,
    VERDANTURF_TENT_MON_PELIPPER,
    VERDANTURF_TENT_MON_MAGIKARP,
    VERDANTURF_TENT_MON_WAILMER,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Bradly[] =
{
    VERDANTURF_TENT_MON_NUZLEAF,
    VERDANTURF_TENT_MON_TAILLOW,
    VERDANTURF_TENT_MON_POOCHYENA,
    VERDANTURF_TENT_MON_DUSTOX,
    VERDANTURF_TENT_MON_GOLDEEN_1,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Dennis[] =
{
    VERDANTURF_TENT_MON_NINJASK,
    VERDANTURF_TENT_MON_TRAPINCH,
    VERDANTURF_TENT_MON_DUSTOX,
    VERDANTURF_TENT_MON_TENTACOOL,
    VERDANTURF_TENT_MON_ARON_2,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Prestin[] =
{
    VERDANTURF_TENT_MON_KADABRA,
    VERDANTURF_TENT_MON_MIGHTYENA,
    VERDANTURF_TENT_MON_SKARMORY,
    VERDANTURF_TENT_MON_ELECTRIKE,
    VERDANTURF_TENT_MON_CACNEA,
    VERDANTURF_TENT_MON_WHISMUR,
    VERDANTURF_TENT_MON_ILLUMISE,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Ernesto[] =
{
    VERDANTURF_TENT_MON_MAGNEMITE,
    VERDANTURF_TENT_MON_VOLTORB,
    VERDANTURF_TENT_MON_ELECTRIKE,
    VERDANTURF_TENT_MON_LOUDRED,
    VERDANTURF_TENT_MON_PELIPPER,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Nala[] =
{
    VERDANTURF_TENT_MON_ZIGZAGOON,
    VERDANTURF_TENT_MON_SHROOMISH,
    VERDANTURF_TENT_MON_WINGULL,
    VERDANTURF_TENT_MON_SWALOT,
    VERDANTURF_TENT_MON_GOLDEEN_1,
    VERDANTURF_TENT_MON_WAILMER,
    VERDANTURF_TENT_MON_PELIPPER,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Darnell[] =
{
    VERDANTURF_TENT_MON_POOCHYENA,
    VERDANTURF_TENT_MON_SOLROCK,
    VERDANTURF_TENT_MON_LOUDRED,
    VERDANTURF_TENT_MON_TRAPINCH,
    VERDANTURF_TENT_MON_VIGOROTH,
    VERDANTURF_TENT_MON_WHISMUR,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Ashlyn[] =
{
    VERDANTURF_TENT_MON_SOLROCK,
    VERDANTURF_TENT_MON_MARILL,
    VERDANTURF_TENT_MON_VOLTORB,
    VERDANTURF_TENT_MON_GRAVELER,
    VERDANTURF_TENT_MON_GOLDEEN_1,
    VERDANTURF_TENT_MON_MAGIKARP,
    VERDANTURF_TENT_MON_CACNEA,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Addison[] =
{
    VERDANTURF_TENT_MON_POOCHYENA,
    VERDANTURF_TENT_MON_ZIGZAGOON,
    VERDANTURF_TENT_MON_SWABLU,
    VERDANTURF_TENT_MON_KADABRA,
    VERDANTURF_TENT_MON_MAGIKARP,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Justine[] =
{
    VERDANTURF_TENT_MON_POOCHYENA,
    VERDANTURF_TENT_MON_ZIGZAGOON,
    VERDANTURF_TENT_MON_SWABLU,
    VERDANTURF_TENT_MON_MARILL,
    VERDANTURF_TENT_MON_LOTAD,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Tyson[] =
{
    VERDANTURF_TENT_MON_MACHOP,
    VERDANTURF_TENT_MON_MAKUHITA,
    VERDANTURF_TENT_MON_SKARMORY,
    VERDANTURF_TENT_MON_GRAVELER,
    VERDANTURF_TENT_MON_SWABLU,
    VERDANTURF_TENT_MON_VIGOROTH,
    VERDANTURF_TENT_MON_WHISMUR,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Laila[] =
{
    VERDANTURF_TENT_MON_MACHOP,
    VERDANTURF_TENT_MON_MAKUHITA,
    VERDANTURF_TENT_MON_NUMEL_2,
    VERDANTURF_TENT_MON_GOLDEEN_2,
    VERDANTURF_TENT_MON_ILLUMISE,
    VERDANTURF_TENT_MON_WHISMUR,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Waren[] =
{
    VERDANTURF_TENT_MON_POOCHYENA,
    VERDANTURF_TENT_MON_ARON_1,
    VERDANTURF_TENT_MON_NUMEL_1,
    VERDANTURF_TENT_MON_SWALOT,
    VERDANTURF_TENT_MON_SWELLOW,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Tobias[] =
{
    VERDANTURF_TENT_MON_MAGIKARP,
    VERDANTURF_TENT_MON_BARBOACH,
    VERDANTURF_TENT_MON_GOLDEEN_2,
    VERDANTURF_TENT_MON_TENTACOOL,
    VERDANTURF_TENT_MON_WAILMER,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Josiah[] =
{
    VERDANTURF_TENT_MON_WINGULL,
    VERDANTURF_TENT_MON_SWABLU,
    VERDANTURF_TENT_MON_SWELLOW,
    VERDANTURF_TENT_MON_PELIPPER,
    VERDANTURF_TENT_MON_TAILLOW,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Dion[] =
{
    VERDANTURF_TENT_MON_NINJASK,
    VERDANTURF_TENT_MON_DUSTOX,
    VERDANTURF_TENT_MON_SWALOT,
    VERDANTURF_TENT_MON_VIGOROTH,
    VERDANTURF_TENT_MON_SEVIPER,
    VERDANTURF_TENT_MON_TENTACOOL,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Kenzie[] =
{
    VERDANTURF_TENT_MON_LOTAD,
    VERDANTURF_TENT_MON_NUMEL_1,
    VERDANTURF_TENT_MON_SWABLU,
    VERDANTURF_TENT_MON_NUZLEAF,
    VERDANTURF_TENT_MON_ELECTRIKE,
    VERDANTURF_TENT_MON_ARON_2,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Lillian[] =
{
    VERDANTURF_TENT_MON_GOLDEEN_2,
    VERDANTURF_TENT_MON_PELIPPER,
    VERDANTURF_TENT_MON_MARILL,
    VERDANTURF_TENT_MON_TENTACOOL,
    VERDANTURF_TENT_MON_MACHOP,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Lesley[] =
{
    VERDANTURF_TENT_MON_NUZLEAF,
    VERDANTURF_TENT_MON_POOCHYENA,
    VERDANTURF_TENT_MON_LOTAD,
    VERDANTURF_TENT_MON_BALTOY,
    VERDANTURF_TENT_MON_ELECTRIKE,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Marquis[] =
{
    VERDANTURF_TENT_MON_GOLDEEN_2,
    VERDANTURF_TENT_MON_PELIPPER,
    VERDANTURF_TENT_MON_MACHOP,
    VERDANTURF_TENT_MON_MAKUHITA,
    VERDANTURF_TENT_MON_BARBOACH,
    VERDANTURF_TENT_MON_MACHOKE,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Freddy[] =
{
    VERDANTURF_TENT_MON_LOTAD,
    VERDANTURF_TENT_MON_SEVIPER,
    VERDANTURF_TENT_MON_NUZLEAF,
    VERDANTURF_TENT_MON_SOLROCK,
    VERDANTURF_TENT_MON_ILLUMISE,
    -1
};

const u16 gVerdanturfBattleTentTrainerMons_Cecilia[] =
{
    VERDANTURF_TENT_MON_SWELLOW,
    VERDANTURF_TENT_MON_NUZLEAF,
    VERDANTURF_TENT_MON_ARON_2,
    VERDANTURF_TENT_MON_MIGHTYENA,
    VERDANTURF_TENT_MON_KADABRA,
    -1
};

const struct BattleFrontierTrainer gVerdanturfBattleTentTrainers[NUM_BATTLE_TENT_TRAINERS] =
{
    [VERDANTURF_TENT_TRAINER_BRENNA] = {
        .facilityClass = FACILITY_CLASS_AROMA_LADY,
        .trainerName = __("ミノ$$$$$$"),
        .speechBefore = { EC_WORD(9, 23), EC_WORD(9, 23), EC_WORD(6, 1), EC_WORD(14, 37), EC_WORD(18, 313), EC_WORD(7, 36) },
        .speechWin = { EC_WORD(6, 38), EC_WORD(6, 7), EC_EMPTY_WORD, EC_WORD(19, 287), EC_WORD(15, 17), EC_WORD(8, 68) },
        .speechLose = { EC_WORD(10, 54), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(15, 37), EC_WORD(5, 69), EC_WORD(7, 22) },
        .monSet = gVerdanturfBattleTentTrainerMons_Brenna,
    },
    [VERDANTURF_TENT_TRAINER_DILAN] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = __("コウゲン$$$$"),
        .speechBefore = { EC_WORD(15, 0), EC_WORD(6, 7), EC_EMPTY_WORD, EC_WORD(15, 35), EC_WORD(9, 36), EC_WORD(8, 17) },
        .speechWin = { EC_WORD(10, 24), EC_WORD(10, 47), EC_WORD(4, 26), EC_WORD(16, 35), EC_WORD(7, 36), EC_WORD(10, 47) },
        .speechLose = { EC_WORD(9, 60), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(9, 7), EC_WORD(15, 17), EC_WORD(6, 1) },
        .monSet = gVerdanturfBattleTentTrainerMons_Dilan,
    },
    [VERDANTURF_TENT_TRAINER_ELIANA] = {
        .facilityClass = FACILITY_CLASS_TUBER_F,
        .trainerName = __("ミミ$$$$$$"),
        .speechBefore = { EC_WORD(14, 44), EC_WORD(13, 52), EC_WORD(6, 1), EC_WORD(2, 74), EC_WORD(19, 57), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(9, 54), EC_WORD(4, 26), EC_WORD(6, 7), EC_WORD(12, 3), EC_WORD(6, 7), EC_EMPTY_WORD },
        .speechLose = { EC_WORD(14, 37), EC_WORD(2, 81), EC_WORD(6, 1), EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD },
        .monSet = gVerdanturfBattleTentTrainerMons_Eliana,
    },
    [VERDANTURF_TENT_TRAINER_MARKUS] = {
        .facilityClass = FACILITY_CLASS_TUBER_M,
        .trainerName = __("ヒコ$$$$$$"),
        .speechBefore = { EC_WORD(2, 18), EC_WORD(5, 55), EC_WORD(8, 19), EC_WORD(3, 47), EC_WORD(18, 120), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(9, 6), EC_WORD(19, 153), EC_WORD(6, 1), EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD },
        .speechLose = { EC_WORD(3, 46), EC_WORD(8, 16), EC_WORD(8, 62), EC_WORD(18, 120), EC_WORD(6, 1), EC_EMPTY_WORD },
        .monSet = gVerdanturfBattleTentTrainerMons_Markus,
    },
    [VERDANTURF_TENT_TRAINER_CAITLYN] = {
        .facilityClass = FACILITY_CLASS_LADY,
        .trainerName = __("ツツミ$$$$$"),
        .speechBefore = { EC_WORD(13, 0), EC_WORD(14, 39), EC_WORD(9, 36), EC_WORD(13, 49), EC_WORD(9, 54), EC_WORD(4, 26) },
        .speechWin = { EC_WORD(7, 57), EC_WORD(1, 14), EC_WORD(3, 40), EC_WORD(10, 28), EC_WORD(4, 28), EC_WORD(6, 7) },
        .speechLose = { EC_WORD(3, 46), EC_WORD(7, 31), EC_WORD(9, 42), EC_WORD(1, 14), EC_WORD(3, 40), EC_WORD(6, 1) },
        .monSet = gVerdanturfBattleTentTrainerMons_Caitlyn,
    },
    [VERDANTURF_TENT_TRAINER_DESIREE] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = __("キラリ$$$$$"),
        .speechBefore = { EC_WORD(5, 1), EC_WORD(8, 52), EC_WORD(2, 99), EC_WORD(5, 62), EC_WORD(20, 29), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(6, 51), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(5, 2), EC_WORD(9, 41), EC_WORD(6, 1) },
        .speechLose = { EC_WORD(2, 100), EC_WORD(10, 4), EC_WORD(8, 53), EC_WORD(2, 21), EC_WORD(4, 26), EC_WORD(6, 7) },
        .monSet = gVerdanturfBattleTentTrainerMons_Desiree,
    },
    [VERDANTURF_TENT_TRAINER_RONALD] = {
        .facilityClass = FACILITY_CLASS_RICH_BOY,
        .trainerName = __("カズオ$$$$$"),
        .speechBefore = { EC_WORD(9, 15), EC_WORD(8, 50), EC_WORD(6, 7), EC_WORD(5, 55), EC_WORD(3, 44), EC_WORD(8, 18) },
        .speechWin = { EC_WORD(3, 45), EC_WORD(6, 2), EC_EMPTY_WORD, EC_WORD(16, 13), EC_WORD(8, 20), EC_WORD(8, 50) },
        .speechLose = { EC_WORD(19, 226), EC_WORD(8, 17), EC_WORD(6, 1), EC_WORD(5, 44), EC_WORD(6, 7), EC_WORD(6, 1) },
        .monSet = gVerdanturfBattleTentTrainerMons_Ronald,
    },
    [VERDANTURF_TENT_TRAINER_ASHTEN] = {
        .facilityClass = FACILITY_CLASS_POKEMANIAC,
        .trainerName = __("リキヤ$$$$$"),
        .speechBefore = { EC_WORD(3, 40), EC_WORD(3, 40), EC_WORD(6, 1), EC_WORD(16, 35), EC_WORD(16, 35), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(10, 36), EC_WORD(3, 18), EC_WORD(10, 48), EC_WORD(9, 36), EC_WORD(6, 4), EC_WORD(6, 4) },
        .speechLose = { EC_WORD(9, 63), EC_WORD(7, 42), EC_WORD(6, 1), EC_WORD(4, 38), EC_WORD(6, 1), EC_EMPTY_WORD },
        .monSet = gVerdanturfBattleTentTrainerMons_Ashten,
    },
    [VERDANTURF_TENT_TRAINER_GERARD] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_M,
        .trainerName = __("タツミ$$$$$"),
        .speechBefore = { EC_WORD(5, 44), EC_WORD(5, 58), EC_WORD(19, 298), EC_WORD(11, 67), EC_WORD(8, 7), EC_WORD(8, 63) },
        .speechWin = { EC_WORD(18, 283), EC_WORD(8, 20), EC_WORD(6, 4), EC_WORD(9, 39), EC_WORD(8, 2), EC_WORD(5, 20) },
        .speechLose = { EC_WORD(10, 30), EC_WORD(7, 23), EC_WORD(6, 2), EC_WORD(11, 73), EC_WORD(10, 47), EC_WORD(6, 1) },
        .monSet = gVerdanturfBattleTentTrainerMons_Gerard,
    },
    [VERDANTURF_TENT_TRAINER_BRADLY] = {
        .facilityClass = FACILITY_CLASS_CAMPER,
        .trainerName = __("ヒデヤ$$$$$"),
        .speechBefore = { EC_WORD(9, 26), EC_WORD(7, 10), EC_WORD(10, 55), EC_WORD(13, 52), EC_WORD(11, 10), EC_WORD(6, 4) },
        .speechWin = { EC_WORD(14, 37), EC_WORD(10, 55), EC_WORD(18, 110), EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD },
        .speechLose = { EC_WORD(15, 0), EC_WORD(6, 4), EC_EMPTY_WORD, EC_WORD(4, 35), EC_WORD(6, 4), EC_EMPTY_WORD },
        .monSet = gVerdanturfBattleTentTrainerMons_Bradly,
    },
    [VERDANTURF_TENT_TRAINER_DENNIS] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = __("ジャニー$$$$"),
        .speechBefore = { EC_WORD(5, 3), EC_WORD(4, 26), EC_WORD(6, 4), EC_WORD(7, 44), EC_WORD(3, 32), EC_WORD(6, 3) },
        .speechWin = { EC_WORD(6, 62), EC_WORD(6, 62), EC_WORD(6, 62), EC_WORD(6, 62), EC_WORD(6, 62), EC_WORD(6, 1) },
        .speechLose = { EC_WORD(9, 50), EC_WORD(8, 37), EC_WORD(6, 1), EC_WORD(5, 68), EC_WORD(16, 24), EC_WORD(6, 1) },
        .monSet = gVerdanturfBattleTentTrainerMons_Dennis,
    },
    [VERDANTURF_TENT_TRAINER_PRESTIN] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = __("デビット$$$$"),
        .speechBefore = { EC_WORD(18, 171), EC_WORD(8, 17), EC_WORD(6, 1), EC_WORD(7, 45), EC_WORD(18, 171), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(9, 65), EC_WORD(8, 17), EC_WORD(8, 62), EC_WORD(11, 73), EC_WORD(8, 62), EC_EMPTY_WORD },
        .speechLose = { EC_WORD(13, 50), EC_WORD(7, 40), EC_EMPTY_WORD, EC_WORD(10, 47), EC_WORD(6, 4), EC_EMPTY_WORD },
        .monSet = gVerdanturfBattleTentTrainerMons_Prestin,
    },
    [VERDANTURF_TENT_TRAINER_ERNESTO] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = __("フッキー$$$$"),
        .speechBefore = { EC_WORD(14, 8), EC_WORD(8, 45), EC_EMPTY_WORD, EC_WORD(12, 33), EC_WORD(6, 38), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(16, 30), EC_WORD(13, 8), EC_WORD(8, 17), EC_WORD(14, 37), EC_WORD(13, 8), EC_WORD(8, 17) },
        .speechLose = { EC_WORD(9, 61), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(13, 8), EC_WORD(9, 19), EC_WORD(6, 4) },
        .monSet = gVerdanturfBattleTentTrainerMons_Ernesto,
    },
    [VERDANTURF_TENT_TRAINER_NALA] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_F,
        .trainerName = __("ヨシキ$$$$$"),
        .speechBefore = { EC_WORD(12, 44), EC_WORD(13, 3), EC_WORD(13, 17), EC_WORD(8, 59), EC_WORD(6, 7), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(12, 42), EC_WORD(6, 38), EC_EMPTY_WORD, EC_WORD(9, 22), EC_WORD(8, 17), EC_WORD(7, 8) },
        .speechLose = { EC_WORD(9, 33), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(9, 11), EC_WORD(6, 0), EC_EMPTY_WORD },
        .monSet = gVerdanturfBattleTentTrainerMons_Nala,
    },
    [VERDANTURF_TENT_TRAINER_DARNELL] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = __("ゾキロフ$$$$"),
        .speechBefore = { EC_WORD(11, 22), EC_WORD(11, 2), EC_WORD(8, 62), EC_WORD(16, 35), EC_WORD(9, 29), EC_WORD(8, 50) },
        .speechWin = { EC_WORD(19, 218), EC_WORD(8, 2), EC_WORD(6, 3), EC_WORD(7, 57), EC_WORD(10, 39), EC_WORD(8, 21) },
        .speechLose = { EC_WORD(6, 54), EC_WORD(6, 4), EC_EMPTY_WORD, EC_WORD(10, 34), EC_WORD(8, 17), EC_WORD(6, 1) },
        .monSet = gVerdanturfBattleTentTrainerMons_Darnell,
    },
    [VERDANTURF_TENT_TRAINER_ASHLYN] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = __("モーリー$$$$"),
        .speechBefore = { EC_WORD(5, 70), EC_WORD(2, 51), EC_WORD(6, 3), EC_WORD(6, 51), EC_WORD(10, 54), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(16, 30), EC_WORD(11, 73), EC_WORD(10, 47), EC_WORD(19, 4), EC_WORD(8, 18), EC_WORD(6, 1) },
        .speechLose = { EC_WORD(7, 2), EC_WORD(6, 1), EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD },
        .monSet = gVerdanturfBattleTentTrainerMons_Ashlyn,
    },
    [VERDANTURF_TENT_TRAINER_ADDISON] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_M,
        .trainerName = __("カンスケ$$$$"),
        .speechBefore = { EC_WORD(6, 34), EC_WORD(6, 4), EC_EMPTY_WORD, EC_WORD(5, 72), EC_WORD(1, 14), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(3, 59), EC_WORD(8, 20), EC_WORD(8, 3), EC_WORD(7, 4), EC_WORD(7, 4), EC_WORD(6, 4) },
        .speechLose = { EC_WORD(6, 61), EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD(15, 37), EC_WORD(6, 4), EC_WORD(6, 3) },
        .monSet = gVerdanturfBattleTentTrainerMons_Addison,
    },
    [VERDANTURF_TENT_TRAINER_JUSTINE] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_F,
        .trainerName = __("ベス$$$$$$"),
        .speechBefore = { EC_WORD(4, 1), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(16, 16), EC_WORD(4, 6), EC_WORD(8, 63) },
        .speechWin = { EC_WORD(12, 12), EC_WORD(15, 17), EC_WORD(8, 68), EC_WORD(16, 13), EC_WORD(8, 24), EC_WORD(5, 6) },
        .speechLose = { EC_WORD(6, 60), EC_WORD(6, 1), EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD },
        .monSet = gVerdanturfBattleTentTrainerMons_Justine,
    },
    [VERDANTURF_TENT_TRAINER_TYSON] = {
        .facilityClass = FACILITY_CLASS_EXPERT_M,
        .trainerName = __("タンカイ$$$$"),
        .speechBefore = { EC_WORD(11, 0), EC_WORD(6, 2), EC_EMPTY_WORD, EC_WORD(2, 84), EC_WORD(8, 2), EC_WORD(6, 3) },
        .speechWin = { EC_WORD(4, 27), EC_WORD(6, 4), EC_EMPTY_WORD, EC_WORD(3, 58), EC_WORD(8, 66), EC_WORD(6, 4) },
        .speechLose = { EC_WORD(4, 27), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(10, 24), EC_WORD(10, 47), EC_WORD(6, 1) },
        .monSet = gVerdanturfBattleTentTrainerMons_Tyson,
    },
    [VERDANTURF_TENT_TRAINER_LAILA] = {
        .facilityClass = FACILITY_CLASS_EXPERT_F,
        .trainerName = __("シヅ$$$$$$"),
        .speechBefore = { EC_WORD(19, 165), EC_WORD(6, 38), EC_EMPTY_WORD, EC_WORD(20, 13), EC_WORD(8, 52), EC_WORD(6, 7) },
        .speechWin = { EC_WORD(6, 9), EC_WORD(20, 13), EC_WORD(8, 52), EC_WORD(7, 44), EC_WORD(20, 13), EC_EMPTY_WORD },
        .speechLose = { EC_WORD(4, 22), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(20, 13), EC_WORD(5, 34), EC_WORD(8, 62) },
        .monSet = gVerdanturfBattleTentTrainerMons_Laila,
    },
    [VERDANTURF_TENT_TRAINER_WAREN] = {
        .facilityClass = FACILITY_CLASS_YOUNGSTER,
        .trainerName = __("アラキ$$$$$"),
        .speechBefore = { EC_WORD(9, 61), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(9, 61), EC_WORD(8, 62), EC_EMPTY_WORD },
        .speechWin = { EC_WORD(19, 185), EC_WORD(8, 18), EC_WORD(6, 1), EC_WORD(10, 28), EC_WORD(6, 1), EC_EMPTY_WORD },
        .speechLose = { EC_WORD(7, 44), EC_WORD(9, 61), EC_WORD(6, 1), EC_WORD(9, 61), EC_WORD(8, 62), EC_EMPTY_WORD },
        .monSet = gVerdanturfBattleTentTrainerMons_Waren,
    },
    [VERDANTURF_TENT_TRAINER_TOBIAS] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = __("コウエイ$$$$"),
        .speechBefore = { EC_WORD(19, 112), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(7, 14), EC_WORD(3, 17), EC_EMPTY_WORD },
        .speechWin = { EC_WORD(15, 3), EC_WORD(6, 2), EC_EMPTY_WORD, EC_WORD(5, 67), EC_WORD(3, 7), EC_WORD(6, 4) },
        .speechLose = { EC_WORD(6, 54), EC_WORD(6, 4), EC_EMPTY_WORD, EC_WORD(19, 164), EC_WORD(8, 20), EC_WORD(8, 5) },
        .monSet = gVerdanturfBattleTentTrainerMons_Tobias,
    },
    [VERDANTURF_TENT_TRAINER_JOSIAH] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = __("ベルナルド$$$"),
        .speechBefore = { EC_WORD(12, 38), EC_WORD(8, 17), EC_WORD(6, 4), EC_WORD(3, 47), EC_WORD(18, 19), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(9, 27), EC_WORD(8, 17), EC_WORD(6, 4), EC_WORD(5, 27), EC_WORD(18, 19), EC_WORD(6, 3) },
        .speechLose = { EC_WORD(6, 56), EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD(14, 5), EC_WORD(8, 50), EC_WORD(6, 1) },
        .monSet = gVerdanturfBattleTentTrainerMons_Josiah,
    },
    [VERDANTURF_TENT_TRAINER_DION] = {
        .facilityClass = FACILITY_CLASS_NINJA_BOY,
        .trainerName = __("フミタダ$$$$"),
        .speechBefore = { EC_WORD(13, 51), EC_WORD(8, 18), EC_WORD(6, 7), EC_WORD(3, 40), EC_WORD(7, 38), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(6, 24), EC_WORD(6, 6), EC_EMPTY_WORD, EC_WORD(3, 40), EC_WORD(13, 33), EC_WORD(6, 3) },
        .speechLose = { EC_WORD(6, 24), EC_WORD(6, 6), EC_EMPTY_WORD, EC_WORD(3, 40), EC_WORD(13, 14), EC_WORD(6, 3) },
        .monSet = gVerdanturfBattleTentTrainerMons_Dion,
    },
    [VERDANTURF_TENT_TRAINER_KENZIE] = {
        .facilityClass = FACILITY_CLASS_PARASOL_LADY,
        .trainerName = __("イボンヌ$$$$"),
        .speechBefore = { EC_WORD(15, 0), EC_WORD(6, 4), EC_EMPTY_WORD, EC_WORD(18, 234), EC_WORD(10, 28), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(7, 31), EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD(19, 236), EC_WORD(7, 23), EC_WORD(9, 40) },
        .speechLose = { EC_WORD(5, 6), EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD(7, 49), EC_WORD(18, 201), EC_WORD(8, 50) },
        .monSet = gVerdanturfBattleTentTrainerMons_Kenzie,
    },
    [VERDANTURF_TENT_TRAINER_LILLIAN] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_F,
        .trainerName = __("キヌヨ$$$$$"),
        .speechBefore = { EC_WORD(2, 93), EC_WORD(8, 46), EC_EMPTY_WORD, EC_WORD(5, 1), EC_WORD(7, 29), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(9, 52), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(3, 6), EC_WORD(7, 36), EC_WORD(6, 1) },
        .speechLose = { EC_WORD(7, 57), EC_WORD(4, 26), EC_WORD(6, 7), EC_WORD(13, 40), EC_WORD(9, 29), EC_WORD(4, 37) },
        .monSet = gVerdanturfBattleTentTrainerMons_Lillian,
    },
    [VERDANTURF_TENT_TRAINER_LESLEY] = {
        .facilityClass = FACILITY_CLASS_PICNICKER,
        .trainerName = __("タミ$$$$$$"),
        .speechBefore = { EC_WORD(5, 2), EC_WORD(2, 92), EC_WORD(6, 1), EC_WORD(19, 303), EC_WORD(7, 36), EC_WORD(10, 39) },
        .speechWin = { EC_WORD(2, 72), EC_WORD(8, 13), EC_WORD(8, 50), EC_WORD(12, 38), EC_WORD(8, 18), EC_WORD(6, 1) },
        .speechLose = { EC_WORD(9, 59), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(9, 9), EC_WORD(4, 26), EC_WORD(6, 1) },
        .monSet = gVerdanturfBattleTentTrainerMons_Lesley,
    },
    [VERDANTURF_TENT_TRAINER_MARQUIS] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = __("コウハ$$$$$"),
        .speechBefore = { EC_WORD(17, 20), EC_WORD(4, 21), EC_WORD(8, 62), EC_WORD(7, 47), EC_WORD(8, 62), EC_EMPTY_WORD },
        .speechWin = { EC_WORD(6, 50), EC_WORD(4, 26), EC_WORD(6, 1), EC_WORD(9, 66), EC_WORD(8, 17), EC_WORD(6, 1) },
        .speechLose = { EC_WORD(18, 37), EC_WORD(8, 2), EC_WORD(6, 3), EC_WORD(18, 37), EC_WORD(8, 2), EC_WORD(6, 2) },
        .monSet = gVerdanturfBattleTentTrainerMons_Marquis,
    },
    [VERDANTURF_TENT_TRAINER_FREDDY] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = __("マルケス$$$$"),
        .speechBefore = { EC_WORD(14, 42), EC_WORD(13, 1), EC_WORD(6, 4), EC_WORD(14, 42), EC_WORD(13, 0), EC_WORD(6, 4) },
        .speechWin = { EC_WORD(6, 44), EC_WORD(6, 4), EC_EMPTY_WORD, EC_WORD(7, 6), EC_WORD(6, 4), EC_EMPTY_WORD },
        .speechLose = { EC_WORD(6, 6), EC_WORD(14, 42), EC_WORD(9, 55), EC_WORD(9, 47), EC_WORD(4, 39), EC_WORD(6, 6) },
        .monSet = gVerdanturfBattleTentTrainerMons_Freddy,
    },
    [VERDANTURF_TENT_TRAINER_CECILIA] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = __("モモ$$$$$$"),
        .speechBefore = { EC_WORD(2, 24), EC_WORD(13, 42), EC_WORD(6, 1), EC_WORD(2, 24), EC_WORD(5, 69), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(3, 12), EC_WORD(8, 65), EC_WORD(6, 3), EC_WORD(2, 24), EC_WORD(5, 69), EC_WORD(7, 40) },
        .speechLose = { EC_WORD(2, 2), EC_WORD(7, 29), EC_WORD(6, 2), EC_WORD(5, 2), EC_WORD(19, 251), EC_WORD(8, 62) },
        .monSet = gVerdanturfBattleTentTrainerMons_Cecilia,
    },
};

const struct FacilityMon gVerdanturfBattleTentMons[NUM_VERDANTURF_TENT_MONS] =
{
    [VERDANTURF_TENT_MON_POOCHYENA] = {
        .species = SPECIES_POOCHYENA,
        .moves = {MOVE_ROAR, MOVE_THIEF, MOVE_BITE, MOVE_HOWL},
        .itemTableId = BATTLE_FRONTIER_ITEM_BLACK_GLASSES,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_SPEED | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_NAUGHTY
    },
    [VERDANTURF_TENT_MON_ZIGZAGOON] = {
        .species = SPECIES_ZIGZAGOON,
        .moves = {MOVE_COVET, MOVE_GROWL, MOVE_PIN_MISSILE, MOVE_MUD_SPORT},
        .itemTableId = BATTLE_FRONTIER_ITEM_SITRUS_BERRY,
        .evSpread = F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_ADAMANT
    },
    [VERDANTURF_TENT_MON_DUSTOX] = {
        .species = SPECIES_DUSTOX,
        .moves = {MOVE_CONFUSION, MOVE_MOONLIGHT, MOVE_PROTECT, MOVE_FLASH},
        .itemTableId = BATTLE_FRONTIER_ITEM_SILVER_POWDER,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED | F_EV_SPREAD_DEFENSE,
        .nature = NATURE_MODEST
    },
    [VERDANTURF_TENT_MON_TAILLOW] = {
        .species = SPECIES_TAILLOW,
        .moves = {MOVE_AGILITY, MOVE_DOUBLE_TEAM, MOVE_WING_ATTACK, MOVE_GROWL},
        .itemTableId = BATTLE_FRONTIER_ITEM_ORAN_BERRY,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_RELAXED
    },
    [VERDANTURF_TENT_MON_SHROOMISH] = {
        .species = SPECIES_SHROOMISH,
        .moves = {MOVE_HEADBUTT, MOVE_STUN_SPORE, MOVE_LEECH_SEED, MOVE_FLASH},
        .itemTableId = BATTLE_FRONTIER_ITEM_LUM_BERRY,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_HP,
        .nature = NATURE_RASH
    },
    [VERDANTURF_TENT_MON_MACHOP] = {
        .species = SPECIES_MACHOP,
        .moves = {MOVE_LOW_KICK, MOVE_LEER, MOVE_FOCUS_ENERGY, MOVE_ENCORE},
        .itemTableId = BATTLE_FRONTIER_ITEM_PERSIM_BERRY,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK,
        .nature = NATURE_LONELY
    },
    [VERDANTURF_TENT_MON_MAGIKARP] = {
        .species = SPECIES_MAGIKARP,
        .moves = {MOVE_SPLASH, MOVE_FLAIL, MOVE_TACKLE, MOVE_NONE},
        .itemTableId = BATTLE_FRONTIER_ITEM_SILK_SCARF,
        .evSpread = F_EV_SPREAD_ATTACK,
        .nature = NATURE_HARDY
    },
    [VERDANTURF_TENT_MON_BARBOACH] = {
        .species = SPECIES_BARBOACH,
        .moves = {MOVE_MUD_SLAP, MOVE_WATER_GUN, MOVE_RAIN_DANCE, MOVE_SPARK},
        .itemTableId = BATTLE_FRONTIER_ITEM_ASPEAR_BERRY,
        .evSpread = F_EV_SPREAD_SPEED,
        .nature = NATURE_HASTY
    },
    [VERDANTURF_TENT_MON_WINGULL] = {
        .species = SPECIES_WINGULL,
        .moves = {MOVE_ATTRACT, MOVE_TWISTER, MOVE_WING_ATTACK, MOVE_SUPERSONIC},
        .itemTableId = BATTLE_FRONTIER_ITEM_DRAGON_FANG,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK,
        .nature = NATURE_IMPISH
    },
    [VERDANTURF_TENT_MON_ARON_1] = {
        .species = SPECIES_ARON,
        .moves = {MOVE_ENDEAVOR, MOVE_METAL_CLAW, MOVE_TACKLE, MOVE_ATTRACT},
        .itemTableId = BATTLE_FRONTIER_ITEM_PECHA_BERRY,
        .evSpread = F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK,
        .nature = NATURE_HARDY
    },
    [VERDANTURF_TENT_MON_NUMEL_1] = {
        .species = SPECIES_NUMEL,
        .moves = {MOVE_EMBER, MOVE_ROCK_SLIDE, MOVE_ROLLOUT, MOVE_GROWL},
        .itemTableId = BATTLE_FRONTIER_ITEM_CHARCOAL,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_ATTACK,
        .nature = NATURE_SASSY
    },
    [VERDANTURF_TENT_MON_SWALOT] = {
        .species = SPECIES_SWALOT,
        .moves = {MOVE_YAWN, MOVE_SLUDGE, MOVE_ACID_ARMOR, MOVE_AMNESIA},
        .itemTableId = BATTLE_FRONTIER_ITEM_POISON_BARB,
        .evSpread = F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_BOLD
    },
    [VERDANTURF_TENT_MON_KECLEON] = {
        .species = SPECIES_KECLEON,
        .moves = {MOVE_SUBSTITUTE, MOVE_FAINT_ATTACK, MOVE_DOUBLE_TEAM, MOVE_BIND},
        .itemTableId = BATTLE_FRONTIER_ITEM_LAX_INCENSE,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED,
        .nature = NATURE_QUIET
    },
    [VERDANTURF_TENT_MON_BALTOY] = {
        .species = SPECIES_BALTOY,
        .moves = {MOVE_SANDSTORM, MOVE_FLASH, MOVE_SELF_DESTRUCT, MOVE_HARDEN},
        .itemTableId = BATTLE_FRONTIER_ITEM_LEFTOVERS,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK,
        .nature = NATURE_NAUGHTY
    },
    [VERDANTURF_TENT_MON_NINJASK] = {
        .species = SPECIES_NINJASK,
        .moves = {MOVE_DIG, MOVE_SCREECH, MOVE_SWORDS_DANCE, MOVE_LEECH_LIFE},
        .itemTableId = BATTLE_FRONTIER_ITEM_PETAYA_BERRY,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_SASSY
    },
    [VERDANTURF_TENT_MON_MAKUHITA] = {
        .species = SPECIES_MAKUHITA,
        .moves = {MOVE_BULK_UP, MOVE_ARM_THRUST, MOVE_SMELLING_SALT, MOVE_SAND_ATTACK},
        .itemTableId = BATTLE_FRONTIER_ITEM_SALAC_BERRY,
        .evSpread = F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK,
        .nature = NATURE_NAUGHTY
    },
    [VERDANTURF_TENT_MON_SWABLU] = {
        .species = SPECIES_SWABLU,
        .moves = {MOVE_REFRESH, MOVE_SAFEGUARD, MOVE_ATTRACT, MOVE_MIRROR_MOVE},
        .itemTableId = BATTLE_FRONTIER_ITEM_BRIGHT_POWDER,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED,
        .nature = NATURE_MILD
    },
    [VERDANTURF_TENT_MON_GOLDEEN_1] = {
        .species = SPECIES_GOLDEEN,
        .moves = {MOVE_WATERFALL, MOVE_MUD_SPORT, MOVE_SUPERSONIC, MOVE_DOUBLE_TEAM},
        .itemTableId = BATTLE_FRONTIER_ITEM_MYSTIC_WATER,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED,
        .nature = NATURE_GENTLE
    },
    [VERDANTURF_TENT_MON_LOTAD] = {
        .species = SPECIES_LOTAD,
        .moves = {MOVE_GROWL, MOVE_WATER_GUN, MOVE_MEGA_DRAIN, MOVE_PROTECT},
        .itemTableId = BATTLE_FRONTIER_ITEM_IAPAPA_BERRY,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_QUIRKY
    },
    [VERDANTURF_TENT_MON_NUMEL_2] = {
        .species = SPECIES_NUMEL,
        .moves = {MOVE_MAGNITUDE, MOVE_EMBER, MOVE_GROWL, MOVE_DEFENSE_CURL},
        .itemTableId = BATTLE_FRONTIER_ITEM_CHARCOAL,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_ATTACK,
        .nature = NATURE_RELAXED
    },
    [VERDANTURF_TENT_MON_LINOONE] = {
        .species = SPECIES_LINOONE,
        .moves = {MOVE_HEADBUTT, MOVE_TICKLE, MOVE_PROTECT, MOVE_REST},
        .itemTableId = BATTLE_FRONTIER_ITEM_QUICK_CLAW,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_IMPISH
    },
    [VERDANTURF_TENT_MON_SEVIPER] = {
        .species = SPECIES_SEVIPER,
        .moves = {MOVE_WRAP, MOVE_GLARE, MOVE_POISON_FANG, MOVE_SWAGGER},
        .itemTableId = BATTLE_FRONTIER_ITEM_ASPEAR_BERRY,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_LONELY
    },
    [VERDANTURF_TENT_MON_SKARMORY] = {
        .species = SPECIES_SKARMORY,
        .moves = {MOVE_AIR_CUTTER, MOVE_SANDSTORM, MOVE_LEER, MOVE_AGILITY},
        .itemTableId = BATTLE_FRONTIER_ITEM_MACHO_BRACE,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_ATTACK,
        .nature = NATURE_BASHFUL
    },
    [VERDANTURF_TENT_MON_SWELLOW] = {
        .species = SPECIES_SWELLOW,
        .moves = {MOVE_AGILITY, MOVE_WING_ATTACK, MOVE_DOUBLE_TEAM, MOVE_SUPERSONIC},
        .itemTableId = BATTLE_FRONTIER_ITEM_SHARP_BEAK,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_NAUGHTY
    },
    [VERDANTURF_TENT_MON_GOLDEEN_2] = {
        .species = SPECIES_GOLDEEN,
        .moves = {MOVE_PECK, MOVE_SUPERSONIC, MOVE_PSYBEAM, MOVE_RAIN_DANCE},
        .itemTableId = BATTLE_FRONTIER_ITEM_KINGS_ROCK,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED | F_EV_SPREAD_HP,
        .nature = NATURE_GENTLE
    },
    [VERDANTURF_TENT_MON_ELECTRIKE] = {
        .species = SPECIES_ELECTRIKE,
        .moves = {MOVE_SHOCK_WAVE, MOVE_TACKLE, MOVE_CHARGE, MOVE_THUNDER_WAVE},
        .itemTableId = BATTLE_FRONTIER_ITEM_FOCUS_BAND,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_MILD
    },
    [VERDANTURF_TENT_MON_NUZLEAF] = {
        .species = SPECIES_NUZLEAF,
        .moves = {MOVE_SUNNY_DAY, MOVE_TORMENT, MOVE_FAKE_OUT, MOVE_THIEF},
        .itemTableId = BATTLE_FRONTIER_ITEM_BLACK_GLASSES,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_BOLD
    },
    [VERDANTURF_TENT_MON_ARON_2] = {
        .species = SPECIES_ARON,
        .moves = {MOVE_TAKE_DOWN, MOVE_METAL_CLAW, MOVE_IRON_DEFENSE, MOVE_ATTRACT},
        .itemTableId = BATTLE_FRONTIER_ITEM_QUICK_CLAW,
        .evSpread = F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_MODEST
    },
    [VERDANTURF_TENT_MON_MIGHTYENA] = {
        .species = SPECIES_MIGHTYENA,
        .moves = {MOVE_HOWL, MOVE_TAKE_DOWN, MOVE_ODOR_SLEUTH, MOVE_SAND_ATTACK},
        .itemTableId = BATTLE_FRONTIER_ITEM_KINGS_ROCK,
        .evSpread = F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_QUIRKY
    },
    [VERDANTURF_TENT_MON_SOLROCK] = {
        .species = SPECIES_SOLROCK,
        .moves = {MOVE_HARDEN, MOVE_FIRE_SPIN, MOVE_MIMIC, MOVE_PSYWAVE},
        .itemTableId = BATTLE_FRONTIER_ITEM_TWISTED_SPOON,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK,
        .nature = NATURE_ADAMANT
    },
    [VERDANTURF_TENT_MON_GRAVELER] = {
        .species = SPECIES_GRAVELER,
        .moves = {MOVE_ROLLOUT, MOVE_ROCK_SMASH, MOVE_SANDSTORM, MOVE_BLOCK},
        .itemTableId = BATTLE_FRONTIER_ITEM_FOCUS_BAND,
        .evSpread = F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK,
        .nature = NATURE_IMPISH
    },
    [VERDANTURF_TENT_MON_KADABRA] = {
        .species = SPECIES_KADABRA,
        .moves = {MOVE_ENCORE, MOVE_PSYBEAM, MOVE_DISABLE, MOVE_KINESIS},
        .itemTableId = BATTLE_FRONTIER_ITEM_FOCUS_BAND,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED | F_EV_SPREAD_HP,
        .nature = NATURE_QUIET
    },
    [VERDANTURF_TENT_MON_VOLTORB] = {
        .species = SPECIES_VOLTORB,
        .moves = {MOVE_PROTECT, MOVE_SELF_DESTRUCT, MOVE_SPARK, MOVE_SCREECH},
        .itemTableId = BATTLE_FRONTIER_ITEM_SCOPE_LENS,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_BASHFUL
    },
    [VERDANTURF_TENT_MON_MAGNEMITE] = {
        .species = SPECIES_MAGNEMITE,
        .moves = {MOVE_METAL_SOUND, MOVE_SUPERSONIC, MOVE_THUNDER_WAVE, MOVE_SHOCK_WAVE},
        .itemTableId = BATTLE_FRONTIER_ITEM_MAGNET,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_SERIOUS
    },
    [VERDANTURF_TENT_MON_PELIPPER] = {
        .species = SPECIES_PELIPPER,
        .moves = {MOVE_WING_ATTACK, MOVE_MIST, MOVE_AGILITY, MOVE_PROTECT},
        .itemTableId = BATTLE_FRONTIER_ITEM_FIGY_BERRY,
        .evSpread = 0,
        .nature = NATURE_BRAVE
    },
    [VERDANTURF_TENT_MON_LOUDRED] = {
        .species = SPECIES_LOUDRED,
        .moves = {MOVE_HOWL, MOVE_UPROAR, MOVE_REST, MOVE_SCREECH},
        .itemTableId = BATTLE_FRONTIER_ITEM_LEFTOVERS,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_CALM
    },
    [VERDANTURF_TENT_MON_MARILL] = {
        .species = SPECIES_MARILL,
        .moves = {MOVE_ROLLOUT, MOVE_DEFENSE_CURL, MOVE_TAIL_WHIP, MOVE_BUBBLE_BEAM},
        .itemTableId = BATTLE_FRONTIER_ITEM_RAWST_BERRY,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_JOLLY
    },
    [VERDANTURF_TENT_MON_TRAPINCH] = {
        .species = SPECIES_TRAPINCH,
        .moves = {MOVE_DIG, MOVE_ROCK_TOMB, MOVE_SANDSTORM, MOVE_FAINT_ATTACK},
        .itemTableId = BATTLE_FRONTIER_ITEM_NONE,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_NAUGHTY
    },
    [VERDANTURF_TENT_MON_TENTACOOL] = {
        .species = SPECIES_TENTACOOL,
        .moves = {MOVE_SCREECH, MOVE_CONFUSE_RAY, MOVE_WRAP, MOVE_ATTRACT},
        .itemTableId = BATTLE_FRONTIER_ITEM_BRIGHT_POWDER,
        .evSpread = F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_RELAXED
    },
    [VERDANTURF_TENT_MON_VIGOROTH] = {
        .species = SPECIES_VIGOROTH,
        .moves = {MOVE_ENCORE, MOVE_SLACK_OFF, MOVE_YAWN, MOVE_SECRET_POWER},
        .itemTableId = BATTLE_FRONTIER_ITEM_MENTAL_HERB,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK,
        .nature = NATURE_QUIRKY
    },
    [VERDANTURF_TENT_MON_WAILMER] = {
        .species = SPECIES_WAILMER,
        .moves = {MOVE_WATER_PULSE, MOVE_ROLLOUT, MOVE_CURSE, MOVE_PROTECT},
        .itemTableId = BATTLE_FRONTIER_ITEM_WHITE_HERB,
        .evSpread = F_EV_SPREAD_HP,
        .nature = NATURE_RELAXED
    },
    [VERDANTURF_TENT_MON_ILLUMISE] = {
        .species = SPECIES_ILLUMISE,
        .moves = {MOVE_TACKLE, MOVE_SWEET_SCENT, MOVE_WISH, MOVE_ENCORE},
        .itemTableId = BATTLE_FRONTIER_ITEM_BRIGHT_POWDER,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_QUIRKY
    },
    [VERDANTURF_TENT_MON_MACHOKE] = {
        .species = SPECIES_MACHOKE,
        .moves = {MOVE_LEER, MOVE_KARATE_CHOP, MOVE_BULK_UP, MOVE_REST},
        .itemTableId = BATTLE_FRONTIER_ITEM_CHESTO_BERRY,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_CALM
    },
    [VERDANTURF_TENT_MON_WHISMUR] = {
        .species = SPECIES_WHISMUR,
        .moves = {MOVE_SECRET_POWER, MOVE_SUPERSONIC, MOVE_STOMP, MOVE_ROAR},
        .itemTableId = BATTLE_FRONTIER_ITEM_RAWST_BERRY,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED,
        .nature = NATURE_QUIRKY
    },
    [VERDANTURF_TENT_MON_CACNEA] = {
        .species = SPECIES_CACNEA,
        .moves = {MOVE_INGRAIN, MOVE_LEECH_SEED, MOVE_NEEDLE_ARM, MOVE_GROWTH},
        .itemTableId = BATTLE_FRONTIER_ITEM_SCOPE_LENS,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_SERIOUS
    }
};

// Fallarbor Battle Tent.
const u16 gFallarborBattleTentTrainerMons_Amber[] =
{
    FALLARBOR_TENT_MON_SWALOT,
    FALLARBOR_TENT_MON_SHROOMISH,
    FALLARBOR_TENT_MON_KIRLIA,
    FALLARBOR_TENT_MON_LOMBRE,
    FALLARBOR_TENT_MON_NUZLEAF,
    FALLARBOR_TENT_MON_CACNEA,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Javier[] =
{
    FALLARBOR_TENT_MON_SOLROCK,
    FALLARBOR_TENT_MON_TRAPINCH,
    FALLARBOR_TENT_MON_BALTOY,
    FALLARBOR_TENT_MON_GRAVELER,
    FALLARBOR_TENT_MON_SANDSHREW,
    FALLARBOR_TENT_MON_CACNEA,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Natalie[] =
{
    FALLARBOR_TENT_MON_MAGIKARP,
    FALLARBOR_TENT_MON_PELIPPER,
    FALLARBOR_TENT_MON_BARBOACH,
    FALLARBOR_TENT_MON_MARILL,
    FALLARBOR_TENT_MON_GOLDEEN_2,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Treve[] =
{
    FALLARBOR_TENT_MON_WINGULL,
    FALLARBOR_TENT_MON_PELIPPER,
    FALLARBOR_TENT_MON_BARBOACH,
    FALLARBOR_TENT_MON_MARILL,
    FALLARBOR_TENT_MON_GOLDEEN_1,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Arianna[] =
{
    FALLARBOR_TENT_MON_ELECTRIKE,
    FALLARBOR_TENT_MON_LINOONE_2,
    FALLARBOR_TENT_MON_MIGHTYENA,
    FALLARBOR_TENT_MON_GOLBAT,
    FALLARBOR_TENT_MON_CACNEA,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Jadyn[] =
{
    FALLARBOR_TENT_MON_NUMEL,
    FALLARBOR_TENT_MON_LOUDRED,
    FALLARBOR_TENT_MON_MIGHTYENA,
    FALLARBOR_TENT_MON_GOLBAT,
    FALLARBOR_TENT_MON_MARILL,
    FALLARBOR_TENT_MON_SWALOT,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Gerardo[] =
{
    FALLARBOR_TENT_MON_SOLROCK,
    FALLARBOR_TENT_MON_ELECTRIKE,
    FALLARBOR_TENT_MON_LINOONE_2,
    FALLARBOR_TENT_MON_MIGHTYENA,
    FALLARBOR_TENT_MON_PELIPPER,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Jonn[] =
{
    FALLARBOR_TENT_MON_ARON_1,
    FALLARBOR_TENT_MON_ARON_2,
    FALLARBOR_TENT_MON_WHISMUR,
    FALLARBOR_TENT_MON_LOUDRED,
    FALLARBOR_TENT_MON_GRAVELER,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Esteban[] =
{
    FALLARBOR_TENT_MON_MAGIKARP,
    FALLARBOR_TENT_MON_WINGULL,
    FALLARBOR_TENT_MON_BARBOACH,
    FALLARBOR_TENT_MON_GOLDEEN_1,
    FALLARBOR_TENT_MON_LOMBRE,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Jameson[] =
{
    FALLARBOR_TENT_MON_LINOONE_1,
    FALLARBOR_TENT_MON_PLUSLE,
    FALLARBOR_TENT_MON_POOCHYENA,
    FALLARBOR_TENT_MON_MAGIKARP,
    FALLARBOR_TENT_MON_NINCADA,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Alanzo[] =
{
    FALLARBOR_TENT_MON_NINCADA,
    FALLARBOR_TENT_MON_BEAUTIFLY,
    FALLARBOR_TENT_MON_DUSTOX,
    FALLARBOR_TENT_MON_ILLUMISE,
    FALLARBOR_TENT_MON_VOLBEAT,
    FALLARBOR_TENT_MON_NINJASK_1,
    FALLARBOR_TENT_MON_NINJASK_2,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Howard[] =
{
    FALLARBOR_TENT_MON_ELECTRIKE,
    FALLARBOR_TENT_MON_LINOONE_2,
    FALLARBOR_TENT_MON_WAILMER,
    FALLARBOR_TENT_MON_SANDSHREW,
    FALLARBOR_TENT_MON_NUZLEAF,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Conrad[] =
{
    FALLARBOR_TENT_MON_ELECTRIKE,
    FALLARBOR_TENT_MON_MAGNEMITE,
    FALLARBOR_TENT_MON_VOLTORB,
    FALLARBOR_TENT_MON_WHISMUR,
    FALLARBOR_TENT_MON_LOUDRED,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Makenna[] =
{
    FALLARBOR_TENT_MON_KECLEON,
    FALLARBOR_TENT_MON_WHISMUR,
    FALLARBOR_TENT_MON_SWABLU,
    FALLARBOR_TENT_MON_BALTOY,
    FALLARBOR_TENT_MON_SHROOMISH,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Brayan[] =
{
    FALLARBOR_TENT_MON_NUMEL,
    FALLARBOR_TENT_MON_KECLEON,
    FALLARBOR_TENT_MON_SOLROCK,
    FALLARBOR_TENT_MON_ILLUMISE,
    FALLARBOR_TENT_MON_MAGNEMITE,
    FALLARBOR_TENT_MON_LINOONE_2,
    FALLARBOR_TENT_MON_WINGULL,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Mariana[] =
{
    FALLARBOR_TENT_MON_NUMEL,
    FALLARBOR_TENT_MON_KECLEON,
    FALLARBOR_TENT_MON_VOLBEAT,
    FALLARBOR_TENT_MON_MAGNEMITE,
    FALLARBOR_TENT_MON_WINGULL,
    FALLARBOR_TENT_MON_BARBOACH,
    FALLARBOR_TENT_MON_GRAVELER,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Sheldon[] =
{
    FALLARBOR_TENT_MON_PLUSLE,
    FALLARBOR_TENT_MON_POOCHYENA,
    FALLARBOR_TENT_MON_WHISMUR,
    FALLARBOR_TENT_MON_WAILMER,
    FALLARBOR_TENT_MON_SWALOT,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Gianna[] =
{
    FALLARBOR_TENT_MON_LINOONE_1,
    FALLARBOR_TENT_MON_PLUSLE,
    FALLARBOR_TENT_MON_BARBOACH,
    FALLARBOR_TENT_MON_MARILL,
    FALLARBOR_TENT_MON_KIRLIA,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Yahir[] =
{
    FALLARBOR_TENT_MON_KECLEON,
    FALLARBOR_TENT_MON_MACHOKE,
    FALLARBOR_TENT_MON_NINJASK_2,
    FALLARBOR_TENT_MON_ARON_2,
    FALLARBOR_TENT_MON_LOUDRED,
    FALLARBOR_TENT_MON_MIGHTYENA,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Britney[] =
{
    FALLARBOR_TENT_MON_KECLEON,
    FALLARBOR_TENT_MON_MAKUHITA,
    FALLARBOR_TENT_MON_NINJASK_1,
    FALLARBOR_TENT_MON_VOLTORB,
    FALLARBOR_TENT_MON_LINOONE_2,
    FALLARBOR_TENT_MON_NUZLEAF,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Hecter[] =
{
    FALLARBOR_TENT_MON_NUMEL,
    FALLARBOR_TENT_MON_LINOONE_1,
    FALLARBOR_TENT_MON_PLUSLE,
    FALLARBOR_TENT_MON_MAGIKARP,
    FALLARBOR_TENT_MON_NINCADA,
    FALLARBOR_TENT_MON_TRAPINCH,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Tannor[] =
{
    FALLARBOR_TENT_MON_MAGIKARP,
    FALLARBOR_TENT_MON_BARBOACH,
    FALLARBOR_TENT_MON_WAILMER,
    FALLARBOR_TENT_MON_GOLDEEN_1,
    FALLARBOR_TENT_MON_GOLDEEN_2,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Benji[] =
{
    FALLARBOR_TENT_MON_SWABLU,
    FALLARBOR_TENT_MON_SKARMORY,
    FALLARBOR_TENT_MON_GOLBAT,
    FALLARBOR_TENT_MON_WINGULL,
    FALLARBOR_TENT_MON_PELIPPER,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Rory[] =
{
    FALLARBOR_TENT_MON_NINCADA,
    FALLARBOR_TENT_MON_DUSTOX,
    FALLARBOR_TENT_MON_NINJASK_1,
    FALLARBOR_TENT_MON_NINJASK_2,
    FALLARBOR_TENT_MON_GOLBAT,
    FALLARBOR_TENT_MON_SWALOT,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Eleanor[] =
{
    FALLARBOR_TENT_MON_LINOONE_2,
    FALLARBOR_TENT_MON_WINGULL,
    FALLARBOR_TENT_MON_WAILMER,
    FALLARBOR_TENT_MON_BALTOY,
    FALLARBOR_TENT_MON_SANDSHREW,
    FALLARBOR_TENT_MON_LOMBRE,
    FALLARBOR_TENT_MON_CACNEA,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Evelyn[] =
{
    FALLARBOR_TENT_MON_PELIPPER,
    FALLARBOR_TENT_MON_WAILMER,
    FALLARBOR_TENT_MON_MARILL,
    FALLARBOR_TENT_MON_GOLDEEN_1,
    FALLARBOR_TENT_MON_GOLDEEN_2,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Arielle[] =
{
    FALLARBOR_TENT_MON_LINOONE_1,
    FALLARBOR_TENT_MON_POOCHYENA,
    FALLARBOR_TENT_MON_SANDSHREW,
    FALLARBOR_TENT_MON_SWALOT,
    FALLARBOR_TENT_MON_KIRLIA,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Connar[] =
{
    FALLARBOR_TENT_MON_MAKUHITA,
    FALLARBOR_TENT_MON_MACHOKE,
    FALLARBOR_TENT_MON_WINGULL,
    FALLARBOR_TENT_MON_PELIPPER,
    FALLARBOR_TENT_MON_WAILMER,
    FALLARBOR_TENT_MON_MARILL,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Maurice[] =
{
    FALLARBOR_TENT_MON_KECLEON,
    FALLARBOR_TENT_MON_MAGIKARP,
    FALLARBOR_TENT_MON_SOLROCK,
    FALLARBOR_TENT_MON_ILLUMISE,
    FALLARBOR_TENT_MON_VOLBEAT,
    -1
};

const u16 gFallarborBattleTentTrainerMons_Kianna[] =
{
    FALLARBOR_TENT_MON_LOUDRED,
    FALLARBOR_TENT_MON_MIGHTYENA,
    FALLARBOR_TENT_MON_SKARMORY,
    FALLARBOR_TENT_MON_GOLBAT,
    FALLARBOR_TENT_MON_GOLDEEN_2,
    FALLARBOR_TENT_MON_GRAVELER,
    -1
};

const struct BattleFrontierTrainer gFallarborBattleTentTrainers[NUM_BATTLE_TENT_TRAINERS] =
{
    [FALLARBOR_TENT_TRAINER_AMBER] = {
        .facilityClass = FACILITY_CLASS_AROMA_LADY,
        .trainerName = __("カトリーヌ$$$"),
        .speechBefore = { EC_WORD(6, 31), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(14, 37), EC_WORD(13, 26), EC_WORD(6, 3) },
        .speechWin = { EC_WORD(15, 0), EC_WORD(6, 6), EC_WORD(13, 4), EC_WORD(13, 4), EC_WORD(8, 52), EC_WORD(18, 171) },
        .speechLose = { EC_WORD(11, 1), EC_WORD(7, 25), EC_EMPTY_WORD, EC_WORD(3, 46), EC_WORD(8, 46), EC_WORD(6, 1) },
        .monSet = gFallarborBattleTentTrainerMons_Amber,
    },
    [FALLARBOR_TENT_TRAINER_JAVIER] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = __("チョウスケ$$$"),
        .speechBefore = { EC_WORD(9, 45), EC_WORD(6, 4), EC_EMPTY_WORD, EC_WORD(12, 2), EC_WORD(9, 45), EC_WORD(6, 6) },
        .speechWin = { EC_WORD(3, 40), EC_WORD(3, 7), EC_WORD(7, 10), EC_WORD(12, 3), EC_WORD(10, 47), EC_WORD(4, 26) },
        .speechLose = { EC_WORD(9, 49), EC_WORD(6, 6), EC_EMPTY_WORD, EC_WORD(13, 21), EC_WORD(9, 54), EC_WORD(6, 4) },
        .monSet = gFallarborBattleTentTrainerMons_Javier,
    },
    [FALLARBOR_TENT_TRAINER_NATALIA] = {
        .facilityClass = FACILITY_CLASS_TUBER_F,
        .trainerName = __("タマヒメ$$$$"),
        .speechBefore = { EC_WORD(11, 68), EC_WORD(11, 68), EC_WORD(6, 3), EC_WORD(5, 72), EC_WORD(10, 58), EC_WORD(3, 40) },
        .speechWin = { EC_WORD(15, 37), EC_WORD(6, 7), EC_WORD(6, 3), EC_WORD(5, 2), EC_WORD(3, 58), EC_WORD(6, 7) },
        .speechLose = { EC_WORD(14, 28), EC_WORD(6, 38), EC_EMPTY_WORD, EC_WORD(2, 65), EC_WORD(3, 40), EC_WORD(8, 5) },
        .monSet = gFallarborBattleTentTrainerMons_Natalie,
    },
    [FALLARBOR_TENT_TRAINER_TREVE] = {
        .facilityClass = FACILITY_CLASS_TUBER_M,
        .trainerName = __("ヘイスケ$$$$"),
        .speechBefore = { EC_WORD(7, 14), EC_WORD(19, 118), EC_WORD(8, 62), EC_WORD(5, 30), EC_WORD(19, 156), EC_WORD(8, 5) },
        .speechWin = { EC_WORD(6, 58), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(18, 95), EC_WORD(10, 28), EC_WORD(6, 1) },
        .speechLose = { EC_WORD(10, 39), EC_WORD(8, 2), EC_WORD(6, 7), EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD },
        .monSet = gFallarborBattleTentTrainerMons_Treve,
    },
    [FALLARBOR_TENT_TRAINER_ARIANNA] = {
        .facilityClass = FACILITY_CLASS_LADY,
        .trainerName = __("イライザ$$$$"),
        .speechBefore = { EC_WORD(3, 47), EC_WORD(13, 17), EC_WORD(8, 50), EC_WORD(5, 68), EC_WORD(8, 52), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(3, 57), EC_WORD(8, 68), EC_EMPTY_WORD, EC_WORD(13, 17), EC_WORD(7, 40), EC_WORD(16, 13) },
        .speechLose = { EC_WORD(6, 12), EC_WORD(6, 4), EC_EMPTY_WORD, EC_WORD(10, 36), EC_WORD(3, 30), EC_WORD(4, 28) },
        .monSet = gFallarborBattleTentTrainerMons_Arianna,
    },
    [FALLARBOR_TENT_TRAINER_JADYN] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = __("サリー$$$$$"),
        .speechBefore = { EC_WORD(7, 44), EC_WORD(8, 52), EC_WORD(12, 30), EC_WORD(6, 38), EC_WORD(3, 8), EC_WORD(8, 51) },
        .speechWin = { EC_WORD(12, 30), EC_WORD(6, 38), EC_WORD(10, 57), EC_WORD(11, 1), EC_WORD(8, 42), EC_WORD(6, 7) },
        .speechLose = { EC_WORD(5, 72), EC_WORD(12, 30), EC_WORD(6, 3), EC_WORD(5, 5), EC_WORD(5, 8), EC_WORD(8, 62) },
        .monSet = gFallarborBattleTentTrainerMons_Jadyn,
    },
    [FALLARBOR_TENT_TRAINER_GERARDO] = {
        .facilityClass = FACILITY_CLASS_RICH_BOY,
        .trainerName = __("テンセイ$$$$"),
        .speechBefore = { EC_WORD(5, 56), EC_WORD(10, 28), EC_WORD(8, 52), EC_WORD(13, 39), EC_WORD(15, 36), EC_WORD(8, 15) },
        .speechWin = { EC_WORD(6, 40), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(6, 50), EC_WORD(4, 26), EC_WORD(6, 1) },
        .speechLose = { EC_WORD(15, 4), EC_WORD(6, 3), EC_EMPTY_WORD, EC_WORD(5, 27), EC_WORD(10, 38), EC_WORD(8, 53) },
        .monSet = gFallarborBattleTentTrainerMons_Gerardo,
    },
    [FALLARBOR_TENT_TRAINER_JONN] = {
        .facilityClass = FACILITY_CLASS_POKEMANIAC,
        .trainerName = __("リキヤ$$$$$"),
        .speechBefore = { EC_WORD(7, 13), EC_WORD(12, 44), EC_WORD(18, 37), EC_WORD(17, 4), EC_WORD(6, 1), EC_EMPTY_WORD },
        .speechWin = { EC_WORD(5, 20), EC_WORD(3, 2), EC_WORD(6, 1), EC_WORD(6, 16), EC_WORD(6, 16), EC_WORD(6, 16) },
        .speechLose = { EC_WORD(3, 45), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(5, 3), EC_WORD(3, 2), EC_WORD(8, 17) },
        .monSet = gFallarborBattleTentTrainerMons_Jonn,
    },
    [FALLARBOR_TENT_TRAINER_ESTEBAN] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_M,
        .trainerName = __("シンコ$$$$$"),
        .speechBefore = { EC_WORD(6, 38), EC_WORD(1, 11), EC_WORD(6, 3), EC_WORD(9, 33), EC_WORD(4, 26), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(20, 7), EC_WORD(8, 2), EC_WORD(6, 1), EC_WORD(20, 13), EC_WORD(1, 11), EC_WORD(8, 17) },
        .speechLose = { EC_WORD(10, 33), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(5, 2), EC_WORD(10, 34), EC_WORD(6, 1) },
        .monSet = gFallarborBattleTentTrainerMons_Esteban,
    },
    [FALLARBOR_TENT_TRAINER_JAMESON] = {
        .facilityClass = FACILITY_CLASS_CAMPER,
        .trainerName = __("テッタ$$$$$"),
        .speechBefore = { EC_WORD(16, 10), EC_WORD(8, 45), EC_WORD(6, 1), EC_WORD(5, 58), EC_WORD(1, 14), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(6, 58), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(16, 10), EC_WORD(1, 14), EC_WORD(9, 60) },
        .speechLose = { EC_WORD(6, 29), EC_WORD(6, 2), EC_EMPTY_WORD, EC_WORD(21, 88), EC_WORD(8, 2), EC_WORD(6, 3) },
        .monSet = gFallarborBattleTentTrainerMons_Jameson,
    },
    [FALLARBOR_TENT_TRAINER_ALANZO] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = __("スケキヨ$$$$"),
        .speechBefore = { EC_WORD(2, 98), EC_WORD(10, 26), EC_WORD(10, 4), EC_WORD(7, 10), EC_WORD(5, 6), EC_WORD(6, 3) },
        .speechWin = { EC_WORD(10, 47), EC_WORD(8, 52), EC_WORD(8, 50), EC_WORD(5, 6), EC_WORD(6, 1), EC_EMPTY_WORD },
        .speechLose = { EC_WORD(10, 18), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(2, 98), EC_WORD(15, 36), EC_WORD(6, 1) },
        .monSet = gFallarborBattleTentTrainerMons_Alanzo,
    },
    [FALLARBOR_TENT_TRAINER_HOWARD] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = __("マルチェロ$$$"),
        .speechBefore = { EC_WORD(5, 71), EC_WORD(3, 12), EC_WORD(8, 62), EC_WORD(5, 5), EC_WORD(1, 14), EC_WORD(6, 4) },
        .speechWin = { EC_WORD(6, 49), EC_WORD(6, 6), EC_EMPTY_WORD, EC_WORD(7, 57), EC_WORD(4, 26), EC_WORD(6, 4) },
        .speechLose = { EC_WORD(7, 47), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(3, 34), EC_WORD(11, 34), EC_WORD(8, 2) },
        .monSet = gFallarborBattleTentTrainerMons_Howard,
    },
    [FALLARBOR_TENT_TRAINER_CONRAD] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = __("ジャッキー$$$"),
        .speechBefore = { EC_WORD(10, 5), EC_WORD(8, 12), EC_EMPTY_WORD, EC_WORD(15, 20), EC_WORD(1, 14), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(6, 60), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(13, 29), EC_WORD(13, 29), EC_WORD(6, 1) },
        .speechLose = { EC_WORD(5, 58), EC_WORD(13, 2), EC_WORD(6, 4), EC_WORD(16, 30), EC_WORD(10, 45), EC_WORD(6, 6) },
        .monSet = gFallarborBattleTentTrainerMons_Conrad,
    },
    [FALLARBOR_TENT_TRAINER_MAKENNA] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_F,
        .trainerName = __("ツミレ$$$$$"),
        .speechBefore = { EC_WORD(2, 105), EC_WORD(11, 66), EC_WORD(6, 1), EC_WORD(5, 69), EC_WORD(15, 35), EC_WORD(3, 33) },
        .speechWin = { EC_WORD(14, 37), EC_WORD(12, 34), EC_WORD(15, 17), EC_WORD(7, 8), EC_WORD(8, 5), EC_EMPTY_WORD },
        .speechLose = { EC_WORD(14, 37), EC_WORD(12, 34), EC_WORD(15, 17), EC_WORD(7, 10), EC_WORD(4, 26), EC_WORD(6, 4) },
        .monSet = gFallarborBattleTentTrainerMons_Makenna,
    },
    [FALLARBOR_TENT_TRAINER_BRAYAN] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = __("アマン$$$$$"),
        .speechBefore = { EC_WORD(11, 76), EC_WORD(8, 2), EC_WORD(6, 3), EC_WORD(5, 72), EC_WORD(3, 30), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(9, 36), EC_WORD(8, 21), EC_EMPTY_WORD, EC_WORD(4, 16), EC_WORD(8, 17), EC_EMPTY_WORD },
        .speechLose = { EC_WORD(3, 57), EC_WORD(8, 52), EC_WORD(8, 2), EC_WORD(5, 70), EC_WORD(6, 4), EC_WORD(6, 3) },
        .monSet = gFallarborBattleTentTrainerMons_Brayan,
    },
    [FALLARBOR_TENT_TRAINER_MARIANA] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = __("トレイシー$$$"),
        .speechBefore = { EC_WORD(10, 63), EC_WORD(7, 3), EC_WORD(6, 4), EC_WORD(9, 14), EC_WORD(7, 3), EC_WORD(6, 4) },
        .speechWin = { EC_WORD(5, 61), EC_WORD(7, 3), EC_WORD(6, 4), EC_WORD(7, 49), EC_WORD(13, 48), EC_WORD(8, 62) },
        .speechLose = { EC_WORD(5, 61), EC_WORD(7, 3), EC_WORD(6, 4), EC_WORD(7, 49), EC_WORD(13, 3), EC_WORD(4, 28) },
        .monSet = gFallarborBattleTentTrainerMons_Mariana,
    },
    [FALLARBOR_TENT_TRAINER_SHELDON] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_M,
        .trainerName = __("ロクロウタ$$$"),
        .speechBefore = { EC_WORD(5, 68), EC_WORD(1, 14), EC_WORD(12, 20), EC_WORD(13, 49), EC_WORD(10, 47), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(6, 57), EC_WORD(2, 19), EC_WORD(6, 7), EC_WORD(6, 57), EC_WORD(3, 59), EC_WORD(6, 7) },
        .speechLose = { EC_WORD(7, 16), EC_WORD(11, 19), EC_WORD(8, 2), EC_WORD(12, 13), EC_WORD(8, 17), EC_WORD(7, 8) },
        .monSet = gFallarborBattleTentTrainerMons_Sheldon,
    },
    [FALLARBOR_TENT_TRAINER_GIANNA] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_F,
        .trainerName = __("チヨ$$$$$$"),
        .speechBefore = { EC_WORD(6, 38), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(16, 33), EC_WORD(1, 14), EC_WORD(12, 44) },
        .speechWin = { EC_WORD(2, 71), EC_WORD(11, 40), EC_WORD(5, 68), EC_WORD(6, 45), EC_WORD(6, 6), EC_EMPTY_WORD },
        .speechLose = { EC_WORD(5, 6), EC_WORD(1, 14), EC_EMPTY_WORD, EC_WORD(9, 22), EC_WORD(8, 43), EC_WORD(6, 2) },
        .monSet = gFallarborBattleTentTrainerMons_Gianna,
    },
    [FALLARBOR_TENT_TRAINER_YAHIR] = {
        .facilityClass = FACILITY_CLASS_EXPERT_M,
        .trainerName = __("ミツテル$$$$"),
        .speechBefore = { EC_WORD(5, 30), EC_WORD(6, 6), EC_WORD(6, 6), EC_WORD(6, 6), EC_WORD(6, 6), EC_WORD(3, 17) },
        .speechWin = { EC_WORD(16, 30), EC_WORD(8, 2), EC_WORD(6, 6), EC_WORD(7, 54), EC_WORD(3, 40), EC_WORD(8, 11) },
        .speechLose = { EC_WORD(16, 30), EC_WORD(6, 4), EC_EMPTY_WORD, EC_WORD(16, 30), EC_WORD(8, 11), EC_WORD(6, 6) },
        .monSet = gFallarborBattleTentTrainerMons_Yahir,
    },
    [FALLARBOR_TENT_TRAINER_BRITNEY] = {
        .facilityClass = FACILITY_CLASS_EXPERT_F,
        .trainerName = __("ウブメ$$$$$"),
        .speechBefore = { EC_WORD(15, 0), EC_WORD(7, 7), EC_WORD(3, 32), EC_WORD(1, 11), EC_WORD(10, 67), EC_WORD(8, 52) },
        .speechWin = { EC_WORD(4, 27), EC_WORD(6, 7), EC_EMPTY_WORD, EC_WORD(10, 51), EC_WORD(8, 52), EC_EMPTY_WORD },
        .speechLose = { EC_WORD(2, 21), EC_WORD(8, 52), EC_WORD(6, 8), EC_WORD(7, 14), EC_WORD(1, 1), EC_WORD(8, 11) },
        .monSet = gFallarborBattleTentTrainerMons_Britney,
    },
    [FALLARBOR_TENT_TRAINER_HECTER] = {
        .facilityClass = FACILITY_CLASS_YOUNGSTER,
        .trainerName = __("ワカト$$$$$"),
        .speechBefore = { EC_WORD(16, 31), EC_WORD(2, 105), EC_WORD(8, 17), EC_WORD(7, 18), EC_WORD(19, 237), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(9, 60), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(19, 237), EC_WORD(13, 47), EC_WORD(8, 17) },
        .speechLose = { EC_WORD(6, 59), EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD(5, 30), EC_WORD(19, 102), EC_WORD(8, 17) },
        .monSet = gFallarborBattleTentTrainerMons_Hecter,
    },
    [FALLARBOR_TENT_TRAINER_TANNOR] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = __("ナガアキ$$$$"),
        .speechBefore = { EC_WORD(6, 44), EC_WORD(6, 8), EC_WORD(6, 1), EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD },
        .speechWin = { EC_WORD(10, 5), EC_WORD(11, 47), EC_WORD(8, 2), EC_WORD(10, 28), EC_WORD(4, 37), EC_WORD(6, 8) },
        .speechLose = { EC_WORD(6, 44), EC_WORD(6, 44), EC_WORD(6, 8), EC_WORD(13, 0), EC_WORD(8, 2), EC_WORD(6, 3) },
        .monSet = gFallarborBattleTentTrainerMons_Tannor,
    },
    [FALLARBOR_TENT_TRAINER_BENJI] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = __("セス$$$$$$"),
        .speechBefore = { EC_WORD(2, 64), EC_WORD(8, 47), EC_EMPTY_WORD, EC_WORD(9, 25), EC_WORD(4, 26), EC_WORD(6, 8) },
        .speechWin = { EC_WORD(4, 11), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(5, 53), EC_WORD(10, 62), EC_WORD(8, 16) },
        .speechLose = { EC_WORD(10, 54), EC_WORD(4, 26), EC_EMPTY_WORD, EC_WORD(9, 14), EC_WORD(4, 26), EC_EMPTY_WORD },
        .monSet = gFallarborBattleTentTrainerMons_Benji,
    },
    [FALLARBOR_TENT_TRAINER_RORY] = {
        .facilityClass = FACILITY_CLASS_NINJA_BOY,
        .trainerName = __("クビリ$$$$$"),
        .speechBefore = { EC_WORD(18, 253), EC_WORD(4, 26), EC_WORD(6, 1), EC_WORD(19, 191), EC_WORD(8, 17), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(8, 18), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(7, 19), EC_WORD(18, 253), EC_WORD(4, 26) },
        .speechLose = { EC_WORD(3, 45), EC_WORD(6, 1), EC_EMPTY_WORD, EC_WORD(11, 31), EC_WORD(8, 55), EC_EMPTY_WORD },
        .monSet = gFallarborBattleTentTrainerMons_Rory,
    },
    [FALLARBOR_TENT_TRAINER_ELEANOR] = {
        .facilityClass = FACILITY_CLASS_PARASOL_LADY,
        .trainerName = __("ルキノ$$$$$"),
        .speechBefore = { EC_WORD(9, 3), EC_WORD(8, 52), EC_WORD(6, 1), EC_WORD(2, 51), EC_WORD(12, 33), EC_EMPTY_WORD },
        .speechWin = { EC_WORD(19, 287), EC_WORD(13, 51), EC_WORD(7, 31), EC_WORD(10, 5), EC_WORD(8, 63), EC_WORD(8, 51) },
        .speechLose = { EC_WORD(10, 47), EC_WORD(8, 53), EC_EMPTY_WORD, EC_WORD(2, 51), EC_WORD(12, 33), EC_EMPTY_WORD },
        .monSet = gFallarborBattleTentTrainerMons_Eleanor,
    },
    [FALLARBOR_TENT_TRAINER_EVELYN] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_F,
        .trainerName = __("ウタ$$$$$$"),
        .speechBefore = { EC_WORD(5, 10), EC_WORD(8, 52), EC_WORD(13, 37), EC_WORD(10, 57), EC_WORD(10, 12), EC_WORD(7, 23) },
        .speechWin = { EC_WORD(10, 12), EC_WORD(1, 9), EC_WORD(6, 1), EC_WORD(10, 57), EC_WORD(1, 9), EC_WORD(8, 62) },
        .speechLose = { EC_WORD(9, 59), EC_WORD(9, 59), EC_WORD(6, 1), EC_WORD(5, 10), EC_WORD(9, 22), EC_WORD(6, 1) },
        .monSet = gFallarborBattleTentTrainerMons_Evelyn,
    },
    [FALLARBOR_TENT_TRAINER_ARIELLE] = {
        .facilityClass = FACILITY_CLASS_PICNICKER,
        .trainerName = __("タニシ$$$$$"),
        .speechBefore = { EC_WORD(16, 28), EC_WORD(7, 23), EC_EMPTY_WORD, EC_WORD(9, 16), EC_WORD(8, 62), EC_EMPTY_WORD },
        .speechWin = { EC_WORD(16, 28), EC_WORD(7, 23), EC_EMPTY_WORD, EC_WORD(10, 28), EC_WORD(8, 48), EC_WORD(6, 1) },
        .speechLose = { EC_WORD(11, 73), EC_WORD(10, 47), EC_WORD(6, 1), EC_WORD(16, 28), EC_WORD(8, 46), EC_WORD(6, 1) },
        .monSet = gFallarborBattleTentTrainerMons_Arielle,
    },
    [FALLARBOR_TENT_TRAINER_CONNAR] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = __("タカヒサ$$$$"),
        .speechBefore = { EC_WORD(7, 44), EC_WORD(9, 59), EC_WORD(8, 62), EC_WORD(2, 52), EC_WORD(10, 47), EC_WORD(7, 8) },
        .speechWin = { EC_WORD(15, 0), EC_WORD(6, 4), EC_WORD(5, 30), EC_WORD(9, 39), EC_WORD(8, 2), EC_WORD(4, 26) },
        .speechLose = { EC_WORD(4, 16), EC_WORD(6, 8), EC_EMPTY_WORD, EC_WORD(4, 0), EC_WORD(6, 8), EC_EMPTY_WORD },
        .monSet = gFallarborBattleTentTrainerMons_Connar,
    },
    [FALLARBOR_TENT_TRAINER_MAURICE] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = __("クルゾウ$$$$"),
        .speechBefore = { EC_WORD(12, 42), EC_WORD(10, 47), EC_WORD(6, 1), EC_WORD(12, 27), EC_WORD(10, 47), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(1, 14), EC_WORD(7, 22), EC_EMPTY_WORD, EC_WORD(10, 12), EC_WORD(10, 4), EC_WORD(6, 1) },
        .speechLose = { EC_WORD(12, 3), EC_WORD(10, 47), EC_WORD(6, 1), EC_WORD(10, 24), EC_WORD(10, 47), EC_WORD(6, 1) },
        .monSet = gFallarborBattleTentTrainerMons_Maurice,
    },
    [FALLARBOR_TENT_TRAINER_KIANNA] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = __("カリア$$$$$"),
        .speechBefore = { EC_WORD(12, 26), EC_WORD(6, 3), EC_EMPTY_WORD, EC_WORD(10, 55), EC_WORD(4, 3), EC_WORD(6, 1) },
        .speechWin = { EC_WORD(10, 55), EC_WORD(13, 10), EC_WORD(6, 38), EC_WORD(9, 59), EC_WORD(4, 26), EC_WORD(6, 8) },
        .speechLose = { EC_WORD(2, 21), EC_WORD(6, 4), EC_WORD(14, 5), EC_WORD(10, 11), EC_WORD(12, 26), EC_WORD(9, 3) },
        .monSet = gFallarborBattleTentTrainerMons_Kianna,
    },
};

const struct FacilityMon gFallarborBattleTentMons[NUM_FALLARBOR_TENT_MONS] =
{
    [FALLARBOR_TENT_MON_NUMEL] = {
        .species = SPECIES_NUMEL,
        .moves = {MOVE_GROWL, MOVE_FLAMETHROWER, MOVE_TACKLE, MOVE_SUNNY_DAY},
        .itemTableId = BATTLE_FRONTIER_ITEM_CHARCOAL,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_QUIET
    },
    [FALLARBOR_TENT_MON_LINOONE_1] = {
        .species = SPECIES_LINOONE,
        .moves = {MOVE_ODOR_SLEUTH, MOVE_COVET, MOVE_ROCK_SMASH, MOVE_CHARM},
        .itemTableId = BATTLE_FRONTIER_ITEM_SILK_SCARF,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE,
        .nature = NATURE_SASSY
    },
    [FALLARBOR_TENT_MON_PLUSLE] = {
        .species = SPECIES_PLUSLE,
        .moves = {MOVE_SPARK, MOVE_GROWL, MOVE_QUICK_ATTACK, MOVE_FAKE_TEARS},
        .itemTableId = BATTLE_FRONTIER_ITEM_MENTAL_HERB,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED,
        .nature = NATURE_MODEST
    },
    [FALLARBOR_TENT_MON_POOCHYENA] = {
        .species = SPECIES_POOCHYENA,
        .moves = {MOVE_YAWN, MOVE_ODOR_SLEUTH, MOVE_HOWL, MOVE_FRUSTRATION},
        .itemTableId = BATTLE_FRONTIER_ITEM_LEPPA_BERRY,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_NAUGHTY
    },
    [FALLARBOR_TENT_MON_KECLEON] = {
        .species = SPECIES_KECLEON,
        .moves = {MOVE_LICK, MOVE_SLASH, MOVE_FAINT_ATTACK, MOVE_PSYBEAM},
        .itemTableId = BATTLE_FRONTIER_ITEM_WIKI_BERRY,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_MODEST
    },
    [FALLARBOR_TENT_MON_MAGIKARP] = {
        .species = SPECIES_MAGIKARP,
        .moves = {MOVE_SPLASH, MOVE_TACKLE, MOVE_FLAIL, MOVE_NONE},
        .itemTableId = BATTLE_FRONTIER_ITEM_DRAGON_SCALE,
        .evSpread = F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_QUIRKY
    },
    [FALLARBOR_TENT_MON_SOLROCK] = {
        .species = SPECIES_SOLROCK,
        .moves = {MOVE_ROCK_THROW, MOVE_FLASH, MOVE_SANDSTORM, MOVE_PSYWAVE},
        .itemTableId = BATTLE_FRONTIER_ITEM_HARD_STONE,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_SASSY
    },
    [FALLARBOR_TENT_MON_MAKUHITA] = {
        .species = SPECIES_MAKUHITA,
        .moves = {MOVE_DETECT, MOVE_ARM_THRUST, MOVE_FAKE_OUT, MOVE_SMELLING_SALT},
        .itemTableId = BATTLE_FRONTIER_ITEM_BLACK_BELT,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_ADAMANT
    },
    [FALLARBOR_TENT_MON_MACHOKE] = {
        .species = SPECIES_MACHOKE,
        .moves = {MOVE_COUNTER, MOVE_REVENGE, MOVE_BULK_UP, MOVE_FOCUS_ENERGY},
        .itemTableId = BATTLE_FRONTIER_ITEM_SCOPE_LENS,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_NAIVE
    },
    [FALLARBOR_TENT_MON_NINCADA] = {
        .species = SPECIES_NINCADA,
        .moves = {MOVE_FURY_SWIPES, MOVE_ENDURE, MOVE_MUD_SLAP, MOVE_DIG},
        .itemTableId = BATTLE_FRONTIER_ITEM_LUM_BERRY,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_SERIOUS
    },
    [FALLARBOR_TENT_MON_BEAUTIFLY] = {
        .species = SPECIES_BEAUTIFLY,
        .moves = {MOVE_FLASH, MOVE_MORNING_SUN, MOVE_HARDEN, MOVE_MEGA_DRAIN},
        .itemTableId = BATTLE_FRONTIER_ITEM_BRIGHT_POWDER,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_SPEED | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK,
        .nature = NATURE_QUIRKY
    },
    [FALLARBOR_TENT_MON_DUSTOX] = {
        .species = SPECIES_DUSTOX,
        .moves = {MOVE_MOONLIGHT, MOVE_HARDEN, MOVE_POISON_STING, MOVE_PSYBEAM},
        .itemTableId = BATTLE_FRONTIER_ITEM_FOCUS_BAND,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_SPEED | F_EV_SPREAD_DEFENSE,
        .nature = NATURE_DOCILE
    },
    [FALLARBOR_TENT_MON_ILLUMISE] = {
        .species = SPECIES_ILLUMISE,
        .moves = {MOVE_METRONOME, MOVE_FLATTER, MOVE_WISH, MOVE_ATTRACT},
        .itemTableId = BATTLE_FRONTIER_ITEM_SALAC_BERRY,
        .evSpread = F_EV_SPREAD_DEFENSE | F_EV_SPREAD_ATTACK,
        .nature = NATURE_ADAMANT
    },
    [FALLARBOR_TENT_MON_VOLBEAT] = {
        .species = SPECIES_VOLBEAT,
        .moves = {MOVE_TACKLE, MOVE_MOONLIGHT, MOVE_SIGNAL_BEAM, MOVE_TAIL_GLOW},
        .itemTableId = BATTLE_FRONTIER_ITEM_LEPPA_BERRY,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_ADAMANT
    },
    [FALLARBOR_TENT_MON_NINJASK_1] = {
        .species = SPECIES_NINJASK,
        .moves = {MOVE_DOUBLE_TEAM, MOVE_PROTECT, MOVE_DIG, MOVE_SAND_ATTACK},
        .itemTableId = BATTLE_FRONTIER_ITEM_PETAYA_BERRY,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_SPEED | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_TIMID
    },
    [FALLARBOR_TENT_MON_NINJASK_2] = {
        .species = SPECIES_NINJASK,
        .moves = {MOVE_SWORDS_DANCE, MOVE_CUT, MOVE_FURY_CUTTER, MOVE_LEECH_LIFE},
        .itemTableId = BATTLE_FRONTIER_ITEM_SILVER_POWDER,
        .evSpread = F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_ADAMANT
    },
    [FALLARBOR_TENT_MON_ARON_1] = {
        .species = SPECIES_ARON,
        .moves = {MOVE_METAL_CLAW, MOVE_PROTECT, MOVE_SHOCK_WAVE, MOVE_METAL_SOUND},
        .itemTableId = BATTLE_FRONTIER_ITEM_SCOPE_LENS,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_LONELY
    },
    [FALLARBOR_TENT_MON_ARON_2] = {
        .species = SPECIES_ARON,
        .moves = {MOVE_SECRET_POWER, MOVE_METAL_CLAW, MOVE_IRON_DEFENSE, MOVE_MUD_SLAP},
        .itemTableId = BATTLE_FRONTIER_ITEM_SITRUS_BERRY,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED,
        .nature = NATURE_GENTLE
    },
    [FALLARBOR_TENT_MON_ELECTRIKE] = {
        .species = SPECIES_ELECTRIKE,
        .moves = {MOVE_CRUNCH, MOVE_THUNDER_WAVE, MOVE_HOWL, MOVE_QUICK_ATTACK},
        .itemTableId = BATTLE_FRONTIER_ITEM_SEA_INCENSE,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_HASTY
    },
    [FALLARBOR_TENT_MON_MAGNEMITE] = {
        .species = SPECIES_MAGNEMITE,
        .moves = {MOVE_THUNDER_WAVE, MOVE_SUPERSONIC, MOVE_ENDURE, MOVE_SPARK},
        .itemTableId = BATTLE_FRONTIER_ITEM_MAGNET,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_QUIET
    },
    [FALLARBOR_TENT_MON_VOLTORB] = {
        .species = SPECIES_VOLTORB,
        .moves = {MOVE_CHARGE, MOVE_SPARK, MOVE_SCREECH, MOVE_SONIC_BOOM},
        .itemTableId = BATTLE_FRONTIER_ITEM_ASPEAR_BERRY,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED,
        .nature = NATURE_MODEST
    },
    [FALLARBOR_TENT_MON_WHISMUR] = {
        .species = SPECIES_WHISMUR,
        .moves = {MOVE_REST, MOVE_SLEEP_TALK, MOVE_HYPER_VOICE, MOVE_ATTRACT},
        .itemTableId = BATTLE_FRONTIER_ITEM_LAX_INCENSE,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_ADAMANT
    },
    [FALLARBOR_TENT_MON_LOUDRED] = {
        .species = SPECIES_LOUDRED,
        .moves = {MOVE_STOMP, MOVE_REST, MOVE_SCREECH, MOVE_UPROAR},
        .itemTableId = BATTLE_FRONTIER_ITEM_CHESTO_BERRY,
        .evSpread = F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_ADAMANT
    },
    [FALLARBOR_TENT_MON_LINOONE_2] = {
        .species = SPECIES_LINOONE,
        .moves = {MOVE_FURY_SWIPES, MOVE_SAND_ATTACK, MOVE_SHOCK_WAVE, MOVE_GROWL},
        .itemTableId = BATTLE_FRONTIER_ITEM_MAGNET,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_MODEST
    },
    [FALLARBOR_TENT_MON_MIGHTYENA] = {
        .species = SPECIES_MIGHTYENA,
        .moves = {MOVE_SAND_ATTACK, MOVE_HOWL, MOVE_SWAGGER, MOVE_SECRET_POWER},
        .itemTableId = BATTLE_FRONTIER_ITEM_KINGS_ROCK,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_JOLLY
    },
    [FALLARBOR_TENT_MON_SWABLU] = {
        .species = SPECIES_SWABLU,
        .moves = {MOVE_TAKE_DOWN, MOVE_SING, MOVE_GROWL, MOVE_SAFEGUARD},
        .itemTableId = BATTLE_FRONTIER_ITEM_FOCUS_BAND,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_QUIRKY
    },
    [FALLARBOR_TENT_MON_SKARMORY] = {
        .species = SPECIES_SKARMORY,
        .moves = {MOVE_AGILITY, MOVE_STEEL_WING, MOVE_SAND_ATTACK, MOVE_TORMENT},
        .itemTableId = BATTLE_FRONTIER_ITEM_METAL_COAT,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_BOLD
    },
    [FALLARBOR_TENT_MON_GOLBAT] = {
        .species = SPECIES_GOLBAT,
        .moves = {MOVE_CONFUSE_RAY, MOVE_BITE, MOVE_DOUBLE_TEAM, MOVE_SUBSTITUTE},
        .itemTableId = BATTLE_FRONTIER_ITEM_PETAYA_BERRY,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_BOLD
    },
    [FALLARBOR_TENT_MON_WINGULL] = {
        .species = SPECIES_WINGULL,
        .moves = {MOVE_WING_ATTACK, MOVE_HAIL, MOVE_DOUBLE_TEAM, MOVE_SUPERSONIC},
        .itemTableId = BATTLE_FRONTIER_ITEM_RAWST_BERRY,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_SPEED,
        .nature = NATURE_MODEST
    },
    [FALLARBOR_TENT_MON_PELIPPER] = {
        .species = SPECIES_PELIPPER,
        .moves = {MOVE_TWISTER, MOVE_ICY_WIND, MOVE_DOUBLE_TEAM, MOVE_WATER_GUN},
        .itemTableId = BATTLE_FRONTIER_ITEM_DRAGON_FANG,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_ADAMANT
    },
    [FALLARBOR_TENT_MON_BARBOACH] = {
        .species = SPECIES_BARBOACH,
        .moves = {MOVE_SPARK, MOVE_WATER_GUN, MOVE_EARTHQUAKE, MOVE_WATER_SPORT},
        .itemTableId = BATTLE_FRONTIER_ITEM_LIECHI_BERRY,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_MODEST
    },
    [FALLARBOR_TENT_MON_WAILMER] = {
        .species = SPECIES_WAILMER,
        .moves = {MOVE_WATER_PULSE, MOVE_RAIN_DANCE, MOVE_SPLASH, MOVE_CURSE},
        .itemTableId = BATTLE_FRONTIER_ITEM_KINGS_ROCK,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_ATTACK,
        .nature = NATURE_QUIET
    },
    [FALLARBOR_TENT_MON_MARILL] = {
        .species = SPECIES_MARILL,
        .moves = {MOVE_DEFENSE_CURL, MOVE_ROLLOUT, MOVE_BUBBLE_BEAM, MOVE_ATTRACT},
        .itemTableId = BATTLE_FRONTIER_ITEM_HARD_STONE,
        .evSpread = F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_ADAMANT
    },
    [FALLARBOR_TENT_MON_GOLDEEN_1] = {
        .species = SPECIES_GOLDEEN,
        .moves = {MOVE_WATERFALL, MOVE_RAIN_DANCE, MOVE_FLAIL, MOVE_PROTECT},
        .itemTableId = BATTLE_FRONTIER_ITEM_GANLON_BERRY,
        .evSpread = F_EV_SPREAD_SP_ATTACK | F_EV_SPREAD_ATTACK,
        .nature = NATURE_HASTY
    },
    [FALLARBOR_TENT_MON_GOLDEEN_2] = {
        .species = SPECIES_GOLDEEN,
        .moves = {MOVE_SLEEP_TALK, MOVE_HORN_DRILL, MOVE_REST, MOVE_SUPERSONIC},
        .itemTableId = BATTLE_FRONTIER_ITEM_MENTAL_HERB,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_CAREFUL
    },
    [FALLARBOR_TENT_MON_TRAPINCH] = {
        .species = SPECIES_TRAPINCH,
        .moves = {MOVE_RETURN, MOVE_SAND_ATTACK, MOVE_ATTRACT, MOVE_STRENGTH},
        .itemTableId = BATTLE_FRONTIER_ITEM_MAGO_BERRY,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_ADAMANT
    },
    [FALLARBOR_TENT_MON_BALTOY] = {
        .species = SPECIES_BALTOY,
        .moves = {MOVE_SELF_DESTRUCT, MOVE_SANDSTORM, MOVE_RAPID_SPIN, MOVE_MIMIC},
        .itemTableId = BATTLE_FRONTIER_ITEM_SCOPE_LENS,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_JOLLY
    },
    [FALLARBOR_TENT_MON_GRAVELER] = {
        .species = SPECIES_GRAVELER,
        .moves = {MOVE_ROCK_BLAST, MOVE_DEFENSE_CURL, MOVE_MAGNITUDE, MOVE_MUD_SPORT},
        .itemTableId = BATTLE_FRONTIER_ITEM_HARD_STONE,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_ADAMANT
    },
    [FALLARBOR_TENT_MON_SANDSHREW] = {
        .species = SPECIES_SANDSHREW,
        .moves = {MOVE_SAND_TOMB, MOVE_SANDSTORM, MOVE_DOUBLE_TEAM, MOVE_FOCUS_PUNCH},
        .itemTableId = BATTLE_FRONTIER_ITEM_SOFT_SAND,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_JOLLY
    },
    [FALLARBOR_TENT_MON_SWALOT] = {
        .species = SPECIES_SWALOT,
        .moves = {MOVE_YAWN, MOVE_ENCORE, MOVE_BULLET_SEED, MOVE_SLUDGE},
        .itemTableId = BATTLE_FRONTIER_ITEM_SCOPE_LENS,
        .evSpread = F_EV_SPREAD_ATTACK | F_EV_SPREAD_HP,
        .nature = NATURE_BRAVE
    },
    [FALLARBOR_TENT_MON_SHROOMISH] = {
        .species = SPECIES_SHROOMISH,
        .moves = {MOVE_HEADBUTT, MOVE_SPORE, MOVE_SWAGGER, MOVE_LEECH_SEED},
        .itemTableId = BATTLE_FRONTIER_ITEM_QUICK_CLAW,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_IMPISH
    },
    [FALLARBOR_TENT_MON_KIRLIA] = {
        .species = SPECIES_KIRLIA,
        .moves = {MOVE_HYPNOSIS, MOVE_GROWL, MOVE_ATTRACT, MOVE_DREAM_EATER},
        .itemTableId = BATTLE_FRONTIER_ITEM_SITRUS_BERRY,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_ATTACK,
        .nature = NATURE_ADAMANT
    },
    [FALLARBOR_TENT_MON_LOMBRE] = {
        .species = SPECIES_LOMBRE,
        .moves = {MOVE_NATURE_POWER, MOVE_WATER_GUN, MOVE_RAIN_DANCE, MOVE_FLASH},
        .itemTableId = BATTLE_FRONTIER_ITEM_LEFTOVERS,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_BASHFUL
    },
    [FALLARBOR_TENT_MON_NUZLEAF] = {
        .species = SPECIES_NUZLEAF,
        .moves = {MOVE_NATURE_POWER, MOVE_TORMENT, MOVE_SWAGGER, MOVE_REST},
        .itemTableId = BATTLE_FRONTIER_ITEM_CHESTO_BERRY,
        .evSpread = F_EV_SPREAD_SPEED | F_EV_SPREAD_ATTACK,
        .nature = NATURE_ADAMANT
    },
    [FALLARBOR_TENT_MON_CACNEA] = {
        .species = SPECIES_CACNEA,
        .moves = {MOVE_SANDSTORM, MOVE_NEEDLE_ARM, MOVE_TEETER_DANCE, MOVE_LEECH_SEED},
        .itemTableId = BATTLE_FRONTIER_ITEM_BRIGHT_POWDER,
        .evSpread = F_EV_SPREAD_SP_DEFENSE | F_EV_SPREAD_SPEED | F_EV_SPREAD_DEFENSE | F_EV_SPREAD_HP,
        .nature = NATURE_ADAMANT
    }
};
