// Pokédex data in JP ROM order.
// JP retains its original compact PokedexEntry layout; do not copy US bytes.

const struct PokedexEntry gPokedexEntries[] =
{
    // 0x54069C
    [NATIONAL_DEX_NONE] =
    {
        .categoryName = __("みかくにん"),
        .height = 0,
        .weight = 0,
        .description = gDummyPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5406B8
    [NATIONAL_DEX_BULBASAUR] =
    {
        .categoryName = __("たね"),
        .height = 7,
        .weight = 69,
        .description = gBulbasaurPokedexText,
        .unused = 0,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5406D4
    [NATIONAL_DEX_IVYSAUR] =
    {
        .categoryName = __("たね"),
        .height = 10,
        .weight = 130,
        .description = gIvysaurPokedexText,
        .unused = 0,
        .pokemonScale = 335,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5406F0
    [NATIONAL_DEX_VENUSAUR] =
    {
        .categoryName = __("たね"),
        .height = 20,
        .weight = 1000,
        .description = gVenusaurPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 388,
        .trainerOffset = 6,
    },

    // 0x54070C
    [NATIONAL_DEX_CHARMANDER] =
    {
        .categoryName = __("とかげ"),
        .height = 6,
        .weight = 85,
        .description = gCharmanderPokedexText,
        .unused = 0,
        .pokemonScale = 444,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540728
    [NATIONAL_DEX_CHARMELEON] =
    {
        .categoryName = __("かえん"),
        .height = 11,
        .weight = 190,
        .description = gCharmeleonPokedexText,
        .unused = 0,
        .pokemonScale = 302,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540744
    [NATIONAL_DEX_CHARIZARD] =
    {
        .categoryName = __("かえん"),
        .height = 17,
        .weight = 905,
        .description = gCharizardPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 302,
        .trainerOffset = 3,
    },

    // 0x540760
    [NATIONAL_DEX_SQUIRTLE] =
    {
        .categoryName = __("かめのこ"),
        .height = 5,
        .weight = 90,
        .description = gSquirtlePokedexText,
        .unused = 0,
        .pokemonScale = 412,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x54077C
    [NATIONAL_DEX_WARTORTLE] =
    {
        .categoryName = __("かめ"),
        .height = 10,
        .weight = 225,
        .description = gWartortlePokedexText,
        .unused = 0,
        .pokemonScale = 332,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540798
    [NATIONAL_DEX_BLASTOISE] =
    {
        .categoryName = __("こうら"),
        .height = 16,
        .weight = 855,
        .description = gBlastoisePokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = -1,
        .trainerScale = 293,
        .trainerOffset = 2,
    },

    // 0x5407B4
    [NATIONAL_DEX_CATERPIE] =
    {
        .categoryName = __("いもむし"),
        .height = 3,
        .weight = 29,
        .description = gCaterpiePokedexText,
        .unused = 0,
        .pokemonScale = 549,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5407D0
    [NATIONAL_DEX_METAPOD] =
    {
        .categoryName = __("さなぎ"),
        .height = 7,
        .weight = 99,
        .description = gMetapodPokedexText,
        .unused = 0,
        .pokemonScale = 350,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5407EC
    [NATIONAL_DEX_BUTTERFREE] =
    {
        .categoryName = __("ちょうちょ"),
        .height = 11,
        .weight = 320,
        .description = gButterfreePokedexText,
        .unused = 0,
        .pokemonScale = 312,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540808
    [NATIONAL_DEX_WEEDLE] =
    {
        .categoryName = __("けむし"),
        .height = 3,
        .weight = 32,
        .description = gWeedlePokedexText,
        .unused = 0,
        .pokemonScale = 455,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540824
    [NATIONAL_DEX_KAKUNA] =
    {
        .categoryName = __("さなぎ"),
        .height = 6,
        .weight = 100,
        .description = gKakunaPokedexText,
        .unused = 0,
        .pokemonScale = 424,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540840
    [NATIONAL_DEX_BEEDRILL] =
    {
        .categoryName = __("どくばち"),
        .height = 10,
        .weight = 295,
        .description = gBeedrillPokedexText,
        .unused = 0,
        .pokemonScale = 366,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x54085C
    [NATIONAL_DEX_PIDGEY] =
    {
        .categoryName = __("ことり"),
        .height = 3,
        .weight = 18,
        .description = gPidgeyPokedexText,
        .unused = 0,
        .pokemonScale = 508,
        .pokemonOffset = -3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540878
    [NATIONAL_DEX_PIDGEOTTO] =
    {
        .categoryName = __("とり"),
        .height = 11,
        .weight = 300,
        .description = gPidgeottoPokedexText,
        .unused = 0,
        .pokemonScale = 331,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540894
    [NATIONAL_DEX_PIDGEOT] =
    {
        .categoryName = __("とり"),
        .height = 15,
        .weight = 395,
        .description = gPidgeotPokedexText,
        .unused = 0,
        .pokemonScale = 269,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5408B0
    [NATIONAL_DEX_RATTATA] =
    {
        .categoryName = __("ねずみ"),
        .height = 3,
        .weight = 35,
        .description = gRattataPokedexText,
        .unused = 0,
        .pokemonScale = 481,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5408CC
    [NATIONAL_DEX_RATICATE] =
    {
        .categoryName = __("ねずみ"),
        .height = 7,
        .weight = 185,
        .description = gRaticatePokedexText,
        .unused = 0,
        .pokemonScale = 459,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5408E8
    [NATIONAL_DEX_SPEAROW] =
    {
        .categoryName = __("ことり"),
        .height = 3,
        .weight = 20,
        .description = gSpearowPokedexText,
        .unused = 0,
        .pokemonScale = 571,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540904
    [NATIONAL_DEX_FEAROW] =
    {
        .categoryName = __("くちばし"),
        .height = 12,
        .weight = 380,
        .description = gFearowPokedexText,
        .unused = 0,
        .pokemonScale = 278,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540920
    [NATIONAL_DEX_EKANS] =
    {
        .categoryName = __("へび"),
        .height = 20,
        .weight = 69,
        .description = gEkansPokedexText,
        .unused = 0,
        .pokemonScale = 298,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x54093C
    [NATIONAL_DEX_ARBOK] =
    {
        .categoryName = __("コブラ"),
        .height = 35,
        .weight = 650,
        .description = gArbokPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 296,
        .trainerOffset = 2,
    },

    // 0x540958
    [NATIONAL_DEX_PIKACHU] =
    {
        .categoryName = __("ねずみ"),
        .height = 4,
        .weight = 60,
        .description = gPikachuPokedexText,
        .unused = 0,
        .pokemonScale = 479,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540974
    [NATIONAL_DEX_RAICHU] =
    {
        .categoryName = __("ねずみ"),
        .height = 8,
        .weight = 300,
        .description = gRaichuPokedexText,
        .unused = 0,
        .pokemonScale = 426,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540990
    [NATIONAL_DEX_SANDSHREW] =
    {
        .categoryName = __("ねずみ"),
        .height = 6,
        .weight = 120,
        .description = gSandshrewPokedexText,
        .unused = 0,
        .pokemonScale = 365,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5409AC
    [NATIONAL_DEX_SANDSLASH] =
    {
        .categoryName = __("ねずみ"),
        .height = 10,
        .weight = 295,
        .description = gSandslashPokedexText,
        .unused = 0,
        .pokemonScale = 341,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5409C8
    [NATIONAL_DEX_NIDORAN_F] =
    {
        .categoryName = __("どくばり"),
        .height = 4,
        .weight = 70,
        .description = gNidoranFPokedexText,
        .unused = 0,
        .pokemonScale = 488,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5409E4
    [NATIONAL_DEX_NIDORINA] =
    {
        .categoryName = __("どくばり"),
        .height = 8,
        .weight = 200,
        .description = gNidorinaPokedexText,
        .unused = 0,
        .pokemonScale = 381,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540A00
    [NATIONAL_DEX_NIDOQUEEN] =
    {
        .categoryName = __("ドリル"),
        .height = 13,
        .weight = 600,
        .description = gNidoqueenPokedexText,
        .unused = 0,
        .pokemonScale = 293,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540A1C
    [NATIONAL_DEX_NIDORAN_M] =
    {
        .categoryName = __("どくばり"),
        .height = 5,
        .weight = 90,
        .description = gNidoranMPokedexText,
        .unused = 0,
        .pokemonScale = 511,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540A38
    [NATIONAL_DEX_NIDORINO] =
    {
        .categoryName = __("どくばり"),
        .height = 9,
        .weight = 195,
        .description = gNidorinoPokedexText,
        .unused = 0,
        .pokemonScale = 408,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540A54
    [NATIONAL_DEX_NIDOKING] =
    {
        .categoryName = __("ドリル"),
        .height = 14,
        .weight = 620,
        .description = gNidokingPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540A70
    [NATIONAL_DEX_CLEFAIRY] =
    {
        .categoryName = __("ようせい"),
        .height = 6,
        .weight = 75,
        .description = gClefairyPokedexText,
        .unused = 0,
        .pokemonScale = 441,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540A8C
    [NATIONAL_DEX_CLEFABLE] =
    {
        .categoryName = __("ようせい"),
        .height = 13,
        .weight = 400,
        .description = gClefablePokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540AA8
    [NATIONAL_DEX_VULPIX] =
    {
        .categoryName = __("きつね"),
        .height = 6,
        .weight = 99,
        .description = gVulpixPokedexText,
        .unused = 0,
        .pokemonScale = 542,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540AC4
    [NATIONAL_DEX_NINETALES] =
    {
        .categoryName = __("きつね"),
        .height = 11,
        .weight = 199,
        .description = gNinetalesPokedexText,
        .unused = 0,
        .pokemonScale = 339,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540AE0
    [NATIONAL_DEX_JIGGLYPUFF] =
    {
        .categoryName = __("ふうせん"),
        .height = 5,
        .weight = 55,
        .description = gJigglypuffPokedexText,
        .unused = 0,
        .pokemonScale = 433,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540AFC
    [NATIONAL_DEX_WIGGLYTUFF] =
    {
        .categoryName = __("ふうせん"),
        .height = 10,
        .weight = 120,
        .description = gWigglytuffPokedexText,
        .unused = 0,
        .pokemonScale = 328,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540B18
    [NATIONAL_DEX_ZUBAT] =
    {
        .categoryName = __("こうもり"),
        .height = 8,
        .weight = 75,
        .description = gZubatPokedexText,
        .unused = 0,
        .pokemonScale = 362,
        .pokemonOffset = -5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540B34
    [NATIONAL_DEX_GOLBAT] =
    {
        .categoryName = __("こうもり"),
        .height = 16,
        .weight = 550,
        .description = gGolbatPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540B50
    [NATIONAL_DEX_ODDISH] =
    {
        .categoryName = __("ざっそう"),
        .height = 5,
        .weight = 54,
        .description = gOddishPokedexText,
        .unused = 0,
        .pokemonScale = 423,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540B6C
    [NATIONAL_DEX_GLOOM] =
    {
        .categoryName = __("ざっそう"),
        .height = 8,
        .weight = 86,
        .description = gGloomPokedexText,
        .unused = 0,
        .pokemonScale = 329,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540B88
    [NATIONAL_DEX_VILEPLUME] =
    {
        .categoryName = __("フラワー"),
        .height = 12,
        .weight = 186,
        .description = gVileplumePokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540BA4
    [NATIONAL_DEX_PARAS] =
    {
        .categoryName = __("きのこ"),
        .height = 3,
        .weight = 54,
        .description = gParasPokedexText,
        .unused = 0,
        .pokemonScale = 593,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540BC0
    [NATIONAL_DEX_PARASECT] =
    {
        .categoryName = __("きのこ"),
        .height = 10,
        .weight = 295,
        .description = gParasectPokedexText,
        .unused = 0,
        .pokemonScale = 307,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540BDC
    [NATIONAL_DEX_VENONAT] =
    {
        .categoryName = __("こんちゅう"),
        .height = 10,
        .weight = 300,
        .description = gVenonatPokedexText,
        .unused = 0,
        .pokemonScale = 360,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = -1,
    },

    // 0x540BF8
    [NATIONAL_DEX_VENOMOTH] =
    {
        .categoryName = __("どくが"),
        .height = 15,
        .weight = 125,
        .description = gVenomothPokedexText,
        .unused = 0,
        .pokemonScale = 285,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 1,
    },

    // 0x540C14
    [NATIONAL_DEX_DIGLETT] =
    {
        .categoryName = __("もぐら"),
        .height = 2,
        .weight = 8,
        .description = gDiglettPokedexText,
        .unused = 0,
        .pokemonScale = 833,
        .pokemonOffset = 25,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540C30
    [NATIONAL_DEX_DUGTRIO] =
    {
        .categoryName = __("もぐら"),
        .height = 7,
        .weight = 333,
        .description = gDugtrioPokedexText,
        .unused = 0,
        .pokemonScale = 406,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540C4C
    [NATIONAL_DEX_MEOWTH] =
    {
        .categoryName = __("ばけねこ"),
        .height = 4,
        .weight = 42,
        .description = gMeowthPokedexText,
        .unused = 0,
        .pokemonScale = 480,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540C68
    [NATIONAL_DEX_PERSIAN] =
    {
        .categoryName = __("シャムネコ"),
        .height = 10,
        .weight = 320,
        .description = gPersianPokedexText,
        .unused = 0,
        .pokemonScale = 320,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540C84
    [NATIONAL_DEX_PSYDUCK] =
    {
        .categoryName = __("あひる"),
        .height = 8,
        .weight = 196,
        .description = gPsyduckPokedexText,
        .unused = 0,
        .pokemonScale = 369,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540CA0
    [NATIONAL_DEX_GOLDUCK] =
    {
        .categoryName = __("あひる"),
        .height = 17,
        .weight = 766,
        .description = gGolduckPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 273,
        .trainerOffset = 1,
    },

    // 0x540CBC
    [NATIONAL_DEX_MANKEY] =
    {
        .categoryName = __("ぶたざる"),
        .height = 5,
        .weight = 280,
        .description = gMankeyPokedexText,
        .unused = 0,
        .pokemonScale = 404,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540CD8
    [NATIONAL_DEX_PRIMEAPE] =
    {
        .categoryName = __("ぶたざる"),
        .height = 10,
        .weight = 320,
        .description = gPrimeapePokedexText,
        .unused = 0,
        .pokemonScale = 326,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540CF4
    [NATIONAL_DEX_GROWLITHE] =
    {
        .categoryName = __("こいぬ"),
        .height = 7,
        .weight = 190,
        .description = gGrowlithePokedexText,
        .unused = 0,
        .pokemonScale = 346,
        .pokemonOffset = 14,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540D10
    [NATIONAL_DEX_ARCANINE] =
    {
        .categoryName = __("でんせつ"),
        .height = 19,
        .weight = 1550,
        .description = gArcaninePokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 312,
        .trainerOffset = 4,
    },

    // 0x540D2C
    [NATIONAL_DEX_POLIWAG] =
    {
        .categoryName = __("おたま"),
        .height = 6,
        .weight = 124,
        .description = gPoliwagPokedexText,
        .unused = 0,
        .pokemonScale = 369,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540D48
    [NATIONAL_DEX_POLIWHIRL] =
    {
        .categoryName = __("おたま"),
        .height = 10,
        .weight = 200,
        .description = gPoliwhirlPokedexText,
        .unused = 0,
        .pokemonScale = 288,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540D64
    [NATIONAL_DEX_POLIWRATH] =
    {
        .categoryName = __("おたま"),
        .height = 13,
        .weight = 540,
        .description = gPoliwrathPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540D80
    [NATIONAL_DEX_ABRA] =
    {
        .categoryName = __("ねんりき"),
        .height = 9,
        .weight = 195,
        .description = gAbraPokedexText,
        .unused = 0,
        .pokemonScale = 363,
        .pokemonOffset = 14,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540D9C
    [NATIONAL_DEX_KADABRA] =
    {
        .categoryName = __("ねんりき"),
        .height = 13,
        .weight = 565,
        .description = gKadabraPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540DB8
    [NATIONAL_DEX_ALAKAZAM] =
    {
        .categoryName = __("ねんりき"),
        .height = 15,
        .weight = 480,
        .description = gAlakazamPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540DD4
    [NATIONAL_DEX_MACHOP] =
    {
        .categoryName = __("かいりき"),
        .height = 8,
        .weight = 195,
        .description = gMachopPokedexText,
        .unused = 0,
        .pokemonScale = 342,
        .pokemonOffset = 14,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540DF0
    [NATIONAL_DEX_MACHOKE] =
    {
        .categoryName = __("かいりき"),
        .height = 15,
        .weight = 705,
        .description = gMachokePokedexText,
        .unused = 0,
        .pokemonScale = 323,
        .pokemonOffset = 9,
        .trainerScale = 257,
        .trainerOffset = 0,
    },

    // 0x540E0C
    [NATIONAL_DEX_MACHAMP] =
    {
        .categoryName = __("かいりき"),
        .height = 16,
        .weight = 1300,
        .description = gMachampPokedexText,
        .unused = 0,
        .pokemonScale = 280,
        .pokemonOffset = 1,
        .trainerScale = 269,
        .trainerOffset = -1,
    },

    // 0x540E28
    [NATIONAL_DEX_BELLSPROUT] =
    {
        .categoryName = __("フラワー"),
        .height = 7,
        .weight = 40,
        .description = gBellsproutPokedexText,
        .unused = 0,
        .pokemonScale = 354,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540E44
    [NATIONAL_DEX_WEEPINBELL] =
    {
        .categoryName = __("ハエとり"),
        .height = 10,
        .weight = 64,
        .description = gWeepinbellPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540E60
    [NATIONAL_DEX_VICTREEBEL] =
    {
        .categoryName = __("ハエとり"),
        .height = 17,
        .weight = 155,
        .description = gVictreebelPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 312,
        .trainerOffset = 3,
    },

    // 0x540E7C
    [NATIONAL_DEX_TENTACOOL] =
    {
        .categoryName = __("くらげ"),
        .height = 9,
        .weight = 455,
        .description = gTentacoolPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540E98
    [NATIONAL_DEX_TENTACRUEL] =
    {
        .categoryName = __("くらげ"),
        .height = 16,
        .weight = 550,
        .description = gTentacruelPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 312,
        .trainerOffset = 1,
    },

    // 0x540EB4
    [NATIONAL_DEX_GEODUDE] =
    {
        .categoryName = __("がんせき"),
        .height = 4,
        .weight = 200,
        .description = gGeodudePokedexText,
        .unused = 0,
        .pokemonScale = 347,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540ED0
    [NATIONAL_DEX_GRAVELER] =
    {
        .categoryName = __("がんせき"),
        .height = 10,
        .weight = 1050,
        .description = gGravelerPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540EEC
    [NATIONAL_DEX_GOLEM] =
    {
        .categoryName = __("メガトン"),
        .height = 14,
        .weight = 3000,
        .description = gGolemPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 296,
        .trainerOffset = 2,
    },

    // 0x540F08
    [NATIONAL_DEX_PONYTA] =
    {
        .categoryName = __("ひのうま"),
        .height = 10,
        .weight = 300,
        .description = gPonytaPokedexText,
        .unused = 0,
        .pokemonScale = 283,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540F24
    [NATIONAL_DEX_RAPIDASH] =
    {
        .categoryName = __("ひのうま"),
        .height = 17,
        .weight = 950,
        .description = gRapidashPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 289,
        .trainerOffset = 1,
    },

    // 0x540F40
    [NATIONAL_DEX_SLOWPOKE] =
    {
        .categoryName = __("まぬけ"),
        .height = 12,
        .weight = 360,
        .description = gSlowpokePokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540F5C
    [NATIONAL_DEX_SLOWBRO] =
    {
        .categoryName = __("やどかり"),
        .height = 16,
        .weight = 785,
        .description = gSlowbroPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 296,
        .trainerOffset = 2,
    },

    // 0x540F78
    [NATIONAL_DEX_MAGNEMITE] =
    {
        .categoryName = __("じしゃく"),
        .height = 3,
        .weight = 60,
        .description = gMagnemitePokedexText,
        .unused = 0,
        .pokemonScale = 288,
        .pokemonOffset = -9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540F94
    [NATIONAL_DEX_MAGNETON] =
    {
        .categoryName = __("じしゃく"),
        .height = 10,
        .weight = 600,
        .description = gMagnetonPokedexText,
        .unused = 0,
        .pokemonScale = 292,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x540FB0
    [NATIONAL_DEX_FARFETCHD] =
    {
        .categoryName = __("かるがも"),
        .height = 8,
        .weight = 150,
        .description = gFarfetchdPokedexText,
        .unused = 0,
        .pokemonScale = 330,
        .pokemonOffset = 2,
        .trainerScale = 293,
        .trainerOffset = 2,
    },

    // 0x540FCC
    [NATIONAL_DEX_DODUO] =
    {
        .categoryName = __("ふたごどり"),
        .height = 14,
        .weight = 392,
        .description = gDoduoPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 257,
        .trainerOffset = -1,
    },

    // 0x540FE8
    [NATIONAL_DEX_DODRIO] =
    {
        .categoryName = __("みつごどり"),
        .height = 18,
        .weight = 852,
        .description = gDodrioPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 268,
        .trainerOffset = 0,
    },

    // 0x541004
    [NATIONAL_DEX_SEEL] =
    {
        .categoryName = __("あしか"),
        .height = 11,
        .weight = 900,
        .description = gSeelPokedexText,
        .unused = 0,
        .pokemonScale = 297,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541020
    [NATIONAL_DEX_DEWGONG] =
    {
        .categoryName = __("あしか"),
        .height = 17,
        .weight = 1200,
        .description = gDewgongPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 275,
        .trainerOffset = 0,
    },

    // 0x54103C
    [NATIONAL_DEX_GRIMER] =
    {
        .categoryName = __("ヘドロ"),
        .height = 9,
        .weight = 300,
        .description = gGrimerPokedexText,
        .unused = 0,
        .pokemonScale = 258,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541058
    [NATIONAL_DEX_MUK] =
    {
        .categoryName = __("ヘドロ"),
        .height = 12,
        .weight = 300,
        .description = gMukPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541074
    [NATIONAL_DEX_SHELLDER] =
    {
        .categoryName = __("2まいがい"),
        .height = 3,
        .weight = 40,
        .description = gShellderPokedexText,
        .unused = 0,
        .pokemonScale = 675,
        .pokemonOffset = 24,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541090
    [NATIONAL_DEX_CLOYSTER] =
    {
        .categoryName = __("2まいがい"),
        .height = 15,
        .weight = 1325,
        .description = gCloysterPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 269,
        .trainerOffset = 1,
    },

    // 0x5410AC
    [NATIONAL_DEX_GASTLY] =
    {
        .categoryName = __("ガスじょう"),
        .height = 13,
        .weight = 1,
        .description = gGastlyPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5410C8
    [NATIONAL_DEX_HAUNTER] =
    {
        .categoryName = __("ガスじょう"),
        .height = 16,
        .weight = 1,
        .description = gHaunterPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 293,
        .trainerOffset = 2,
    },

    // 0x5410E4
    [NATIONAL_DEX_GENGAR] =
    {
        .categoryName = __("シャドー"),
        .height = 15,
        .weight = 405,
        .description = gGengarPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 302,
        .trainerOffset = 2,
    },

    // 0x541100
    [NATIONAL_DEX_ONIX] =
    {
        .categoryName = __("いわへび"),
        .height = 88,
        .weight = 2100,
        .description = gOnixPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 515,
        .trainerOffset = 14,
    },

    // 0x54111C
    [NATIONAL_DEX_DROWZEE] =
    {
        .categoryName = __("さいみん"),
        .height = 10,
        .weight = 324,
        .description = gDrowzeePokedexText,
        .unused = 0,
        .pokemonScale = 274,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541138
    [NATIONAL_DEX_HYPNO] =
    {
        .categoryName = __("さいみん"),
        .height = 16,
        .weight = 756,
        .description = gHypnoPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 257,
        .trainerOffset = 0,
    },

    // 0x541154
    [NATIONAL_DEX_KRABBY] =
    {
        .categoryName = __("さわがに"),
        .height = 4,
        .weight = 65,
        .description = gKrabbyPokedexText,
        .unused = 0,
        .pokemonScale = 469,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541170
    [NATIONAL_DEX_KINGLER] =
    {
        .categoryName = __("はさみ"),
        .height = 13,
        .weight = 600,
        .description = gKinglerPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x54118C
    [NATIONAL_DEX_VOLTORB] =
    {
        .categoryName = __("ボール"),
        .height = 5,
        .weight = 104,
        .description = gVoltorbPokedexText,
        .unused = 0,
        .pokemonScale = 364,
        .pokemonOffset = -8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5411A8
    [NATIONAL_DEX_ELECTRODE] =
    {
        .categoryName = __("ボール"),
        .height = 12,
        .weight = 666,
        .description = gElectrodePokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5411C4
    [NATIONAL_DEX_EXEGGCUTE] =
    {
        .categoryName = __("たまご"),
        .height = 4,
        .weight = 25,
        .description = gExeggcutePokedexText,
        .unused = 0,
        .pokemonScale = 489,
        .pokemonOffset = -4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5411E0
    [NATIONAL_DEX_EXEGGUTOR] =
    {
        .categoryName = __("やしのみ"),
        .height = 20,
        .weight = 1200,
        .description = gExeggutorPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 309,
        .trainerOffset = 5,
    },

    // 0x5411FC
    [NATIONAL_DEX_CUBONE] =
    {
        .categoryName = __("こどく"),
        .height = 4,
        .weight = 65,
        .description = gCubonePokedexText,
        .unused = 0,
        .pokemonScale = 545,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541218
    [NATIONAL_DEX_MAROWAK] =
    {
        .categoryName = __("ほねずき"),
        .height = 10,
        .weight = 450,
        .description = gMarowakPokedexText,
        .unused = 0,
        .pokemonScale = 293,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541234
    [NATIONAL_DEX_HITMONLEE] =
    {
        .categoryName = __("キック"),
        .height = 15,
        .weight = 498,
        .description = gHitmonleePokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 259,
        .trainerOffset = 1,
    },

    // 0x541250
    [NATIONAL_DEX_HITMONCHAN] =
    {
        .categoryName = __("パンチ"),
        .height = 14,
        .weight = 502,
        .description = gHitmonchanPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 277,
        .trainerOffset = 2,
    },

    // 0x54126C
    [NATIONAL_DEX_LICKITUNG] =
    {
        .categoryName = __("なめまわし"),
        .height = 12,
        .weight = 655,
        .description = gLickitungPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541288
    [NATIONAL_DEX_KOFFING] =
    {
        .categoryName = __("どくガス"),
        .height = 6,
        .weight = 10,
        .description = gKoffingPokedexText,
        .unused = 0,
        .pokemonScale = 369,
        .pokemonOffset = -1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5412A4
    [NATIONAL_DEX_WEEZING] =
    {
        .categoryName = __("どくガス"),
        .height = 12,
        .weight = 95,
        .description = gWeezingPokedexText,
        .unused = 0,
        .pokemonScale = 305,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5412C0
    [NATIONAL_DEX_RHYHORN] =
    {
        .categoryName = __("とげとげ"),
        .height = 10,
        .weight = 1150,
        .description = gRhyhornPokedexText,
        .unused = 0,
        .pokemonScale = 267,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5412DC
    [NATIONAL_DEX_RHYDON] =
    {
        .categoryName = __("ドリル"),
        .height = 19,
        .weight = 1200,
        .description = gRhydonPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 299,
        .trainerOffset = 2,
    },

    // 0x5412F8
    [NATIONAL_DEX_CHANSEY] =
    {
        .categoryName = __("たまご"),
        .height = 11,
        .weight = 346,
        .description = gChanseyPokedexText,
        .unused = 0,
        .pokemonScale = 257,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541314
    [NATIONAL_DEX_TANGELA] =
    {
        .categoryName = __("ツルじょう"),
        .height = 10,
        .weight = 350,
        .description = gTangelaPokedexText,
        .unused = 0,
        .pokemonScale = 304,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541330
    [NATIONAL_DEX_KANGASKHAN] =
    {
        .categoryName = __("おやこ"),
        .height = 22,
        .weight = 800,
        .description = gKangaskhanPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 387,
        .trainerOffset = 8,
    },

    // 0x54134C
    [NATIONAL_DEX_HORSEA] =
    {
        .categoryName = __("ドラゴン"),
        .height = 4,
        .weight = 80,
        .description = gHorseaPokedexText,
        .unused = 0,
        .pokemonScale = 399,
        .pokemonOffset = -1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541368
    [NATIONAL_DEX_SEADRA] =
    {
        .categoryName = __("ドラゴン"),
        .height = 12,
        .weight = 250,
        .description = gSeadraPokedexText,
        .unused = 0,
        .pokemonScale = 299,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541384
    [NATIONAL_DEX_GOLDEEN] =
    {
        .categoryName = __("きんぎょ"),
        .height = 6,
        .weight = 150,
        .description = gGoldeenPokedexText,
        .unused = 0,
        .pokemonScale = 379,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5413A0
    [NATIONAL_DEX_SEAKING] =
    {
        .categoryName = __("きんぎょ"),
        .height = 13,
        .weight = 390,
        .description = gSeakingPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5413BC
    [NATIONAL_DEX_STARYU] =
    {
        .categoryName = __("ほしがた"),
        .height = 8,
        .weight = 345,
        .description = gStaryuPokedexText,
        .unused = 0,
        .pokemonScale = 326,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5413D8
    [NATIONAL_DEX_STARMIE] =
    {
        .categoryName = __("なぞの"),
        .height = 11,
        .weight = 800,
        .description = gStarmiePokedexText,
        .unused = 0,
        .pokemonScale = 301,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5413F4
    [NATIONAL_DEX_MR_MIME] =
    {
        .categoryName = __("バリアー"),
        .height = 13,
        .weight = 545,
        .description = gMrMimePokedexText,
        .unused = 0,
        .pokemonScale = 258,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541410
    [NATIONAL_DEX_SCYTHER] =
    {
        .categoryName = __("かまきり"),
        .height = 15,
        .weight = 560,
        .description = gScytherPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 293,
        .trainerOffset = 2,
    },

    // 0x54142C
    [NATIONAL_DEX_JYNX] =
    {
        .categoryName = __("ひとがた"),
        .height = 14,
        .weight = 406,
        .description = gJynxPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 300,
        .trainerOffset = 1,
    },

    // 0x541448
    [NATIONAL_DEX_ELECTABUZZ] =
    {
        .categoryName = __("でんげき"),
        .height = 11,
        .weight = 300,
        .description = gElectabuzzPokedexText,
        .unused = 0,
        .pokemonScale = 351,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541464
    [NATIONAL_DEX_MAGMAR] =
    {
        .categoryName = __("ひふき"),
        .height = 13,
        .weight = 445,
        .description = gMagmarPokedexText,
        .unused = 0,
        .pokemonScale = 277,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541480
    [NATIONAL_DEX_PINSIR] =
    {
        .categoryName = __("くわがた"),
        .height = 15,
        .weight = 550,
        .description = gPinsirPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 257,
        .trainerOffset = 0,
    },

    // 0x54149C
    [NATIONAL_DEX_TAUROS] =
    {
        .categoryName = __("あばれうし"),
        .height = 14,
        .weight = 884,
        .description = gTaurosPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5414B8
    [NATIONAL_DEX_MAGIKARP] =
    {
        .categoryName = __("さかな"),
        .height = 9,
        .weight = 100,
        .description = gMagikarpPokedexText,
        .unused = 0,
        .pokemonScale = 310,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5414D4
    [NATIONAL_DEX_GYARADOS] =
    {
        .categoryName = __("きょうあく"),
        .height = 65,
        .weight = 2350,
        .description = gGyaradosPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 481,
        .trainerOffset = 13,
    },

    // 0x5414F0
    [NATIONAL_DEX_LAPRAS] =
    {
        .categoryName = __("のりもの"),
        .height = 25,
        .weight = 2200,
        .description = gLaprasPokedexText,
        .unused = 0,
        .pokemonScale = 257,
        .pokemonOffset = 10,
        .trainerScale = 423,
        .trainerOffset = 8,
    },

    // 0x54150C
    [NATIONAL_DEX_DITTO] =
    {
        .categoryName = __("へんしん"),
        .height = 3,
        .weight = 40,
        .description = gDittoPokedexText,
        .unused = 0,
        .pokemonScale = 633,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541528
    [NATIONAL_DEX_EEVEE] =
    {
        .categoryName = __("しんか"),
        .height = 3,
        .weight = 65,
        .description = gEeveePokedexText,
        .unused = 0,
        .pokemonScale = 476,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541544
    [NATIONAL_DEX_VAPOREON] =
    {
        .categoryName = __("あわはき"),
        .height = 10,
        .weight = 290,
        .description = gVaporeonPokedexText,
        .unused = 0,
        .pokemonScale = 316,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541560
    [NATIONAL_DEX_JOLTEON] =
    {
        .categoryName = __("かみなり"),
        .height = 8,
        .weight = 245,
        .description = gJolteonPokedexText,
        .unused = 0,
        .pokemonScale = 283,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x54157C
    [NATIONAL_DEX_FLAREON] =
    {
        .categoryName = __("ほのお"),
        .height = 9,
        .weight = 250,
        .description = gFlareonPokedexText,
        .unused = 0,
        .pokemonScale = 306,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541598
    [NATIONAL_DEX_PORYGON] =
    {
        .categoryName = __("バーチャル"),
        .height = 8,
        .weight = 365,
        .description = gPorygonPokedexText,
        .unused = 0,
        .pokemonScale = 328,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5415B4
    [NATIONAL_DEX_OMANYTE] =
    {
        .categoryName = __("うずまき"),
        .height = 4,
        .weight = 75,
        .description = gOmanytePokedexText,
        .unused = 0,
        .pokemonScale = 521,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5415D0
    [NATIONAL_DEX_OMASTAR] =
    {
        .categoryName = __("うずまき"),
        .height = 10,
        .weight = 350,
        .description = gOmastarPokedexText,
        .unused = 0,
        .pokemonScale = 307,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5415EC
    [NATIONAL_DEX_KABUTO] =
    {
        .categoryName = __("こうら"),
        .height = 5,
        .weight = 115,
        .description = gKabutoPokedexText,
        .unused = 0,
        .pokemonScale = 454,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541608
    [NATIONAL_DEX_KABUTOPS] =
    {
        .categoryName = __("こうら"),
        .height = 13,
        .weight = 405,
        .description = gKabutopsPokedexText,
        .unused = 0,
        .pokemonScale = 271,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541624
    [NATIONAL_DEX_AERODACTYL] =
    {
        .categoryName = __("かせき"),
        .height = 18,
        .weight = 590,
        .description = gAerodactylPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 302,
        .trainerOffset = 4,
    },

    // 0x541640
    [NATIONAL_DEX_SNORLAX] =
    {
        .categoryName = __("いねむり"),
        .height = 21,
        .weight = 4600,
        .description = gSnorlaxPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 423,
        .trainerOffset = 11,
    },

    // 0x54165C
    [NATIONAL_DEX_ARTICUNO] =
    {
        .categoryName = __("れいとう"),
        .height = 17,
        .weight = 554,
        .description = gArticunoPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 309,
        .trainerOffset = 2,
    },

    // 0x541678
    [NATIONAL_DEX_ZAPDOS] =
    {
        .categoryName = __("でんげき"),
        .height = 16,
        .weight = 526,
        .description = gZapdosPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 318,
        .trainerOffset = 3,
    },

    // 0x541694
    [NATIONAL_DEX_MOLTRES] =
    {
        .categoryName = __("かえん"),
        .height = 20,
        .weight = 600,
        .description = gMoltresPokedexText,
        .unused = 0,
        .pokemonScale = 270,
        .pokemonOffset = 0,
        .trainerScale = 387,
        .trainerOffset = 8,
    },

    // 0x5416B0
    [NATIONAL_DEX_DRATINI] =
    {
        .categoryName = __("ドラゴン"),
        .height = 18,
        .weight = 33,
        .description = gDratiniPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 8,
        .trainerScale = 386,
        .trainerOffset = 6,
    },

    // 0x5416CC
    [NATIONAL_DEX_DRAGONAIR] =
    {
        .categoryName = __("ドラゴン"),
        .height = 40,
        .weight = 165,
        .description = gDragonairPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 411,
        .trainerOffset = 5,
    },

    // 0x5416E8
    [NATIONAL_DEX_DRAGONITE] =
    {
        .categoryName = __("ドラゴン"),
        .height = 22,
        .weight = 2100,
        .description = gDragonitePokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 309,
        .trainerOffset = 4,
    },

    // 0x541704
    [NATIONAL_DEX_MEWTWO] =
    {
        .categoryName = __("いでんし"),
        .height = 20,
        .weight = 1220,
        .description = gMewtwoPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 309,
        .trainerOffset = 4,
    },

    // 0x541720
    [NATIONAL_DEX_MEW] =
    {
        .categoryName = __("しんしゅ"),
        .height = 4,
        .weight = 40,
        .description = gMewPokedexText,
        .unused = 0,
        .pokemonScale = 457,
        .pokemonOffset = -2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x54173C
    [NATIONAL_DEX_CHIKORITA] =
    {
        .categoryName = __("はっぱ"),
        .height = 9,
        .weight = 64,
        .description = gChikoritaPokedexText,
        .unused = 0,
        .pokemonScale = 512,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541758
    [NATIONAL_DEX_BAYLEEF] =
    {
        .categoryName = __("はっぱ"),
        .height = 12,
        .weight = 158,
        .description = gBayleefPokedexText,
        .unused = 0,
        .pokemonScale = 296,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541774
    [NATIONAL_DEX_MEGANIUM] =
    {
        .categoryName = __("ハーブ"),
        .height = 18,
        .weight = 1005,
        .description = gMeganiumPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 277,
        .trainerOffset = 1,
    },

    // 0x541790
    [NATIONAL_DEX_CYNDAQUIL] =
    {
        .categoryName = __("ひねずみ"),
        .height = 5,
        .weight = 79,
        .description = gCyndaquilPokedexText,
        .unused = 0,
        .pokemonScale = 539,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5417AC
    [NATIONAL_DEX_QUILAVA] =
    {
        .categoryName = __("かざん"),
        .height = 9,
        .weight = 190,
        .description = gQuilavaPokedexText,
        .unused = 0,
        .pokemonScale = 329,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5417C8
    [NATIONAL_DEX_TYPHLOSION] =
    {
        .categoryName = __("かざん"),
        .height = 17,
        .weight = 795,
        .description = gTyphlosionPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 268,
        .trainerOffset = 1,
    },

    // 0x5417E4
    [NATIONAL_DEX_TOTODILE] =
    {
        .categoryName = __("おおあご"),
        .height = 6,
        .weight = 95,
        .description = gTotodilePokedexText,
        .unused = 0,
        .pokemonScale = 487,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541800
    [NATIONAL_DEX_CROCONAW] =
    {
        .categoryName = __("おおあご"),
        .height = 11,
        .weight = 250,
        .description = gCroconawPokedexText,
        .unused = 0,
        .pokemonScale = 378,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x54181C
    [NATIONAL_DEX_FERALIGATR] =
    {
        .categoryName = __("おおあご"),
        .height = 23,
        .weight = 888,
        .description = gFeraligatrPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 342,
        .trainerOffset = 7,
    },

    // 0x541838
    [NATIONAL_DEX_SENTRET] =
    {
        .categoryName = __("みはり"),
        .height = 8,
        .weight = 60,
        .description = gSentretPokedexText,
        .unused = 0,
        .pokemonScale = 439,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541854
    [NATIONAL_DEX_FURRET] =
    {
        .categoryName = __("どうなが"),
        .height = 18,
        .weight = 325,
        .description = gFurretPokedexText,
        .unused = 0,
        .pokemonScale = 346,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541870
    [NATIONAL_DEX_HOOTHOOT] =
    {
        .categoryName = __("ふくろう"),
        .height = 7,
        .weight = 212,
        .description = gHoothootPokedexText,
        .unused = 0,
        .pokemonScale = 380,
        .pokemonOffset = -2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x54188C
    [NATIONAL_DEX_NOCTOWL] =
    {
        .categoryName = __("ふくろう"),
        .height = 16,
        .weight = 408,
        .description = gNoctowlPokedexText,
        .unused = 0,
        .pokemonScale = 278,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5418A8
    [NATIONAL_DEX_LEDYBA] =
    {
        .categoryName = __("いつつぼし"),
        .height = 10,
        .weight = 108,
        .description = gLedybaPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5418C4
    [NATIONAL_DEX_LEDIAN] =
    {
        .categoryName = __("いつつぼし"),
        .height = 14,
        .weight = 356,
        .description = gLedianPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5418E0
    [NATIONAL_DEX_SPINARAK] =
    {
        .categoryName = __("いとはき"),
        .height = 5,
        .weight = 85,
        .description = gSpinarakPokedexText,
        .unused = 0,
        .pokemonScale = 414,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5418FC
    [NATIONAL_DEX_ARIADOS] =
    {
        .categoryName = __("あしなが"),
        .height = 11,
        .weight = 335,
        .description = gAriadosPokedexText,
        .unused = 0,
        .pokemonScale = 316,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541918
    [NATIONAL_DEX_CROBAT] =
    {
        .categoryName = __("こうもり"),
        .height = 18,
        .weight = 750,
        .description = gCrobatPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 281,
        .trainerOffset = 1,
    },

    // 0x541934
    [NATIONAL_DEX_CHINCHOU] =
    {
        .categoryName = __("あんこう"),
        .height = 5,
        .weight = 120,
        .description = gChinchouPokedexText,
        .unused = 0,
        .pokemonScale = 424,
        .pokemonOffset = -2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541950
    [NATIONAL_DEX_LANTURN] =
    {
        .categoryName = __("ライト"),
        .height = 12,
        .weight = 225,
        .description = gLanturnPokedexText,
        .unused = 0,
        .pokemonScale = 269,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x54196C
    [NATIONAL_DEX_PICHU] =
    {
        .categoryName = __("こねずみ"),
        .height = 3,
        .weight = 20,
        .description = gPichuPokedexText,
        .unused = 0,
        .pokemonScale = 508,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541988
    [NATIONAL_DEX_CLEFFA] =
    {
        .categoryName = __("ほしがた"),
        .height = 3,
        .weight = 30,
        .description = gCleffaPokedexText,
        .unused = 0,
        .pokemonScale = 462,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5419A4
    [NATIONAL_DEX_IGGLYBUFF] =
    {
        .categoryName = __("ふうせん"),
        .height = 3,
        .weight = 10,
        .description = gIgglybuffPokedexText,
        .unused = 0,
        .pokemonScale = 457,
        .pokemonOffset = -1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5419C0
    [NATIONAL_DEX_TOGEPI] =
    {
        .categoryName = __("はりたま"),
        .height = 3,
        .weight = 15,
        .description = gTogepiPokedexText,
        .unused = 0,
        .pokemonScale = 507,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5419DC
    [NATIONAL_DEX_TOGETIC] =
    {
        .categoryName = __("しあわせ"),
        .height = 6,
        .weight = 32,
        .description = gTogeticPokedexText,
        .unused = 0,
        .pokemonScale = 424,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5419F8
    [NATIONAL_DEX_NATU] =
    {
        .categoryName = __("ことり"),
        .height = 2,
        .weight = 20,
        .description = gNatuPokedexText,
        .unused = 0,
        .pokemonScale = 610,
        .pokemonOffset = 25,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541A14
    [NATIONAL_DEX_XATU] =
    {
        .categoryName = __("せいれい"),
        .height = 15,
        .weight = 150,
        .description = gXatuPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 318,
        .trainerOffset = 4,
    },

    // 0x541A30
    [NATIONAL_DEX_MAREEP] =
    {
        .categoryName = __("わたげ"),
        .height = 6,
        .weight = 78,
        .description = gMareepPokedexText,
        .unused = 0,
        .pokemonScale = 379,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541A4C
    [NATIONAL_DEX_FLAAFFY] =
    {
        .categoryName = __("わたげ"),
        .height = 8,
        .weight = 133,
        .description = gFlaaffyPokedexText,
        .unused = 0,
        .pokemonScale = 372,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541A68
    [NATIONAL_DEX_AMPHAROS] =
    {
        .categoryName = __("ライト"),
        .height = 14,
        .weight = 615,
        .description = gAmpharosPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541A84
    [NATIONAL_DEX_BELLOSSOM] =
    {
        .categoryName = __("フラワー"),
        .height = 4,
        .weight = 58,
        .description = gBellossomPokedexText,
        .unused = 0,
        .pokemonScale = 472,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541AA0
    [NATIONAL_DEX_MARILL] =
    {
        .categoryName = __("みずねずみ"),
        .height = 4,
        .weight = 85,
        .description = gMarillPokedexText,
        .unused = 0,
        .pokemonScale = 476,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541ABC
    [NATIONAL_DEX_AZUMARILL] =
    {
        .categoryName = __("みずうさぎ"),
        .height = 8,
        .weight = 285,
        .description = gAzumarillPokedexText,
        .unused = 0,
        .pokemonScale = 448,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541AD8
    [NATIONAL_DEX_SUDOWOODO] =
    {
        .categoryName = __("まね"),
        .height = 12,
        .weight = 380,
        .description = gSudowoodoPokedexText,
        .unused = 0,
        .pokemonScale = 305,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541AF4
    [NATIONAL_DEX_POLITOED] =
    {
        .categoryName = __("かえる"),
        .height = 11,
        .weight = 339,
        .description = gPolitoedPokedexText,
        .unused = 0,
        .pokemonScale = 289,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541B10
    [NATIONAL_DEX_HOPPIP] =
    {
        .categoryName = __("わたくさ"),
        .height = 4,
        .weight = 5,
        .description = gHoppipPokedexText,
        .unused = 0,
        .pokemonScale = 562,
        .pokemonOffset = -7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541B2C
    [NATIONAL_DEX_SKIPLOOM] =
    {
        .categoryName = __("わたくさ"),
        .height = 6,
        .weight = 10,
        .description = gSkiploomPokedexText,
        .unused = 0,
        .pokemonScale = 387,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541B48
    [NATIONAL_DEX_JUMPLUFF] =
    {
        .categoryName = __("わたくさ"),
        .height = 8,
        .weight = 30,
        .description = gJumpluffPokedexText,
        .unused = 0,
        .pokemonScale = 418,
        .pokemonOffset = -4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541B64
    [NATIONAL_DEX_AIPOM] =
    {
        .categoryName = __("おなが"),
        .height = 8,
        .weight = 115,
        .description = gAipomPokedexText,
        .unused = 0,
        .pokemonScale = 363,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541B80
    [NATIONAL_DEX_SUNKERN] =
    {
        .categoryName = __("たね"),
        .height = 3,
        .weight = 18,
        .description = gSunkernPokedexText,
        .unused = 0,
        .pokemonScale = 541,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541B9C
    [NATIONAL_DEX_SUNFLORA] =
    {
        .categoryName = __("たいよう"),
        .height = 8,
        .weight = 85,
        .description = gSunfloraPokedexText,
        .unused = 0,
        .pokemonScale = 444,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541BB8
    [NATIONAL_DEX_YANMA] =
    {
        .categoryName = __("うすばね"),
        .height = 12,
        .weight = 380,
        .description = gYanmaPokedexText,
        .unused = 0,
        .pokemonScale = 274,
        .pokemonOffset = -1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541BD4
    [NATIONAL_DEX_WOOPER] =
    {
        .categoryName = __("みずうお"),
        .height = 4,
        .weight = 85,
        .description = gWooperPokedexText,
        .unused = 0,
        .pokemonScale = 479,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541BF0
    [NATIONAL_DEX_QUAGSIRE] =
    {
        .categoryName = __("みずうお"),
        .height = 14,
        .weight = 750,
        .description = gQuagsirePokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541C0C
    [NATIONAL_DEX_ESPEON] =
    {
        .categoryName = __("たいよう"),
        .height = 9,
        .weight = 265,
        .description = gEspeonPokedexText,
        .unused = 0,
        .pokemonScale = 363,
        .pokemonOffset = 14,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541C28
    [NATIONAL_DEX_UMBREON] =
    {
        .categoryName = __("げっこう"),
        .height = 10,
        .weight = 270,
        .description = gUmbreonPokedexText,
        .unused = 0,
        .pokemonScale = 317,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541C44
    [NATIONAL_DEX_MURKROW] =
    {
        .categoryName = __("くらやみ"),
        .height = 5,
        .weight = 21,
        .description = gMurkrowPokedexText,
        .unused = 0,
        .pokemonScale = 401,
        .pokemonOffset = -8,
        .trainerScale = 256,
        .trainerOffset = 1,
    },

    // 0x541C60
    [NATIONAL_DEX_SLOWKING] =
    {
        .categoryName = __("おうじゃ"),
        .height = 20,
        .weight = 795,
        .description = gSlowkingPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 309,
        .trainerOffset = 5,
    },

    // 0x541C7C
    [NATIONAL_DEX_MISDREAVUS] =
    {
        .categoryName = __("よなき"),
        .height = 7,
        .weight = 10,
        .description = gMisdreavusPokedexText,
        .unused = 0,
        .pokemonScale = 407,
        .pokemonOffset = -8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541C98
    [NATIONAL_DEX_UNOWN] =
    {
        .categoryName = __("シンボル"),
        .height = 5,
        .weight = 50,
        .description = gUnownPokedexText,
        .unused = 0,
        .pokemonScale = 411,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541CB4
    [NATIONAL_DEX_WOBBUFFET] =
    {
        .categoryName = __("がまん"),
        .height = 13,
        .weight = 285,
        .description = gWobbuffetPokedexText,
        .unused = 0,
        .pokemonScale = 274,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541CD0
    [NATIONAL_DEX_GIRAFARIG] =
    {
        .categoryName = __("くびなが"),
        .height = 15,
        .weight = 415,
        .description = gGirafarigPokedexText,
        .unused = 0,
        .pokemonScale = 281,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541CEC
    [NATIONAL_DEX_PINECO] =
    {
        .categoryName = __("みのむし"),
        .height = 6,
        .weight = 72,
        .description = gPinecoPokedexText,
        .unused = 0,
        .pokemonScale = 445,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541D08
    [NATIONAL_DEX_FORRETRESS] =
    {
        .categoryName = __("みのむし"),
        .height = 12,
        .weight = 1258,
        .description = gForretressPokedexText,
        .unused = 0,
        .pokemonScale = 293,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541D24
    [NATIONAL_DEX_DUNSPARCE] =
    {
        .categoryName = __("つちへび"),
        .height = 15,
        .weight = 140,
        .description = gDunsparcePokedexText,
        .unused = 0,
        .pokemonScale = 316,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541D40
    [NATIONAL_DEX_GLIGAR] =
    {
        .categoryName = __("とびさそり"),
        .height = 11,
        .weight = 648,
        .description = gGligarPokedexText,
        .unused = 0,
        .pokemonScale = 350,
        .pokemonOffset = -1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541D5C
    [NATIONAL_DEX_STEELIX] =
    {
        .categoryName = __("てつへび"),
        .height = 92,
        .weight = 4000,
        .description = gSteelixPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 516,
        .trainerOffset = 13,
    },

    // 0x541D78
    [NATIONAL_DEX_SNUBBULL] =
    {
        .categoryName = __("ようせい"),
        .height = 6,
        .weight = 78,
        .description = gSnubbullPokedexText,
        .unused = 0,
        .pokemonScale = 465,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541D94
    [NATIONAL_DEX_GRANBULL] =
    {
        .categoryName = __("ようせい"),
        .height = 14,
        .weight = 487,
        .description = gGranbullPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541DB0
    [NATIONAL_DEX_QWILFISH] =
    {
        .categoryName = __("ふうせん"),
        .height = 5,
        .weight = 39,
        .description = gQwilfishPokedexText,
        .unused = 0,
        .pokemonScale = 430,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541DCC
    [NATIONAL_DEX_SCIZOR] =
    {
        .categoryName = __("はさみ"),
        .height = 18,
        .weight = 1180,
        .description = gScizorPokedexText,
        .unused = 0,
        .pokemonScale = 278,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541DE8
    [NATIONAL_DEX_SHUCKLE] =
    {
        .categoryName = __("はっこう"),
        .height = 6,
        .weight = 205,
        .description = gShucklePokedexText,
        .unused = 0,
        .pokemonScale = 485,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541E04
    [NATIONAL_DEX_HERACROSS] =
    {
        .categoryName = __("1ぽんヅノ"),
        .height = 15,
        .weight = 540,
        .description = gHeracrossPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541E20
    [NATIONAL_DEX_SNEASEL] =
    {
        .categoryName = __("かぎづめ"),
        .height = 9,
        .weight = 280,
        .description = gSneaselPokedexText,
        .unused = 0,
        .pokemonScale = 413,
        .pokemonOffset = -3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541E3C
    [NATIONAL_DEX_TEDDIURSA] =
    {
        .categoryName = __("こぐま"),
        .height = 6,
        .weight = 88,
        .description = gTeddiursaPokedexText,
        .unused = 0,
        .pokemonScale = 455,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541E58
    [NATIONAL_DEX_URSARING] =
    {
        .categoryName = __("とうみん"),
        .height = 18,
        .weight = 1258,
        .description = gUrsaringPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541E74
    [NATIONAL_DEX_SLUGMA] =
    {
        .categoryName = __("ようがん"),
        .height = 7,
        .weight = 350,
        .description = gSlugmaPokedexText,
        .unused = 0,
        .pokemonScale = 329,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541E90
    [NATIONAL_DEX_MAGCARGO] =
    {
        .categoryName = __("ようがん"),
        .height = 8,
        .weight = 550,
        .description = gMagcargoPokedexText,
        .unused = 0,
        .pokemonScale = 332,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541EAC
    [NATIONAL_DEX_SWINUB] =
    {
        .categoryName = __("いのぶた"),
        .height = 4,
        .weight = 65,
        .description = gSwinubPokedexText,
        .unused = 0,
        .pokemonScale = 324,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541EC8
    [NATIONAL_DEX_PILOSWINE] =
    {
        .categoryName = __("いのしし"),
        .height = 11,
        .weight = 558,
        .description = gPiloswinePokedexText,
        .unused = 0,
        .pokemonScale = 306,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541EE4
    [NATIONAL_DEX_CORSOLA] =
    {
        .categoryName = __("さんご"),
        .height = 6,
        .weight = 50,
        .description = gCorsolaPokedexText,
        .unused = 0,
        .pokemonScale = 410,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541F00
    [NATIONAL_DEX_REMORAID] =
    {
        .categoryName = __("ふんしゃ"),
        .height = 6,
        .weight = 120,
        .description = gRemoraidPokedexText,
        .unused = 0,
        .pokemonScale = 316,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541F1C
    [NATIONAL_DEX_OCTILLERY] =
    {
        .categoryName = __("ふんしゃ"),
        .height = 9,
        .weight = 285,
        .description = gOctilleryPokedexText,
        .unused = 0,
        .pokemonScale = 296,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541F38
    [NATIONAL_DEX_DELIBIRD] =
    {
        .categoryName = __("はこびや"),
        .height = 9,
        .weight = 160,
        .description = gDelibirdPokedexText,
        .unused = 0,
        .pokemonScale = 293,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541F54
    [NATIONAL_DEX_MANTINE] =
    {
        .categoryName = __("カイト"),
        .height = 21,
        .weight = 2200,
        .description = gMantinePokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 342,
        .trainerOffset = 7,
    },

    // 0x541F70
    [NATIONAL_DEX_SKARMORY] =
    {
        .categoryName = __("よろいどり"),
        .height = 17,
        .weight = 505,
        .description = gSkarmoryPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 271,
        .trainerOffset = 1,
    },

    // 0x541F8C
    [NATIONAL_DEX_HOUNDOUR] =
    {
        .categoryName = __("ダーク"),
        .height = 6,
        .weight = 108,
        .description = gHoundourPokedexText,
        .unused = 0,
        .pokemonScale = 393,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541FA8
    [NATIONAL_DEX_HOUNDOOM] =
    {
        .categoryName = __("ダーク"),
        .height = 14,
        .weight = 350,
        .description = gHoundoomPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541FC4
    [NATIONAL_DEX_KINGDRA] =
    {
        .categoryName = __("ドラゴン"),
        .height = 18,
        .weight = 1520,
        .description = gKingdraPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 287,
        .trainerOffset = 0,
    },

    // 0x541FE0
    [NATIONAL_DEX_PHANPY] =
    {
        .categoryName = __("ながはな"),
        .height = 5,
        .weight = 335,
        .description = gPhanpyPokedexText,
        .unused = 0,
        .pokemonScale = 465,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x541FFC
    [NATIONAL_DEX_DONPHAN] =
    {
        .categoryName = __("よろい"),
        .height = 11,
        .weight = 1200,
        .description = gDonphanPokedexText,
        .unused = 0,
        .pokemonScale = 313,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542018
    [NATIONAL_DEX_PORYGON2] =
    {
        .categoryName = __("バーチャル"),
        .height = 6,
        .weight = 325,
        .description = gPorygon2PokedexText,
        .unused = 0,
        .pokemonScale = 320,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542034
    [NATIONAL_DEX_STANTLER] =
    {
        .categoryName = __("おおツノ"),
        .height = 14,
        .weight = 712,
        .description = gStantlerPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542050
    [NATIONAL_DEX_SMEARGLE] =
    {
        .categoryName = __("えかき"),
        .height = 12,
        .weight = 580,
        .description = gSmearglePokedexText,
        .unused = 0,
        .pokemonScale = 287,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x54206C
    [NATIONAL_DEX_TYROGUE] =
    {
        .categoryName = __("けんか"),
        .height = 7,
        .weight = 210,
        .description = gTyroguePokedexText,
        .unused = 0,
        .pokemonScale = 292,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542088
    [NATIONAL_DEX_HITMONTOP] =
    {
        .categoryName = __("さかだち"),
        .height = 14,
        .weight = 480,
        .description = gHitmontopPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 257,
        .trainerOffset = 0,
    },

    // 0x5420A4
    [NATIONAL_DEX_SMOOCHUM] =
    {
        .categoryName = __("くちづけ"),
        .height = 4,
        .weight = 60,
        .description = gSmoochumPokedexText,
        .unused = 0,
        .pokemonScale = 440,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5420C0
    [NATIONAL_DEX_ELEKID] =
    {
        .categoryName = __("でんき"),
        .height = 6,
        .weight = 235,
        .description = gElekidPokedexText,
        .unused = 0,
        .pokemonScale = 363,
        .pokemonOffset = 14,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5420DC
    [NATIONAL_DEX_MAGBY] =
    {
        .categoryName = __("ひだね"),
        .height = 7,
        .weight = 214,
        .description = gMagbyPokedexText,
        .unused = 0,
        .pokemonScale = 284,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5420F8
    [NATIONAL_DEX_MILTANK] =
    {
        .categoryName = __("ちちうし"),
        .height = 12,
        .weight = 755,
        .description = gMiltankPokedexText,
        .unused = 0,
        .pokemonScale = 280,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542114
    [NATIONAL_DEX_BLISSEY] =
    {
        .categoryName = __("しあわせ"),
        .height = 15,
        .weight = 468,
        .description = gBlisseyPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 310,
        .trainerOffset = 3,
    },

    // 0x542130
    [NATIONAL_DEX_RAIKOU] =
    {
        .categoryName = __("いかずち"),
        .height = 19,
        .weight = 1780,
        .description = gRaikouPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 345,
        .trainerOffset = 7,
    },

    // 0x54214C
    [NATIONAL_DEX_ENTEI] =
    {
        .categoryName = __("かざん"),
        .height = 21,
        .weight = 1980,
        .description = gEnteiPokedexText,
        .unused = 0,
        .pokemonScale = 259,
        .pokemonOffset = 0,
        .trainerScale = 345,
        .trainerOffset = 7,
    },

    // 0x542168
    [NATIONAL_DEX_SUICUNE] =
    {
        .categoryName = __("オーロラ"),
        .height = 20,
        .weight = 1870,
        .description = gSuicunePokedexText,
        .unused = 0,
        .pokemonScale = 269,
        .pokemonOffset = 0,
        .trainerScale = 345,
        .trainerOffset = 7,
    },

    // 0x542184
    [NATIONAL_DEX_LARVITAR] =
    {
        .categoryName = __("いわはだ"),
        .height = 6,
        .weight = 720,
        .description = gLarvitarPokedexText,
        .unused = 0,
        .pokemonScale = 472,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5421A0
    [NATIONAL_DEX_PUPITAR] =
    {
        .categoryName = __("だんがん"),
        .height = 12,
        .weight = 1520,
        .description = gPupitarPokedexText,
        .unused = 0,
        .pokemonScale = 292,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5421BC
    [NATIONAL_DEX_TYRANITAR] =
    {
        .categoryName = __("よろい"),
        .height = 20,
        .weight = 2020,
        .description = gTyranitarPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 345,
        .trainerOffset = 7,
    },

    // 0x5421D8
    [NATIONAL_DEX_LUGIA] =
    {
        .categoryName = __("せんすい"),
        .height = 52,
        .weight = 2160,
        .description = gLugiaPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 721,
        .trainerOffset = 19,
    },

    // 0x5421F4
    [NATIONAL_DEX_HO_OH] =
    {
        .categoryName = __("にじいろ"),
        .height = 38,
        .weight = 1990,
        .description = gHoOhPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 610,
        .trainerOffset = 17,
    },

    // 0x542210
    [NATIONAL_DEX_CELEBI] =
    {
        .categoryName = __("ときわたり"),
        .height = 6,
        .weight = 50,
        .description = gCelebiPokedexText,
        .unused = 0,
        .pokemonScale = 393,
        .pokemonOffset = -10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x54222C
    [NATIONAL_DEX_TREECKO] =
    {
        .categoryName = __("もりトカゲ"),
        .height = 5,
        .weight = 50,
        .description = gTreeckoPokedexText,
        .unused = 0,
        .pokemonScale = 541,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542248
    [NATIONAL_DEX_GROVYLE] =
    {
        .categoryName = __("もりトカゲ"),
        .height = 9,
        .weight = 216,
        .description = gGrovylePokedexText,
        .unused = 0,
        .pokemonScale = 360,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542264
    [NATIONAL_DEX_SCEPTILE] =
    {
        .categoryName = __("みつりん"),
        .height = 17,
        .weight = 522,
        .description = gSceptilePokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = -1,
        .trainerScale = 275,
        .trainerOffset = 2,
    },

    // 0x542280
    [NATIONAL_DEX_TORCHIC] =
    {
        .categoryName = __("ひよこ"),
        .height = 4,
        .weight = 25,
        .description = gTorchicPokedexText,
        .unused = 0,
        .pokemonScale = 566,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x54229C
    [NATIONAL_DEX_COMBUSKEN] =
    {
        .categoryName = __("わかどり"),
        .height = 9,
        .weight = 195,
        .description = gCombuskenPokedexText,
        .unused = 0,
        .pokemonScale = 343,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5422B8
    [NATIONAL_DEX_BLAZIKEN] =
    {
        .categoryName = __("もうか"),
        .height = 19,
        .weight = 520,
        .description = gBlazikenPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 301,
        .trainerOffset = 4,
    },

    // 0x5422D4
    [NATIONAL_DEX_MUDKIP] =
    {
        .categoryName = __("ぬまうお"),
        .height = 4,
        .weight = 76,
        .description = gMudkipPokedexText,
        .unused = 0,
        .pokemonScale = 535,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5422F0
    [NATIONAL_DEX_MARSHTOMP] =
    {
        .categoryName = __("ぬまうお"),
        .height = 7,
        .weight = 280,
        .description = gMarshtompPokedexText,
        .unused = 0,
        .pokemonScale = 340,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x54230C
    [NATIONAL_DEX_SWAMPERT] =
    {
        .categoryName = __("ぬまうお"),
        .height = 15,
        .weight = 819,
        .description = gSwampertPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542328
    [NATIONAL_DEX_POOCHYENA] =
    {
        .categoryName = __("かみつき"),
        .height = 5,
        .weight = 136,
        .description = gPoochyenaPokedexText,
        .unused = 0,
        .pokemonScale = 481,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542344
    [NATIONAL_DEX_MIGHTYENA] =
    {
        .categoryName = __("かみつき"),
        .height = 10,
        .weight = 370,
        .description = gMightyenaPokedexText,
        .unused = 0,
        .pokemonScale = 362,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542360
    [NATIONAL_DEX_ZIGZAGOON] =
    {
        .categoryName = __("まめだぬき"),
        .height = 4,
        .weight = 175,
        .description = gZigzagoonPokedexText,
        .unused = 0,
        .pokemonScale = 560,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x54237C
    [NATIONAL_DEX_LINOONE] =
    {
        .categoryName = __("とっしん"),
        .height = 5,
        .weight = 325,
        .description = gLinoonePokedexText,
        .unused = 0,
        .pokemonScale = 321,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542398
    [NATIONAL_DEX_WURMPLE] =
    {
        .categoryName = __("いもむし"),
        .height = 3,
        .weight = 36,
        .description = gWurmplePokedexText,
        .unused = 0,
        .pokemonScale = 711,
        .pokemonOffset = 24,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5423B4
    [NATIONAL_DEX_SILCOON] =
    {
        .categoryName = __("さなぎ"),
        .height = 6,
        .weight = 100,
        .description = gSilcoonPokedexText,
        .unused = 0,
        .pokemonScale = 431,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5423D0
    [NATIONAL_DEX_BEAUTIFLY] =
    {
        .categoryName = __("ちょうちょ"),
        .height = 10,
        .weight = 284,
        .description = gBeautiflyPokedexText,
        .unused = 0,
        .pokemonScale = 298,
        .pokemonOffset = -1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5423EC
    [NATIONAL_DEX_CASCOON] =
    {
        .categoryName = __("さなぎ"),
        .height = 7,
        .weight = 115,
        .description = gCascoonPokedexText,
        .unused = 0,
        .pokemonScale = 391,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542408
    [NATIONAL_DEX_DUSTOX] =
    {
        .categoryName = __("どくが"),
        .height = 12,
        .weight = 316,
        .description = gDustoxPokedexText,
        .unused = 0,
        .pokemonScale = 269,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542424
    [NATIONAL_DEX_LOTAD] =
    {
        .categoryName = __("うきくさ"),
        .height = 5,
        .weight = 26,
        .description = gLotadPokedexText,
        .unused = 0,
        .pokemonScale = 406,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542440
    [NATIONAL_DEX_LOMBRE] =
    {
        .categoryName = __("ようき"),
        .height = 12,
        .weight = 325,
        .description = gLombrePokedexText,
        .unused = 0,
        .pokemonScale = 277,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x54245C
    [NATIONAL_DEX_LUDICOLO] =
    {
        .categoryName = __("のうてんき"),
        .height = 15,
        .weight = 550,
        .description = gLudicoloPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 268,
        .trainerOffset = -1,
    },

    // 0x542478
    [NATIONAL_DEX_SEEDOT] =
    {
        .categoryName = __("どんぐり"),
        .height = 5,
        .weight = 40,
        .description = gSeedotPokedexText,
        .unused = 0,
        .pokemonScale = 472,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542494
    [NATIONAL_DEX_NUZLEAF] =
    {
        .categoryName = __("いじわる"),
        .height = 10,
        .weight = 280,
        .description = gNuzleafPokedexText,
        .unused = 0,
        .pokemonScale = 299,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5424B0
    [NATIONAL_DEX_SHIFTRY] =
    {
        .categoryName = __("よこしま"),
        .height = 13,
        .weight = 596,
        .description = gShiftryPokedexText,
        .unused = 0,
        .pokemonScale = 290,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5424CC
    [NATIONAL_DEX_TAILLOW] =
    {
        .categoryName = __("こツバメ"),
        .height = 3,
        .weight = 23,
        .description = gTaillowPokedexText,
        .unused = 0,
        .pokemonScale = 465,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5424E8
    [NATIONAL_DEX_SWELLOW] =
    {
        .categoryName = __("ツバメ"),
        .height = 7,
        .weight = 198,
        .description = gSwellowPokedexText,
        .unused = 0,
        .pokemonScale = 428,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542504
    [NATIONAL_DEX_WINGULL] =
    {
        .categoryName = __("うみねこ"),
        .height = 6,
        .weight = 95,
        .description = gWingullPokedexText,
        .unused = 0,
        .pokemonScale = 295,
        .pokemonOffset = -2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542520
    [NATIONAL_DEX_PELIPPER] =
    {
        .categoryName = __("みずどり"),
        .height = 12,
        .weight = 280,
        .description = gPelipperPokedexText,
        .unused = 0,
        .pokemonScale = 288,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x54253C
    [NATIONAL_DEX_RALTS] =
    {
        .categoryName = __("きもち"),
        .height = 4,
        .weight = 66,
        .description = gRaltsPokedexText,
        .unused = 0,
        .pokemonScale = 457,
        .pokemonOffset = -3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542558
    [NATIONAL_DEX_KIRLIA] =
    {
        .categoryName = __("かんじょう"),
        .height = 8,
        .weight = 202,
        .description = gKirliaPokedexText,
        .unused = 0,
        .pokemonScale = 354,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542574
    [NATIONAL_DEX_GARDEVOIR] =
    {
        .categoryName = __("ほうよう"),
        .height = 16,
        .weight = 484,
        .description = gGardevoirPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542590
    [NATIONAL_DEX_SURSKIT] =
    {
        .categoryName = __("あめんぼ"),
        .height = 5,
        .weight = 17,
        .description = gSurskitPokedexText,
        .unused = 0,
        .pokemonScale = 375,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5425AC
    [NATIONAL_DEX_MASQUERAIN] =
    {
        .categoryName = __("めだま"),
        .height = 8,
        .weight = 36,
        .description = gMasquerainPokedexText,
        .unused = 0,
        .pokemonScale = 378,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5425C8
    [NATIONAL_DEX_SHROOMISH] =
    {
        .categoryName = __("きのこ"),
        .height = 4,
        .weight = 45,
        .description = gShroomishPokedexText,
        .unused = 0,
        .pokemonScale = 513,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5425E4
    [NATIONAL_DEX_BRELOOM] =
    {
        .categoryName = __("きのこ"),
        .height = 12,
        .weight = 392,
        .description = gBreloomPokedexText,
        .unused = 0,
        .pokemonScale = 324,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542600
    [NATIONAL_DEX_SLAKOTH] =
    {
        .categoryName = __("なまけもの"),
        .height = 8,
        .weight = 240,
        .description = gSlakothPokedexText,
        .unused = 0,
        .pokemonScale = 291,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x54261C
    [NATIONAL_DEX_VIGOROTH] =
    {
        .categoryName = __("あばれザル"),
        .height = 14,
        .weight = 465,
        .description = gVigorothPokedexText,
        .unused = 0,
        .pokemonScale = 301,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542638
    [NATIONAL_DEX_SLAKING] =
    {
        .categoryName = __("ものぐさ"),
        .height = 20,
        .weight = 1305,
        .description = gSlakingPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 300,
        .trainerOffset = 1,
    },

    // 0x542654
    [NATIONAL_DEX_NINCADA] =
    {
        .categoryName = __("したづみ"),
        .height = 5,
        .weight = 55,
        .description = gNincadaPokedexText,
        .unused = 0,
        .pokemonScale = 405,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542670
    [NATIONAL_DEX_NINJASK] =
    {
        .categoryName = __("しのび"),
        .height = 8,
        .weight = 120,
        .description = gNinjaskPokedexText,
        .unused = 0,
        .pokemonScale = 383,
        .pokemonOffset = -9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x54268C
    [NATIONAL_DEX_SHEDINJA] =
    {
        .categoryName = __("ぬけがら"),
        .height = 8,
        .weight = 12,
        .description = gShedinjaPokedexText,
        .unused = 0,
        .pokemonScale = 372,
        .pokemonOffset = -8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5426A8
    [NATIONAL_DEX_WHISMUR] =
    {
        .categoryName = __("ささやき"),
        .height = 6,
        .weight = 163,
        .description = gWhismurPokedexText,
        .unused = 0,
        .pokemonScale = 373,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5426C4
    [NATIONAL_DEX_LOUDRED] =
    {
        .categoryName = __("おおごえ"),
        .height = 10,
        .weight = 405,
        .description = gLoudredPokedexText,
        .unused = 0,
        .pokemonScale = 356,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5426E0
    [NATIONAL_DEX_EXPLOUD] =
    {
        .categoryName = __("そうおん"),
        .height = 15,
        .weight = 840,
        .description = gExploudPokedexText,
        .unused = 0,
        .pokemonScale = 284,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5426FC
    [NATIONAL_DEX_MAKUHITA] =
    {
        .categoryName = __("こんじょう"),
        .height = 10,
        .weight = 864,
        .description = gMakuhitaPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542718
    [NATIONAL_DEX_HARIYAMA] =
    {
        .categoryName = __("つっぱり"),
        .height = 23,
        .weight = 2538,
        .description = gHariyamaPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 343,
        .trainerOffset = 7,
    },

    // 0x542734
    [NATIONAL_DEX_AZURILL] =
    {
        .categoryName = __("みずたま"),
        .height = 2,
        .weight = 20,
        .description = gAzurillPokedexText,
        .unused = 0,
        .pokemonScale = 603,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542750
    [NATIONAL_DEX_NOSEPASS] =
    {
        .categoryName = __("コンパス"),
        .height = 10,
        .weight = 970,
        .description = gNosepassPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 9,
        .trainerScale = 289,
        .trainerOffset = 3,
    },

    // 0x54276C
    [NATIONAL_DEX_SKITTY] =
    {
        .categoryName = __("こねこ"),
        .height = 6,
        .weight = 110,
        .description = gSkittyPokedexText,
        .unused = 0,
        .pokemonScale = 492,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542788
    [NATIONAL_DEX_DELCATTY] =
    {
        .categoryName = __("おすまし"),
        .height = 11,
        .weight = 326,
        .description = gDelcattyPokedexText,
        .unused = 0,
        .pokemonScale = 322,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5427A4
    [NATIONAL_DEX_SABLEYE] =
    {
        .categoryName = __("くらやみ"),
        .height = 5,
        .weight = 110,
        .description = gSableyePokedexText,
        .unused = 0,
        .pokemonScale = 451,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5427C0
    [NATIONAL_DEX_MAWILE] =
    {
        .categoryName = __("あざむき"),
        .height = 6,
        .weight = 115,
        .description = gMawilePokedexText,
        .unused = 0,
        .pokemonScale = 466,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5427DC
    [NATIONAL_DEX_ARON] =
    {
        .categoryName = __("てつヨロイ"),
        .height = 4,
        .weight = 600,
        .description = gAronPokedexText,
        .unused = 0,
        .pokemonScale = 419,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5427F8
    [NATIONAL_DEX_LAIRON] =
    {
        .categoryName = __("てつヨロイ"),
        .height = 9,
        .weight = 1200,
        .description = gLaironPokedexText,
        .unused = 0,
        .pokemonScale = 275,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542814
    [NATIONAL_DEX_AGGRON] =
    {
        .categoryName = __("てつヨロイ"),
        .height = 21,
        .weight = 3600,
        .description = gAggronPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = -1,
        .trainerScale = 350,
        .trainerOffset = 6,
    },

    // 0x542830
    [NATIONAL_DEX_MEDITITE] =
    {
        .categoryName = __("めいそう"),
        .height = 6,
        .weight = 112,
        .description = gMedititePokedexText,
        .unused = 0,
        .pokemonScale = 465,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x54284C
    [NATIONAL_DEX_MEDICHAM] =
    {
        .categoryName = __("めいそう"),
        .height = 13,
        .weight = 315,
        .description = gMedichamPokedexText,
        .unused = 0,
        .pokemonScale = 298,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542868
    [NATIONAL_DEX_ELECTRIKE] =
    {
        .categoryName = __("いなずま"),
        .height = 6,
        .weight = 152,
        .description = gElectrikePokedexText,
        .unused = 0,
        .pokemonScale = 290,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542884
    [NATIONAL_DEX_MANECTRIC] =
    {
        .categoryName = __("ほうでん"),
        .height = 15,
        .weight = 402,
        .description = gManectricPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 257,
        .trainerOffset = 0,
    },

    // 0x5428A0
    [NATIONAL_DEX_PLUSLE] =
    {
        .categoryName = __("おうえん"),
        .height = 4,
        .weight = 42,
        .description = gPluslePokedexText,
        .unused = 0,
        .pokemonScale = 515,
        .pokemonOffset = -9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5428BC
    [NATIONAL_DEX_MINUN] =
    {
        .categoryName = __("おうえん"),
        .height = 4,
        .weight = 42,
        .description = gMinunPokedexText,
        .unused = 0,
        .pokemonScale = 512,
        .pokemonOffset = -7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5428D8
    [NATIONAL_DEX_VOLBEAT] =
    {
        .categoryName = __("ほたる"),
        .height = 7,
        .weight = 177,
        .description = gVolbeatPokedexText,
        .unused = 0,
        .pokemonScale = 442,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5428F4
    [NATIONAL_DEX_ILLUMISE] =
    {
        .categoryName = __("ほたる"),
        .height = 6,
        .weight = 177,
        .description = gIllumisePokedexText,
        .unused = 0,
        .pokemonScale = 572,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542910
    [NATIONAL_DEX_ROSELIA] =
    {
        .categoryName = __("いばら"),
        .height = 3,
        .weight = 20,
        .description = gRoseliaPokedexText,
        .unused = 0,
        .pokemonScale = 677,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x54292C
    [NATIONAL_DEX_GULPIN] =
    {
        .categoryName = __("いぶくろ"),
        .height = 4,
        .weight = 103,
        .description = gGulpinPokedexText,
        .unused = 0,
        .pokemonScale = 593,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542948
    [NATIONAL_DEX_SWALOT] =
    {
        .categoryName = __("どくぶくろ"),
        .height = 17,
        .weight = 800,
        .description = gSwalotPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 345,
        .trainerOffset = 3,
    },

    // 0x542964
    [NATIONAL_DEX_CARVANHA] =
    {
        .categoryName = __("どうもう"),
        .height = 8,
        .weight = 208,
        .description = gCarvanhaPokedexText,
        .unused = 0,
        .pokemonScale = 362,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542980
    [NATIONAL_DEX_SHARPEDO] =
    {
        .categoryName = __("きょうぼう"),
        .height = 18,
        .weight = 888,
        .description = gSharpedoPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 317,
        .trainerOffset = 3,
    },

    // 0x54299C
    [NATIONAL_DEX_WAILMER] =
    {
        .categoryName = __("たまくじら"),
        .height = 20,
        .weight = 1300,
        .description = gWailmerPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 493,
        .trainerOffset = 0,
    },

    // 0x5429B8
    [NATIONAL_DEX_WAILORD] =
    {
        .categoryName = __("うきくじら"),
        .height = 145,
        .weight = 3980,
        .description = gWailordPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 1352,
        .trainerOffset = 18,
    },

    // 0x5429D4
    [NATIONAL_DEX_NUMEL] =
    {
        .categoryName = __("どんかん"),
        .height = 7,
        .weight = 240,
        .description = gNumelPokedexText,
        .unused = 0,
        .pokemonScale = 342,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5429F0
    [NATIONAL_DEX_CAMERUPT] =
    {
        .categoryName = __("ふんか"),
        .height = 19,
        .weight = 2200,
        .description = gCameruptPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 7,
        .trainerScale = 345,
        .trainerOffset = 6,
    },

    // 0x542A0C
    [NATIONAL_DEX_TORKOAL] =
    {
        .categoryName = __("せきたん"),
        .height = 5,
        .weight = 804,
        .description = gTorkoalPokedexText,
        .unused = 0,
        .pokemonScale = 390,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542A28
    [NATIONAL_DEX_SPOINK] =
    {
        .categoryName = __("とびはね"),
        .height = 7,
        .weight = 306,
        .description = gSpoinkPokedexText,
        .unused = 0,
        .pokemonScale = 423,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542A44
    [NATIONAL_DEX_GRUMPIG] =
    {
        .categoryName = __("あやつり"),
        .height = 9,
        .weight = 715,
        .description = gGrumpigPokedexText,
        .unused = 0,
        .pokemonScale = 358,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542A60
    [NATIONAL_DEX_SPINDA] =
    {
        .categoryName = __("ぶちパンダ"),
        .height = 11,
        .weight = 50,
        .description = gSpindaPokedexText,
        .unused = 0,
        .pokemonScale = 321,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542A7C
    [NATIONAL_DEX_TRAPINCH] =
    {
        .categoryName = __("ありじごく"),
        .height = 7,
        .weight = 150,
        .description = gTrapinchPokedexText,
        .unused = 0,
        .pokemonScale = 298,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542A98
    [NATIONAL_DEX_VIBRAVA] =
    {
        .categoryName = __("しんどう"),
        .height = 11,
        .weight = 153,
        .description = gVibravaPokedexText,
        .unused = 0,
        .pokemonScale = 370,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542AB4
    [NATIONAL_DEX_FLYGON] =
    {
        .categoryName = __("せいれい"),
        .height = 20,
        .weight = 820,
        .description = gFlygonPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 268,
        .trainerOffset = 1,
    },

    // 0x542AD0
    [NATIONAL_DEX_CACNEA] =
    {
        .categoryName = __("サボテン"),
        .height = 4,
        .weight = 513,
        .description = gCacneaPokedexText,
        .unused = 0,
        .pokemonScale = 455,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542AEC
    [NATIONAL_DEX_CACTURNE] =
    {
        .categoryName = __("カカシぐさ"),
        .height = 13,
        .weight = 774,
        .description = gCacturnePokedexText,
        .unused = 0,
        .pokemonScale = 327,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542B08
    [NATIONAL_DEX_SWABLU] =
    {
        .categoryName = __("わたどり"),
        .height = 4,
        .weight = 12,
        .description = gSwabluPokedexText,
        .unused = 0,
        .pokemonScale = 422,
        .pokemonOffset = -8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542B24
    [NATIONAL_DEX_ALTARIA] =
    {
        .categoryName = __("ハミング"),
        .height = 11,
        .weight = 206,
        .description = gAltariaPokedexText,
        .unused = 0,
        .pokemonScale = 327,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542B40
    [NATIONAL_DEX_ZANGOOSE] =
    {
        .categoryName = __("ネコイタチ"),
        .height = 13,
        .weight = 403,
        .description = gZangoosePokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542B5C
    [NATIONAL_DEX_SEVIPER] =
    {
        .categoryName = __("キバへび"),
        .height = 27,
        .weight = 525,
        .description = gSeviperPokedexText,
        .unused = 0,
        .pokemonScale = 275,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542B78
    [NATIONAL_DEX_LUNATONE] =
    {
        .categoryName = __("いんせき"),
        .height = 10,
        .weight = 1680,
        .description = gLunatonePokedexText,
        .unused = 0,
        .pokemonScale = 300,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542B94
    [NATIONAL_DEX_SOLROCK] =
    {
        .categoryName = __("いんせき"),
        .height = 12,
        .weight = 1540,
        .description = gSolrockPokedexText,
        .unused = 0,
        .pokemonScale = 328,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542BB0
    [NATIONAL_DEX_BARBOACH] =
    {
        .categoryName = __("ひげうお"),
        .height = 4,
        .weight = 19,
        .description = gBarboachPokedexText,
        .unused = 0,
        .pokemonScale = 581,
        .pokemonOffset = -3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542BCC
    [NATIONAL_DEX_WHISCASH] =
    {
        .categoryName = __("ひげうお"),
        .height = 9,
        .weight = 236,
        .description = gWhiscashPokedexText,
        .unused = 0,
        .pokemonScale = 317,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542BE8
    [NATIONAL_DEX_CORPHISH] =
    {
        .categoryName = __("ごろつき"),
        .height = 6,
        .weight = 115,
        .description = gCorphishPokedexText,
        .unused = 0,
        .pokemonScale = 484,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542C04
    [NATIONAL_DEX_CRAWDAUNT] =
    {
        .categoryName = __("ならずもの"),
        .height = 11,
        .weight = 328,
        .description = gCrawdauntPokedexText,
        .unused = 0,
        .pokemonScale = 365,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542C20
    [NATIONAL_DEX_BALTOY] =
    {
        .categoryName = __("どぐう"),
        .height = 5,
        .weight = 215,
        .description = gBaltoyPokedexText,
        .unused = 0,
        .pokemonScale = 457,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542C3C
    [NATIONAL_DEX_CLAYDOL] =
    {
        .categoryName = __("どぐう"),
        .height = 15,
        .weight = 1080,
        .description = gClaydolPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 280,
        .trainerOffset = 1,
    },

    // 0x542C58
    [NATIONAL_DEX_LILEEP] =
    {
        .categoryName = __("ウミユリ"),
        .height = 10,
        .weight = 238,
        .description = gLileepPokedexText,
        .unused = 0,
        .pokemonScale = 305,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542C74
    [NATIONAL_DEX_CRADILY] =
    {
        .categoryName = __("いわつぼ"),
        .height = 15,
        .weight = 604,
        .description = gCradilyPokedexText,
        .unused = 0,
        .pokemonScale = 267,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542C90
    [NATIONAL_DEX_ANORITH] =
    {
        .categoryName = __("むかしエビ"),
        .height = 7,
        .weight = 125,
        .description = gAnorithPokedexText,
        .unused = 0,
        .pokemonScale = 296,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542CAC
    [NATIONAL_DEX_ARMALDO] =
    {
        .categoryName = __("かっちゅう"),
        .height = 15,
        .weight = 682,
        .description = gArmaldoPokedexText,
        .unused = 0,
        .pokemonScale = 312,
        .pokemonOffset = 3,
        .trainerScale = 271,
        .trainerOffset = 0,
    },

    // 0x542CC8
    [NATIONAL_DEX_FEEBAS] =
    {
        .categoryName = __("さかな"),
        .height = 6,
        .weight = 74,
        .description = gFeebasPokedexText,
        .unused = 0,
        .pokemonScale = 423,
        .pokemonOffset = -4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542CE4
    [NATIONAL_DEX_MILOTIC] =
    {
        .categoryName = __("いつくしみ"),
        .height = 62,
        .weight = 1620,
        .description = gMiloticPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 360,
        .trainerOffset = 7,
    },

    // 0x542D00
    [NATIONAL_DEX_CASTFORM] =
    {
        .categoryName = __("てんき"),
        .height = 3,
        .weight = 8,
        .description = gCastformPokedexText,
        .unused = 0,
        .pokemonScale = 435,
        .pokemonOffset = -5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542D1C
    [NATIONAL_DEX_KECLEON] =
    {
        .categoryName = __("いろへんげ"),
        .height = 10,
        .weight = 220,
        .description = gKecleonPokedexText,
        .unused = 0,
        .pokemonScale = 316,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542D38
    [NATIONAL_DEX_SHUPPET] =
    {
        .categoryName = __("にんぎょう"),
        .height = 6,
        .weight = 23,
        .description = gShuppetPokedexText,
        .unused = 0,
        .pokemonScale = 440,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542D54
    [NATIONAL_DEX_BANETTE] =
    {
        .categoryName = __("ぬいぐるみ"),
        .height = 11,
        .weight = 125,
        .description = gBanettePokedexText,
        .unused = 0,
        .pokemonScale = 262,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542D70
    [NATIONAL_DEX_DUSKULL] =
    {
        .categoryName = __("おむかえ"),
        .height = 8,
        .weight = 150,
        .description = gDuskullPokedexText,
        .unused = 0,
        .pokemonScale = 406,
        .pokemonOffset = -4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542D8C
    [NATIONAL_DEX_DUSCLOPS] =
    {
        .categoryName = __("てまねき"),
        .height = 16,
        .weight = 306,
        .description = gDusclopsPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 299,
        .trainerOffset = 1,
    },

    // 0x542DA8
    [NATIONAL_DEX_TROPIUS] =
    {
        .categoryName = __("フルーツ"),
        .height = 20,
        .weight = 1000,
        .description = gTropiusPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 344,
        .trainerOffset = 7,
    },

    // 0x542DC4
    [NATIONAL_DEX_CHIMECHO] =
    {
        .categoryName = __("ふうりん"),
        .height = 6,
        .weight = 10,
        .description = gChimechoPokedexText,
        .unused = 0,
        .pokemonScale = 505,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542DE0
    [NATIONAL_DEX_ABSOL] =
    {
        .categoryName = __("わざわい"),
        .height = 12,
        .weight = 470,
        .description = gAbsolPokedexText,
        .unused = 0,
        .pokemonScale = 301,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542DFC
    [NATIONAL_DEX_WYNAUT] =
    {
        .categoryName = __("ほがらか"),
        .height = 6,
        .weight = 140,
        .description = gWynautPokedexText,
        .unused = 0,
        .pokemonScale = 484,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542E18
    [NATIONAL_DEX_SNORUNT] =
    {
        .categoryName = __("ゆきかさ"),
        .height = 7,
        .weight = 168,
        .description = gSnoruntPokedexText,
        .unused = 0,
        .pokemonScale = 380,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542E34
    [NATIONAL_DEX_GLALIE] =
    {
        .categoryName = __("がんめん"),
        .height = 15,
        .weight = 2565,
        .description = gGlaliePokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 344,
        .trainerOffset = 0,
    },

    // 0x542E50
    [NATIONAL_DEX_SPHEAL] =
    {
        .categoryName = __("てたたき"),
        .height = 8,
        .weight = 395,
        .description = gSphealPokedexText,
        .unused = 0,
        .pokemonScale = 315,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542E6C
    [NATIONAL_DEX_SEALEO] =
    {
        .categoryName = __("たままわし"),
        .height = 11,
        .weight = 876,
        .description = gSealeoPokedexText,
        .unused = 0,
        .pokemonScale = 338,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542E88
    [NATIONAL_DEX_WALREIN] =
    {
        .categoryName = __("こおりわり"),
        .height = 14,
        .weight = 1506,
        .description = gWalreinPokedexText,
        .unused = 0,
        .pokemonScale = 316,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542EA4
    [NATIONAL_DEX_CLAMPERL] =
    {
        .categoryName = __("2まいがい"),
        .height = 4,
        .weight = 525,
        .description = gClamperlPokedexText,
        .unused = 0,
        .pokemonScale = 691,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542EC0
    [NATIONAL_DEX_HUNTAIL] =
    {
        .categoryName = __("しんかい"),
        .height = 17,
        .weight = 270,
        .description = gHuntailPokedexText,
        .unused = 0,
        .pokemonScale = 307,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542EDC
    [NATIONAL_DEX_GOREBYSS] =
    {
        .categoryName = __("なんかい"),
        .height = 18,
        .weight = 226,
        .description = gGorebyssPokedexText,
        .unused = 0,
        .pokemonScale = 278,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542EF8
    [NATIONAL_DEX_RELICANTH] =
    {
        .categoryName = __("ちょうじゅ"),
        .height = 10,
        .weight = 234,
        .description = gRelicanthPokedexText,
        .unused = 0,
        .pokemonScale = 316,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542F14
    [NATIONAL_DEX_LUVDISC] =
    {
        .categoryName = __("ランデブー"),
        .height = 6,
        .weight = 87,
        .description = gLuvdiscPokedexText,
        .unused = 0,
        .pokemonScale = 371,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542F30
    [NATIONAL_DEX_BAGON] =
    {
        .categoryName = __("いしあたま"),
        .height = 6,
        .weight = 421,
        .description = gBagonPokedexText,
        .unused = 0,
        .pokemonScale = 448,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542F4C
    [NATIONAL_DEX_SHELGON] =
    {
        .categoryName = __("にんたい"),
        .height = 11,
        .weight = 1105,
        .description = gShelgonPokedexText,
        .unused = 0,
        .pokemonScale = 311,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542F68
    [NATIONAL_DEX_SALAMENCE] =
    {
        .categoryName = __("ドラゴン"),
        .height = 15,
        .weight = 1026,
        .description = gSalamencePokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542F84
    [NATIONAL_DEX_BELDUM] =
    {
        .categoryName = __("てっきゅう"),
        .height = 6,
        .weight = 952,
        .description = gBeldumPokedexText,
        .unused = 0,
        .pokemonScale = 414,
        .pokemonOffset = -1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542FA0
    [NATIONAL_DEX_METANG] =
    {
        .categoryName = __("てつツメ"),
        .height = 12,
        .weight = 2025,
        .description = gMetangPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x542FBC
    [NATIONAL_DEX_METAGROSS] =
    {
        .categoryName = __("てつあし"),
        .height = 16,
        .weight = 5500,
        .description = gMetagrossPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 447,
        .trainerOffset = 9,
    },

    // 0x542FD8
    [NATIONAL_DEX_REGIROCK] =
    {
        .categoryName = __("いわやま"),
        .height = 17,
        .weight = 2300,
        .description = gRegirockPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 309,
        .trainerOffset = 1,
    },

    // 0x542FF4
    [NATIONAL_DEX_REGICE] =
    {
        .categoryName = __("ひょうざん"),
        .height = 18,
        .weight = 1750,
        .description = gRegicePokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 301,
        .trainerOffset = 2,
    },

    // 0x543010
    [NATIONAL_DEX_REGISTEEL] =
    {
        .categoryName = __("くろがね"),
        .height = 19,
        .weight = 2050,
        .description = gRegisteelPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 359,
        .trainerOffset = 6,
    },

    // 0x54302C
    [NATIONAL_DEX_LATIAS] =
    {
        .categoryName = __("むげん"),
        .height = 14,
        .weight = 400,
        .description = gLatiasPokedexText,
        .unused = 0,
        .pokemonScale = 304,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x543048
    [NATIONAL_DEX_LATIOS] =
    {
        .categoryName = __("むげん"),
        .height = 20,
        .weight = 600,
        .description = gLatiosPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 294,
        .trainerOffset = 3,
    },

    // 0x543064
    [NATIONAL_DEX_KYOGRE] =
    {
        .categoryName = __("かいてい"),
        .height = 45,
        .weight = 3520,
        .description = gKyogrePokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 614,
        .trainerOffset = 13,
    },

    // 0x543080
    [NATIONAL_DEX_GROUDON] =
    {
        .categoryName = __("たいりく"),
        .height = 35,
        .weight = 9500,
        .description = gGroudonPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 515,
        .trainerOffset = 14,
    },

    // 0x54309C
    [NATIONAL_DEX_RAYQUAZA] =
    {
        .categoryName = __("てんくう"),
        .height = 70,
        .weight = 2065,
        .description = gRayquazaPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 448,
        .trainerOffset = 12,
    },

    // 0x5430B8
    [NATIONAL_DEX_JIRACHI] =
    {
        .categoryName = __("ねがいごと"),
        .height = 3,
        .weight = 11,
        .description = gJirachiPokedexText,
        .unused = 0,
        .pokemonScale = 608,
        .pokemonOffset = -8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    // 0x5430D4
    [NATIONAL_DEX_DEOXYS] =
    {
        .categoryName = __("DNA"),
        .height = 17,
        .weight = 608,
        .description = gDeoxysPokedexText,
        .unused = 0,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 290,
        .trainerOffset = 2,
    },

};
