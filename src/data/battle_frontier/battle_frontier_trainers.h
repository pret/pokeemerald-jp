const struct BattleFrontierTrainer gBattleFrontierTrainers[FRONTIER_TRAINERS_COUNT] =
{
    [FRONTIER_TRAINER_BRADY] = {
        .facilityClass = FACILITY_CLASS_YOUNGSTER,
        .trainerName = __("トキヒト$$$$"),
        .speechBefore = {EC_WORD_THEY_RE, EC_WORD_ABSOLUTELY, EC_WORD_LOSS, EC_WORD_LIKE, EC_WORD_ELLIPSIS_EXCL, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_THEY, EC_WORD_STRONG, EC_WORD_NOT, EC_WORD_HEH, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_THINGS, EC_WORD_ELLIPSIS, EC_WORD_QUES, EC_WORD_WHY, EC_WORD_QUES, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Brady
    },
    [FRONTIER_TRAINER_CONNER] = {
        .facilityClass = FACILITY_CLASS_YOUNGSTER,
        .trainerName = __("ヒロミチ$$$$"),
        .speechBefore = {EC_WORD_YAY, EC_WORD_WINS, EC_WORD_EVEN_SO, EC_WORD_LOSS, EC_WORD_EVEN_SO, EC_WORD_ENJOY},
        .speechWin = {EC_WORD_YAY, EC_WORD_WHEN_I_WIN, EC_EMPTY_WORD, EC_WORD_ENJOY, EC_WORD_HEY_QUES, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_AWW, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_ANY, EC_WORD_ANGRY, EC_WORD_HEY_QUES},
        .monSet = gBattleFrontierTrainerMons_Conner
    },
    [FRONTIER_TRAINER_BRADLEY] = {
        .facilityClass = FACILITY_CLASS_YOUNGSTER,
        .trainerName = __("モトヨシ$$$$"),
        .speechBefore = {EC_WORD_OI_OI_OI, EC_WORD_HE, EC_WORD_EXCL_EXCL, EC_WORD_THEY_WERE, EC_WORD_OPPONENT, EC_WORD_CAN},
        .speechWin = {EC_WORD_EHEHE, EC_WORD_SMELL, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_TOMORROW, EC_WORD_HOWEVER, EC_WORD_REALLY, EC_WORD_OF, EC_WORD_MATCH, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Bradley
    },
    [FRONTIER_TRAINER_CYBIL] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = __("ユカコ$$$$$"),
        .speechBefore = {EC_WORD_YOU, EC_WORD_JOKING, EC_EMPTY_WORD, EC_WORD_ELSE, EC_WORD_CASE, EC_WORD_NONE},
        .speechWin = {EC_MOVE2(STRUGGLE), EC_WORD_WELL, EC_WORD_NONE, EC_WORD_ANYWHERE, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_ELLIPSIS_EXCL, EC_EMPTY_WORD, EC_WORD_LIE, EC_WORD_AN, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Cybil
    },
    [FRONTIER_TRAINER_RODETTE] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = __("マヤ$$$$$$"),
        .speechBefore = {EC_WORD_ANTICIPATION, EC_WORD_DASH, EC_WORD_EXCL_EXCL, EC_WORD_TRIES, EC_WORD_URGH, EC_WORD_DASH},
        .speechWin = {EC_WORD_EEK, EC_WORD_I, EC_WORD_DESTROYED, EC_WORD_STRONG, EC_WORD_ISN_T_IT_QUES, EC_WORD_DASH},
        .speechLose = {EC_WORD_REAR, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_WORD_USELESS, EC_WORD_EVER, EC_WORD_I},
        .monSet = gBattleFrontierTrainerMons_Rodette
    },
    [FRONTIER_TRAINER_PEGGY] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = __("ニナ$$$$$$"),
        .speechBefore = {EC_WORD_HERE_GOES, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_BEING, EC_WORD_HERE_IT_IS, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_WAHAHAHA, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_BEING, EC_WORD_HOHOHO, EC_WORD_ELLIPSIS_EXCL, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_BAD, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_BEING, EC_WORD_SAD, EC_WORD_MAYBE, EC_WORD_ELLIPSIS_EXCL},
        .monSet = gBattleFrontierTrainerMons_Peggy
    },
    [FRONTIER_TRAINER_KEITH] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_M,
        .trainerName = __("キミオ$$$$$"),
        .speechBefore = {EC_WORD_STUDY, EC_WORD_AT, EC_WORD_IS, EC_WORD_NONE, EC_WORD_ARE, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_HE_S, EC_WORD_STUDY, EC_WORD_LACKING, EC_WORD_EVER, EC_WORD_DASH_DASH_DASH, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_URGH, EC_WORD_ELLIPSIS, EC_WORD_MORE, EC_WORD_MORE, EC_WORD_STUDY, EC_WORD_WERE},
        .monSet = gBattleFrontierTrainerMons_Keith
    },
    [FRONTIER_TRAINER_GRAYSON] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_M,
        .trainerName = __("キミツグ$$$$"),
        .speechBefore = {EC_WORD_POKEMON, EC_WORD_PLAYED, EC_WORD_IS, EC_WORD_NONE, EC_WORD_OTHER, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_UP, EC_WORD_WERE, EC_EMPTY_WORD, EC_WORD_GIVE_UP, EC_WORD_TIMES, EC_WORD_QUES},
        .speechLose = {EC_WORD_THEY, EC_WORD_TOO_WEAK, EC_WORD_ELLIPSIS, EC_WORD_AS_IF, EC_WORD_TOYS, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Grayson
    },
    [FRONTIER_TRAINER_GLENN] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_M,
        .trainerName = __("スギオ$$$$$"),
        .speechBefore = {EC_WORD_IF_I_WIN, EC_WORD_COOL, EC_WORD_HEY_QUES, EC_WORD_THEY, EC_WORD_ELLIPSIS_EXCL, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_MUCH, EC_WORD_EXCL_EXCL, EC_WORD_COOL, EC_WORD_HEY_QUES, EC_WORD_THEY, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_SHOCKED, EC_WORD_EXCL_EXCL, EC_WORD_COOL, EC_WORD_THEY_RE, EC_WORD_ABSENT, EC_WORD_BELONGS_TO},
        .monSet = gBattleFrontierTrainerMons_Glenn
    },
    [FRONTIER_TRAINER_LILIANA] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_F,
        .trainerName = __("アケミ$$$$$"),
        .speechBefore = {EC_WORD_CAN_WIN, EC_WORD_UNTIL, EC_WORD_CONCEDE, EC_WORD_NONE, EC_WORD_ANYWHERE, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_CONCEDE, EC_WORD_NONE, EC_WORD_AN, EC_WORD_SHE, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_HAH, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_WORD_ALMOST, EC_WORD_CONCEDE, EC_WORD_THAN},
        .monSet = gBattleFrontierTrainerMons_Liliana
    },
    [FRONTIER_TRAINER_ELISE] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_F,
        .trainerName = __("モエカ$$$$$"),
        .speechBefore = {EC_WORD_FATHER, EC_WORD_FROM, EC_WORD_TEACHES, EC_WORD_RECEIVED, EC_WORD_STRATEGY, EC_WORD_WITHOUT},
        .speechWin = {EC_WORD_FATHER, EC_WORD_WON, EC_WORD_ANYWHERE, EC_WORD_HAPPY, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_FATHER, EC_WORD_SHE, EC_WORD_LOST, EC_WORD_DARN, EC_WORD_OF, EC_WORD_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Elise
    },
    [FRONTIER_TRAINER_ZOEY] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_F,
        .trainerName = __("レイミ$$$$$"),
        .speechBefore = {EC_WORD_SERIOUS, EC_WORD_MATCH, EC_WORD_PLEASE, EC_WORD_WOULD, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_THANKS, EC_WORD_COULD, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_SERIOUS, EC_WORD_A, EC_WORD_QUES, EC_WORD_ELLIPSIS, EC_WORD_REALLY, EC_WORD_QUES},
        .monSet = gBattleFrontierTrainerMons_Zoey
    },
    [FRONTIER_TRAINER_MANUEL] = {
        .facilityClass = FACILITY_CLASS_RICH_BOY,
        .trainerName = __("ケイタロウ$$$"),
        .speechBefore = {EC_WORD_INSIDE, EC_WORD_THEY_WERE, EC_WORD_LOSE, EC_WORD_ONCE, EC_WORD_NONE, EC_WORD_EVER},
        .speechWin = {EC_WORD_SNORT, EC_WORD_OH_DEAR, EC_WORD_NATURALLY, EC_WORD_CAN, EC_WORD_HUH_QUES, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_AWW, EC_WORD_MOTHER, EC_WORD_THEY, EC_WORD_LOSS, EC_WORD_WAS, EC_WORD_YO},
        .monSet = gBattleFrontierTrainerMons_Manuel
    },
    [FRONTIER_TRAINER_RUSS] = {
        .facilityClass = FACILITY_CLASS_RICH_BOY,
        .trainerName = __("ミキマサ$$$$"),
        .speechBefore = {EC_WORD_THEIR, EC_WORD_POKEMON, EC_MOVE2(COVET), EC_WORD_PERSON, EC_WORD_FULL, EC_WORD_CAN},
        .speechWin = {EC_WORD_TODAY, EC_WORD_OF, EC_WORD_NIGHT, EC_WORD_POKEMON, EC_WORD_PARTY, EC_WORD_WERE},
        .speechLose = {EC_WORD_HE, EC_WORD_JOKING, EC_WORD_CASE, EC_WORD_SLIDE, EC_WORD_IS_IT_QUES, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Russ
    },
    [FRONTIER_TRAINER_DUSTIN] = {
        .facilityClass = FACILITY_CLASS_RICH_BOY,
        .trainerName = __("チハル$$$$$"),
        .speechBefore = {EC_WORD_COOL, EC_WORD_THEY_WERE, EC_WORD_ADORE, EC_WORD_GIGGLE, EC_WORD_HERE_I_COME, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_GIGGLE, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_STRONG, EC_WORD_THEY_WERE, EC_WORD_ADORE},
        .speechLose = {EC_WORD_GIGGLE, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_WEAK, EC_WORD_THEY_WERE, EC_WORD_ADORE},
        .monSet = gBattleFrontierTrainerMons_Dustin
    },
    [FRONTIER_TRAINER_TINA] = {
        .facilityClass = FACILITY_CLASS_LADY,
        .trainerName = __("アサエ$$$$$"),
        .speechBefore = {EC_WORD_IF_I_WIN, EC_MOVE2(SWEET_KISS), EC_WORD_GIVE, EC_WORD_FROM, EC_WORD_LOST, EC_WORD_EVER},
        .speechWin = {EC_WORD_YUP, EC_MOVE2(SWEET_KISS), EC_WORD_WITHOUT, EC_WORD_ELLIPSIS, EC_POKEMON_NATIONAL(SMOOCHUM), EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_SON, EC_MOVE(LOVELY_KISS), EC_WORD_WITHOUT, EC_WORD_ELLIPSIS, EC_WORD_SLIMY, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Tina
    },
    [FRONTIER_TRAINER_GILLIAN1] = {
        .facilityClass = FACILITY_CLASS_LADY,
        .trainerName = __("ユキノ$$$$$"),
        .speechBefore = {EC_WORD_GOURMET, EC_WORD_SHOPPING, EC_WORD_FALL, EC_WORD_FALL, EC_WORD_MAYBE, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_ANY, EC_WORD_POKEMON, EC_WORD_EXCELLENT, EC_WORD_MAYBE, EC_WORD_EVER, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_LOSS, EC_WORD_EVEN_SO, EC_WORD_POKEMON, EC_WORD_FALL, EC_WORD_NONE, EC_WORD_MAYBE},
        .monSet = gBattleFrontierTrainerMons_Gillian
    },
    [FRONTIER_TRAINER_ZOE] = {
        .facilityClass = FACILITY_CLASS_LADY,
        .trainerName = __("コウコ$$$$$"),
        .speechBefore = {EC_WORD_WORRY, EC_WORD_JOKING, EC_WORD_NONE, EC_WORD_MAYBE, EC_WORD_ELLIPSIS, EC_WORD_HOHOHO},
        .speechWin = {EC_WORD_GOOD, EC_WORD_CASE, EC_WORD_AT, EC_WORD_MAYBE, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_POKEMON, EC_WORD_WEAK, EC_WORD_CASE, EC_WORD_WORRY, EC_WORD_A, EC_WORD_WOMAN},
        .monSet = gBattleFrontierTrainerMons_Zoe
    },
    [FRONTIER_TRAINER_CHEN] = {
        .facilityClass = FACILITY_CLASS_CAMPER,
        .trainerName = __("マヒロ$$$$$"),
        .speechBefore = {EC_WORD_HUSTLE, EC_WORD_OVERDO, EC_WORD_OF, EC_WORD_THEY, EC_WORD_FOR, EC_WORD_HAVEN_T},
        .speechWin = {EC_WORD_INCREASING, EC_WORD_HUSTLE, EC_WORD_OVERDO, EC_WORD_WERE, EC_WORD_ARE, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_THEIR, EC_WORD_HUSTLE, EC_WORD_GOOD_BYE, EC_WORD_DOWNCAST, EC_WORD_RIBBON, EC_WORD_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Chen
    },
    [FRONTIER_TRAINER_AL] = {
        .facilityClass = FACILITY_CLASS_CAMPER,
        .trainerName = __("ヒビキ$$$$$"),
        .speechBefore = {EC_WORD_DESTROYED, EC_WORD_STRONG, EC_WORD_THINK, EC_WORD_DEEP, EC_WORD_HE, EC_WORD_ELLIPSIS_EXCL},
        .speechWin = {EC_WORD_YAY, EC_WORD_THEY_WERE, EC_WORD_DESTROYED, EC_WORD_TOO_STRONG, EC_WORD_WON_T, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_ANY, EC_WORD_EVER, EC_WORD_HE_S, EC_WORD_DESTROYED, EC_WORD_TOO_STRONG, EC_WORD_WERE},
        .monSet = gBattleFrontierTrainerMons_Al
    },
    [FRONTIER_TRAINER_MITCH] = {
        .facilityClass = FACILITY_CLASS_CAMPER,
        .trainerName = __("ツカサ$$$$$"),
        .speechBefore = {EC_MOVE(NATURE_POWER), EC_WORD_TO_THEM, EC_WORD_PARTNER, EC_WORD_KNOWS, EC_WORD_NEED, EC_WORD_OTHER},
        .speechWin = {EC_WORD_HAHAHA, EC_WORD_UP, EC_WORD_WERE, EC_WORD_GIVE_UP, EC_WORD_OR, EC_WORD_QUES_EXCL},
        .speechLose = {EC_WORD_THINGS, EC_WORD_FUNNY, EC_WORD_HEY_QUES, EC_MOVE(NATURE_POWER), EC_WORD_HAH, EC_WORD_QUES},
        .monSet = gBattleFrontierTrainerMons_Mitch
    },
    [FRONTIER_TRAINER_ANNE] = {
        .facilityClass = FACILITY_CLASS_PICNICKER,
        .trainerName = __("ナオカ$$$$$"),
        .speechBefore = {EC_WORD_WAIT, EC_WORD_WAIT, EC_WORD_SOON, EC_WORD_MATCH, EC_WORD_KNOWS, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_HAPPINESS, EC_WORD_NON_STOP, EC_MOVE(FLAIL), EC_WORD_WANDERING, EC_WORD_HAPPILY, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_ANGER, EC_WORD_NON_STOP, EC_WORD_SADLY, EC_WORD_WANDERING, EC_WORD_WIMPY, EC_WORD_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Anne
    },
    [FRONTIER_TRAINER_ALIZE] = {
        .facilityClass = FACILITY_CLASS_PICNICKER,
        .trainerName = __("トシエ$$$$$"),
        .speechBefore = {EC_WORD_I, EC_WORD_VERY, EC_WORD_STRONG, EC_WORD_THAT, EC_WORD_ABOVE, EC_WORD_CUTE},
        .speechWin = {EC_WORD_YAY, EC_WORD_I, EC_WORD_STRONG, EC_WORD_EXCL_EXCL, EC_WORD_CUTE, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_URGH, EC_WORD_I, EC_WORD_WEAK, EC_WORD_ELLIPSIS, EC_WORD_CUTE, EC_WORD_BUT},
        .monSet = gBattleFrontierTrainerMons_Alize
    },
    [FRONTIER_TRAINER_LAUREN] = {
        .facilityClass = FACILITY_CLASS_PICNICKER,
        .trainerName = __("コトエ$$$$$"),
        .speechBefore = {EC_WORD_GRANDMOTHER, EC_WORD_BECOMES, EC_WORD_ALMOST, EC_WORD_MONTH, EC_WORD_POKEMON, EC_WORD_WITHOUT},
        .speechWin = {EC_WORD_STRONG, EC_WORD_GRANDMOTHER, EC_WORD_TRY, EC_WORD_SEES, EC_WORD_GWAH, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_STRONG, EC_WORD_GRANDMOTHER, EC_WORD_OF, EC_WORD_DREAM, EC_WORD_IMPOSSIBLE, EC_WORD_IS_IT_QUES},
        .monSet = gBattleFrontierTrainerMons_Lauren
    },
    [FRONTIER_TRAINER_KIPP] = {
        .facilityClass = FACILITY_CLASS_TUBER_M,
        .trainerName = __("カイ$$$$$$"),
        .speechBefore = {EC_WORD_IF_I_WIN, EC_MOVE2(SURF), EC_WORD_VACATION, EC_WORD_WENT, EC_WORD_WITHOUT, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_YAY, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_MOVE2(SURF), EC_WORD_WERE, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_AWW, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_MOVE2(MUDDY_WATER), EC_WORD_WERE, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Kipp
    },
    [FRONTIER_TRAINER_JASON] = {
        .facilityClass = FACILITY_CLASS_TUBER_M,
        .trainerName = __("ヒロ$$$$$$"),
        .speechBefore = {EC_WORD_MUCH, EC_WORD_STRATEGY, EC_WORD_TO_THEM, EC_WORD_TEACHES, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_HUH_QUES, EC_WORD_MUCH, EC_WORD_STRATEGY, EC_WORD_HAH, EC_WORD_QUES, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_UNDERSTOOD, EC_WORD_MUCH, EC_WORD_STRATEGY, EC_WORD_APPRECIATE, EC_WORD_THANKS, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Jason
    },
    [FRONTIER_TRAINER_JOHN] = {
        .facilityClass = FACILITY_CLASS_TUBER_M,
        .trainerName = __("ゲン$$$$$$"),
        .speechBefore = {EC_WORD_EHEHE, EC_WORD_TRAINER, EC_WORD_BEGINNING, EC_WORD_WAS, EC_WORD_AT, EC_WORD_SHALLOW},
        .speechWin = {EC_WORD_BEGINNING, EC_WORD_WAS, EC_WORD_AT, EC_WORD_EVEN_SO, EC_WORD_CAN_WIN, EC_WORD_EVER},
        .speechLose = {EC_WORD_BEGINNING, EC_WORD_WAS, EC_WORD_AT, EC_WORD_THOSE, EC_WORD_UNAVOIDABLE, EC_WORD_DOESN_T},
        .monSet = gBattleFrontierTrainerMons_John
    },
    [FRONTIER_TRAINER_ANN] = {
        .facilityClass = FACILITY_CLASS_TUBER_F,
        .trainerName = __("カヤ$$$$$$"),
        .speechBefore = {EC_WORD_UNBELIEVABLE, EC_WORD_EXCITING, EC_WORD_WOULD, EC_WORD_EXCITING, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_YAY, EC_WORD_HAPPY, EC_WORD_THERE, EC_WORD_HAPPILY, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_WAAAH, EC_WORD_ANGRY, EC_WORD_THERE, EC_WORD_SADLY, EC_WORD_ELLIPSIS, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Ann
    },
    [FRONTIER_TRAINER_EILEEN] = {
        .facilityClass = FACILITY_CLASS_TUBER_F,
        .trainerName = __("ノン$$$$$$"),
        .speechBefore = {EC_WORD_ADULT, EC_WORD_SISTER, EC_MOVE2(ROLE_PLAY), EC_WORD_BATTLE, EC_WORD_BEGINNING, EC_WORD_WITHOUT},
        .speechWin = {EC_WORD_SIGH, EC_WORD_THANKS, EC_WORD_ELLIPSIS_EXCL, EC_WORD_ADULT, EC_WORD_SISTER, EC_WORD_A},
        .speechLose = {EC_WORD_UH_OH, EC_WORD_ADULT, EC_WORD_SISTER, EC_WORD_EVEN_SO, EC_WORD_CAN_T_WIN, EC_WORD_BELONGS_TO},
        .monSet = gBattleFrontierTrainerMons_Eileen
    },
    [FRONTIER_TRAINER_CARLIE] = {
        .facilityClass = FACILITY_CLASS_TUBER_F,
        .trainerName = __("ルイ$$$$$$"),
        .speechBefore = {EC_WORD_HERS, EC_WORD_SUMMER, EC_WORD_HOLIDAY, EC_WORD_MONTH, EC_WORD_POKEMON, EC_WORD_RPG},
        .speechWin = {EC_WORD_SUMMER, EC_WORD_HOLIDAY, EC_WORD_EXCELLENT, EC_WORD_ENJOYS, EC_WORD_THAN, EC_WORD_DASH},
        .speechLose = {EC_WORD_POKEMON, EC_WORD_RPG, EC_WORD_IS, EC_WORD_CAN_T_WIN, EC_WORD_EVER, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Carlie
    },
    [FRONTIER_TRAINER_GORDON] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_M,
        .trainerName = __("ミナト$$$$$"),
        .speechBefore = {EC_WORD_YEEHAW_EXCL, EC_WORD_INSIDE, EC_WORD_VICTORY, EC_WORD_ME, EC_WORD_OF, EC_WORD_DIDN_T},
        .speechWin = {EC_WORD_WOW, EC_WORD_REALLY, EC_WORD_WON, EC_WORD_OTHER, EC_WORD_YEEHAW_EXCL, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_LOSING, EC_WORD_IMPOSSIBLE, EC_WORD_A, EC_WORD_OR, EC_WORD_ELLIPSIS, EC_WORD_UH_OH},
        .monSet = gBattleFrontierTrainerMons_Gordon
    },
    [FRONTIER_TRAINER_AYDEN] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_M,
        .trainerName = __("ナミノリ$$$$"),
        .speechBefore = {EC_WORD_HOT, EC_WORD_MATCH, EC_WORD_GETS, EC_WORD_OF, EC_WORD_MISS, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_HOT, EC_WORD_EXCL_EXCL, EC_WORD_TASTY, EC_WORD_WATER, EC_WORD_THIRSTY, EC_POKEMON(GULPIN)},
        .speechLose = {EC_WORD_COLD, EC_WORD_YO, EC_WORD_ELLIPSIS, EC_WORD_THEY_RE, EC_WORD_SHAKY, EC_POKEMON_NATIONAL(SNUBBULL)},
        .monSet = gBattleFrontierTrainerMons_Ayden
    },
    [FRONTIER_TRAINER_MARCO] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_M,
        .trainerName = __("ホウサク$$$$"),
        .speechBefore = {EC_WORD_BOARD, EC_WORD_OWN, EC_WORD_THEY_RE, EC_WORD_WINTER, EC_WORD_EVEN_SO, EC_WORD_HASSLE},
        .speechWin = {EC_WORD_CURRENT, EC_WORD_FROM, EC_WORD_BOARD, EC_WORD_SAID, EC_WORD_COME, EC_WORD_OTHER},
        .speechLose = {EC_WORD_USELESS, EC_WORD_HAVEN_T, EC_MOVE2(FRUSTRATION), EC_WORD_ELLIPSIS, EC_WORD_BOARD, EC_WORD_AWESOME},
        .monSet = gBattleFrontierTrainerMons_Marco
    },
    [FRONTIER_TRAINER_CIERRA] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_F,
        .trainerName = __("リリー$$$$$"),
        .speechBefore = {EC_WORD_HOBBY, EC_WORD_SPORTS, EC_WORD_WILD, EC_WORD_ANY, EC_WORD_SYNCHRONIZE, EC_WORD_IS_IT_QUES},
        .speechWin = {EC_WORD_GIGGLE, EC_WORD_SYNCHRONIZE, EC_WORD_POKEMON, EC_WORD_READY, EC_WORD_TASTY, EC_WORD_ANYWHERE},
        .speechLose = {EC_WORD_EXCUSE_ME, EC_WORD_SYNCHRONIZE, EC_WORD_ONLY, EC_WORD_FINALLY, EC_WORD_HIGH, EC_WORD_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Cierra
    },
    [FRONTIER_TRAINER_MARCY] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_F,
        .trainerName = __("トウコ$$$$$"),
        .speechBefore = {EC_WORD_CUTE_CHARM, EC_WORD_SISTER, EC_WORD_WITHOUT, EC_WORD_CAN_WIN, EC_WORD_IS_IT_QUES, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_SIGH, EC_WORD_STRONG, EC_WORD_SISTER, EC_MOVE2(ATTRACT), EC_WORD_AN, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_WAAAH, EC_MOVE2(ATTRACT), EC_WORD_SISTER, EC_WORD_FOR, EC_WORD_ALSO, EC_WORD_DASH},
        .monSet = gBattleFrontierTrainerMons_Marcy
    },
    [FRONTIER_TRAINER_KATHY] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_F,
        .trainerName = __("クレア$$$$$"),
        .speechBefore = {EC_WORD_ENJOY, EC_WORD_FEELING, EC_WORD_WITHOUT, EC_WORD_TODAY, EC_WORD_WINS, EC_WORD_WHICH},
        .speechWin = {EC_WORD_YAHOO, EC_WORD_REALLY, EC_WORD_WINS, EC_WORD_WHICH, EC_WORD_ENJOYS, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_AGREE, EC_WORD_EH_QUES, EC_WORD_LOSE, EC_WORD_ONCE, EC_WORD_NONE, EC_WORD_AFTER},
        .monSet = gBattleFrontierTrainerMons_Kathy
    },
    [FRONTIER_TRAINER_PEYTON] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_M,
        .trainerName = __("スギハル$$$$"),
        .speechBefore = {EC_WORD_ADORE, EC_WORD_ADORE, EC_WORD_POKEMON, EC_WORD_ADORE, EC_POKEMON_NATIONAL(KRABBY), EC_WORD_SO},
        .speechWin = {EC_WORD_ADORE, EC_WORD_POKEMON, EC_WORD_TOGETHER, EC_WORD_WHEN_I_WIN, EC_WORD_JOY, EC_WORD_SO},
        .speechLose = {EC_WORD_ADORE, EC_WORD_POKEMON, EC_WORD_LOST, EC_WORD_CUTENESS, EC_WORD_INCREASING, EC_WORD_PRETTY},
        .monSet = gBattleFrontierTrainerMons_Peyton
    },
    [FRONTIER_TRAINER_JULIAN] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_M,
        .trainerName = __("ナオジ$$$$$"),
        .speechBefore = {EC_WORD_HE_S, EC_WORD_POKEMON, EC_WORD_ADORE, EC_WORD_SHALLOW, EC_WORD_EVER, EC_WORD_QUES},
        .speechWin = {EC_WORD_UH_OH, EC_WORD_HE, EC_EMPTY_WORD, EC_WORD_QUESTION, EC_WORD_WERE, EC_WORD_HEY_QUES},
        .speechLose = {EC_WORD_OKAY, EC_WORD_HE_S, EC_WORD_POKEMON, EC_WORD_ADORE, EC_WORD_SEE, EC_WORD_WERE},
        .monSet = gBattleFrontierTrainerMons_Julian
    },
    [FRONTIER_TRAINER_QUINN] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_M,
        .trainerName = __("ミノブ$$$$$"),
        .speechBefore = {EC_WORD_HERS, EC_WORD_POKEMON, EC_WORD_LADY, EC_WORD_AM, EC_WORD_EVER, EC_WORD_ELLIPSIS},
        .speechWin = {EC_WORD_IDOL, EC_WORD_WERE, EC_WORD_EXCL_EXCL, EC_WORD_HERS, EC_WORD_POKEMON, EC_WORD_LADY},
        .speechLose = {EC_MOVE(NIGHTMARE), EC_WORD_WERE, EC_WORD_EXCL_EXCL, EC_WORD_HERS, EC_WORD_POKEMON, EC_WORD_LADY},
        .monSet = gBattleFrontierTrainerMons_Quinn
    },
    [FRONTIER_TRAINER_HAYLEE] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_F,
        .trainerName = __("ヌマエ$$$$$"),
        .speechBefore = {EC_WORD_HERS, EC_WORD_FEELING, EC_WORD_AM, EC_WORD_YET, EC_WORD_UNDERSTAND, EC_WORD_NONE},
        .speechWin = {EC_WORD_HAPPY, EC_WORD_GWAH, EC_WORD_FEELING, EC_POKEMON(CASTFORM), EC_POKEMON(CASTFORM), EC_EMPTY_WORD},
        .speechLose = {EC_WORD_ANGRY, EC_WORD_GWAH, EC_WORD_FEELING, EC_POKEMON(SHELGON), EC_WORD_WITHOUT, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Haylee
    },
    [FRONTIER_TRAINER_AMANDA] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_F,
        .trainerName = __("フミカ$$$$$"),
        .speechBefore = {EC_WORD_SHE, EC_WORD_FATHER, EC_WORD_GRANDMOTHER, EC_WORD_CHILDREN, EC_WORD_WE, EC_WORD_TRAINER},
        .speechWin = {EC_WORD_FATHER, EC_WORD_WON, EC_WORD_ANYWHERE, EC_WORD_NIGHT, EC_WORD_MOVIE, EC_WORD_DATE},
        .speechLose = {EC_WORD_FATHER, EC_WORD_LOSS, EC_WORD_WITHOUT, EC_WORD_ALMOST, EC_WORD_HOME, EC_WORD_GO_HOME},
        .monSet = gBattleFrontierTrainerMons_Amanda
    },
    [FRONTIER_TRAINER_STACY] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_F,
        .trainerName = __("キリエ$$$$$"),
        .speechBefore = {EC_WORD_WHEN, EC_WORD_POKEMON, EC_WORD_AROUND, EC_WORD_CUTE, EC_WORD_DIDN_T, EC_WORD_WITHOUT},
        .speechWin = {EC_WORD_EVER, EC_WORD_QUES, EC_WORD_LAVISH, EC_WORD_FANTASTIC, EC_WORD_CAN_WIN, EC_WORD_OF},
        .speechLose = {EC_WORD_OH_QUES, EC_WORD_QUES, EC_WORD_EVERY, EC_WORD_LAVISH, EC_WORD_IMPOSSIBLE, EC_WORD_QUES},
        .monSet = gBattleFrontierTrainerMons_Stacy
    },
    [FRONTIER_TRAINER_RAFAEL] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_M,
        .trainerName = __("ヨリノブ$$$$"),
        .speechBefore = {EC_WORD_ISN_T_IT_QUES, EC_WORD_ISN_T_IT_QUES, EC_WORD_SAID, EC_WORD_LOOKS, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_BESIDE, EC_WORD_BESIDE, EC_WORD_INSIDE, EC_WORD_MOMENTUM, EC_WORD_SO, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_THINGS, EC_WORD_WITHOUT, EC_WORD_THINGS, EC_WORD_WITHOUT, EC_WORD_IT, EC_WORD_USELESS},
        .monSet = gBattleFrontierTrainerMons_Rafael
    },
    [FRONTIER_TRAINER_OLIVER] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_M,
        .trainerName = __("コダマ$$$$$"),
        .speechBefore = {EC_WORD_THEIR, EC_WORD_GENIUS, EC_WORD_FOE, EC_WORD_TALENT, EC_WORD_SHOW, EC_WORD_GIVE},
        .speechWin = {EC_WORD_HEH, EC_WORD_GENIUS, EC_WORD_FOE, EC_WORD_TALENT, EC_WORD_SHOW, EC_WORD_DONE},
        .speechLose = {EC_WORD_PLACE, EC_WORD_MORE, EC_WORD_GENIUS, EC_WORD_AROUND, EC_WORD_CASE, EC_WORD_IS_IT_QUES},
        .monSet = gBattleFrontierTrainerMons_Oliver
    },
    [FRONTIER_TRAINER_PAYTON] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_M,
        .trainerName = __("ハンペイ$$$$"),
        .speechBefore = {EC_WORD_WE, EC_WORD_EGG, EC_WORD_FROM, EC_WORD_CARE, EC_WORD_KNOWS, EC_WORD_OUT},
        .speechWin = {EC_WORD_WE, EC_WORD_GOOD, EC_WORD_ARE, EC_WORD_SMOOTH, EC_WORD_KNOWS, EC_WORD_GIVE},
        .speechLose = {EC_WORD_WE, EC_WORD_DISAPPOINT, EC_WORD_CAN_T, EC_WORD_SMOOTH, EC_WORD_KNOWS, EC_WORD_GIVE},
        .monSet = gBattleFrontierTrainerMons_Payton
    },
    [FRONTIER_TRAINER_PAMELA] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_F,
        .trainerName = __("ミイナ$$$$$"),
        .speechBefore = {EC_WORD_POKEMON, EC_WORD_WE, EC_WORD_KIND, EC_WORD_TRAINER, EC_WORD_ADORE, EC_WORD_THERE},
        .speechWin = {EC_WORD_CLOSE, EC_WORD_THERE, EC_WORD_EVER, EC_WORD_YOU, EC_WORD_KIND, EC_WORD_FROM},
        .speechLose = {EC_WORD_YOU, EC_WORD_KIND, EC_WORD_ABOVE, EC_WORD_STRONG, EC_WORD_FABULOUS, EC_WORD_EVER},
        .monSet = gBattleFrontierTrainerMons_Pamela
    },
    [FRONTIER_TRAINER_ELIZA] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_F,
        .trainerName = __("マカコ$$$$$"),
        .speechBefore = {EC_WORD_POKEMON, EC_WORD_HERS, EC_WORD_CHILDREN, EC_WORD_SEE, EC_WORD_CUTE, EC_WORD_OF},
        .speechWin = {EC_WORD_GIGGLE, EC_WORD_MOTHER, EC_WORD_HAPPY, EC_WORD_WE, EC_WORD_MUCH, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_OH_QUES, EC_WORD_OH_QUES, EC_WORD_WE, EC_WORD_LOST, EC_WORD_FORGIVE, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Eliza
    },
    [FRONTIER_TRAINER_MARISA] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_F,
        .trainerName = __("ジュンカ$$$$"),
        .speechBefore = {EC_WORD_SERIOUS, EC_WORD_MATCH, EC_WORD_EVER, EC_WORD_SISTER, EC_WORD_PROMISE, EC_WORD_WITHOUT},
        .speechWin = {EC_WORD_ANOTHER, EC_WORD_TRY, EC_WORD_EVER, EC_WORD_SISTER, EC_WORD_PROMISE, EC_WORD_WITHOUT},
        .speechLose = {EC_WORD_SMELL, EC_WORD_ABSOLUTELY, EC_WORD_WITHOUT, EC_WORD_SISTER, EC_WORD_PROMISE, EC_WORD_WITHOUT},
        .monSet = gBattleFrontierTrainerMons_Marisa
    },
    [FRONTIER_TRAINER_LEWIS] = {
        .facilityClass = FACILITY_CLASS_BUG_CATCHER,
        .trainerName = __("エイタ$$$$$"),
        .speechBefore = {EC_WORD_BUG, EC_WORD_SCARY, EC_WORD_BELONGS_TO, EC_WORD_EHEHE, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_EHEHE, EC_WORD_MMM, EC_WORD_BUG, EC_WORD_WERE, EC_WORD_ARE, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_BUG, EC_WORD_SCARY, EC_WORD_ONCE, EC_WORD_IS, EC_WORD_NONE, EC_WORD_BELONGS_TO},
        .monSet = gBattleFrontierTrainerMons_Lewis
    },
    [FRONTIER_TRAINER_YOSHI] = {
        .facilityClass = FACILITY_CLASS_BUG_CATCHER,
        .trainerName = __("カスケ$$$$$"),
        .speechBefore = {EC_WORD_BUG, EC_WORD_HEART, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_RATHER, EC_WORD_BUG, EC_WORD_INVINCIBLE, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_BUG, EC_WORD_BUG, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Yoshi
    },
    [FRONTIER_TRAINER_DESTIN] = {
        .facilityClass = FACILITY_CLASS_BUG_CATCHER,
        .trainerName = __("タケフミ$$$$"),
        .speechBefore = {EC_WORD_HIGHS, EC_WORD_BUG, EC_WORD_BUG, EC_WORD_SLIDE, EC_WORD_HEY_QUES, EC_WORD_ELLIPSIS},
        .speechWin = {EC_WORD_HOT, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_MOVE(OVERHEAT), EC_WORD_WERE, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_THIN, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_WATER, EC_WORD_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Destin
    },
    [FRONTIER_TRAINER_KEON] = {
        .facilityClass = FACILITY_CLASS_NINJA_BOY,
        .trainerName = __("テツ$$$$$$"),
        .speechBefore = {EC_WORD_FORGET, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_WORD_HOO_HAH, EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_FORGET, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_WORD_THEY, EC_WORD_STRONG, EC_WORD_ELLIPSIS},
        .speechLose = {EC_WORD_APOLOGIZE, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Keon
    },
    [FRONTIER_TRAINER_STUART] = {
        .facilityClass = FACILITY_CLASS_NINJA_BOY,
        .trainerName = __("イサフミ$$$$"),
        .speechBefore = {EC_WORD_SON, EC_WORD_PROMISE, EC_WORD_EXCL_EXCL, EC_WORD_HOT, EC_WORD_BATTLE, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_YAY, EC_WORD_YAY, EC_WORD_EXCL_EXCL, EC_WORD_THEY, EC_WORD_THAT_S, EC_WORD_MEGA},
        .speechLose = {EC_WORD_1_HIT_KO_EXCL, EC_WORD_WON_T, EC_WORD_HEY_QUES, EC_WORD_LOSER, EC_WORD_HEY_QUES, EC_WORD_THEY},
        .monSet = gBattleFrontierTrainerMons_Stuart
    },
    [FRONTIER_TRAINER_NESTOR] = {
        .facilityClass = FACILITY_CLASS_NINJA_BOY,
        .trainerName = __("ダイゴロウ$$$"),
        .speechBefore = {EC_WORD_DESTROYED, EC_MOVE2(CURSE), EC_WORD_ATTACK, EC_WORD_HE, EC_WORD_IGNORANT, EC_WORD_QUES},
        .speechWin = {EC_WORD_HE, EC_WORD_WERE, EC_WORD_EVER, EC_WORD_DESTROYED, EC_MOVE2(CURSE), EC_WORD_OF},
        .speechLose = {EC_WORD_DESTROYED, EC_WORD_FAST, EC_WORD_ISN_T_IT_QUES, EC_WORD_LOSER, EC_WORD_WITHOUT, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Nestor
    },
    [FRONTIER_TRAINER_DERRICK] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = __("タダスケ$$$$"),
        .speechBefore = {EC_MOVE2(MEDITATE), EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_SHAKY, EC_WORD_ELLIPSIS, EC_WORD_SHAKY},
        .speechWin = {EC_WORD_BEAUTIFUL, EC_WORD_OR, EC_WORD_QUES_EXCL, EC_WORD_THEIR, EC_MOVE2(MEDITATE), EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_THIN, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_WORD_YET, EC_MOVE2(MEDITATE), EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Derrick
    },
    [FRONTIER_TRAINER_BRYSON] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = __("ホウジ$$$$$"),
        .speechBefore = {EC_WORD_SHE, EC_WORD_OF, EC_MOVE2(COTTON_SPORE), EC_WORD_SOMEHOW, EC_MOVE2(POISON_POWDER), EC_WORD_WERE},
        .speechWin = {EC_WORD_DAUGHTER, EC_WORD_FAINT, EC_WORD_TIMES, EC_MOVE2(POISON_POWDER), EC_WORD_FOR, EC_WORD_WERE},
        .speechLose = {EC_WORD_AWFUL, EC_MOVE2(WHIRLWIND), EC_WORD_JOKING, EC_WORD_HERS, EC_MOVE2(COTTON_SPORE), EC_WORD_DASH_DASH_DASH},
        .monSet = gBattleFrontierTrainerMons_Bryson
    },
    [FRONTIER_TRAINER_CLAYTON] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = __("サンペイ$$$$"),
        .speechBefore = {EC_WORD_NONE, EC_WORD_NONE, EC_WORD_QUES_EXCL, EC_WORD_NONE, EC_WORD_ARE, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_HERS, EC_WORD_POKENAV, EC_WORD_EXCL_EXCL, EC_WORD_AWW, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_HERS, EC_WORD_SENSE, EC_WORD_EXCL_EXCL, EC_WORD_AWW, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Clayton
    },
    [FRONTIER_TRAINER_TRENTON] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = __("カズト$$$$$"),
        .speechBefore = {EC_WORD_MISS, EC_WORD_MISS, EC_WORD_DASH, EC_WORD_WATER, EC_WORD_OF, EC_WORD_SERVICE},
        .speechWin = {EC_WORD_THIRSTY, EC_WORD_ELLIPSIS, EC_WORD_TASTY, EC_WORD_WANT, EC_WORD_OF, EC_WORD_TIMES},
        .speechLose = {EC_WORD_STORE, EC_WORD_OF, EC_WORD_WATER, EC_WORD_THOSE, EC_WORD_TASTY, EC_WORD_HEY_QUES},
        .monSet = gBattleFrontierTrainerMons_Trenton
    },
    [FRONTIER_TRAINER_JENSON] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = __("シズカ$$$$$"),
        .speechBefore = {EC_WORD_THEIR, EC_WORD_POKEMON, EC_WORD_PREPOSTEROUS, EC_WORD_DAMP, EC_WORD_THOSE, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_HIGHS, EC_WORD_HIS, EC_WORD_POKEMON, EC_WORD_DAMP, EC_WORD_LACKING, EC_WORD_HEY_QUES},
        .speechLose = {EC_WORD_JOKING, EC_WORD_CASE, EC_WORD_WERE, EC_WORD_THEIR, EC_WORD_POKEMON, EC_POKEMON_NATIONAL(CUBONE)},
        .monSet = gBattleFrontierTrainerMons_Jenson
    },
    [FRONTIER_TRAINER_WESLEY] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = __("モズク$$$$$"),
        .speechBefore = {EC_POKEMON_NATIONAL(MEW), EC_WORD_ELLIPSIS, EC_POKEMON_NATIONAL(MEW), EC_WORD_WE_VE, EC_WORD_OF, EC_MOVE2(GROWL)},
        .speechWin = {EC_WORD_CUTE, EC_WORD_OR, EC_WORD_EXCL_EXCL, EC_WORD_ANY, EC_WORD_THESE_WERE, EC_WORD_OR},
        .speechLose = {EC_POKEMON_NATIONAL(MEW), EC_POKEMON_NATIONAL(MEW), EC_WORD_EXCL_EXCL, EC_POKEMON_NATIONAL(MEW), EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Wesley
    },
    [FRONTIER_TRAINER_ANTON] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = __("ザック$$$$$"),
        .speechBefore = {EC_WORD_OKAY, EC_MOVE(THRASH), EC_WORD_OR, EC_WORD_DECIDE, EC_WORD_IS, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_WAHAHAHA, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_BADLY, EC_WORD_OF, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_THIN, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_WORD_DEEP, EC_WORD_HARD, EC_WORD_OF},
        .monSet = gBattleFrontierTrainerMons_Anton
    },
    [FRONTIER_TRAINER_LAWSON] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = __("モリアキ$$$$"),
        .speechBefore = {EC_WORD_YET, EC_WORD_YOUNG, EC_WORD_IS, EC_WORD_VERY, EC_WORD_HERE_GOES, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_LOSER, EC_WORD_HEY_QUES, EC_WORD_EXCL_EXCL, EC_WORD_VERY, EC_WORD_LOSER, EC_WORD_OTHER},
        .speechLose = {EC_WORD_GRANDFATHER, EC_WORD_WHAT_S_UP_QUES, EC_WORD_EXCL_EXCL, EC_WORD_WOBBLY, EC_WORD_IS, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Lawson
    },
    [FRONTIER_TRAINER_SAMMY] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = __("ボガール$$$$"),
        .speechBefore = {EC_WORD_MISS, EC_WORD_BEGINNING, EC_WORD_IS, EC_WORD_WE_VE, EC_WORD_OF, EC_WORD_PARTY},
        .speechWin = {EC_WORD_ENJOY, EC_WORD_OF, EC_WORD_DASH_DASH_DASH, EC_WORD_WE_VE, EC_WORD_OF, EC_WORD_PARTY},
        .speechLose = {EC_WORD_WE_VE, EC_WORD_OF, EC_WORD_PARTY, EC_WORD_PARTY, EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Sammy
    },
    [FRONTIER_TRAINER_ARNIE] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = __("トヨジ$$$$$"),
        .speechBefore = {EC_WORD_RIVAL, EC_WORD_ABSENT, EC_WORD_WITHOUT, EC_WORD_THEY_WERE, EC_WORD_NO_1, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_UH_HUH, EC_WORD_EVER, EC_WORD_DASH, EC_WORD_THEY_WERE, EC_WORD_WIN, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_YEAH, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_REJECT, EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Arnie
    },
    [FRONTIER_TRAINER_ADRIAN] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = __("シゲタ$$$$$"),
        .speechBefore = {EC_WORD_YAHOO, EC_WORD_YAHOO, EC_WORD_YAHOO, EC_WORD_YAHOO, EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_THANKS, EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL, EC_WORD_THANKS, EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_GOOD_BYE, EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL, EC_WORD_GOOD_BYE, EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Adrian
    },
    [FRONTIER_TRAINER_TRISTAN] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = __("ティム$$$$$"),
        .speechBefore = {EC_WORD_THEY_RE, EC_WORD_GENIUS, EC_WORD_THOSE, EC_WORD_READY, EC_WORD_LISTENS, EC_WORD_EVER},
        .speechWin = {EC_WORD_WOWEE, EC_WORD_DASH, EC_WORD_EXCL_EXCL, EC_WORD_ANY, EC_WORD_GENIUS, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_BATTLE, EC_WORD_OF, EC_WORD_TALENT, EC_WORD_NONE, EC_WORD_BUT, EC_WORD_HUH_QUES},
        .monSet = gBattleFrontierTrainerMons_Tristan
    },
    [FRONTIER_TRAINER_JULIANA] = {
        .facilityClass = FACILITY_CLASS_PARASOL_LADY,
        .trainerName = __("ナオエ$$$$$"),
        .speechBefore = {EC_WORD_HAH, EC_WORD_SHOPPING, EC_WORD_AT, EC_WORD_DANGER, EC_WORD_IS_IT_QUES, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_AROUND, EC_WORD_POKEMON, EC_WORD_PLUSH_DOLL, EC_WORD_WANT, EC_WORD_DIDN_T, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_POKEMON, EC_WORD_PLUSH_DOLL, EC_WORD_MORE, EC_WORD_WANT, EC_WORD_DIDN_T, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Juliana
    },
    [FRONTIER_TRAINER_RYLEE] = {
        .facilityClass = FACILITY_CLASS_PARASOL_LADY,
        .trainerName = __("ロビン$$$$$"),
        .speechBefore = {EC_WORD_GUTS, EC_WORD_SHOW, EC_WORD_WOMAN, EC_WORD_GUTS, EC_WORD_NATURAL, EC_WORD_DISLIKE},
        .speechWin = {EC_WORD_BYE_BYE, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_GUTS, EC_WORD_NATURAL, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_OH_DEAR, EC_WORD_TOUGH, EC_WORD_ELLIPSIS, EC_WORD_FABULOUS, EC_WORD_IS, EC_WORD_NONE},
        .monSet = gBattleFrontierTrainerMons_Rylee
    },
    [FRONTIER_TRAINER_CHELSEA] = {
        .facilityClass = FACILITY_CLASS_PARASOL_LADY,
        .trainerName = __("ヤスミン$$$$"),
        .speechBefore = {EC_WORD_DECIDE, EC_WORD_KNOWS, EC_WORD_SINCE, EC_WORD_SHE, EC_WORD_VITAL_SPIRIT, EC_WORD_THOSE},
        .speechWin = {EC_WORD_UNDERSTANDS, EC_WORD_OUT, EC_WORD_EVER, EC_WORD_SHE, EC_WORD_OF, EC_WORD_VITAL_SPIRIT},
        .speechLose = {EC_WORD_NEGATIVE, EC_WORD_OVERWHELMING, EC_WORD_EXCL_EXCL, EC_WORD_DESTROYED, EC_WORD_STRONG, EC_WORD_GWAH},
        .monSet = gBattleFrontierTrainerMons_Chelsea
    },
    [FRONTIER_TRAINER_DANELA] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = __("ナグモ$$$$$"),
        .speechBefore = {EC_WORD_HI, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_YOURS, EC_WORD_OPPONENT, EC_WORD_HUH_QUES},
        .speechWin = {EC_WORD_WEAK, EC_WORD_DASH, EC_WORD_EXCL_EXCL, EC_WORD_TRY, EC_WORD_HUH_QUES, EC_WORD_DASH},
        .speechLose = {EC_WORD_GREAT, EC_WORD_ANYWHERE, EC_EMPTY_WORD, EC_WORD_BYE_BYE, EC_WORD_DASH, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Danela
    },
    [FRONTIER_TRAINER_LIZBETH] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = __("アリア$$$$$"),
        .speechBefore = {EC_WORD_PLACE, EC_WORD_IF_I_WIN, EC_WORD_SISTER, EC_MOVE2(PRESENT), EC_WORD_GIVE, EC_WORD_EVER},
        .speechWin = {EC_WORD_TRIES, EC_WORD_SON, EC_MOVE2(PRESENT), EC_POKEMON_NATIONAL(SMOOCHUM), EC_WORD_DID, EC_MOVE2(PRESENT)},
        .speechLose = {EC_MOVE2(PRESENT), EC_WORD_QUES_EXCL, EC_EMPTY_WORD, EC_WORD_HIGHS, EC_MOVE(DOUBLE_SLAP), EC_WORD_WITHOUT},
        .monSet = gBattleFrontierTrainerMons_Lizbeth
    },
    [FRONTIER_TRAINER_AMELIA] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = __("ヨウコ$$$$$"),
        .speechBefore = {EC_WORD_CUTE, EC_WORD_FASHION, EC_WORD_ADORE, EC_WORD_BATTLE, EC_WORD_AROUND, EC_WORD_EVER},
        .speechWin = {EC_WORD_UNAVOIDABLE, EC_WORD_ANYWHERE, EC_EMPTY_WORD, EC_WORD_YOU, EC_WORD_LOSER, EC_WORD_FROM},
        .speechLose = {EC_WORD_ALMOST, EC_WORD_BEING, EC_WORD_EXCL_EXCL, EC_WORD_SHE, EC_WORD_CHANGE, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Amelia
    },
    [FRONTIER_TRAINER_JILLIAN] = {
        .facilityClass = FACILITY_CLASS_AROMA_LADY,
        .trainerName = __("ミホコ$$$$$"),
        .speechBefore = {EC_WORD_KID, EC_WORD_KID, EC_WORD_ELLIPSIS, EC_WORD_WHAT, EC_WORD_WONDER, EC_WORD_QUES},
        .speechWin = {EC_WORD_OH_DEAR, EC_MOVE(SWEET_SCENT), EC_WORD_BLEND, EC_WORD_OF, EC_WORD_WATER, EC_WORD_EVER},
        .speechLose = {EC_WORD_NEGATIVE, EC_WORD_THICK_FAT, EC_WORD_FROM, EC_WORD_HOT, EC_MOVE2(MUDDY_WATER), EC_WORD_AFTER},
        .monSet = gBattleFrontierTrainerMons_Jillian
    },
    [FRONTIER_TRAINER_ABBIE] = {
        .facilityClass = FACILITY_CLASS_AROMA_LADY,
        .trainerName = __("ソヨギ$$$$$"),
        .speechBefore = {EC_WORD_WOMAN, EC_WORD_HIDDEN, EC_WORD_OF, EC_MOVE(AROMATHERAPY), EC_WORD_EVEN_SO, EC_WORD_GO_AHEAD},
        .speechWin = {EC_WORD_SIGH, EC_WORD_QUITE, EC_WORD_BADLY, EC_MOVE(AROMATHERAPY), EC_WORD_WITHOUT, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_OH_DEAR, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_WORD_OBLIVIOUS, EC_WORD_FOR, EC_WORD_EVER},
        .monSet = gBattleFrontierTrainerMons_Abbie
    },
    [FRONTIER_TRAINER_BRIANA] = {
        .facilityClass = FACILITY_CLASS_AROMA_LADY,
        .trainerName = __("メリー$$$$$"),
        .speechBefore = {EC_WORD_WOMAN, EC_WORD_SAD, EC_WORD_ELLIPSIS, EC_WORD_YOU_RE, EC_WORD_WORKING, EC_WORD_AT},
        .speechWin = {EC_WORD_HIGHS, EC_WORD_IMPOSSIBLE, EC_WORD_ELLIPSIS, EC_WORD_OUT, EC_WORD_OUT, EC_WORD_HARD},
        .speechLose = {EC_WORD_ELLIPSIS, EC_WORD_MEET, EC_WORD_ELLIPSIS, EC_WORD_YOU, EC_WORD_ELLIPSIS, EC_WORD_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Briana
    },
    [FRONTIER_TRAINER_ANTONIO] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = __("ダレン$$$$$"),
        .speechBefore = {EC_WORD_SCATTER, EC_WORD_ELLIPSIS, EC_WORD_QUES, EC_WORD_KNOW, EC_WORD_THAN, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_SCATTER, EC_MOVE(BUBBLE), EC_WORD_NONE, EC_WORD_IS_IT_QUES, EC_WORD_MYSELF, EC_WORD_ELLIPSIS},
        .speechLose = {EC_WORD_SCATTER, EC_WORD_JOKING, EC_EMPTY_WORD, EC_MOVE(UPROAR), EC_WORD_ONLY, EC_WORD_WERE},
        .monSet = gBattleFrontierTrainerMons_Antonio
    },
    [FRONTIER_TRAINER_JADEN] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = __("ヨシノブ$$$$"),
        .speechBefore = {EC_WORD_AS_IF, EC_WORD_LIE, EC_WORD_SEE, EC_WORD_PLACE, EC_WORD_ADORE, EC_WORD_SHALLOW},
        .speechWin = {EC_WORD_MONTH, EC_WORD_MEET, EC_WORD_BUT, EC_WORD_THEY_RE, EC_MOVE(THRASH), EC_WORD_ONLY},
        .speechLose = {EC_WORD_FOREVER, EC_WORD_CAN_T, EC_EMPTY_WORD, EC_WORD_ALMOST, EC_WORD_GOOD_BYE, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Jaden
    },
    [FRONTIER_TRAINER_DAKOTA] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = __("ティンタン$$$"),
        .speechBefore = {EC_MOVE2(METRONOME), EC_WORD_ONLY, EC_WORD_IS, EC_WORD_DANCE, EC_WORD_SEE_YA, EC_WORD_OF},
        .speechWin = {EC_WORD_FAINT, EC_WORD_OR, EC_WORD_EXCL_EXCL, EC_MOVE(THRASH), EC_WORD_OF, EC_WORD_WITHOUT},
        .speechLose = {EC_WORD_GOT, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_FAINT, EC_WORD_SEE, EC_WORD_CAN_T},
        .monSet = gBattleFrontierTrainerMons_Dakota
    },
    [FRONTIER_TRAINER_BRAYDEN] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = __("バッシー$$$$"),
        .speechBefore = {EC_WORD_CLEAR_BODY, EC_WORD_OF, EC_WORD_TOYS, EC_WORD_JOKING, EC_WORD_IMPOSSIBLE, EC_WORD_CAN_T},
        .speechWin = {EC_WORD_ANY, EC_WORD_NORMAL, EC_WORD_CAN, EC_WORD_TOYS, EC_WORD_HAH, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_CLEAR_BODY, EC_WORD_AT, EC_WORD_WERE, EC_WORD_APPEAR, EC_WORD_OF, EC_WORD_THAT_S},
        .monSet = gBattleFrontierTrainerMons_Brayden
    },
    [FRONTIER_TRAINER_CORSON] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = __("シンノスケ$$$"),
        .speechBefore = {EC_POKEMON_NATIONAL(CHANSEY), EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_MOVE2(BEAT_UP), EC_WORD_ISN_T, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_PUSHOVER, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_MEGA, EC_WORD_OTHER, EC_WORD_THEY},
        .speechLose = {EC_WORD_WHY, EC_WORD_WERE, EC_WORD_QUES_EXCL, EC_WORD_ANGRY, EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Corson
    },
    [FRONTIER_TRAINER_TREVIN] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = __("マーロン$$$$"),
        .speechBefore = {EC_WORD_ME, EC_WORD_AS_MUCH_AS, EC_WORD_MUCH, EC_WORD_TRAINER, EC_WORD_ABSENT, EC_WORD_OTHER},
        .speechWin = {EC_WORD_GOOD, EC_WORD_AFTER, EC_WORD_EXCL_EXCL, EC_WORD_ME, EC_WORD_EXCELLENT, EC_WORD_ISN_T},
        .speechLose = {EC_WORD_SERIOUSLY, EC_WORD_OR, EC_WORD_QUES_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Trevin
    },
    [FRONTIER_TRAINER_PATRICK] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = __("ジョニー$$$$"),
        .speechBefore = {EC_WORD_THEY, EC_WORD_PERFECTION, EC_WORD_EXCL_EXCL, EC_WORD_CONCEDE, EC_WORD_HEY_QUES, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_DISAPPOINTED, EC_WORD_SLIDE, EC_WORD_HEY_QUES, EC_WORD_THEY, EC_WORD_PERFECTION, EC_WORD_THOSE},
        .speechLose = {EC_WORD_DISAPPOINTS, EC_WORD_ELLIPSIS, EC_WORD_THAT_WAS, EC_WORD_PERFECTION, EC_WORD_AS, EC_WORD_THEY_RE},
        .monSet = gBattleFrontierTrainerMons_Patrick
    },
    [FRONTIER_TRAINER_KADEN] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = __("ブイチ$$$$$"),
        .speechBefore = {EC_WORD_HE_S, EC_WORD_WHO, EC_WORD_WERE, EC_WORD_WHAT, EC_WORD_SLIDE, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_HIGHS, EC_WORD_DASH, EC_EMPTY_WORD, EC_WORD_SURPRISE, EC_WORD_THESE, EC_WORD_OTHER},
        .speechLose = {EC_WORD_THEY_RE, EC_WORD_WHO, EC_WORD_ELLIPSIS, EC_WORD_FATHER, EC_WORD_ELLIPSIS, EC_WORD_MOTHER},
        .monSet = gBattleFrontierTrainerMons_Kaden
    },
    [FRONTIER_TRAINER_MAXWELL] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = __("サブロウタ$$$"),
        .speechBefore = {EC_WORD_HEY_QUES, EC_WORD_HIS, EC_WORD_RIVAL, EC_WORD_THAT_S, EC_WORD_WHO, EC_WORD_QUES},
        .speechWin = {EC_WORD_ME, EC_WORD_OF, EC_WORD_RIVAL, EC_WORD_HER, EC_WORD_OFF, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_ME, EC_WORD_OF, EC_WORD_RIVAL, EC_WORD_I_CHOOSE_YOU, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Maxwell
    },
    [FRONTIER_TRAINER_DARYL] = {
        .facilityClass = FACILITY_CLASS_HIKER,
        .trainerName = __("ヒダカ$$$$$"),
        .speechBefore = {EC_WORD_UGLY, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_ALWAYS, EC_MOVE2(TAKE_DOWN), EC_WORD_ISN_T},
        .speechWin = {EC_WORD_UP, EC_WORD_WERE, EC_WORD_QUES_EXCL, EC_WORD_OLD, EC_WORD_ISN_T, EC_WORD_WE_VE},
        .speechLose = {EC_WORD_HE_S, EC_WORD_LEGEND, EC_WORD_OF, EC_WORD_DESTROYED, EC_MOVE(DOUBLE_EDGE), EC_WORD_OR},
        .monSet = gBattleFrontierTrainerMons_Daryl
    },
    [FRONTIER_TRAINER_KENNETH] = {
        .facilityClass = FACILITY_CLASS_HIKER,
        .trainerName = __("エミール$$$$"),
        .speechBefore = {EC_WORD_YO, EC_WORD_YO, EC_WORD_EXCL_EXCL, EC_MOVE2(SLACK_OFF), EC_WORD_SEE_YA, EC_WORD_ARE},
        .speechWin = {EC_WORD_WAHAHAHA, EC_MOVE(TORMENT), EC_WORD_STRATEGY, EC_WORD_WON_T, EC_WORD_OF, EC_WORD_WERE},
        .speechLose = {EC_WORD_YO, EC_WORD_YO, EC_WORD_EXCL_EXCL, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_FORGIVE, EC_WORD_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Kenneth
    },
    [FRONTIER_TRAINER_RICH] = {
        .facilityClass = FACILITY_CLASS_HIKER,
        .trainerName = __("ソウキ$$$$$"),
        .speechBefore = {EC_WORD_A_TINY_BIT, EC_WORD_YOU, EC_MOVE(FACADE), EC_WORD_JOKING, EC_WORD_ALL_RIGHT, EC_WORD_QUES},
        .speechWin = {EC_WORD_HIGHS, EC_WORD_UH_HUH, EC_WORD_HUH_QUES, EC_WORD_ALL_RIGHT, EC_WORD_OR, EC_WORD_QUES},
        .speechLose = {EC_WORD_THIN, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_WORD_SHE_WAS, EC_WORD_TERRIBLE, EC_WORD_ELLIPSIS_EXCL},
        .monSet = gBattleFrontierTrainerMons_Rich
    },
    [FRONTIER_TRAINER_CADEN] = {
        .facilityClass = FACILITY_CLASS_KINDLER,
        .trainerName = __("モンジロウ$$$"),
        .speechBefore = {EC_WORD_VITAL_SPIRIT, EC_WORD_OR, EC_WORD_QUES, EC_WORD_NO_MATCH, EC_WORD_OTHER, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_ELLIPSIS, EC_POKEMON_NATIONAL(MOLTRES), EC_WORD_ELLIPSIS, EC_POKEMON_NATIONAL(MOLTRES), EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_HAH, EC_WORD_TIRED, EC_WORD_TOO, EC_WORD_NEGATIVE, EC_WORD_HOT, EC_WORD_HOT},
        .monSet = gBattleFrontierTrainerMons_Caden
    },
    [FRONTIER_TRAINER_MARLON] = {
        .facilityClass = FACILITY_CLASS_KINDLER,
        .trainerName = __("アサト$$$$$"),
        .speechBefore = {EC_WORD_RADIO, EC_WORD_SEEMS, EC_WORD_HEY_QUES, EC_WORD_POKEDEX, EC_WORD_THAT_S, EC_WORD_HEY_QUES},
        .speechWin = {EC_WORD_RADIO, EC_WORD_OR, EC_WORD_ELLIPSIS, EC_WORD_MEGA, EC_WORD_HEY_QUES, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS},
        .speechLose = {EC_WORD_DIFFERENT, EC_WORD_BELONGS_TO, EC_WORD_IS, EC_WORD_POKENAV, EC_WORD_THAT_S, EC_WORD_CONFUSED},
        .monSet = gBattleFrontierTrainerMons_Marlon
    },
    [FRONTIER_TRAINER_NASH] = {
        .facilityClass = FACILITY_CLASS_KINDLER,
        .trainerName = __("モウキ$$$$$"),
        .speechBefore = {EC_WORD_SHE_IS, EC_WORD_FIRE, EC_WORD_EXCL_EXCL, EC_WORD_MISS, EC_WORD_COME_ON, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_FUFUFU, EC_WORD_ELLIPSIS, EC_WORD_HE_S, EC_WORD_FIERY, EC_WORD_OF, EC_MOVE2(ATTRACT)},
        .speechLose = {EC_WORD_EEK, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_WATER, EC_WORD_IMPOSSIBLE, EC_WORD_DASH_DASH_DASH},
        .monSet = gBattleFrontierTrainerMons_Nash
    },
    [FRONTIER_TRAINER_ROBBY] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_M,
        .trainerName = __("アユム$$$$$"),
        .speechBefore = {EC_WORD_HAHAHA, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_MEET_YOU, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_WOMAN, EC_WORD_REFRESHING, EC_WORD_LEADER, EC_WORD_THERE, EC_WORD_WITHOUT, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_SHALLOW, EC_WORD_BAD, EC_WORD_EXCL_EXCL, EC_WORD_TOYS, EC_WORD_THROW, EC_WORD_ARE},
        .monSet = gBattleFrontierTrainerMons_Robby
    },
    [FRONTIER_TRAINER_REECE] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_M,
        .trainerName = __("デリック$$$$"),
        .speechBefore = {EC_MOVE2(TELEPORT), EC_WORD_INSTEAD, EC_WORD_FAST, EC_WORD_SHE_WAS, EC_WORD_OPPONENT, EC_WORD_WERE},
        .speechWin = {EC_WORD_ANY, EC_WORD_FAST, EC_WORD_EXCL_EXCL, EC_WORD_SHE_WAS, EC_WORD_NO_1, EC_WORD_ISN_T},
        .speechLose = {EC_WORD_LIE, EC_WORD_CAN_T_WIN, EC_WORD_AFTER, EC_MOVE2(TELEPORT), EC_WORD_JOKING, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Reece
    },
    [FRONTIER_TRAINER_KATHRYN] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_F,
        .trainerName = __("メロディ$$$$"),
        .speechBefore = {EC_WORD_TRAINS, EC_WORD_WAS, EC_WORD_ONLY, EC_WORD_IS, EC_WORD_IMPOSSIBLE, EC_WORD_QUES},
        .speechWin = {EC_MOVE(TORMENT), EC_WORD_DEEP, EC_WORD_SLIDE, EC_WORD_FROM, EC_WORD_WITHOUT, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_BAD, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_WHY, EC_WORD_IMPOSSIBLE, EC_WORD_FOR},
        .monSet = gBattleFrontierTrainerMons_Kathryn
    },
    [FRONTIER_TRAINER_ELLEN] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_F,
        .trainerName = __("ナツル$$$$$"),
        .speechBefore = {EC_WORD_EGG, EC_WORD_OF, EC_WORD_FROM, EC_WORD_DO, EC_WORD_ELLIPSIS, EC_WORD_AWESOME},
        .speechWin = {EC_WORD_GOING, EC_WORD_ANYWHERE, EC_EMPTY_WORD, EC_WORD_BESIDE, EC_WORD_EXCELLENT, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_SHALLOW, EC_WORD_OUTSIDE, EC_EMPTY_WORD, EC_WORD_WHEN_I_WIN, EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Ellen
    },
    [FRONTIER_TRAINER_RAMON] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = __("カルロス$$$$"),
        .speechBefore = {EC_WORD_OH_KAY, EC_WORD_DONE, EC_WORD_EXCL_EXCL, EC_WORD_EXCELLENT, EC_WORD_WERE, EC_WORD_DASH},
        .speechWin = {EC_WORD_WHY, EC_WORD_HAPPY, EC_WORD_OR, EC_WORD_QUES, EC_WORD_WON, EC_WORD_FROM},
        .speechLose = {EC_WORD_WHY, EC_WORD_HAPPY, EC_WORD_OR, EC_WORD_QUES, EC_WORD_SECRET, EC_WORD_CAN_T},
        .monSet = gBattleFrontierTrainerMons_Ramon
    },
    [FRONTIER_TRAINER_ARTHUR] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = __("ケント$$$$$"),
        .speechBefore = {EC_WORD_VITAL_SPIRIT, EC_WORD_AWESOME, EC_WORD_EXCL_EXCL, EC_WORD_AWESOME, EC_WORD_WERE, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_PERFECT, EC_WORD_AWESOME, EC_WORD_EXCL_EXCL, EC_WORD_EXCELLENT, EC_WORD_CAN_T, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_LOSS, EC_WORD_ISN_T, EC_WORD_AWESOME, EC_WORD_AWESOME, EC_WORD_THANK_YOU, EC_WORD_A},
        .monSet = gBattleFrontierTrainerMons_Arthur
    },
    [FRONTIER_TRAINER_ALONDRA] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_F,
        .trainerName = __("リル$$$$$$"),
        .speechBefore = {EC_WORD_DAILY, EC_MOVE2(DIVE), EC_WORD_WITHOUT, EC_WORD_DAILY, EC_WORD_ENJOYS, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_MOVE2(DIVE), EC_WORD_LEGEND, EC_EMPTY_WORD, EC_WORD_SHE_WAS, EC_WORD_MAKING, EC_WORD_IN},
        .speechLose = {EC_MOVE2(DIVE), EC_WORD_EXCELLENT, EC_WORD_EVEN_SO, EC_WORD_A_TINY_BIT, EC_WORD_SHAKY, EC_WORD_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Alondra
    },
    [FRONTIER_TRAINER_ADRIANA] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_F,
        .trainerName = __("タマエ$$$$$"),
        .speechBefore = {EC_WORD_INCREDIBLE, EC_WORD_AS_MUCH_AS, EC_WORD_OF, EC_WORD_SWIFT_SWIM, EC_WORD_SHOW, EC_WORD_GIVE},
        .speechWin = {EC_WORD_SWIFT_SWIM, EC_WORD_SWIFT_SWIM, EC_WORD_SWIFT_SWIM, EC_WORD_SWIFT_SWIM, EC_WORD_SWIFT_SWIM, EC_WORD_SWIFT_SWIM},
        .speechLose = {EC_WORD_SWIFT_SWIM, EC_WORD_SWIFT_SWIM, EC_WORD_SWIFT_SWIM, EC_WORD_ELLIPSIS, EC_WORD_TIRED, EC_WORD_WAS},
        .monSet = gBattleFrontierTrainerMons_Adriana
    },
    [FRONTIER_TRAINER_MALIK] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_M,
        .trainerName = __("チョウ$$$$$"),
        .speechBefore = {EC_WORD_HIGHS, EC_WORD_TOTALLY, EC_WORD_BATTLE, EC_WORD_DISASTER, EC_WORD_WERE, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_FINALLY, EC_WORD_WON, EC_WORD_ELLIPSIS, EC_WORD_TIRED, EC_WORD_WAS, EC_WORD_HEY_QUES},
        .speechLose = {EC_WORD_FINALLY, EC_WORD_LOSS, EC_WORD_WAS, EC_WORD_TIRED, EC_WORD_WAS, EC_WORD_HEY_QUES},
        .monSet = gBattleFrontierTrainerMons_Malik
    },
    [FRONTIER_TRAINER_JILL] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_F,
        .trainerName = __("ヒカル$$$$$"),
        .speechBefore = {EC_MOVE2(QUICK_ATTACK), EC_WORD_OF, EC_WORD_SHINE, EC_WORD_COUNT_ON, EC_WORD_DOES, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_MOVE2(QUICK_ATTACK), EC_WORD_OF, EC_WORD_SHINE, EC_WORD_WON, EC_WORD_DOES, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_MOVE2(QUICK_ATTACK), EC_WORD_OF, EC_WORD_SHINE, EC_WORD_GIVE_UP, EC_WORD_DOES, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Jill
    },
    [FRONTIER_TRAINER_ERIK] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_M,
        .trainerName = __("ジュウベイ$$$"),
        .speechBefore = {EC_WORD_OH, EC_WORD_YES, EC_WORD_EXCL_EXCL, EC_WORD_THE, EC_MOVE(SWIFT), EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_OH, EC_WORD_THANK_YOU, EC_WORD_EXCL_EXCL, EC_WORD_THE, EC_MOVE(SWIFT), EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_WOWEE, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_NO, EC_WORD_NO, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Erik
    },
    [FRONTIER_TRAINER_YAZMIN] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_F,
        .trainerName = __("ソナ$$$$$$"),
        .speechBefore = {EC_WORD_BIKE, EC_WORD_JOKING, EC_WORD_EXCL_EXCL, EC_WORD_I, EC_WORD_RUNS, EC_WORD_IN},
        .speechWin = {EC_WORD_THIN, EC_WORD_EXCELLENT, EC_WORD_EXCL_EXCL, EC_WORD_YET, EC_WORD_RUN, EC_WORD_GWAH},
        .speechLose = {EC_WORD_BYE_BYE, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_RUNS, EC_WORD_CHANGE, EC_WORD_GWAH},
        .monSet = gBattleFrontierTrainerMons_Yazmin
    },
    [FRONTIER_TRAINER_JAMAL] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = __("ビル$$$$$$"),
        .speechBefore = {EC_WORD_GIGGLE, EC_WORD_ELLIPSIS_EXCL, EC_WORD_NEARLY, EC_WORD_FATHER, EC_WORD_OR, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS},
        .speechWin = {EC_WORD_HIGHS, EC_WORD_WAIT, EC_WORD_GOOD, EC_WORD_TOGETHER, EC_WORD_PLAY, EC_WORD_GOOD},
        .speechLose = {EC_WORD_CHILDREN, EC_WORD_POKEMON, EC_WORD_MOTHER, EC_WORD_WE, EC_WORD_ADORE, EC_WORD_HAVEN_T},
        .monSet = gBattleFrontierTrainerMons_Jamal
    },
    [FRONTIER_TRAINER_LESLIE] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_F,
        .trainerName = __("カーリー$$$$"),
        .speechBefore = {EC_WORD_ANTICIPATION, EC_WORD_EXCL_EXCL, EC_WORD_NEARLY, EC_WORD_MOTHER, EC_WORD_FOR, EC_WORD_ELLIPSIS_EXCL},
        .speechWin = {EC_WORD_JOY, EC_WORD_AT, EC_WORD_EXCL_EXCL, EC_WORD_A_TINY_BIT, EC_WORD_SCARY, EC_WORD_GOOD},
        .speechLose = {EC_WORD_LOSS, EC_WORD_EVEN_SO, EC_WORD_MOTHER, EC_WORD_HAPPINESS, EC_WORD_FULL, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Leslie
    },
    [FRONTIER_TRAINER_DAVE] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_M,
        .trainerName = __("シアムン$$$$"),
        .speechBefore = {EC_WORD_HOLIDAY, EC_WORD_WERE, EC_WORD_HUH_QUES, EC_WORD_UP, EC_WORD_WOULD, EC_WORD_OR},
        .speechWin = {EC_WORD_SPORTS, EC_WORD_TOURNAMENT, EC_WORD_WENT, EC_WORD_OR, EC_WORD_HEY_QUES, EC_WORD_ANY},
        .speechLose = {EC_WORD_DROOLING, EC_WORD_GAME, EC_WORD_OR, EC_WORD_ANY, EC_WORD_ELLIPSIS, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Dave
    },
    [FRONTIER_TRAINER_CARLO] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_M,
        .trainerName = __("ジンベイ$$$$"),
        .speechBefore = {EC_WORD_ELLIPSIS, EC_WORD_HAH, EC_WORD_EXCL_EXCL, EC_WORD_HOO_HAH, EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_GIVE_UP, EC_WORD_OR, EC_WORD_EXCL_EXCL, EC_WORD_TRULY, EC_WORD_VERY, EC_MOVE(EXTREME_SPEED)},
        .speechLose = {EC_WORD_VERY, EC_MOVE(EXTREME_SPEED), EC_EMPTY_WORD, EC_WORD_WON_T, EC_WORD_OF, EC_WORD_WERE},
        .monSet = gBattleFrontierTrainerMons_Carlo
    },
    [FRONTIER_TRAINER_EMILIA] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_F,
        .trainerName = __("キャリー$$$$"),
        .speechBefore = {EC_WORD_HERS, EC_WORD_WORRY, EC_WORD_QUES, EC_WORD_NONE, EC_WORD_HEY_QUES, EC_WORD_ELLIPSIS},
        .speechWin = {EC_WORD_AHAHA, EC_WORD_ELLIPSIS, EC_WORD_GIGGLE, EC_WORD_HIGHS, EC_WORD_EXCELLENT, EC_WORD_ELLIPSIS},
        .speechLose = {EC_WORD_AHAHA, EC_WORD_ELLIPSIS, EC_WORD_GIGGLE, EC_WORD_HIGHS, EC_WORD_ENJOY, EC_WORD_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Emilia
    },
    [FRONTIER_TRAINER_DALIA] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_F,
        .trainerName = __("カナエ$$$$$"),
        .speechBefore = {EC_WORD_BESIDE, EC_WORD_A_LOT, EC_WORD_EXPENSIVE, EC_WORD_BIKE, EC_WORD_THOSE, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_USELESS, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_TALKING, EC_WORD_ALL, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_BIKE, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_HERS, EC_WORD_FRIEND, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Dalia
    },
    [FRONTIER_TRAINER_HITOMI] = {
        .facilityClass = FACILITY_CLASS_BLACK_BELT,
        .trainerName = __("カズ$$$$$$"),
        .speechBefore = {EC_WORD_HOO_HAH, EC_WORD_DASH, EC_WORD_EXCL_EXCL, EC_WORD_WAS, EC_WORD_DASH, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_WHAT, EC_WORD_DASH, EC_WORD_QUES_EXCL, EC_WORD_ME, EC_WORD_DONE, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_AIYEEH, EC_WORD_DASH, EC_WORD_EXCL_EXCL, EC_WORD_FORGET, EC_WORD_YO, EC_WORD_DASH_DASH_DASH},
        .monSet = gBattleFrontierTrainerMons_Hitomi
    },
    [FRONTIER_TRAINER_RICARDO] = {
        .facilityClass = FACILITY_CLASS_BLACK_BELT,
        .trainerName = __("ヤスキ$$$$$"),
        .speechBefore = {EC_WORD_MISS, EC_WORD_COME_ON, EC_EMPTY_WORD, EC_WORD_PLAYED, EC_WORD_SEE_YA, EC_WORD_WITHOUT},
        .speechWin = {EC_WORD_QUESTION, EC_WORD_WERE, EC_WORD_OTHER, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_RICKETY, EC_WORD_ELLIPSIS, EC_WORD_FORGIVE, EC_WORD_BEING, EC_WORD_APOLOGIZE, EC_WORD_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Ricardo
    },
    [FRONTIER_TRAINER_SHIZUKA] = {
        .facilityClass = FACILITY_CLASS_BLACK_BELT,
        .trainerName = __("バラトシン$$$"),
        .speechBefore = {EC_WORD_SHOW, EC_WORD_OR, EC_WORD_ELLIPSIS, EC_WORD_SERIOUS, EC_WORD_OF, EC_WORD_POWER},
        .speechWin = {EC_WORD_FAINTED, EC_WORD_NONE, EC_WORD_OTHER, EC_WORD_ELSE, EC_WORD_TRAINER, EC_WORD_WERE},
        .speechLose = {EC_WORD_PERFECTION, EC_WORD_WERE, EC_EMPTY_WORD, EC_WORD_HE_S, EC_WORD_ELLIPSIS, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Shizuka
    },
    [FRONTIER_TRAINER_JOANA] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = __("チナツ$$$$$"),
        .speechBefore = {EC_WORD_TO_HER, EC_WORD_CAN_T_WIN, EC_WORD_EXCL_EXCL, EC_WORD_YOU_RE, EC_WORD_LOSE, EC_WORD_GWAH},
        .speechWin = {EC_WORD_WHOAH, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_HOW_DO, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_LOST, EC_WORD_NONE, EC_WORD_EXCL_EXCL, EC_WORD_YET, EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Joana
    },
    [FRONTIER_TRAINER_KELLY] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = __("ミワコ$$$$$"),
        .speechBefore = {EC_WORD_NIGHTTIME, EC_WORD_OF, EC_WORD_SCHOOL, EC_WORD_THAT_S, EC_WORD_SERIOUSLY, EC_WORD_DANGER},
        .speechWin = {EC_MOVE(UPROAR), EC_WORD_GRANDMOTHER, EC_WORD_GHOST, EC_WORD_NEED, EC_WORD_OF, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_TEACHER, EC_WORD_BEEN, EC_WORD_JOY, EC_WORD_SEE, EC_WORD_DISASTER, EC_WORD_SINCE},
        .monSet = gBattleFrontierTrainerMons_Kelly
    },
    [FRONTIER_TRAINER_RAYNA] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = __("クォン$$$$$"),
        .speechBefore = {EC_WORD_SHE_IS, EC_WORD_EXCELLENT, EC_WORD_OF, EC_WORD_HUGE_POWER, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_FAINT, EC_WORD_QUES_EXCL, EC_EMPTY_WORD, EC_WORD_HERS, EC_WORD_POWER, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_LOSER, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_WORD_SHE, EC_WORD_LOSER, EC_WORD_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Rayna
    },
    [FRONTIER_TRAINER_EVAN] = {
        .facilityClass = FACILITY_CLASS_EXPERT_M,
        .trainerName = __("ノブアキ$$$$"),
        .speechBefore = {EC_WORD_FANTASTIC, EC_WORD_DASH, EC_WORD_THAT_S, EC_WORD_STENCH, EC_WORD_SLIDE, EC_WORD_OF},
        .speechWin = {EC_WORD_VORACIOUS, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_WORD_OH_QUES, EC_MOVE(SWEET_SCENT), EC_WORD_ELLIPSIS_EXCL},
        .speechLose = {EC_WORD_VORACIOUS, EC_WORD_ELLIPSIS, EC_WORD_UNBELIEVABLE, EC_WORD_ANY, EC_WORD_HABIT, EC_WORD_DASH_DASH_DASH},
        .monSet = gBattleFrontierTrainerMons_Evan
    },
    [FRONTIER_TRAINER_JORDAN] = {
        .facilityClass = FACILITY_CLASS_EXPERT_M,
        .trainerName = __("タイケン$$$$"),
        .speechBefore = {EC_WORD_GOOD, EC_WORD_ARE, EC_EMPTY_WORD, EC_WORD_COME_ON, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_INSIDE, EC_WORD_TO_HER, EC_EMPTY_WORD, EC_WORD_CAN_WIN, EC_WORD_OR, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_SHALLOW, EC_WORD_QUES_EXCL, EC_EMPTY_WORD, EC_WORD_WHY, EC_WORD_EVERY, EC_WORD_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Jordan
    },
    [FRONTIER_TRAINER_JOEL] = {
        .facilityClass = FACILITY_CLASS_EXPERT_M,
        .trainerName = __("タモン$$$$$"),
        .speechBefore = {EC_WORD_FUFUFU, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_LOL, EC_WORD_LOL, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_HAHAHA, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Joel
    },
    [FRONTIER_TRAINER_KRISTEN] = {
        .facilityClass = FACILITY_CLASS_EXPERT_F,
        .trainerName = __("シズ$$$$$$"),
        .speechBefore = {EC_WORD_HOHOHO, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_WORD_CHILDREN, EC_WORD_OR, EC_WORD_ELLIPSIS},
        .speechWin = {EC_WORD_ANY, EC_WORD_CHILDREN, EC_WORD_ELLIPSIS, EC_WORD_HOHOHO, EC_WORD_ELLIPSIS, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_STRONG, EC_WORD_CHILDREN, EC_WORD_ELLIPSIS, EC_WORD_HUMPH, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Kristen
    },
    [FRONTIER_TRAINER_SELPHY] = {
        .facilityClass = FACILITY_CLASS_EXPERT_F,
        .trainerName = __("オーレン$$$$"),
        .speechBefore = {EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_HAH, EC_WORD_QUES, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_WHAT_S_UP_QUES, EC_WORD_QUES},
        .speechWin = {EC_WORD_HIGHS, EC_WORD_ELLIPSIS, EC_WORD_YEAH_YEAH, EC_WORD_EAT, EC_WORD_HUH_QUES, EC_WORD_ELLIPSIS},
        .speechLose = {EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_HIGHS, EC_WORD_YEAH_YEAH, EC_WORD_THESE_WERE, EC_WORD_THERE, EC_WORD_OR},
        .monSet = gBattleFrontierTrainerMons_Selphy
    },
    [FRONTIER_TRAINER_CHLOE] = {
        .facilityClass = FACILITY_CLASS_EXPERT_F,
        .trainerName = __("キンショウ$$$"),
        .speechBefore = {EC_WORD_MISS, EC_WORD_ISN_T_IT_QUES, EC_WORD_ISN_T_IT_QUES, EC_WORD_MATCH, EC_WORD_IS, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_MORE, EC_WORD_IS, EC_WORD_EXCL_EXCL, EC_WORD_MORE, EC_WORD_MATCH, EC_WORD_IS},
        .speechLose = {EC_WORD_OH_YEAH, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_STRONG, EC_WORD_HUH_QUES, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Chloe
    },
    [FRONTIER_TRAINER_NORTON] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_M,
        .trainerName = __("ユーリ$$$$$"),
        .speechBefore = {EC_WORD_ANY, EC_WORD_HE, EC_WORD_OR, EC_WORD_IGNORANT, EC_WORD_ARE, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_PARDON, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_PUSHOVER, EC_WORD_WON_T, EC_WORD_OTHER},
        .speechLose = {EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_THIN, EC_EMPTY_WORD, EC_WORD_ELSE, EC_WORD_TRAINER, EC_WORD_WERE},
        .monSet = gBattleFrontierTrainerMons_Norton
    },
    [FRONTIER_TRAINER_LUKAS] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_M,
        .trainerName = __("フユオ$$$$$"),
        .speechBefore = {EC_WORD_COLD, EC_WORD_ELLIPSIS, EC_WORD_ELLIPSIS, EC_WORD_COLD, EC_WORD_COLD, EC_WORD_ELLIPSIS},
        .speechWin = {EC_WORD_SHINE, EC_WORD_ROCK_HEAD, EC_EMPTY_WORD, EC_WORD_AS_IF, EC_WORD_RUBY, EC_WORD_ELLIPSIS},
        .speechLose = {EC_WORD_SHINE, EC_WORD_ROCK_HEAD, EC_EMPTY_WORD, EC_WORD_THIS, EC_MOVE2(PETAL_DANCE), EC_WORD_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Lukas
    },
    [FRONTIER_TRAINER_ZACH] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_M,
        .trainerName = __("キンゾウ$$$$"),
        .speechBefore = {EC_WORD_THEY, EC_WORD_MUCH, EC_EMPTY_WORD, EC_MOVE2(MIMIC), EC_WORD_CAPABLE, EC_WORD_WITHOUT},
        .speechWin = {EC_WORD_HERE_GOES, EC_POKEMON(BARBOACH), EC_WORD_HAVEN_T, EC_WORD_SHAKY, EC_WORD_ELLIPSIS, EC_WORD_SHAKY},
        .speechLose = {EC_WORD_HERE_GOES, EC_POKEMON_NATIONAL(MANKEY), EC_WORD_HAVEN_T, EC_WORD_ARRGH, EC_WORD_ARRGH, EC_WORD_ARRGH},
        .monSet = gBattleFrontierTrainerMons_Zach
    },
    [FRONTIER_TRAINER_KAITLYN] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_F,
        .trainerName = __("ビビアン$$$$"),
        .speechBefore = {EC_WORD_HUMPH, EC_WORD_EXCL_EXCL, EC_MOVE2(CONFUSION), EC_WORD_OF, EC_MOVE(ROCK_SMASH), EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_DONE, EC_WORD_EXCL_EXCL, EC_WORD_OUR, EC_WORD_NEWS, EC_WORD_EVER, EC_WORD_I},
        .speechLose = {EC_WORD_USELESS, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_AS_IF, EC_WORD_IMPOSSIBLE, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Kaitlyn
    },
    [FRONTIER_TRAINER_BREANNA] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_F,
        .trainerName = __("ローザ$$$$$"),
        .speechBefore = {EC_WORD_SERIOUSLY, EC_WORD_CONGRATS, EC_EMPTY_WORD, EC_WORD_THE, EC_MOVE2(SPIT_UP), EC_WORD_CONTEST},
        .speechWin = {EC_WORD_MORE, EC_WORD_TAKE_THAT, EC_WORD_EXCL_EXCL, EC_WORD_MORE, EC_WORD_TAKE_THAT, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_GUTS, EC_WORD_QUES, EC_EMPTY_WORD, EC_WORD_TALENT, EC_WORD_QUES, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Breanna
    },
    [FRONTIER_TRAINER_KENDRA] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_F,
        .trainerName = __("ナリス$$$$$"),
        .speechBefore = {EC_WORD_SMARTNESS, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_EMPTY_WORD, EC_WORD_AM, EC_WORD_LIMBER, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS},
        .speechWin = {EC_WORD_OKAY, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_WIMPY, EC_WORD_OF, EC_WORD_SHE},
        .speechLose = {EC_WORD_IMPOSSIBLE, EC_WORD_EVER, EC_EMPTY_WORD, EC_WORD_MORE, EC_WORD_PURE_POWER, EC_WORD_EVER},
        .monSet = gBattleFrontierTrainerMons_Kendra
    },
    [FRONTIER_TRAINER_MOLLY] = {
        .facilityClass = FACILITY_CLASS_HEX_MANIAC,
        .trainerName = __("アマネ$$$$$"),
        .speechBefore = {EC_WORD_TAKE_THAT, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_MOVE2(ATTRACT), EC_WORD_MODE, EC_WORD_SHIELD_DUST},
        .speechWin = {EC_WORD_HEHEHE, EC_WORD_ALMOST, EC_WORD_HERS, EC_WORD_TOYS, EC_WORD_WITHOUT, EC_WORD_YOU},
        .speechLose = {EC_WORD_WITH, EC_WORD_OR, EC_WORD_EXCL_EXCL, EC_WORD_SHE, EC_WORD_GIRL, EC_WORD_WITHOUT},
        .monSet = gBattleFrontierTrainerMons_Molly
    },
    [FRONTIER_TRAINER_JAZMIN] = {
        .facilityClass = FACILITY_CLASS_HEX_MANIAC,
        .trainerName = __("ウノ$$$$$$"),
        .speechBefore = {EC_WORD_OH_DEAR, EC_WORD_DISASTER, EC_WORD_EXCL_EXCL, EC_WORD_SON, EC_WORD_BADLY, EC_WORD_SWARM},
        .speechWin = {EC_WORD_WORK, EC_WORD_IT, EC_WORD_EARLY_BIRD, EC_WORD_PREPOSTEROUS, EC_WORD_EXCL_EXCL, EC_WORD_FATHER},
        .speechLose = {EC_WORD_SHOPPING, EC_WORD_IT, EC_WORD_EARLY_BIRD, EC_WORD_PREPOSTEROUS, EC_WORD_EXCL_EXCL, EC_WORD_MOTHER},
        .monSet = gBattleFrontierTrainerMons_Jazmin
    },
    [FRONTIER_TRAINER_KELSEY] = {
        .facilityClass = FACILITY_CLASS_HEX_MANIAC,
        .trainerName = __("ミサ$$$$$$"),
        .speechBefore = {EC_WORD_HIGHS, EC_MOVE2(REST), EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_SHE, EC_MOVE2(REST), EC_WORD_YO},
        .speechWin = {EC_WORD_ELLIPSIS, EC_POKEMON_NATIONAL(KAKUNA), EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_POKEMON_NATIONAL(KAKUNA), EC_WORD_ELLIPSIS},
        .speechLose = {EC_WORD_ELLIPSIS, EC_POKEMON_NATIONAL(GASTLY), EC_WORD_DASH, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_POKEMON_NATIONAL(GASTLY), EC_WORD_DASH},
        .monSet = gBattleFrontierTrainerMons_Kelsey
    },
    [FRONTIER_TRAINER_JALEN] = {
        .facilityClass = FACILITY_CLASS_POKEMANIAC,
        .trainerName = __("ゴウキ$$$$$"),
        .speechBefore = {EC_WORD_WOMAN, EC_MOVE(THRASH), EC_WORD_OF, EC_WORD_FORGET, EC_WORD_NONE, EC_WORD_THERE},
        .speechWin = {EC_WORD_HAHAHA, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_ANGRY, EC_WORD_TIMES, EC_WORD_QUES},
        .speechLose = {EC_WORD_WERE, EC_WORD_IMPOSSIBLE, EC_WORD_WERE, EC_WORD_GRAAAH, EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Jalen
    },
    [FRONTIER_TRAINER_GRIFFEN] = {
        .facilityClass = FACILITY_CLASS_POKEMANIAC,
        .trainerName = __("タテオ$$$$$"),
        .speechBefore = {EC_WORD_WELL_THEN, EC_WORD_SHINE, EC_WORD_LIQUID_OOZE, EC_WORD_THIRSTY, EC_MOVE2(SWALLOW), EC_WORD_ARE},
        .speechWin = {EC_WORD_AWW, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_MOVE2(ACID_ARMOR), EC_MOVE2(ACID_ARMOR), EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_AWW, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_SUCTION_CUPS, EC_WORD_CAPABLE, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Griffen
    },
    [FRONTIER_TRAINER_XANDER] = {
        .facilityClass = FACILITY_CLASS_POKEMANIAC,
        .trainerName = __("コウガ$$$$$"),
        .speechBefore = {EC_WORD_STORE, EC_WORD_BROTHER, EC_WORD_FROM, EC_WORD_OF, EC_WORD_RENTAL, EC_WORD_POKEMON},
        .speechWin = {EC_WORD_BROTHER, EC_WORD_DASH_DASH_DASH, EC_WORD_THANKS, EC_WORD_THEY, EC_WORD_WON, EC_WORD_YO},
        .speechLose = {EC_WORD_STORE, EC_WORD_BROTHER, EC_WORD_STORE, EC_WORD_LEADER, EC_WORD_ISN_T, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Xander
    },
    [FRONTIER_TRAINER_MARVIN] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = __("ハシ$$$$$$"),
        .speechBefore = {EC_WORD_ALL_RIGHT, EC_WORD_IS_IT_QUES, EC_WORD_CONCEDE, EC_WORD_NONE, EC_WORD_IS_IT_QUES, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_YET, EC_WORD_NO_MATCH, EC_WORD_TIMES, EC_WORD_YOU_RE, EC_WORD_SERIOUS, EC_WORD_IS_IT_QUES},
        .speechLose = {EC_WORD_FEELING, EC_WORD_QUES, EC_EMPTY_WORD, EC_WORD_RATHER, EC_WORD_EXCELLENT, EC_WORD_OFF},
        .monSet = gBattleFrontierTrainerMons_Marvin
    },
    [FRONTIER_TRAINER_BRENNAN] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = __("キク$$$$$$"),
        .speechBefore = {EC_WORD_NEARLY, EC_WORD_NEWS, EC_WORD_IS, EC_WORD_OUTSIDE, EC_WORD_SEE, EC_WORD_OF},
        .speechWin = {EC_WORD_WHAT, EC_WORD_QUES_EXCL, EC_WORD_DAMP, EC_WORD_COMICS, EC_WORD_FESTIVAL, EC_WORD_QUES},
        .speechLose = {EC_WORD_WOWEE, EC_WORD_QUES_EXCL, EC_WORD_DOWNCAST, EC_WORD_LIVING, EC_WORD_CHANNEL, EC_WORD_QUES},
        .monSet = gBattleFrontierTrainerMons_Brennan
    },
    [FRONTIER_TRAINER_BALEY] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = __("ヒコキチ$$$$"),
        .speechBefore = {EC_WORD_WAY, EC_WORD_WAY, EC_WORD_EXCL_EXCL, EC_WORD_ME, EC_WORD_OF, EC_MOVE(SCREECH)},
        .speechWin = {EC_MOVE(SCREECH), EC_WORD_STRATEGY, EC_EMPTY_WORD, EC_WORD_ANY, EC_WORD_EXCELLENT, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_YOU_RE, EC_WORD_LEGEND, EC_WORD_OF, EC_WORD_OBLIVIOUS, EC_WORD_OBLIVIOUS, EC_WORD_QUES},
        .monSet = gBattleFrontierTrainerMons_Baley
    },
    [FRONTIER_TRAINER_ZACKARY] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = __("ヒサヤ$$$$$"),
        .speechBefore = {EC_MOVE(DIG), EC_WORD_DASH, EC_WORD_HEY, EC_MOVE(DIG), EC_WORD_DASH, EC_WORD_WOWEE},
        .speechWin = {EC_MOVE2(DIVE), EC_WORD_DASH, EC_WORD_HEY, EC_WORD_HE_S, EC_MOVE2(DIVE), EC_WORD_WOWEE},
        .speechLose = {EC_MOVE2(DIVE), EC_WORD_DASH, EC_WORD_HEY, EC_WORD_WE_VE, EC_MOVE2(DIVE), EC_WORD_NO},
        .monSet = gBattleFrontierTrainerMons_Zackary
    },
    [FRONTIER_TRAINER_GABRIEL] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = __("ホズミ$$$$$"),
        .speechBefore = {EC_WORD_TOUGH, EC_WORD_I_CHOOSE_YOU, EC_WORD_THICK_FAT, EC_WORD_OF, EC_MOVE(ENDEAVOR), EC_MOVE2(BELLY_DRUM)},
        .speechWin = {EC_WORD_THICK, EC_WORD_EXCL_EXCL, EC_WORD_THICK, EC_WORD_EXCL_EXCL, EC_WORD_THICK, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_SHALLOW, EC_WORD_QUES, EC_WORD_RIPPED, EC_WORD_ISN_T_IT_QUES, EC_WORD_OR, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Gabriel
    },
    [FRONTIER_TRAINER_EMILY] = {
        .facilityClass = FACILITY_CLASS_PARASOL_LADY,
        .trainerName = __("セリカ$$$$$"),
        .speechBefore = {EC_WORD_SPIRALING, EC_WORD_TWIRLING, EC_EMPTY_WORD, EC_MOVE(HYPNOSIS), EC_WORD_WITHOUT, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_SPIRALING, EC_WORD_TWIRLING, EC_EMPTY_WORD, EC_WORD_STRATEGY, EC_WORD_PERFECTION, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_SPIRALING, EC_WORD_TWIRLING, EC_EMPTY_WORD, EC_WORD_SHE_WAS, EC_WORD_IMPOSSIBLE, EC_WORD_SEE},
        .monSet = gBattleFrontierTrainerMons_Emily
    },
    [FRONTIER_TRAINER_JORDYN] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = __("パトリック$$$"),
        .speechBefore = {EC_WORD_NITWIT, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_IGNORANT, EC_WORD_OF, EC_WORD_HERS, EC_WORD_SECRET},
        .speechWin = {EC_WORD_HOHOHO, EC_WORD_BETTER, EC_WORD_EXCL_EXCL, EC_WORD_SHE, EC_WORD_BROTHER, EC_WORD_WITHOUT},
        .speechLose = {EC_MOVE2(FORESIGHT), EC_WORD_JOKING, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_SHE, EC_WORD_ANGRY, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Jordyn
    },
    [FRONTIER_TRAINER_SOFIA] = {
        .facilityClass = FACILITY_CLASS_AROMA_LADY,
        .trainerName = __("ルリカ$$$$$"),
        .speechBefore = {EC_WORD_PROBABLY, EC_POKEMON(LOUDRED), EC_WORD_THAT_S, EC_MOVE(SWEET_SCENT), EC_WORD_WOULD, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_SISTER, EC_WORD_WHY, EC_WORD_OR, EC_WORD_THAT_WAS, EC_WORD_THINK, EC_WORD_OF},
        .speechLose = {EC_WORD_DEPT_STORE, EC_WORD_SISTER, EC_WORD_THAT_S, EC_WORD_IGNORANT, EC_WORD_WONDER, EC_WORD_EVER},
        .monSet = gBattleFrontierTrainerMons_Sofia
    },
    [FRONTIER_TRAINER_BRADEN] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = __("タツ$$$$$$"),
        .speechBefore = {EC_WORD_I_CHOOSE_YOU, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_DECIDE, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_FEELING, EC_WORD_EXCELLENT, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_GIVE_UP, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Braden
    },
    [FRONTIER_TRAINER_KAYDEN] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = __("リュウガ$$$$"),
        .speechBefore = {EC_WORD_CHILD_S_PLAY, EC_WORD_WERE, EC_WORD_EXCL_EXCL, EC_WORD_GOURMET, EC_WORD_DID, EC_WORD_DIDN_T},
        .speechWin = {EC_WORD_REJECT, EC_WORD_EXCL_EXCL, EC_WORD_SHE_IS, EC_WORD_REJECT, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_VORACIOUS, EC_EMPTY_WORD, EC_WORD_EXCL_EXCL, EC_WORD_THIS, EC_WORD_GOOD, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Kayden
    },
    [FRONTIER_TRAINER_COOPER] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = __("トミー$$$$$"),
        .speechBefore = {EC_WORD_CHILDREN, EC_WORD_OR, EC_WORD_QUES_EXCL, EC_WORD_OUTSIDE, EC_WORD_PUSHOVER, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_EXCITING, EC_EMPTY_WORD, EC_WORD_EXCITING, EC_WORD_STRONG, EC_WORD_ISN_T_IT_QUES, EC_EMPTY_WORD},
        .speechLose = {EC_POKEMON_NATIONAL(CLEFFA), EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL, EC_WORD_EXCUSE_ME, EC_WORD_EXCUSE_ME, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Cooper
    },
    [FRONTIER_TRAINER_JULIA] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = __("マユ$$$$$$"),
        .speechBefore = {EC_WORD_MOMENTUM, EC_WORD_IS, EC_WORD_CAN_T_WIN, EC_WORD_SO, EC_WORD_TO_HER, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_ANGERS, EC_WORD_OF, EC_WORD_QUES, EC_WORD_BADLY, EC_WORD_GUTS, EC_WORD_EVER},
        .speechLose = {EC_WORD_FOR_NOW, EC_WORD_GOOD_BYE, EC_EMPTY_WORD, EC_WORD_EVEN_SO, EC_WORD_REJECT, EC_WORD_FROM},
        .monSet = gBattleFrontierTrainerMons_Julia
    },
    [FRONTIER_TRAINER_AMARA] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = __("フミコ$$$$$"),
        .speechBefore = {EC_WORD_SPIRIT, EC_WORD_PERFECT, EC_WORD_EXCL_EXCL, EC_WORD_WROOOAAR_EXCL, EC_WORD_DASH, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_OH_DEAR, EC_WORD_NEGATIVE, EC_EMPTY_WORD, EC_WORD_I, EC_MOVE(ENDEAVOR), EC_WORD_WITH},
        .speechLose = {EC_WORD_EEK, EC_WORD_TOO_STRONG, EC_EMPTY_WORD, EC_WORD_AS_IF, EC_MOVE(STRENGTH), EC_WORD_NITWIT},
        .monSet = gBattleFrontierTrainerMons_Amara
    },
    [FRONTIER_TRAINER_LYNN] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = __("フユミ$$$$$"),
        .speechBefore = {EC_WORD_SWARM, EC_WORD_BELIEVE, EC_WORD_YOU_VE, EC_MOVE(ODOR_SLEUTH), EC_WORD_GWAH, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_UH_HUH, EC_WORD_YOUR, EC_WORD_SECRET, EC_WORD_WITHOUT, EC_WORD_OVER, EC_WORD_ABOUT},
        .speechLose = {EC_WORD_TICKLISH, EC_WORD_ELLIPSIS, EC_WORD_YOUR, EC_WORD_SECRET, EC_WORD_PERFECT, EC_WORD_RECEIVED},
        .monSet = gBattleFrontierTrainerMons_Lynn
    },
    [FRONTIER_TRAINER_JOVAN] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_M,
        .trainerName = __("ヨシテル$$$$"),
        .speechBefore = {EC_WORD_HIS, EC_WORD_SENSE, EC_WORD_NO, EC_WORD_THANK_YOU, EC_WORD_WHOM, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_THEIR, EC_WORD_OVERGROW, EC_WORD_BATTLE, EC_WORD_SENSE, EC_WORD_COOL, EC_WORD_AN},
        .speechLose = {EC_WORD_ALWAYS, EC_WORD_OF, EC_WORD_POWER, EC_WORD_IS, EC_WORD_NONE, EC_WORD_DOESN_T},
        .monSet = gBattleFrontierTrainerMons_Jovan
    },
    [FRONTIER_TRAINER_DOMINIC] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_M,
        .trainerName = __("マサハル$$$$"),
        .speechBefore = {EC_WORD_CAMERA, EC_WORD_DASH, EC_MOVE(AGILITY), EC_WORD_OF, EC_WORD_CAMERA, EC_WORD_DASH},
        .speechWin = {EC_WORD_NON_STOP, EC_WORD_DASH, EC_MOVE(AGILITY), EC_WORD_OF, EC_WORD_CAMERA, EC_WORD_DASH},
        .speechLose = {EC_WORD_RELEASE, EC_WORD_LIKE, EC_WORD_DASH, EC_MOVE(AGILITY), EC_WORD_OF, EC_WORD_CAMERA},
        .monSet = gBattleFrontierTrainerMons_Dominic
    },
    [FRONTIER_TRAINER_NIKOLAS] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_M,
        .trainerName = __("ショウジ$$$$"),
        .speechBefore = {EC_WORD_ALMOST, EC_WORD_ALMOST, EC_WORD_EXCL_EXCL, EC_WORD_POKEMON, EC_WORD_OF, EC_MOVE2(MIMIC)},
        .speechWin = {EC_WORD_ALMOST, EC_WORD_DASH, EC_WORD_ALMOST, EC_WORD_DASH, EC_POKEMON_NATIONAL(MILTANK), EC_WORD_ALMOST},
        .speechLose = {EC_WORD_ALMOST, EC_WORD_EXCL_EXCL, EC_WORD_ALMOST, EC_WORD_EXCL_EXCL, EC_POKEMON_NATIONAL(TAUROS), EC_WORD_ALMOST},
        .monSet = gBattleFrontierTrainerMons_Nikolas
    },
    [FRONTIER_TRAINER_VALERIA] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_F,
        .trainerName = __("イベ$$$$$$"),
        .speechBefore = {EC_WORD_A_TINY_BIT, EC_WORD_EXCL_EXCL, EC_WORD_WHY, EC_MOVE2(LEER), EC_WORD_OF, EC_WORD_WITHOUT},
        .speechWin = {EC_WORD_HUMPH, EC_WORD_EXCL_EXCL, EC_WORD_YOU, EC_WORD_MEAN, EC_WORD_THOSE, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_YEAH, EC_WORD_EXCL_EXCL, EC_MOVE(SCARY_FACE), EC_WORD_TRAINER, EC_MOVE(THRASH), EC_WORD_DASH},
        .monSet = gBattleFrontierTrainerMons_Valeria
    },
    [FRONTIER_TRAINER_DELANEY] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_F,
        .trainerName = __("マナカ$$$$$"),
        .speechBefore = {EC_WORD_DAYS, EC_WORD_SCHOOL, EC_WORD_END, EC_WORD_EXCL_EXCL, EC_WORD_PLAYS, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_SECRET, EC_WORD_OF, EC_WORD_DATE, EC_WORD_SCHOOL, EC_WORD_OF, EC_WORD_BOY},
        .speechLose = {EC_WORD_WEEK, EC_WORD_FROM, EC_WORD_CHORES, EC_WORD_EXCL_EXCL, EC_WORD_UH_OH, EC_WORD_WHOM},
        .monSet = gBattleFrontierTrainerMons_Delaney
    },
    [FRONTIER_TRAINER_MEGHAN] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_F,
        .trainerName = __("ヨシコ$$$$$"),
        .speechBefore = {EC_WORD_DAYS, EC_WORD_SCHOOL, EC_WORD_END, EC_WORD_EXCL_EXCL, EC_WORD_PLAYS, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_SECRET, EC_WORD_OF, EC_WORD_DATE, EC_WORD_COMICS, EC_WORD_OF, EC_WORD_BOY},
        .speechLose = {EC_WORD_NEARLY, EC_WORD_CLASS, EC_WORD_BEGINNING, EC_WORD_UH_OH, EC_WORD_WHOM, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Meghan
    },
    [FRONTIER_TRAINER_ROBERTO] = {
        .facilityClass = FACILITY_CLASS_DRAGON_TAMER,
        .trainerName = __("ギュウゾウ$$$"),
        .speechBefore = {EC_WORD_INVINCIBLE, EC_WORD_OF, EC_EMPTY_WORD, EC_WORD_DRAGON, EC_WORD_FIGHT, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_HE_S, EC_WORD_GREAT, EC_WORD_ARE, EC_WORD_UNAVOIDABLE, EC_WORD_WITHOUT, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_RICKETY, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_WORD_SATISFIED, EC_WORD_REFUSE, EC_WORD_BELONGS_TO},
        .monSet = gBattleFrontierTrainerMons_Roberto
    },
    [FRONTIER_TRAINER_DAMIAN] = {
        .facilityClass = FACILITY_CLASS_DRAGON_TAMER,
        .trainerName = __("ラモン$$$$$"),
        .speechBefore = {EC_WORD_HERS, EC_WORD_TOUGHNESS, EC_WORD_TOO_LATE, EC_MOVE(BRICK_BREAK), EC_WORD_MACHINE, EC_WORD_SO},
        .speechWin = {EC_WORD_HERE_GOES, EC_WORD_WROOOAAR_EXCL, EC_WORD_EXCL_EXCL, EC_WORD_BREAK, EC_WORD_EXCL_EXCL, EC_WORD_YEEHAW_EXCL},
        .speechLose = {EC_WORD_HERE_GOES, EC_WORD_WROOOAAR_EXCL, EC_WORD_EXCL_EXCL, EC_WORD_NO, EC_WORD_EXCL_EXCL, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Damian
    },
    [FRONTIER_TRAINER_BRODY] = {
        .facilityClass = FACILITY_CLASS_DRAGON_TAMER,
        .trainerName = __("ヒロカツ$$$$"),
        .speechBefore = {EC_WORD_DOWNCAST, EC_WORD_ELLIPSIS, EC_WORD_HERS, EC_WORD_FASHION, EC_WORD_IMPOSSIBLE, EC_WORD_QUES},
        .speechWin = {EC_WORD_FORGET, EC_WORD_NONE, EC_WORD_FAMILY, EC_WORD_OF, EC_WORD_FASHION, EC_WORD_AS},
        .speechLose = {EC_WORD_HUMPH, EC_WORD_EXCL_EXCL, EC_WORD_YOURS, EC_WORD_LOSER, EC_WORD_FASHION, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Brody
    },
    [FRONTIER_TRAINER_GRAHAM] = {
        .facilityClass = FACILITY_CLASS_DRAGON_TAMER,
        .trainerName = __("コテツ$$$$$"),
        .speechBefore = {EC_WORD_HOO_HAH, EC_WORD_DASH, EC_WORD_EXCL_EXCL, EC_WORD_HOO_HAH, EC_WORD_DASH, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_WAHAHAHA, EC_WORD_WAHAHAHA, EC_EMPTY_WORD, EC_WORD_WAHAHAHA, EC_WORD_WAHAHAHA, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_EXCUSE_ME, EC_WORD_APOLOGIZE, EC_WORD_THEY_WERE, EC_WORD_BADLY, EC_WORD_THERE, EC_WORD_FROM},
        .monSet = gBattleFrontierTrainerMons_Graham
    },
    [FRONTIER_TRAINER_TYLOR] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_M,
        .trainerName = __("ノブハル$$$$"),
        .speechBefore = {EC_POKEMON_NATIONAL(PIDGEY), EC_WORD_WOULD, EC_WORD_EVER, EC_POKEMON_NATIONAL(PIDGEY), EC_POKEMON_NATIONAL(PIDGEY), EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_QUES_EXCL, EC_WORD_WOMAN, EC_WORD_FLAME_BODY, EC_WORD_EXCL_EXCL, EC_WORD_GRAAAH, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_QUES_EXCL, EC_WORD_WOMAN, EC_EMPTY_WORD, EC_WORD_SON, EC_MOVE2(ATTRACT), EC_WORD_QUES_EXCL},
        .monSet = gBattleFrontierTrainerMons_Tylor
    },
    [FRONTIER_TRAINER_JAREN] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_F,
        .trainerName = __("リョウ$$$$$"),
        .speechBefore = {EC_WORD_SPIRIT, EC_WORD_HUH_QUES, EC_WORD_ELLIPSIS, EC_WORD_NONE, EC_WORD_NONE, EC_WORD_ELLIPSIS},
        .speechWin = {EC_WORD_CUTE, EC_WORD_POKEMON, EC_WORD_ELLIPSIS, EC_WORD_ABSENT, EC_WORD_WONDER, EC_WORD_ELLIPSIS},
        .speechLose = {EC_WORD_YOUR, EC_WORD_POKEMON, EC_EMPTY_WORD, EC_WORD_CUTE, EC_WORD_OF, EC_WORD_HUH_QUES},
        .monSet = gBattleFrontierTrainerMons_Jaren
    },
    [FRONTIER_TRAINER_CORDELL] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_M,
        .trainerName = __("クニハル$$$$"),
        .speechBefore = {EC_WORD_ANY, EC_WORD_INNER_FOCUS, EC_WORD_CAN_T, EC_WORD_POKEMON, EC_WORD_BATTLE, EC_WORD_THAT_S},
        .speechWin = {EC_WORD_LOSS, EC_WORD_ACCEPT, EC_WORD_EASY, EC_WORD_NONE, EC_WORD_OF, EC_WORD_QUES},
        .speechLose = {EC_WORD_WELL_THEN, EC_WORD_BYE_BYE, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Cordell
    },
    [FRONTIER_TRAINER_JAZLYN] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_F,
        .trainerName = __("ハマエ$$$$$"),
        .speechBefore = {EC_WORD_POKEDEX, EC_WORD_THAT_S, EC_EMPTY_WORD, EC_WORD_ANY, EC_WORD_ROCK_SOLID, EC_WORD_QUES},
        .speechWin = {EC_WORD_SHOW, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_OH_DEAR, EC_WORD_ROCK_SOLID, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_ILLUMINATE, EC_WORD_POKEDEX, EC_WORD_THAT_S, EC_WORD_CUTE, EC_WORD_BE, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Jazlyn
    },
    [FRONTIER_TRAINER_ZACHERY] = {
        .facilityClass = FACILITY_CLASS_YOUNGSTER,
        .trainerName = __("ジュビリー$$$"),
        .speechBefore = {EC_WORD_DONE, EC_WORD_THEIR, EC_WORD_NOPE, EC_WORD_GOTCHA, EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_YES, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_EXCITE, EC_WORD_WERE, EC_WORD_OTHER},
        .speechLose = {EC_WORD_NO, EC_WORD_NO, EC_WORD_EXCL_EXCL, EC_WORD_GIVE_UP, EC_WORD_GIVE_UP, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Zachery
    },
    [FRONTIER_TRAINER_JOHAN] = {
        .facilityClass = FACILITY_CLASS_YOUNGSTER,
        .trainerName = __("カズヤ$$$$$"),
        .speechBefore = {EC_WORD_NEARLY, EC_WORD_WINTER, EC_WORD_ON, EC_WORD_COLD, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_SADLY},
        .speechWin = {EC_WORD_WON, EC_WORD_WITHOUT, EC_EMPTY_WORD, EC_WORD_ALLOWANCE, EC_WORD_GIMME, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_ALLOWANCE, EC_WORD_NONE, EC_WORD_FROM, EC_WORD_APOLOGIZE, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Johan
    },
    [FRONTIER_TRAINER_SHEA] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = __("カツミ$$$$$"),
        .speechBefore = {EC_WORD_BEAUTIFUL, EC_WORD_BATTLE, EC_WORD_THAT_S, EC_WORD_THOSE_WERE, EC_WORD_QUES, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_TOTALLY, EC_WORD_LOSER, EC_EMPTY_WORD, EC_WORD_YOUR, EC_WORD_BATTLE, EC_WORD_THAT_S},
        .speechLose = {EC_WORD_HMM, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_BEAUTIFUL, EC_WORD_THAT_S, EC_WORD_QUES},
        .monSet = gBattleFrontierTrainerMons_Shea
    },
    [FRONTIER_TRAINER_KAILA] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = __("ジリアン$$$$"),
        .speechBefore = {EC_WORD_MASTER, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_ALMOST, EC_WORD_IMPOSSIBLE, EC_WORD_FOR},
        .speechWin = {EC_WORD_THIRSTY, EC_WORD_ELLIPSIS, EC_WORD_THIRSTY, EC_WORD_WEAK, EC_WORD_SINCE, EC_WORD_MASTER},
        .speechLose = {EC_WORD_MASTER, EC_WORD_ELLIPSIS, EC_WORD_SHE, EC_WORD_MASTER, EC_WORD_LIKES, EC_WORD_FOR},
        .monSet = gBattleFrontierTrainerMons_Kaila
    },
    [FRONTIER_TRAINER_ISIAH] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_M,
        .trainerName = __("ショウスケ$$$"),
        .speechBefore = {EC_WORD_POKEMON, EC_MOVE2(SLACK_OFF), EC_MOVE2(MIMIC), EC_WORD_STUDY, EC_WORD_TRIES, EC_MOVE2(MIMIC)},
        .speechWin = {EC_WORD_MOTHER, EC_WORD_NITWIT, EC_WORD_ISN_T_IT_QUES, EC_WORD_ALLOWANCE, EC_WORD_SATISFIED, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_ALMOST, EC_WORD_STUDY, EC_EMPTY_WORD, EC_WORD_NEVER, EC_WORD_HEY_QUES, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Isiah
    },
    [FRONTIER_TRAINER_GARRETT] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_M,
        .trainerName = __("トモユキ$$$$"),
        .speechBefore = {EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_COMICS, EC_WORD_ELLIPSIS, EC_WORD_ANIME, EC_WORD_ELLIPSIS, EC_WORD_GAME},
        .speechWin = {EC_WORD_TOYS, EC_WORD_ELLIPSIS, EC_WORD_IDOL, EC_WORD_ELLIPSIS, EC_WORD_IDOL, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS},
        .speechLose = {EC_WORD_TOYS, EC_WORD_ELLIPSIS, EC_WORD_IDOL, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_STUDY, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Garrett
    },
    [FRONTIER_TRAINER_HAYLIE] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_F,
        .trainerName = __("シズコ$$$$$"),
        .speechBefore = {EC_WORD_WORRY, EC_WORD_BIG, EC_WORD_ELLIPSIS, EC_WORD_INSOMNIA, EC_WORD_SHOULD, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS},
        .speechWin = {EC_WORD_POKEMON, EC_WORD_BATTLE, EC_WORD_IF_I_WIN, EC_WORD_NATURAL_CURE, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_HIGHS, EC_WORD_ELLIPSIS, EC_MOVE(PURSUIT), EC_WORD_INCREASING, EC_WORD_INSOMNIA, EC_WORD_YO},
        .monSet = gBattleFrontierTrainerMons_Haylie
    },
    [FRONTIER_TRAINER_MEGAN] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_F,
        .trainerName = __("イリス$$$$$"),
        .speechBefore = {EC_WORD_HMM, EC_MOVE(AROMATHERAPY), EC_WORD_BATH, EC_WORD_LIVING, EC_WORD_COULDN_T, EC_WORD_IS_IT_QUES},
        .speechWin = {EC_WORD_CLEAR_BODY, EC_WORD_UNTIL, EC_EMPTY_WORD, EC_WORD_TRIES, EC_WORD_OF, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_GETS, EC_WORD_AFTER, EC_WORD_EXCL_EXCL, EC_MOVE(AROMATHERAPY), EC_WORD_LIVING, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Megan
    },
    [FRONTIER_TRAINER_ISSAC] = {
        .facilityClass = FACILITY_CLASS_RICH_BOY,
        .trainerName = __("ケンシ$$$$$"),
        .speechBefore = {EC_WORD_SNORT, EC_WORD_QUES, EC_WORD_THEIR, EC_WORD_HOBBY, EC_WORD_TIMES, EC_WORD_QUES},
        .speechWin = {EC_MOVE2(MUD_SPORT), EC_WORD_IS_IT_QUES, EC_WORD_THICK_FAT, EC_WORD_OF, EC_POKEMON_NATIONAL(CLEFFA), EC_WORD_DASH_DASH_DASH},
        .speechLose = {EC_MOVE2(WATER_SPORT), EC_WORD_IS_IT_QUES, EC_WORD_THICK_FAT, EC_WORD_OF, EC_POKEMON_NATIONAL(CLEFFA), EC_WORD_DASH_DASH_DASH},
        .monSet = gBattleFrontierTrainerMons_Issac
    },
    [FRONTIER_TRAINER_QUINTON] = {
        .facilityClass = FACILITY_CLASS_RICH_BOY,
        .trainerName = __("ズイシ$$$$$"),
        .speechBefore = {EC_WORD_THEY, EC_WORD_SAD, EC_WORD_POKEMON, EC_WORD_BATTLE, EC_WORD_WEAK, EC_WORD_ELLIPSIS},
        .speechWin = {EC_WORD_LOL, EC_WORD_ELLIPSIS, EC_WORD_YEAH, EC_WORD_MEGA, EC_WORD_EVER, EC_WORD_LOL},
        .speechLose = {EC_WORD_CRIES, EC_WORD_EXCL_EXCL, EC_WORD_OPPOSITE, EC_MOVE(SPITE), EC_WORD_WERE, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Quinton
    },
    [FRONTIER_TRAINER_SALMA] = {
        .facilityClass = FACILITY_CLASS_LADY,
        .trainerName = __("ジキ$$$$$$"),
        .speechBefore = {EC_WORD_OH_QUES, EC_WORD_OH_QUES, EC_WORD_YOU, EC_WORD_HUSTLE, EC_WORD_HUH_QUES, EC_WORD_ELLIPSIS},
        .speechWin = {EC_WORD_WHOAH, EC_WORD_WE_VE, EC_WORD_OF, EC_WORD_WINS, EC_WORD_IS, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_BAD, EC_WORD_EXCL_EXCL, EC_WORD_WHY, EC_WORD_LOSE, EC_WORD_OF, EC_WORD_IS},
        .monSet = gBattleFrontierTrainerMons_Salma
    },
    [FRONTIER_TRAINER_ANSLEY] = {
        .facilityClass = FACILITY_CLASS_LADY,
        .trainerName = __("マリー$$$$$"),
        .speechBefore = {EC_WORD_BORING, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_YOU, EC_WORD_FLAME_BODY, EC_WORD_DANCE, EC_WORD_ALL},
        .speechWin = {EC_WORD_AWFUL, EC_WORD_MAYBE, EC_WORD_EXCL_EXCL, EC_WORD_INCREASING, EC_WORD_BORING, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_AWFUL, EC_WORD_MAYBE, EC_WORD_EXCL_EXCL, EC_MOVE2(FRUSTRATION), EC_WORD_KNOWS, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Ansley
    },
    [FRONTIER_TRAINER_HOLDEN] = {
        .facilityClass = FACILITY_CLASS_BUG_CATCHER,
        .trainerName = __("カンタ$$$$$"),
        .speechBefore = {EC_WORD_COMMEMORATE, EC_WORD_DID, EC_WORD_DOESN_T, EC_WORD_WITHOUT, EC_WORD_INSIDE, EC_WORD_COOLNESS},
        .speechWin = {EC_WORD_OH_YEAH, EC_WORD_DASH_DASH_DASH, EC_WORD_PUSHOVER, EC_WORD_ISN_T_IT_QUES, EC_WORD_EXCL_EXCL, EC_WORD_HE},
        .speechLose = {EC_WORD_TOO_LATE, EC_WORD_LEADER, EC_WORD_CAN_T, EC_WORD_HIS, EC_WORD_POKEMON, EC_WORD_SENSE},
        .monSet = gBattleFrontierTrainerMons_Holden
    },
    [FRONTIER_TRAINER_LUCA] = {
        .facilityClass = FACILITY_CLASS_BUG_CATCHER,
        .trainerName = __("アヤキ$$$$$"),
        .speechBefore = {EC_WORD_NOPE, EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL, EC_WORD_SWIFT_SWIM, EC_WORD_MATCH, EC_WORD_WERE},
        .speechWin = {EC_WORD_HEY, EC_WORD_HEY, EC_WORD_EXCL_EXCL, EC_WORD_SWIFT_SWIM, EC_WORD_WON, EC_WORD_OTHER},
        .speechLose = {EC_WORD_LISTENING, EC_WORD_QUES, EC_WORD_CHILDREN, EC_WORD_MR, EC_WORD_WITH, EC_WORD_WITHOUT},
        .monSet = gBattleFrontierTrainerMons_Luca
    },
    [FRONTIER_TRAINER_JAMISON] = {
        .facilityClass = FACILITY_CLASS_NINJA_BOY,
        .trainerName = __("サノスケ$$$$"),
        .speechBefore = {EC_MOVE2(SECRET_POWER), EC_WORD_TAKE_THAT, EC_WORD_EXCL_EXCL, EC_WORD_HIDDEN, EC_WORD_POKEMON, EC_WORD_ARENA_TRAP},
        .speechWin = {EC_WORD_LOOKS, EC_WORD_WAS, EC_WORD_QUES, EC_WORD_POKEMON, EC_WORD_ARENA_TRAP, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_MMM, EC_WORD_ELLIPSIS, EC_WORD_HIDDEN, EC_WORD_POKEMON, EC_MOVE(SMOKESCREEN), EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Jamison
    },
    [FRONTIER_TRAINER_GUNNAR] = {
        .facilityClass = FACILITY_CLASS_NINJA_BOY,
        .trainerName = __("ハンゾウ$$$$"),
        .speechBefore = {EC_MOVE(CUT), EC_WORD_WERE, EC_WORD_HIGHS, EC_WORD_WE, EC_MOVE(SLASH), EC_WORD_DASH_DASH_DASH},
        .speechWin = {EC_WORD_MUFUFU, EC_WORD_ELLIPSIS, EC_MOVE(SPITE), EC_WORD_JOKING, EC_WORD_NATURAL, EC_WORD_IS},
        .speechLose = {EC_WORD_OI_OI_OI, EC_WORD_OI_OI_OI, EC_WORD_EXCL_EXCL, EC_MOVE(SCARY_FACE), EC_WORD_JOKING, EC_WORD_USELESS},
        .monSet = gBattleFrontierTrainerMons_Gunnar
    },
    [FRONTIER_TRAINER_CRAIG] = {
        .facilityClass = FACILITY_CLASS_TUBER_M,
        .trainerName = __("カンクン$$$$"),
        .speechBefore = {EC_WORD_LOCOMOTIVE, EC_WORD_WAIT, EC_WORD_EXCL_EXCL, EC_WORD_VACATION, EC_WORD_VACATION, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_CAME, EC_WORD_SINCE, EC_EMPTY_WORD, EC_WORD_LOCOMOTIVE, EC_WORD_ELLIPSIS, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_LOCOMOTIVE, EC_WORD_HERE_I_COME, EC_WORD_DASH_DASH_DASH, EC_WORD_NON_STOP, EC_WORD_WITHOUT, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Craig
    },
    [FRONTIER_TRAINER_PIERCE] = {
        .facilityClass = FACILITY_CLASS_TUBER_M,
        .trainerName = __("オタワ$$$$$"),
        .speechBefore = {EC_WORD_CAME, EC_WORD_WERE, EC_WORD_THAT_S, EC_WORD_DROUGHT, EC_WORD_WON_T, EC_WORD_HEY_QUES},
        .speechWin = {EC_WORD_HAH, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_DROUGHT, EC_WORD_USELESS, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_HEHE, EC_WORD_QUES, EC_EMPTY_WORD, EC_MOVE(HAIL), EC_WORD_WON_T, EC_WORD_QUES},
        .monSet = gBattleFrontierTrainerMons_Pierce
    },
    [FRONTIER_TRAINER_REGINA] = {
        .facilityClass = FACILITY_CLASS_TUBER_F,
        .trainerName = __("ヤヤ$$$$$$"),
        .speechBefore = {EC_MOVE2(WATER_SPORT), EC_WORD_LIKES, EC_WORD_CAN, EC_WORD_TEACHES, EC_WORD_GIVE, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_YET, EC_MOVE2(WATER_SPORT), EC_EMPTY_WORD, EC_WORD_END, EC_WORD_LIKE, EC_WORD_DOESN_T},
        .speechLose = {EC_MOVE2(WATER_SPORT), EC_WORD_PERFECT, EC_WORD_WERE, EC_WORD_YET, EC_WORD_CHILDREN, EC_WORD_ISN_T_IT_QUES},
        .monSet = gBattleFrontierTrainerMons_Regina
    },
    [FRONTIER_TRAINER_ALISON] = {
        .facilityClass = FACILITY_CLASS_TUBER_F,
        .trainerName = __("キリカ$$$$$"),
        .speechBefore = {EC_WORD_KINDERGARTEN, EC_WORD_OF, EC_WORD_BOOK, EC_WORD_OVERWHELMING, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_PERFECTION, EC_MOVE2(DESTINY_BOND), EC_WORD_DATE, EC_WORD_MAGAZINE, EC_WORD_THAT_S, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_MEGA, EC_WORD_SERVICE, EC_MOVE(TORMENT), EC_WORD_STRATEGY, EC_WORD_THAT_S, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Alison
    },
    [FRONTIER_TRAINER_HANK] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = __("カズホ$$$$$"),
        .speechBefore = {EC_WORD_FINAL, EC_WORD_WEEK, EC_WORD_BUG, EC_WORD_EVENTS, EC_WORD_BEGINNING, EC_WORD_OUT},
        .speechWin = {EC_WORD_BUG, EC_WORD_FASHION, EC_WORD_BUG, EC_WORD_DESIGN, EC_WORD_BUG, EC_WORD_GOURMET},
        .speechLose = {EC_WORD_WHY, EC_WORD_BATTLE, EC_WORD_QUES, EC_WORD_BUG, EC_WORD_DISLIKE, EC_WORD_QUES},
        .monSet = gBattleFrontierTrainerMons_Hank
    },
    [FRONTIER_TRAINER_EARL] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = __("ヨウジロウ$$$"),
        .speechBefore = {EC_WORD_INVINCIBLE, EC_WORD_OF, EC_WORD_BUG, EC_WORD_MAN, EC_WORD_I_VE_ARRIVED, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_WHOAH, EC_WORD_BUG, EC_WORD_MAN, EC_WORD_WHAT_S_UP_QUES, EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_BUG, EC_WORD_MAN, EC_EMPTY_WORD, EC_WORD_PREPOSTEROUS, EC_WORD_RUN_AWAY, EC_WORD_WITHOUT},
        .monSet = gBattleFrontierTrainerMons_Earl
    },
    [FRONTIER_TRAINER_RAMIRO] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = __("ヒロノリ$$$$"),
        .speechBefore = {EC_WORD_BROTHER, EC_WORD_EVER, EC_WORD_FISHING, EC_WORD_SCHOOL, EC_WORD_WON_T, EC_WORD_OF},
        .speechWin = {EC_WORD_FISHING, EC_WORD_CONTEST, EC_EMPTY_WORD, EC_WORD_HALL_OF_FAME, EC_WORD_WITH, EC_WORD_SERIOUSLY},
        .speechLose = {EC_WORD_GO_HOME, EC_WORD_HEY_QUES, EC_WORD_FISHING, EC_WORD_KINDERGARTEN, EC_WORD_FROM, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Ramiro
    },
    [FRONTIER_TRAINER_HUNTER] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = __("カンネン$$$$"),
        .speechBefore = {EC_WORD_YOU, EC_WORD_TOUGH, EC_WORD_HUGE_POWER, EC_WORD_BABE, EC_MOVE(CROSS_CHOP), EC_WORD_GIMME},
        .speechWin = {EC_WORD_TOO_WEAK, EC_WORD_ELLIPSIS, EC_WORD_TOUGH, EC_MOVE(CROSS_CHOP), EC_WORD_GIMME, EC_WORD_YO},
        .speechLose = {EC_WORD_MISTAKE, EC_WORD_OUT, EC_WORD_QUES, EC_WORD_THEIR, EC_WORD_APPEAL, EC_WORD_QUES},
        .monSet = gBattleFrontierTrainerMons_Hunter
    },
    [FRONTIER_TRAINER_AIDEN] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = __("キジロウ$$$$"),
        .speechBefore = {EC_WORD_PRETTY, EC_WORD_HEALTHY, EC_WORD_CAN, EC_WORD_WORKING, EC_WORD_UNCLE, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_UH_HUH, EC_WORD_HEALTHY, EC_WORD_WITH, EC_WORD_UNCLE, EC_WORD_ELLIPSIS, EC_WORD_THIN},
        .speechLose = {EC_WORD_HEALTHY, EC_WORD_CAN_T, EC_WORD_ELLIPSIS, EC_WORD_ELLIPSIS, EC_WORD_THIN, EC_WORD_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Aiden
    },
    [FRONTIER_TRAINER_XAVIER] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = __("シャロン$$$$"),
        .speechBefore = {EC_WORD_HEY, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_LOOK, EC_WORD_LOOK, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_THANK_YOU, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_BYE_BYE, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_WOWEE, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_NO, EC_WORD_NO, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Xavier
    },
    [FRONTIER_TRAINER_CLINTON] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = __("リマー$$$$$"),
        .speechBefore = {EC_WORD_GWAHAHAHA, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_MOVE2(REST), EC_WORD_TIMES, EC_WORD_QUES_EXCL},
        .speechWin = {EC_WORD_GWAHAHAHA, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_MOVE2(FURY_SWIPES), EC_WORD_OFF, EC_WORD_WITHOUT},
        .speechLose = {EC_WORD_TCH, EC_WORD_ELLIPSIS, EC_WORD_ME, EC_WORD_REJECT, EC_WORD_OF, EC_WORD_OR},
        .monSet = gBattleFrontierTrainerMons_Clinton
    },
    [FRONTIER_TRAINER_JESSE] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = __("トーヤ$$$$$"),
        .speechBefore = {EC_WORD_ELLIPSIS, EC_WORD_MOTHER, EC_WORD_DASH_DASH_DASH, EC_WORD_HERE_I_COME, EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_GIGGLE, EC_WORD_AHAHA, EC_WORD_ELLIPSIS, EC_WORD_GRAAAH, EC_WORD_EXCL_EXCL, EC_WORD_WHOAH},
        .speechLose = {EC_WORD_WHOAH, EC_WORD_WHOAH, EC_WORD_ELLIPSIS, EC_WORD_ELLIPSIS, EC_WORD_SHE_IS, EC_WORD_QUES},
        .monSet = gBattleFrontierTrainerMons_Jesse
    },
    [FRONTIER_TRAINER_EDUARDO] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = __("ロイド$$$$$"),
        .speechBefore = {EC_MOVE(SING), EC_WORD_GROUP, EC_WORD_BREAK, EC_WORD_YO, EC_WORD_HEY, EC_WORD_YO},
        .speechWin = {EC_WORD_SMELL, EC_WORD_BYE_BYE, EC_WORD_TOURNAMENT, EC_WORD_EVER, EC_EMPTY_WORD, EC_WORD_NIGHTTIME},
        .speechLose = {EC_WORD_NIGHTTIME, EC_WORD_FROM, EC_MOVE(MORNING_SUN), EC_WORD_UNTIL, EC_WORD_FOREVER, EC_WORD_PARTY},
        .monSet = gBattleFrontierTrainerMons_Eduardo
    },
    [FRONTIER_TRAINER_HAL] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = __("デイブ$$$$$"),
        .speechBefore = {EC_WORD_HAPPENING, EC_WORD_ISN_T_IT_QUES, EC_WORD_QUES, EC_WORD_THEY, EC_WORD_QUES, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_MOOD, EC_WORD_PERFECT, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_WE, EC_WORD_THANK_YOU, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Hal
    },
    [FRONTIER_TRAINER_GAGE] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = __("ナゴム$$$$$"),
        .speechBefore = {EC_WORD_TAKE_THAT, EC_WORD_FLYING, EC_WORD_TYPE, EC_WORD_OF, EC_WORD_HIDDEN, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_WINS, EC_WORD_GOTCHA, EC_WORD_EXCL_EXCL, EC_WORD_FLYING, EC_WORD_TYPE, EC_WORD_VICTORY},
        .speechLose = {EC_WORD_IF_I_LOSE, EC_MOVE(FLY), EC_WORD_EXCL_EXCL, EC_WORD_SMELL_YA, EC_WORD_WERE, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Gage
    },
    [FRONTIER_TRAINER_ARNOLD] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = __("ケイマ$$$$$"),
        .speechBefore = {EC_WORD_TWIRLING, EC_WORD_KNOWS, EC_WORD_LOOKS, EC_WORD_INCREDIBLE, EC_WORD_DREAM, EC_WORD_SO},
        .speechWin = {EC_WORD_MARVEL_SCALE, EC_WORD_SON, EC_WORD_AWESOME, EC_WORD_APPEAR, EC_WORD_FROM, EC_WORD_SCARY},
        .speechLose = {EC_WORD_THOSE, EC_WORD_TWIRLING, EC_WORD_SO, EC_WORD_MISS, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Arnold
    },
    [FRONTIER_TRAINER_JARRETT] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = __("ラザ$$$$$$"),
        .speechBefore = {EC_WORD_HIGHS, EC_WORD_OUTSIDE, EC_WORD_OUTSIDE, EC_WORD_HIGHS, EC_WORD_OUTSIDE, EC_WORD_OUTSIDE},
        .speechWin = {EC_WORD_FRONT, EC_WORD_OF, EC_WORD_SERENE_GRACE, EC_WORD_FESTIVAL, EC_WORD_DANCE, EC_WORD_OVER},
        .speechLose = {EC_WORD_HIGHS, EC_WORD_OUTSIDE, EC_WORD_OUTSIDE, EC_WORD_HIGHS, EC_WORD_OUTSIDE, EC_WORD_AWFUL},
        .monSet = gBattleFrontierTrainerMons_Jarrett
    },
    [FRONTIER_TRAINER_GARETT] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = __("シュウタ$$$$"),
        .speechBefore = {EC_WORD_THEY, EC_WORD_SISTER, EC_WORD_FROM, EC_MOVE2(SWEET_KISS), EC_WORD_RECEIVED, EC_WORD_OF},
        .speechWin = {EC_WORD_THEIR, EC_WORD_TREASURE, EC_WORD_SO, EC_WORD_ELLIPSIS, EC_WORD_GIGGLE, EC_WORD_ELLIPSIS},
        .speechLose = {EC_WORD_TREASURE, EC_WORD_THAT_S, EC_WORD_MONEY, EC_WORD_IS, EC_WORD_NONE, EC_WORD_BE},
        .monSet = gBattleFrontierTrainerMons_Garett
    },
    [FRONTIER_TRAINER_EMANUEL] = {
        .facilityClass = FACILITY_CLASS_HIKER,
        .trainerName = __("ブンチョウ$$$"),
        .speechBefore = {EC_WORD_IMPOSSIBLE, EC_WORD_WERE, EC_WORD_SMART, EC_WORD_ONLY, EC_WORD_JOKING, EC_WORD_WITHOUT},
        .speechWin = {EC_WORD_GWAHAHAHA, EC_WORD_EXCL_EXCL, EC_WORD_WE_VE, EC_WORD_HERO, EC_WORD_IS, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_WHAT, EC_WORD_ELLIPSIS_EXCL, EC_EMPTY_WORD, EC_MOVE2(FAINT_ATTACK), EC_WORD_OR, EC_WORD_QUES_EXCL},
        .monSet = gBattleFrontierTrainerMons_Emanuel
    },
    [FRONTIER_TRAINER_GUSTAVO] = {
        .facilityClass = FACILITY_CLASS_HIKER,
        .trainerName = __("ブンケン$$$$"),
        .speechBefore = {EC_WORD_ELLIPSIS, EC_MOVE2(TAKE_DOWN), EC_WORD_ELLIPSIS, EC_MOVE2(TAKE_DOWN), EC_WORD_WERE, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_SURRENDER, EC_WORD_ELLIPSIS, EC_WORD_QUES, EC_WORD_YET, EC_WORD_LACKING, EC_WORD_ARE},
        .speechLose = {EC_WORD_URGH, EC_WORD_ELLIPSIS, EC_WORD_YET, EC_WORD_ELLIPSIS, EC_WORD_YET, EC_WORD_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Gustavo
    },
    [FRONTIER_TRAINER_KAMERON] = {
        .facilityClass = FACILITY_CLASS_KINDLER,
        .trainerName = __("チカゾウ$$$$"),
        .speechBefore = {EC_WORD_TAKE_THAT, EC_WORD_FIRE, EC_WORD_OF, EC_WORD_SUPER, EC_MOVE2(TRICK), EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_FIRE, EC_WORD_OF, EC_MOVE2(TRICK), EC_MOVE(ASTONISH), EC_WORD_A, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_FIRE, EC_WORD_OF, EC_MOVE2(TRICK), EC_MOVE2(DETECT), EC_WORD_OUT, EC_WORD_OR},
        .monSet = gBattleFrontierTrainerMons_Kameron
    },
    [FRONTIER_TRAINER_ALFREDO] = {
        .facilityClass = FACILITY_CLASS_KINDLER,
        .trainerName = __("トミタカ$$$$"),
        .speechBefore = {EC_WORD_SEEK, EC_WORD_ARE, EC_WORD_FIRE, EC_WORD_OF, EC_WORD_GENIUS, EC_WORD_GOURMET},
        .speechWin = {EC_WORD_PERFECT, EC_WORD_TASTY, EC_WORD_EXCL_EXCL, EC_WORD_OUTSIDE, EC_WORD_PERFECTION, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_REAR, EC_WORD_QUES, EC_EMPTY_WORD, EC_WORD_SHREDDED, EC_WORD_WERE, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Alfredo
    },
    [FRONTIER_TRAINER_RUBEN] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = __("ジュン$$$$$"),
        .speechBefore = {EC_WORD_WAIT, EC_WORD_EXCL_EXCL, EC_WORD_IMPOSSIBLE, EC_WORD_IS, EC_WORD_EXCL_EXCL, EC_WORD_USELESS},
        .speechWin = {EC_WORD_AIYEEH, EC_MOVE2(SPLASH), EC_WORD_EXCL_EXCL, EC_MOVE2(BATON_PASS), EC_WORD_IS, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_SHAKY, EC_WORD_ELLIPSIS, EC_WORD_HIGHS, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_THIS, EC_WORD_DAMP},
        .monSet = gBattleFrontierTrainerMons_Ruben
    },
    [FRONTIER_TRAINER_LAMAR] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = __("パーカー$$$$"),
        .speechBefore = {EC_MOVE2(PRESENT), EC_WORD_QUES_EXCL, EC_WORD_THIS, EC_WORD_THIS, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS},
        .speechWin = {EC_WORD_ELLIPSIS, EC_WORD_VORACIOUS, EC_WORD_ELLIPSIS, EC_WORD_HMM, EC_WORD_OUTSIDE, EC_WORD_TASTY},
        .speechLose = {EC_WORD_MMM, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_WORD_GAME, EC_WORD_OR, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Lamar
    },
    [FRONTIER_TRAINER_JAXON] = {
        .facilityClass = FACILITY_CLASS_YOUNGSTER,
        .trainerName = __("トモアキ$$$$"),
        .speechBefore = {EC_WORD_COOL, EC_WORD_BATTLE_ARMOR, EC_MOVE2(COVET), EC_WORD_THEY, EC_WORD_ALLOWANCE, EC_WORD_HOW},
        .speechWin = {EC_WORD_MOTHER, EC_WORD_AS_IF, EC_WORD_IMPOSSIBLE, EC_WORD_FATHER, EC_WORD_MORE, EC_WORD_IMPOSSIBLE},
        .speechLose = {EC_WORD_SOMEONE, EC_WORD_TO_THEM, EC_WORD_BATTLE_ARMOR, EC_WORD_GIMME, EC_WORD_OFF, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Jaxon
    },
    [FRONTIER_TRAINER_LOGAN] = {
        .facilityClass = FACILITY_CLASS_YOUNGSTER,
        .trainerName = __("シズオ$$$$$"),
        .speechBefore = {EC_WORD_LISTEN, EC_WORD_THEY, EC_WORD_IF_I_LOSE, EC_WORD_STUDY, EC_WORD_SLIDE, EC_WORD_FROM},
        .speechWin = {EC_WORD_LOL, EC_WORD_ELLIPSIS, EC_WORD_STUDY, EC_WORD_QUES, EC_WORD_PREPOSTEROUS, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_NEGATIVE, EC_WORD_NEGATIVE, EC_WORD_EXCL_EXCL, EC_MOVE2(REST), EC_WORD_DOESN_T, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Logan
    },
    [FRONTIER_TRAINER_EMILEE] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = __("クニエ$$$$$"),
        .speechBefore = {EC_WORD_EVERY, EC_WORD_BATTLE, EC_WORD_THAT_S, EC_WORD_MISTAKE, EC_WORD_NONE, EC_WORD_QUES},
        .speechWin = {EC_WORD_ICE, EC_WORD_OF, EC_MOVE2(SURF), EC_WORD_SWIFT_SWIM, EC_WORD_BATTLE, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_VITAL_SPIRIT, EC_WORD_OF, EC_WORD_PICKUP, EC_WORD_BATTLE, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Emilee
    },
    [FRONTIER_TRAINER_JOSIE] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = __("ニコル$$$$$"),
        .speechBefore = {EC_WORD_SHED_SKIN, EC_WORD_FASHION, EC_WORD_THAT_S, EC_WORD_FABULOUS, EC_WORD_ISN_T_IT_QUES, EC_WORD_QUES},
        .speechWin = {EC_WORD_MODE, EC_WORD_FASHION, EC_WORD_THAT_S, EC_WORD_ADORE, EC_WORD_WITHOUT, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_LOSER, EC_WORD_QUES, EC_EMPTY_WORD, EC_WORD_YOUR, EC_WORD_SENSE, EC_WORD_MAN},
        .monSet = gBattleFrontierTrainerMons_Josie
    },
    [FRONTIER_TRAINER_ARMANDO] = {
        .facilityClass = FACILITY_CLASS_CAMPER,
        .trainerName = __("マスジ$$$$$"),
        .speechBefore = {EC_WORD_LACKING, EC_WORD_HEY_QUES, EC_WORD_DASH, EC_WORD_GRASS, EC_WORD_POKEMON, EC_WORD_ELLIPSIS},
        .speechWin = {EC_WORD_OUR, EC_WORD_GRASS, EC_WORD_POKEMON, EC_WORD_TRADE, EC_WORD_LET_S, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_GRASS, EC_WORD_POKEMON, EC_WORD_LACKING, EC_WORD_FROM, EC_WORD_WERE, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Armando
    },
    [FRONTIER_TRAINER_SKYLER] = {
        .facilityClass = FACILITY_CLASS_CAMPER,
        .trainerName = __("シンキチ$$$$"),
        .speechBefore = {EC_WORD_GOOD, EC_WORD_BELONGS_TO, EC_EMPTY_WORD, EC_WORD_THEY_RE, EC_MOVE2(INGRAIN), EC_WORD_WITHOUT},
        .speechWin = {EC_WORD_STRONG, EC_WORD_AN, EC_EMPTY_WORD, EC_WORD_THEIR, EC_MOVE2(INGRAIN), EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_THEIR, EC_WORD_EVER, EC_EMPTY_WORD, EC_MOVE(SLASH), EC_WORD_OF, EC_WORD_OR},
        .monSet = gBattleFrontierTrainerMons_Skyler
    },
    [FRONTIER_TRAINER_RUTH] = {
        .facilityClass = FACILITY_CLASS_PICNICKER,
        .trainerName = __("ヒトエ$$$$$"),
        .speechBefore = {EC_WORD_WALK, EC_WORD_FEELING, EC_WORD_OF, EC_WORD_BATTLE, EC_WORD_BEFORE, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_PUSHOVER, EC_WORD_PUSHOVER, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_ALMOST},
        .speechLose = {EC_WORD_ALMOST, EC_WORD_STOP, EC_WORD_EXCL_EXCL, EC_WORD_WALK, EC_WORD_FEELING, EC_WORD_FOR},
        .monSet = gBattleFrontierTrainerMons_Ruth
    },
    [FRONTIER_TRAINER_MELODY] = {
        .facilityClass = FACILITY_CLASS_PICNICKER,
        .trainerName = __("リサ$$$$$$"),
        .speechBefore = {EC_WORD_SUNDAY, EC_WORD_PLAY, EC_WORD_HEY_QUES, EC_MOVE2(SUNNY_DAY), EC_WORD_BECOMES, EC_WORD_WANT},
        .speechWin = {EC_WORD_SUNDAY, EC_WORD_YET, EC_WORD_EVER, EC_MOVE2(SUNNY_DAY), EC_WORD_PLEASE, EC_WORD_BEFORE},
        .speechLose = {EC_WORD_EH_QUES, EC_MOVE(HAIL), EC_WORD_FOR, EC_WORD_DISAPPOINT, EC_WORD_STAY_AT_HOME, EC_WORD_EVER},
        .monSet = gBattleFrontierTrainerMons_Melody
    },
    [FRONTIER_TRAINER_PEDRO] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_M,
        .trainerName = __("ウミヘイ$$$$"),
        .speechBefore = {EC_WORD_SWIFT_SWIM, EC_WORD_DASH_DASH_DASH, EC_EMPTY_WORD, EC_WORD_SWIFT_SWIM, EC_WORD_DASH_DASH_DASH, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_SWIFT_SWIM, EC_WORD_DASH_DASH_DASH, EC_EMPTY_WORD, EC_WORD_BYE_BYE, EC_WORD_DASH_DASH_DASH, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_UNBELIEVABLE, EC_MOVE(WHIRLPOOL), EC_WORD_WERE, EC_WORD_SPIRALING, EC_WORD_DASH_DASH_DASH, EC_WORD_SPIRALING},
        .monSet = gBattleFrontierTrainerMons_Pedro
    },
    [FRONTIER_TRAINER_ERICK] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_M,
        .trainerName = __("ゴウジン$$$$"),
        .speechBefore = {EC_WORD_WENT, EC_WORD_WITHOUT, EC_EMPTY_WORD, EC_WORD_SHE, EC_MOVE(DOUBLE_EDGE), EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_RUN_AWAY, EC_WORD_QUES, EC_EMPTY_WORD, EC_WORD_LOSER, EC_WORD_OF, EC_WORD_EVER},
        .speechLose = {EC_WORD_OH_QUES, EC_WORD_STRONG, EC_EMPTY_WORD, EC_WORD_COOL, EC_WORD_ELLIPSIS, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Erick
    },
    [FRONTIER_TRAINER_ELAINE] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_F,
        .trainerName = __("アンナ$$$$$"),
        .speechBefore = {EC_WORD_HEROINE, EC_WORD_OF, EC_WORD_TRAVEL, EC_WORD_YET, EC_WORD_AS, EC_WORD_ELLIPSIS},
        .speechWin = {EC_WORD_THANK_YOU, EC_WORD_EXCL_EXCL, EC_WORD_VITAL_SPIRIT, EC_WORD_RESUSCITATE, EC_WORD_BEFORE, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_IMPOSSIBLE, EC_WORD_EVER, EC_WORD_SHE, EC_WORD_IS, EC_WORD_HEROINE, EC_WORD_JOKING},
        .monSet = gBattleFrontierTrainerMons_Elaine
    },
    [FRONTIER_TRAINER_JOYCE] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_F,
        .trainerName = __("ハイネ$$$$$"),
        .speechBefore = {EC_WORD_EHEHE, EC_WORD_DASH, EC_WORD_GIGGLE, EC_WORD_HOHOHO, EC_WORD_DASH, EC_WORD_MUFUFU},
        .speechWin = {EC_WORD_LALALA, EC_WORD_LALALA, EC_EMPTY_WORD, EC_POKEMON_NATIONAL(CHANSEY), EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_OH_QUES, EC_WORD_LALALA, EC_EMPTY_WORD, EC_WORD_LALALA, EC_WORD_DASH_DASH_DASH, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Joyce
    },
    [FRONTIER_TRAINER_TODD] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_M,
        .trainerName = __("バンリ$$$$$"),
        .speechBefore = {EC_WORD_LIGHTNINGROD, EC_WORD_IS, EC_WORD_EXCL_EXCL, EC_WORD_THICK, EC_WORD_LIGHTNINGROD, EC_WORD_IS},
        .speechWin = {EC_WORD_BOARD, EC_WORD_IS, EC_WORD_NONE, EC_WORD_LIGHTNINGROD, EC_WORD_IS, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_TRUST, EC_WORD_IS, EC_WORD_EXCL_EXCL, EC_WORD_LIGHTNINGROD, EC_WORD_IS, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Todd
    },
    [FRONTIER_TRAINER_GAVIN] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_M,
        .trainerName = __("チカオ$$$$$"),
        .speechBefore = {EC_WORD_HERE_GOES, EC_WORD_EXCL_EXCL, EC_WORD_WE_VE, EC_WORD_OF, EC_WORD_TRUST, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_END, EC_WORD_QUES},
        .speechLose = {EC_WORD_DARN, EC_WORD_EXCL_EXCL, EC_POKEMON_NATIONAL(JIGGLYPUFF), EC_WORD_EXCL_EXCL, EC_WORD_HIGHS, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Gavin
    },
    [FRONTIER_TRAINER_MALORY] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_F,
        .trainerName = __("ハルエ$$$$$"),
        .speechBefore = {EC_WORD_PROMISE, EC_WORD_WITHOUT, EC_WORD_CUTE, EC_WORD_POKEMON, EC_WORD_SHOW, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_GIGGLE, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_WORD_THANKS, EC_WORD_ELLIPSIS, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_TCH, EC_WORD_ELLIPSIS, EC_WORD_WANNABE, EC_WORD_POKEMON, EC_WORD_IS, EC_WORD_NONE},
        .monSet = gBattleFrontierTrainerMons_Malory
    },
    [FRONTIER_TRAINER_ESTHER] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_F,
        .trainerName = __("スガコ$$$$$"),
        .speechBefore = {EC_WORD_FATHER, EC_WORD_OF, EC_MOVE2(PRESENT), EC_WORD_AS_IF, EC_WORD_LACKING, EC_WORD_ANYWHERE},
        .speechWin = {EC_WORD_ALLOWANCE, EC_WORD_RUBY, EC_WORD_SAPPHIRE, EC_WORD_GIMME, EC_WORD_LIKE, EC_WORD_QUES_EXCL},
        .speechLose = {EC_WORD_MESSAGE, EC_WORD_CARDS, EC_EMPTY_WORD, EC_WORD_HUMPH, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Esther
    },
    [FRONTIER_TRAINER_OSCAR] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_M,
        .trainerName = __("ナツノスケ$$$"),
        .speechBefore = {EC_WORD_SERIOUS, EC_WORD_OF, EC_WORD_POWER, EC_WORD_SHOW, EC_WORD_LOOKS, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_DIFFERENT, EC_WORD_EXCL_EXCL, EC_WORD_SERIOUS, EC_WORD_OF, EC_WORD_POWER, EC_WORD_CAN},
        .speechLose = {EC_WORD_ENTERTAINING, EC_WORD_NOTHING, EC_WORD_HEY_QUES, EC_WORD_TOO_STRONG, EC_WORD_WERE, EC_WORD_ARE},
        .monSet = gBattleFrontierTrainerMons_Oscar
    },
    [FRONTIER_TRAINER_WILSON] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_M,
        .trainerName = __("シガノスケ$$$"),
        .speechBefore = {EC_WORD_TRY, EC_WORD_EARLY_BIRD, EC_WORD_ELLIPSIS, EC_WORD_WORKING, EC_WORD_WORKING, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS},
        .speechWin = {EC_WORD_TRY, EC_WORD_TRY, EC_WORD_ELLIPSIS, EC_MOVE(HARDEN), EC_MOVE(HARDEN), EC_WORD_ELLIPSIS},
        .speechLose = {EC_WORD_TRUST, EC_WORD_TRUST, EC_WORD_TRUST, EC_WORD_TRY, EC_WORD_TRY, EC_WORD_TRUST},
        .monSet = gBattleFrontierTrainerMons_Wilson
    },
    [FRONTIER_TRAINER_CLARE] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_F,
        .trainerName = __("テツコ$$$$$"),
        .speechBefore = {EC_WORD_YAY, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_STRONG, EC_WORD_TRAINER, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_SHOCKED, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_USELESS, EC_WORD_TRAINER, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_COOL, EC_WORD_DASH_DASH_DASH, EC_EMPTY_WORD, EC_WORD_GENIUS, EC_WORD_TRAINER, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Clare
    },
    [FRONTIER_TRAINER_TESS] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_F,
        .trainerName = __("トキ$$$$$$"),
        .speechBefore = {EC_POKEMON(GULPIN), EC_WORD_PATTERN, EC_WORD_OF, EC_WORD_SWEETS, EC_WORD_EATS, EC_WORD_QUES},
        .speechWin = {EC_WORD_POKEMON, EC_WORD_HIDDEN, EC_WORD_GOURMET, EC_WORD_WERE, EC_WORD_THAT_S, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_GOING, EC_WORD_WITHOUT, EC_EMPTY_WORD, EC_WORD_HOW, EC_WORD_WERE, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Tess
    },
    [FRONTIER_TRAINER_LEON] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = __("ヒョウ$$$$$"),
        .speechBefore = {EC_WORD_MYSELF, EC_WORD_FAR, EC_WORD_TRAINER, EC_WORD_INSTEAD, EC_WORD_MUCH, EC_WORD_CAN},
        .speechWin = {EC_WORD_DONE, EC_WORD_WON, EC_WORD_CAN, EC_WORD_HAPPY, EC_WORD_CAN, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_AWFUL, EC_WORD_CAN, EC_WORD_EXCL_EXCL, EC_WORD_ALMOST, EC_WORD_CHANGE, EC_WORD_CAN},
        .monSet = gBattleFrontierTrainerMons_Leon
    },
    [FRONTIER_TRAINER_ALONZO] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = __("リョウガ$$$$"),
        .speechBefore = {EC_WORD_SHE_IS, EC_WORD_LOSS, EC_WORD_WAS, EC_WORD_CASE, EC_WORD_NONE, EC_WORD_OTHER},
        .speechWin = {EC_WORD_SAD, EC_WORD_PLACE, EC_EMPTY_WORD, EC_WORD_LIKES, EC_WORD_CAN, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_INCREDIBLE, EC_WORD_EVERY, EC_WORD_ELLIPSIS_EXCL, EC_WORD_EVERY, EC_WORD_CASE, EC_WORD_THAT_S},
        .monSet = gBattleFrontierTrainerMons_Alonzo
    },
    [FRONTIER_TRAINER_VINCE] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = __("ホクト$$$$$"),
        .speechBefore = {EC_WORD_ABOVE, EC_WORD_ALTHOUGH, EC_WORD_ABOVE, EC_WORD_THEY_WERE, EC_WORD_TOP, EC_WORD_ISN_T},
        .speechWin = {EC_WORD_ANY, EC_WORD_TOP, EC_WORD_TRAINER, EC_WORD_THEIR, EC_WORD_CASE, EC_WORD_ISN_T},
        .speechLose = {EC_WORD_TOP, EC_WORD_IS, EC_WORD_NONE, EC_WORD_JOKING, EC_WORD_REJECT, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Vince
    },
    [FRONTIER_TRAINER_BRYON] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = __("カイザ$$$$$"),
        .speechBefore = {EC_WORD_HERS, EC_WORD_POWER, EC_WORD_CURRENT, EC_WORD_DAUGHTER, EC_MOVE2(SLAM), EC_WORD_ELLIPSIS_EXCL},
        .speechWin = {EC_WORD_SNORT, EC_WORD_NATURALLY, EC_WORD_THOSE, EC_WORD_ANGRY, EC_WORD_CASE, EC_WORD_NONE},
        .speechLose = {EC_WORD_HERS, EC_WORD_POWER, EC_WORD_LACKING, EC_WORD_IS_IT_QUES, EC_WORD_UNDERSTAND, EC_WORD_NONE},
        .monSet = gBattleFrontierTrainerMons_Bryon
    },
    [FRONTIER_TRAINER_AVA] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = __("エレナ$$$$$"),
        .speechBefore = {EC_WORD_SHE, EC_MOVE(EARTHQUAKE), EC_WORD_INSIDE, EC_WORD_WORLD, EC_WORD_OF, EC_WORD_TREASURE},
        .speechWin = {EC_WORD_HIGHS, EC_WORD_HERS, EC_WORD_WORLD, EC_WORD_FABULOUS, EC_WORD_DO, EC_WORD_ELLIPSIS_EXCL},
        .speechLose = {EC_WORD_HUH_QUES, EC_WORD_AWFUL, EC_WORD_CASE, EC_WORD_SLIDE, EC_WORD_OF, EC_WORD_EVER},
        .monSet = gBattleFrontierTrainerMons_Ava
    },
    [FRONTIER_TRAINER_MIRIAM] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = __("ルリ$$$$$$"),
        .speechBefore = {EC_WORD_OH_DEAR, EC_MOVE(SCARY_FACE), EC_WORD_OF, EC_WORD_TRAINER, EC_WORD_MRS, EC_WORD_EVER},
        .speechWin = {EC_WORD_SCARY, EC_WORD_ONCE, EC_WORD_IS, EC_WORD_NOTHING, EC_WORD_OF, EC_WORD_EVER},
        .speechLose = {EC_WORD_WAAAH, EC_WORD_ANY, EC_WORD_YOU, EC_WORD_SCARY, EC_WORD_ANYWHERE, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Miriam
    },
    [FRONTIER_TRAINER_CARRIE] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = __("チヅコ$$$$$"),
        .speechBefore = {EC_WORD_GUTS, EC_WORD_SHOW, EC_WORD_HERE_IT_IS, EC_WORD_OH, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_OKAY, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_ANY, EC_WORD_GUTS, EC_WORD_WITHOUT},
        .speechLose = {EC_WORD_IMPOSSIBLE, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_MOVE2(EXPLOSION), EC_WORD_WITHOUT, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Carrie
    },
    [FRONTIER_TRAINER_GILLIAN2] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = __("ユキノ$$$$$"),
        .speechBefore = {EC_WORD_STRONG, EC_WORD_MATCH, EC_WORD_A_LOT, EC_WORD_GETS, EC_WORD_OF, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_MORE, EC_WORD_MORE, EC_WORD_STRONG, EC_WORD_MATCH, EC_WORD_WANT, EC_WORD_OF},
        .speechLose = {EC_WORD_THOSE_WERE, EC_WORD_IS, EC_WORD_A_TINY_BIT, EC_WORD_TOO_STRONG, EC_WORD_FOR, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Gillian2
    },
    [FRONTIER_TRAINER_TYLER] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_M,
        .trainerName = __("マサノブ$$$$"),
        .speechBefore = {EC_WORD_YO, EC_WORD_YO, EC_WORD_EXCL_EXCL, EC_WORD_WENT, EC_WORD_YO, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_YO, EC_WORD_YO, EC_WORD_EXCL_EXCL, EC_WORD_WON, EC_WORD_YO, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_YO, EC_WORD_YO, EC_WORD_EXCL_EXCL, EC_WORD_LOSS, EC_WORD_WAS, EC_WORD_YO},
        .monSet = gBattleFrontierTrainerMons_Tyler
    },
    [FRONTIER_TRAINER_CHAZ] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_M,
        .trainerName = __("ハルアキ$$$$"),
        .speechBefore = {EC_WORD_DANGER, EC_WORD_AS_MUCH_AS, EC_WORD_THEIR, EC_WORD_POKEMON, EC_WORD_HEALTHY, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_WHEN_I_WIN, EC_WORD_INCREASING, EC_WORD_HEALTHY, EC_WORD_EXCL_EXCL, EC_WORD_WOW, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_HIS, EC_WORD_HEALTHY, EC_WORD_ONCE, EC_WORD_WAS, EC_WORD_THAT_S, EC_WORD_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Chaz
    },
    [FRONTIER_TRAINER_NELSON] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_M,
        .trainerName = __("ナミオ$$$$$"),
        .speechBefore = {EC_WORD_SEE_YA, EC_WORD_EVERY, EC_WORD_POKEMON, EC_WORD_UP, EC_WORD_IS_IT_QUES, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_PARENT, EC_WORD_TOO_STRONG, EC_WORD_WAS, EC_WORD_SEE, EC_WORD_CAN_T, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_MATCH_UP, EC_WORD_WELL, EC_WORD_NOTHING, EC_WORD_IS_IT_QUES, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Nelson
    },
    [FRONTIER_TRAINER_SHANIA] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_F,
        .trainerName = __("アユ$$$$$$"),
        .speechBefore = {EC_WORD_DAILY, EC_WORD_TO_HER, EC_WORD_POKEMON, EC_MOVE(CHARM), EC_WORD_CUTE, EC_WORD_OF},
        .speechWin = {EC_WORD_CUTE, EC_WORD_STRONG, EC_WORD_POKEMON, EC_WORD_SHE, EC_WORD_JOY, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_EVERY, EC_WORD_CUTE, EC_WORD_POKEMON, EC_MOVE(ASTONISH), EC_WORD_JOKING, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Shania
    },
    [FRONTIER_TRAINER_STELLA] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_F,
        .trainerName = __("ルリミ$$$$$"),
        .speechBefore = {EC_WORD_WHEN, EC_WORD_POKEMON, EC_WORD_QUES, EC_WORD_SEE, EC_WORD_SEE, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_ELSE, EC_WORD_CASE, EC_WORD_NONE, EC_WORD_SINCE, EC_WORD_AHAHA, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_HMM, EC_WORD_THIS, EC_WORD_MUCH, EC_WORD_POKEMON, EC_WORD_SINCE, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Stella
    },
    [FRONTIER_TRAINER_DORINE] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_F,
        .trainerName = __("カホコ$$$$$"),
        .speechBefore = {EC_WORD_GIRL, EC_WORD_EVEN_SO, EC_MOVE2(SUPERPOWER), EC_WORD_HERE_IT_IS, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_UP, EC_WORD_WERE, EC_WORD_EXCL_EXCL, EC_WORD_MUCH, EC_WORD_AN, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_UH_OH, EC_WORD_SKILLED, EC_WORD_LESS, EC_WORD_NONE, EC_WORD_ELLIPSIS, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Dorine
    },
    [FRONTIER_TRAINER_MADDOX] = {
        .facilityClass = FACILITY_CLASS_DRAGON_TAMER,
        .trainerName = __("リュウマ$$$$"),
        .speechBefore = {EC_WORD_ME, EC_WORD_FOE, EC_WORD_ALTHOUGH, EC_WORD_ANY, EC_WORD_DRAGON, EC_WORD_LOVEY_DOVEY},
        .speechWin = {EC_WORD_ME, EC_WORD_FOE, EC_WORD_ALTHOUGH, EC_WORD_DRAGON, EC_WORD_WHEN_I_WIN, EC_WORD_NATURALLY},
        .speechLose = {EC_WORD_ME, EC_WORD_FOE, EC_WORD_ALTHOUGH, EC_WORD_LOSS, EC_WORD_DRAGON, EC_WORD_INCREDIBLE},
        .monSet = gBattleFrontierTrainerMons_Maddox
    },
    [FRONTIER_TRAINER_DAVIN] = {
        .facilityClass = FACILITY_CLASS_DRAGON_TAMER,
        .trainerName = __("コリュウ$$$$"),
        .speechBefore = {EC_WORD_THOSE_WERE, EC_WORD_EXCL_EXCL, EC_MOVE2(ROAR), EC_WORD_OF, EC_WORD_IS, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_WHOAH, EC_WORD_VICTORY, EC_WORD_IS, EC_WORD_GRAAAH, EC_WORD_GRAAAH, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_WHOAH, EC_WORD_WHY, EC_WORD_IS, EC_WORD_EEK, EC_WORD_EEK, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Davin
    },
    [FRONTIER_TRAINER_TREVON] = {
        .facilityClass = FACILITY_CLASS_DRAGON_TAMER,
        .trainerName = __("サイガ$$$$$"),
        .speechBefore = {EC_WORD_DRAGON, EC_WORD_ONLY, EC_WORD_OF, EC_WORD_LIVING, EC_WORD_ISN_T, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_THEIR, EC_WORD_LIVING, EC_EMPTY_WORD, EC_WORD_MISTAKE, EC_WORD_NOTHING, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_HIGHS, EC_WORD_THEIR, EC_WORD_DRAGON, EC_WORD_LIVING, EC_WORD_RICKETY, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Trevon
    },
    [FRONTIER_TRAINER_MATEO] = {
        .facilityClass = FACILITY_CLASS_BLACK_BELT,
        .trainerName = __("ノブ$$$$$$"),
        .speechBefore = {EC_WORD_WROOOAAR_EXCL, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_SOON, EC_WORD_END, EC_WORD_ISN_T},
        .speechWin = {EC_WORD_WOW, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_SOON, EC_WORD_END, EC_WORD_WON_T},
        .speechLose = {EC_WORD_ARRGH, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_YET, EC_WORD_END, EC_WORD_NEGATIVE},
        .monSet = gBattleFrontierTrainerMons_Mateo
    },
    [FRONTIER_TRAINER_BRET] = {
        .facilityClass = FACILITY_CLASS_BLACK_BELT,
        .trainerName = __("ソウマ$$$$$"),
        .speechBefore = {EC_WORD_THEY_RE, EC_WORD_TOUGH, EC_WORD_POKEMON, EC_WORD_NO_1, EC_WORD_ADORE, EC_WORD_SHALLOW},
        .speechWin = {EC_WORD_TOUGH, EC_WORD_POKEMON, EC_WORD_CAN_T, EC_WORD_BESIDE, EC_WORD_FROM, EC_WORD_FLOWERS},
        .speechLose = {EC_WORD_THEY, EC_WORD_REALLY, EC_WORD_HAH, EC_WORD_PLUSH_DOLL, EC_WORD_ADORE, EC_WORD_SHALLOW},
        .monSet = gBattleFrontierTrainerMons_Bret
    },
    [FRONTIER_TRAINER_RAUL] = {
        .facilityClass = FACILITY_CLASS_BLACK_BELT,
        .trainerName = __("ジョウ$$$$$"),
        .speechBefore = {EC_WORD_WIMPY, EC_WORD_KNOWS, EC_WORD_NEED, EC_WORD_TRAINER, EC_WORD_JOKING, EC_WORD_REJECT},
        .speechWin = {EC_WORD_HUMPH, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_WIMPY, EC_WORD_TRAINER, EC_WORD_ELLIPSIS},
        .speechLose = {EC_WORD_SORRY, EC_WORD_HE_S, EC_WORD_ROCK_SOLID, EC_WORD_TRAINER, EC_WORD_WERE, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Raul
    },
    [FRONTIER_TRAINER_KAY] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = __("アコ$$$$$$"),
        .speechBefore = {EC_WORD_THIN, EC_WORD_ELLIPSIS, EC_WORD_YET, EC_WORD_MATCH, EC_WORD_FOR, EC_WORD_QUES_EXCL},
        .speechWin = {EC_WORD_WON, EC_WORD_BUT, EC_EMPTY_WORD, EC_WORD_ELLIPSIS, EC_WORD_TIRED, EC_WORD_OUT},
        .speechLose = {EC_WORD_THIN, EC_WORD_END, EC_WORD_EVER, EC_WORD_ELLIPSIS, EC_WORD_TIRED, EC_WORD_WAS},
        .monSet = gBattleFrontierTrainerMons_Kay
    },
    [FRONTIER_TRAINER_ELENA] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = __("カナ$$$$$$"),
        .speechBefore = {EC_WORD_BATTLE, EC_WORD_BABE, EC_WORD_THAT_S, EC_WORD_EVERY, EC_WORD_FOR, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_BATTLE, EC_WORD_BABE, EC_WORD_THAT_S, EC_WORD_GOOD, EC_WORD_NOT, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_BATTLE, EC_WORD_BABE, EC_WORD_DISLIKE, EC_WORD_FOR, EC_WORD_QUES, EC_WORD_CRY},
        .monSet = gBattleFrontierTrainerMons_Elena
    },
    [FRONTIER_TRAINER_ALANA] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = __("タエ$$$$$$"),
        .speechBefore = {EC_WORD_TAKE_THAT, EC_WORD_HERS, EC_WORD_LOSS, EC_WORD_NONE, EC_WORD_ATTACK, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_SNORT, EC_WORD_YOU, EC_WORD_YET, EC_WORD_SEE, EC_WORD_EVER, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_LOSS, EC_WORD_NONE, EC_WORD_ATTACK, EC_WORD_USELESS, EC_WORD_WON_T, EC_WORD_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Alana
    },
    [FRONTIER_TRAINER_ALEXAS] = {
        .facilityClass = FACILITY_CLASS_EXPERT_M,
        .trainerName = __("オトゾウ$$$$"),
        .speechBefore = {EC_WORD_YOUNG, EC_WORD_TRAINER, EC_WORD_MRS, EC_WORD_GO_AHEAD, EC_WORD_COUNT_ON, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_WAHAHAHA, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_CONCEDE, EC_WORD_ALL, EC_EMPTY_WORD},
        .speechLose = {EC_POKEMON_NATIONAL(HOOTHOOT), EC_WORD_UNDERSTOOD, EC_EMPTY_WORD, EC_WORD_STRONG, EC_WORD_CHILDREN, EC_WORD_WERE},
        .monSet = gBattleFrontierTrainerMons_Alexas
    },
    [FRONTIER_TRAINER_WESTON] = {
        .facilityClass = FACILITY_CLASS_EXPERT_M,
        .trainerName = __("グンペイ$$$$"),
        .speechBefore = {EC_WORD_FRONT, EC_WORD_GO_EASY, EC_WORD_REFUSE, EC_WORD_THERE, EC_WORD_ARE, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_LIKES, EC_WORD_APPROVED, EC_WORD_LIKE, EC_WORD_OR, EC_WORD_QUES, EC_WORD_FRONT},
        .speechLose = {EC_WORD_PARENT, EC_WORD_PARENT, EC_EMPTY_WORD, EC_WORD_SURRENDER, EC_WORD_THERE, EC_WORD_ARE},
        .monSet = gBattleFrontierTrainerMons_Weston
    },
    [FRONTIER_TRAINER_JASPER] = {
        .facilityClass = FACILITY_CLASS_EXPERT_M,
        .trainerName = __("モキチ$$$$$"),
        .speechBefore = {EC_WORD_YEEHAW_EXCL, EC_WORD_GRANDFATHER, EC_WORD_ELLIPSIS, EC_WORD_BROTHER, EC_WORD_HERE_I_COME, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_WOWEE, EC_WORD_GRANDFATHER, EC_WORD_ELLIPSIS, EC_WORD_BROTHER, EC_WORD_STRONG, EC_WORD_AN},
        .speechLose = {EC_WORD_SHOCKED, EC_WORD_GRANDFATHER, EC_WORD_ELLIPSIS, EC_WORD_BROTHER, EC_WORD_KNOCKOUT, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Jasper
    },
    [FRONTIER_TRAINER_NADIA] = {
        .facilityClass = FACILITY_CLASS_EXPERT_F,
        .trainerName = __("マツ$$$$$$"),
        .speechBefore = {EC_WORD_HOME, EC_WORD_LOSS, EC_WORD_LIKE, EC_WORD_EH_QUES, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_HOME, EC_WORD_WON, EC_WORD_EH_QUES, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_HAH, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_LOST, EC_WORD_ALMOST, EC_WORD_WAS},
        .monSet = gBattleFrontierTrainerMons_Nadia
    },
    [FRONTIER_TRAINER_MIRANDA] = {
        .facilityClass = FACILITY_CLASS_EXPERT_F,
        .trainerName = __("キヨ$$$$$$"),
        .speechBefore = {EC_WORD_NEAR, EC_WORD_NEAR, EC_EMPTY_WORD, EC_WORD_BEGINNING, EC_WORD_YO, EC_WORD_TIMES},
        .speechWin = {EC_WORD_OH_QUES, EC_WORD_OH_QUES, EC_EMPTY_WORD, EC_WORD_ALMOST, EC_WORD_END, EC_WORD_TIMES},
        .speechLose = {EC_WORD_PARENT, EC_WORD_PARENT, EC_EMPTY_WORD, EC_WORD_SHE_WAS, EC_WORD_TOO_WEAK, EC_WORD_TIMES},
        .monSet = gBattleFrontierTrainerMons_Miranda
    },
    [FRONTIER_TRAINER_EMMA] = {
        .facilityClass = FACILITY_CLASS_EXPERT_F,
        .trainerName = __("イカホ$$$$$"),
        .speechBefore = {EC_WORD_LISTENING, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_YOU_RE, EC_WORD_FATHER, EC_WORD_TIMES},
        .speechWin = {EC_WORD_FATHER, EC_WORD_IS, EC_WORD_NONE, EC_WORD_OF, EC_WORD_TIMES, EC_WORD_QUES},
        .speechLose = {EC_WORD_PERSON, EC_WORD_MISTAKE, EC_WORD_DARN, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Emma
    },
    [FRONTIER_TRAINER_ROLANDO] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_M,
        .trainerName = __("アサオ$$$$$"),
        .speechBefore = {EC_WORD_THEY_RE, EC_WORD_POKEMON, EC_WORD_HERO, EC_WORD_OLD, EC_WORD_OFF, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_OH_YEAH, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_WORD_GIVE_UP, EC_WORD_OR, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_HERO, EC_WORD_INSTEAD, EC_WORD_STRONG, EC_WORD_THAT_S, EC_WORD_OVER, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Rolando
    },
    [FRONTIER_TRAINER_STANLY] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_M,
        .trainerName = __("トキオ$$$$$"),
        .speechBefore = {EC_WORD_LOL, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_WORD_PUSHOVER, EC_WORD_THESE_WERE, EC_WORD_ISN_T},
        .speechWin = {EC_WORD_LOL, EC_WORD_REALLY, EC_WORD_PUSHOVER, EC_WORD_WON_T, EC_WORD_OTHER, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_LOL, EC_WORD_HAPPY, EC_WORD_IS_IT_QUES, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_CRIES},
        .monSet = gBattleFrontierTrainerMons_Stanly
    },
    [FRONTIER_TRAINER_DARIO] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_M,
        .trainerName = __("レイ$$$$$$"),
        .speechBefore = {EC_MOVE2(FUTURE_SIGHT), EC_WORD_WERE, EC_WORD_YOU, EC_WORD_OR, EC_WORD_SHE_WAS, EC_WORD_WIN},
        .speechWin = {EC_WORD_SNORT, EC_MOVE2(FUTURE_SIGHT), EC_WORD_PERFECTION, EC_WORD_WON_T, EC_WORD_OTHER, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_URGH, EC_MOVE2(FUTURE_SIGHT), EC_WORD_ONLY, EC_WORD_PERFECTION, EC_WORD_WON_T, EC_WORD_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Dario
    },
    [FRONTIER_TRAINER_KARLEE] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_F,
        .trainerName = __("エナ$$$$$$"),
        .speechBefore = {EC_WORD_NEARLY, EC_WORD_GOOD, EC_WORD_CASE, EC_WORD_HAS, EC_WORD_ANYWHERE, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_UH_HUH, EC_WORD_EVER, EC_WORD_EXCL_EXCL, EC_WORD_EXCELLENT, EC_WORD_WITHOUT, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_GOOD, EC_WORD_CASE, EC_WORD_SON, EC_WORD_EXISTS, EC_WORD_SEE, EC_WORD_EVER},
        .monSet = gBattleFrontierTrainerMons_Karlee
    },
    [FRONTIER_TRAINER_JAYLIN] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_F,
        .trainerName = __("エリサ$$$$$"),
        .speechBefore = {EC_WORD_WE, EC_WORD_TOO_WEAK, EC_EMPTY_WORD, EC_WORD_BORING, EC_WORD_DO, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS},
        .speechWin = {EC_WORD_EVERY, EC_WORD_IS, EC_EMPTY_WORD, EC_MOVE(YAWN), EC_WORD_APPEAR, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS},
        .speechLose = {EC_WORD_EVER, EC_WORD_HAVE, EC_WORD_FROM, EC_WORD_LOSS, EC_WORD_WAS, EC_WORD_OF},
        .monSet = gBattleFrontierTrainerMons_Jaylin
    },
    [FRONTIER_TRAINER_INGRID] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_F,
        .trainerName = __("ムツコ$$$$$"),
        .speechBefore = {EC_WORD_EXCESS, EC_WORD_MEAN, EC_WORD_REFUSE, EC_WORD_SO, EC_WORD_SHE, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_GIGGLE, EC_WORD_GOOD, EC_WORD_MATCH, EC_WORD_WON_T, EC_WORD_AN, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_YOURS, EC_WORD_MEAN, EC_WORD_SLIDE, EC_WORD_FROM, EC_WORD_WERE, EC_WORD_DOESN_T},
        .monSet = gBattleFrontierTrainerMons_Ingrid
    },
    [FRONTIER_TRAINER_DELILAH] = {
        .facilityClass = FACILITY_CLASS_HEX_MANIAC,
        .trainerName = __("ミナヨ$$$$$"),
        .speechBefore = {EC_WORD_CHOICE, EC_WORD_WHEN_I_WIN, EC_WORD_ALMOST, EC_MOVE(SPITE), EC_WORD_NATURAL, EC_WORD_THERE},
        .speechWin = {EC_WORD_ANGRY, EC_WORD_THERE, EC_WORD_OR, EC_WORD_GIGGLE, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_EMPTY_WORD},
        .speechLose = {EC_MOVE(SPITE), EC_WORD_OUT, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Delilah
    },
    [FRONTIER_TRAINER_CARLY] = {
        .facilityClass = FACILITY_CLASS_HEX_MANIAC,
        .trainerName = __("トミコ$$$$$"),
        .speechBefore = {EC_MOVE2(CURSE), EC_WORD_OF, EC_WORD_STRATEGY, EC_MOVE2(POISON_POWDER), EC_WORD_SCATTER, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS},
        .speechWin = {EC_WORD_STRATEGY, EC_WORD_SKILLED, EC_WORD_WENT, EC_WORD_JOKING, EC_WORD_ELLIPSIS, EC_WORD_SCARY},
        .speechLose = {EC_WORD_REALLY, EC_MOVE2(CURSE), EC_WORD_OUT, EC_WORD_FROM, EC_WORD_ELLIPSIS_EXCL, EC_WORD_SCATTER},
        .monSet = gBattleFrontierTrainerMons_Carly
    },
    [FRONTIER_TRAINER_LEXIE] = {
        .facilityClass = FACILITY_CLASS_HEX_MANIAC,
        .trainerName = __("ミサヨ$$$$$"),
        .speechBefore = {EC_WORD_SCARY, EC_WORD_POKEMON, EC_WORD_LOOKS, EC_WORD_SEE, EC_WORD_OR, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_WAHAHAHA, EC_WORD_SCARY, EC_WORD_POKEMON, EC_WORD_ACCEPT, EC_WORD_OR, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_AIYEEH, EC_WORD_YOURS, EC_WORD_SCARY, EC_WORD_ELLIPSIS_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Lexie
    },
    [FRONTIER_TRAINER_MILLER] = {
        .facilityClass = FACILITY_CLASS_POKEMANIAC,
        .trainerName = __("モリヤ$$$$$"),
        .speechBefore = {EC_WORD_LISTENING, EC_WORD_QUES, EC_EMPTY_WORD, EC_WORD_LISTENING, EC_WORD_QUES_EXCL, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_HIGHS, EC_WORD_LISTENING, EC_WORD_MOTHER, EC_WORD_WON, EC_WORD_WITHOUT, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_HAH, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_WHO_IS, EC_WORD_PHONE, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Miller
    },
    [FRONTIER_TRAINER_MARV] = {
        .facilityClass = FACILITY_CLASS_POKEMANIAC,
        .trainerName = __("ヒフミ$$$$$"),
        .speechBefore = {EC_WORD_DRAGON, EC_WORD_OF, EC_WORD_UP, EC_WORD_EXCITING, EC_WORD_OF, EC_WORD_UP},
        .speechWin = {EC_WORD_UP, EC_WORD_WERE, EC_WORD_EXCL_EXCL, EC_WORD_OF, EC_WORD_UP, EC_WORD_DASH},
        .speechLose = {EC_WORD_SHOULD, EC_WORD_LOSS, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_OF, EC_WORD_UP, EC_WORD_DASH},
        .monSet = gBattleFrontierTrainerMons_Marv
    },
    [FRONTIER_TRAINER_LAYTON] = {
        .facilityClass = FACILITY_CLASS_POKEMANIAC,
        .trainerName = __("フミアキ$$$$"),
        .speechBefore = {EC_WORD_HEH, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_COOLNESS, EC_WORD_ALTHOUGH, EC_MOVE(EARTHQUAKE), EC_WORD_APPROVED},
        .speechWin = {EC_WORD_THEY_VE, EC_WORD_ADORE, EC_WORD_BECOMES, EC_WORD_ALMOST, EC_WORD_GOOD, EC_WORD_OTHER},
        .speechLose = {EC_WORD_HE, EC_WORD_COOL, EC_WORD_EXCL_EXCL, EC_WORD_DAUGHTER, EC_WORD_LOVEY_DOVEY, EC_MOVE2(ATTRACT)},
        .monSet = gBattleFrontierTrainerMons_Layton
    },
    [FRONTIER_TRAINER_BROOKS] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = __("スミス$$$$$"),
        .speechBefore = {EC_WORD_HI, EC_WORD_LEVEL, EC_WORD_BATTLE, EC_POKEMON_NATIONAL(LEDIAN), EC_WORD_QUES, EC_WORD_START},
        .speechWin = {EC_WORD_YES, EC_WORD_HI, EC_WORD_LEVEL, EC_WORD_BATTLE, EC_WORD_EXCITE, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_BYE_BYE, EC_WORD_EXCL_EXCL, EC_WORD_SUPER, EC_WORD_TRAINER, EC_WORD_THANK_YOU, EC_WORD_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Brooks
    },
    [FRONTIER_TRAINER_GREGORY] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = __("コリン$$$$$"),
        .speechBefore = {EC_WORD_SHE_IS, EC_WORD_MAN, EC_WORD_IS, EC_WORD_NONE, EC_WORD_THERE, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_MAN, EC_WORD_IS, EC_WORD_NONE, EC_WORD_BROTHER, EC_WORD_WERE, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_SHE_IS, EC_WORD_MAN, EC_WORD_IS, EC_WORD_NONE, EC_WORD_THAT_S, EC_WORD_DASH_DASH_DASH},
        .monSet = gBattleFrontierTrainerMons_Gregory
    },
    [FRONTIER_TRAINER_REESE] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = __("ブラウン$$$$"),
        .speechBefore = {EC_WORD_UNCLE, EC_WORD_FROM, EC_WORD_MESSAGE, EC_WORD_THOSE, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_DIET, EC_WORD_INSTEAD, EC_WORD_SPORTS, EC_WORD_CORRECT, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_MAIL, EC_WORD_INSTEAD, EC_WORD_LETTER, EC_WORD_BEAUTIFUL, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Reese
    },
    [FRONTIER_TRAINER_MASON] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_M,
        .trainerName = __("トーマ$$$$$"),
        .speechBefore = {EC_WORD_PLEASE, EC_WORD_WOULD, EC_WORD_EXCL_EXCL, EC_WORD_EXCITING, EC_WORD_ELLIPSIS, EC_WORD_THERE},
        .speechWin = {EC_WORD_HAPPY, EC_WORD_ELLIPSIS, EC_WORD_THERE, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_DISAPPOINTS, EC_WORD_ELLIPSIS, EC_WORD_THERE, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Mason
    },
    [FRONTIER_TRAINER_TOBY] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_M,
        .trainerName = __("ナツオ$$$$$"),
        .speechBefore = {EC_WORD_WAHAHAHA, EC_WORD_RUNS, EC_WORD_FIGHTS, EC_WORD_WE, EC_WORD_THEIR, EC_WORD_WINS},
        .speechWin = {EC_WORD_OH_YEAH, EC_WORD_EXCL_EXCL, EC_WORD_THEY, EC_WORD_THAT_S, EC_WORD_GENIUS, EC_WORD_DASH_DASH_DASH},
        .speechLose = {EC_WORD_DEFEATED, EC_WORD_BUT, EC_WORD_RUNS, EC_WORD_LOST, EC_WORD_NONE, EC_WORD_DOESN_T},
        .monSet = gBattleFrontierTrainerMons_Toby
    },
    [FRONTIER_TRAINER_DOROTHY] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_F,
        .trainerName = __("チサ$$$$$$"),
        .speechBefore = {EC_WORD_BATTLE, EC_WORD_THAT_S, EC_WORD_SPORTS, EC_WORD_SEE, EC_WORD_ENJOY, EC_WORD_WHILE},
        .speechWin = {EC_WORD_THANK_YOU, EC_WORD_WHEN_I_WIN, EC_WORD_LIKES, EC_WORD_THAT_S, EC_WORD_THESE, EC_WORD_ANYWHERE},
        .speechLose = {EC_WORD_THANK_YOU, EC_WORD_LOST, EC_WORD_LIKES, EC_WORD_THAT_S, EC_WORD_THESE, EC_WORD_ANYWHERE},
        .monSet = gBattleFrontierTrainerMons_Dorothy
    },
    [FRONTIER_TRAINER_PIPER] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_F,
        .trainerName = __("ミチ$$$$$$"),
        .speechBefore = {EC_WORD_UH_HUH, EC_WORD_IF, EC_WORD_IF, EC_WORD_REFUSE, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_MORE, EC_WORD_BREAK, EC_WORD_MATCH, EC_WORD_SLIDE, EC_WORD_OF, EC_WORD_WITHOUT},
        .speechLose = {EC_WORD_CRY, EC_WORD_ANGRY, EC_WORD_ELLIPSIS_EXCL, EC_WORD_OI_OI_OI, EC_WORD_OI_OI_OI, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Piper
    },
    [FRONTIER_TRAINER_FINN] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = __("ソウタ$$$$$"),
        .speechBefore = {EC_WORD_WHY, EC_WORD_HIGH, EC_WORD_NEXT, EC_WORD_NEXT, EC_WORD_ELLIPSIS_EXCL, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_HIGHS, EC_WORD_YET, EC_WORD_NON_STOP, EC_WORD_OF, EC_WORD_OR, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_THEY, EC_WORD_A_LITTLE, EC_WORD_HOLIDAY, EC_WORD_LET_S, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Finn
    },
    [FRONTIER_TRAINER_SAMIR] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = __("テルアキ$$$$"),
        .speechBefore = {EC_MOVE2(DIVE), EC_WORD_KNOWS, EC_WORD_I_VE_ARRIVED, EC_POKEMON_NATIONAL(QUAGSIRE), EC_POKEMON_NATIONAL(ZUBAT), EC_WORD_SHAKY},
        .speechWin = {EC_WORD_HIYAH, EC_WORD_GOOD, EC_WORD_ARE, EC_MOVE2(DIVE), EC_WORD_FESTIVAL, EC_WORD_WERE},
        .speechLose = {EC_WORD_HE, EC_WORD_JOKING, EC_MOVE2(WATER_GUN), EC_WORD_WERE, EC_POKEMON_NATIONAL(CLEFAIRY), EC_POKEMON_NATIONAL(CLEFAIRY)},
        .monSet = gBattleFrontierTrainerMons_Samir
    },
    [FRONTIER_TRAINER_FIONA] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_F,
        .trainerName = __("サキコ$$$$$"),
        .speechBefore = {EC_WORD_SPORTS, EC_WORD_MATCH, EC_WORD_ELLIPSIS, EC_WORD_LIMBER, EC_WORD_THESE, EC_WORD_QUES},
        .speechWin = {EC_WORD_LIMBER, EC_WORD_LACKING, EC_WORD_FROM, EC_WORD_LOSE, EC_WORD_OF, EC_WORD_WITHOUT},
        .speechLose = {EC_MOVE(ENDEAVOR), EC_WORD_IS, EC_WORD_CAN_T_WIN, EC_WORD_OF, EC_WORD_WHILE, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Fiona
    },
    [FRONTIER_TRAINER_GLORIA] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_F,
        .trainerName = __("シオ$$$$$$"),
        .speechBefore = {EC_WORD_TAKE_THAT, EC_WORD_HERS, EC_WORD_SUCTION_CUPS, EC_WORD_ATTACK, EC_WORD_TIGHT, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_TICKLISH, EC_WORD_YOU, EC_WORD_ALMOST, EC_WORD_USELESS, EC_WORD_EVER, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_SUCTION_CUPS, EC_WORD_ATTACK, EC_WORD_ELLIPSIS, EC_WORD_THAT_S, EC_WORD_CONFUSED, EC_WORD_QUES},
        .monSet = gBattleFrontierTrainerMons_Gloria
    },
    [FRONTIER_TRAINER_NICO] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_M,
        .trainerName = __("トウア$$$$$"),
        .speechBefore = {EC_POKEMON(CHIMECHO), EC_POKEMON(CHIMECHO), EC_WORD_EXCL_EXCL, EC_WORD_UH_HUH, EC_WORD_HERE_I_COME, EC_WORD_DASH},
        .speechWin = {EC_WORD_OOPS, EC_WORD_FORGIVE, EC_EMPTY_WORD, EC_WORD_HEH, EC_WORD_ELLIPSIS, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_GOOD_BYE, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_POKEMON(CHIMECHO), EC_POKEMON(CHIMECHO)},
        .monSet = gBattleFrontierTrainerMons_Nico
    },
    [FRONTIER_TRAINER_JEREMY] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_M,
        .trainerName = __("ナルオ$$$$$"),
        .speechBefore = {EC_WORD_THEIR, EC_WORD_BIG, EC_WORD_DREAM, EC_WORD_POKEMON, EC_WORD_MASTER, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_OUTSIDE, EC_WORD_GO, EC_WORD_THAN, EC_WORD_POKEMON, EC_WORD_MASTER, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_ALMOST, EC_MOVE2(MINIMIZE), EC_WORD_OR, EC_WORD_MYSELF, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Jeremy
    },
    [FRONTIER_TRAINER_CAITLIN] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_F,
        .trainerName = __("サチエ$$$$$"),
        .speechBefore = {EC_WORD_GOOD, EC_POKEMON_NATIONAL(MAGNEMITE), EC_WORD_ANYWHERE, EC_WORD_UH_HUH, EC_WORD_I, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_GOOD, EC_WORD_GIRL, EC_WORD_AN, EC_WORD_STRONG, EC_WORD_CUTE, EC_WORD_I},
        .speechLose = {EC_WORD_OH_DEAR, EC_MOVE2(IRON_DEFENSE), EC_WORD_MRS, EC_WORD_FOR, EC_WORD_EVER, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Caitlin
    },
    [FRONTIER_TRAINER_REENA] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_F,
        .trainerName = __("コスズ$$$$$"),
        .speechBefore = {EC_WORD_DAILY, EC_WORD_HEALTHY, EC_EMPTY_WORD, EC_WORD_CLOUD_NINE, EC_WORD_SISTER, EC_WORD_HAVEN_T},
        .speechWin = {EC_WORD_AHAHA, EC_WORD_WHEN_I_WIN, EC_WORD_DARN, EC_WORD_SISTER, EC_WORD_MUCH, EC_WORD_NOT},
        .speechLose = {EC_WORD_AHAHA, EC_WORD_LOST, EC_WORD_DARN, EC_WORD_SISTER, EC_WORD_IMPORTANT, EC_WORD_NOT},
        .monSet = gBattleFrontierTrainerMons_Reena
    },
    [FRONTIER_TRAINER_AVERY] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = __("サダハル$$$$"),
        .speechBefore = {EC_WORD_JUST, EC_WORD_BUG, EC_WORD_POKEMON, EC_WORD_FULL, EC_MOVE(GRUDGE), EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_JUST, EC_WORD_BUG, EC_WORD_POKEMON, EC_WORD_EXCELLENT, EC_WORD_MAYBE, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_JUST, EC_WORD_BUG, EC_WORD_POKEMON, EC_WORD_EVEN_SO, EC_WORD_SURRENDER, EC_WORD_MAYBE},
        .monSet = gBattleFrontierTrainerMons_Avery
    },
    [FRONTIER_TRAINER_LIAM] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = __("トシカズ$$$$"),
        .speechBefore = {EC_WORD_FIRE, EC_WORD_FLYING, EC_WORD_MOVE, EC_WORD_ELLIPSIS, EC_WORD_BEING, EC_WORD_THOSE},
        .speechWin = {EC_WORD_OVER, EC_WORD_BUG, EC_WORD_POKEMON, EC_WORD_PRETTY, EC_WORD_STRONG, EC_WORD_OTHER},
        .speechLose = {EC_WORD_BEING, EC_WORD_AROUND, EC_WORD_OF, EC_WORD_ALSO, EC_WORD_DASH, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Liam
    },
    [FRONTIER_TRAINER_THEO] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = __("キハチ$$$$$"),
        .speechBefore = {EC_WORD_NAP, EC_WORD_INSTEAD, EC_WORD_BATH, EC_WORD_INSTEAD, EC_WORD_FISHING, EC_WORD_DON_T},
        .speechWin = {EC_WORD_ANY, EC_WORD_FISHING, EC_WORD_EXCL_EXCL, EC_WORD_WATER, EC_WORD_POKEMON, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_POKEMON_NATIONAL(EXEGGCUTE), EC_WORD_CAN, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Theo
    },
    [FRONTIER_TRAINER_BAILEY] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = __("ノンキ$$$$$"),
        .speechBefore = {EC_WORD_GO_EASY, EC_WORD_KNOWS, EC_WORD_GIVE, EC_WORD_ADULT, EC_WORD_THOSE, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_HAPPINESS, EC_MOVE(ENDURE), EC_WORD_ELLIPSIS, EC_WORD_ADULT, EC_WORD_THOSE, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_ANGER, EC_MOVE2(SWALLOW), EC_WORD_ELLIPSIS, EC_WORD_ADULT, EC_WORD_THOSE, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Bailey
    },
    [FRONTIER_TRAINER_HUGO] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = __("カンジ$$$$$"),
        .speechBefore = {EC_WORD_SORRY, EC_WORD_GIVE_ME, EC_EMPTY_WORD, EC_WORD_UNCLE, EC_WORD_TRY, EC_WORD_OUT},
        .speechWin = {EC_WORD_UNCLE, EC_WORD_EVEN_SO, EC_WORD_TRY, EC_WORD_CAN_WIN, EC_WORD_DOESN_T, EC_WORD_THERE},
        .speechLose = {EC_WORD_UNCLE, EC_WORD_TRY, EC_WORD_WAS, EC_WORD_THERE, EC_WORD_WHILE, EC_WORD_QUES},
        .monSet = gBattleFrontierTrainerMons_Hugo
    },
    [FRONTIER_TRAINER_BRYCE] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = __("ノリユキ$$$$"),
        .speechBefore = {EC_WORD_YESTERDAY, EC_WORD_UNTIL, EC_WORD_VACATION, EC_WORD_KNOWS, EC_WORD_WAS, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_WHOAH, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_WE_VE, EC_WORD_WON, EC_WORD_BELONGS_TO},
        .speechLose = {EC_WORD_ALMOST, EC_WORD_GOOD, EC_EMPTY_WORD, EC_MOVE2(REST), EC_WORD_FROM, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS},
        .monSet = gBattleFrontierTrainerMons_Bryce
    },
    [FRONTIER_TRAINER_GIDEON] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = __("スミオ$$$$$"),
        .speechBefore = {EC_WORD_BROTHER, EC_WORD_SCARY, EC_WORD_IS_IT_QUES, EC_WORD_COOL, EC_WORD_BUT, EC_WORD_HEY_QUES},
        .speechWin = {EC_WORD_ANY, EC_WORD_COOL, EC_WORD_BROTHER, EC_WORD_OFF, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_HUH_QUES, EC_WORD_THEIR, EC_WORD_FASHION, EC_WORD_GOOD, EC_WORD_AN, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Gideon
    },
    [FRONTIER_TRAINER_TRISTON] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = __("ヒサオ$$$$$"),
        .speechBefore = {EC_WORD_FIGHTS, EC_WORD_NATURAL, EC_WORD_POKEMON, EC_WORD_ONLY, EC_WORD_SEE, EC_WORD_HEY_QUES},
        .speechWin = {EC_WORD_THINGS, EC_WORD_QUES_EXCL, EC_EMPTY_WORD, EC_WORD_GWAH, EC_WORD_YAY, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_HAH, EC_WORD_UH_HUH, EC_WORD_EVER, EC_WORD_ABSOLUTELY, EC_WORD_LOSE, EC_WORD_DOESN_T},
        .monSet = gBattleFrontierTrainerMons_Triston
    },
    [FRONTIER_TRAINER_CHARLES] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = __("カズサ$$$$$"),
        .speechBefore = {EC_WORD_UPSIDE_DOWN, EC_WORD_WORD, EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL, EC_WORD_BUT, EC_WORD_HOWEVER},
        .speechWin = {EC_WORD_UPSIDE_DOWN, EC_WORD_WORD, EC_WORD_DASH_DASH_DASH, EC_WORD_QUES, EC_MOVE(RAGE), EC_WORD_WOWEE},
        .speechLose = {EC_WORD_UPSIDE_DOWN, EC_WORD_WORD, EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL, EC_WORD_WAS, EC_WORD_CURRENT},
        .monSet = gBattleFrontierTrainerMons_Charles
    },
    [FRONTIER_TRAINER_RAYMOND] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = __("トシヤ$$$$$"),
        .speechBefore = {EC_WORD_THEIR, EC_WORD_SONG, EC_WORD_LISTENS, EC_WORD_SEES, EC_WORD_OR, EC_WORD_QUES},
        .speechWin = {EC_WORD_EXCITE, EC_WORD_DASH_DASH_DASH, EC_WORD_HIGHS, EC_WORD_ME, EC_WORD_SATISFIED, EC_WORD_DASH_DASH_DASH},
        .speechLose = {EC_WORD_TERRIBLE, EC_WORD_DASH_DASH_DASH, EC_WORD_DOWNCAST, EC_WORD_DASH_DASH_DASH, EC_WORD_HIGHS, EC_WORD_DASH_DASH_DASH},
        .monSet = gBattleFrontierTrainerMons_Raymond
    },
    [FRONTIER_TRAINER_DIRK] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = __("ヨリト$$$$$"),
        .speechBefore = {EC_WORD_ALTHOUGH, EC_WORD_ALTHOUGH, EC_WORD_ALTHOUGH, EC_WORD_FLYING, EC_WORD_POKEMON, EC_WORD_NEED},
        .speechWin = {EC_WORD_FLYING, EC_WORD_POKEMON, EC_WORD_ALTHOUGH, EC_WORD_NO_MATCH, EC_WORD_WHILE, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_FLYING, EC_WORD_POKEMON, EC_WORD_MORE, EC_WORD_NEED, EC_WORD_OF, EC_WORD_IS_IT_QUES},
        .monSet = gBattleFrontierTrainerMons_Dirk
    },
    [FRONTIER_TRAINER_HAROLD] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = __("スミト$$$$$"),
        .speechBefore = {EC_WORD_EVERY, EC_WORD_POKEMON, EC_WORD_HE_S, EC_WORD_LIKES, EC_WORD_WONDER, EC_WORD_QUES},
        .speechWin = {EC_WORD_LIKES, EC_WORD_SEE, EC_WORD_CAN_T, EC_WORD_EHEHE, EC_WORD_ELLIPSIS, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_EXCESS, EC_WORD_LIKES, EC_WORD_IS, EC_WORD_NONE, EC_WORD_QUES, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Harold
    },
    [FRONTIER_TRAINER_OMAR] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = __("タカ$$$$$$"),
        .speechBefore = {EC_WORD_WORLD, EC_WORD_GOURMET, EC_MOVE2(PRESENT), EC_WORD_SLIDE, EC_WORD_FROM, EC_WORD_LOST},
        .speechWin = {EC_WORD_DONE, EC_WORD_HE, EC_WORD_ALTHOUGH, EC_WORD_ARENA_TRAP, EC_MOVE(HAIL), EC_MOVE2(PRESENT)},
        .speechLose = {EC_WORD_HE, EC_WORD_JOKING, EC_WORD_EXCESS, EC_WORD_DIDN_T, EC_WORD_ENOUGH, EC_WORD_WERE},
        .monSet = gBattleFrontierTrainerMons_Omar
    },
    [FRONTIER_TRAINER_PETER] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = __("ナンリ$$$$$"),
        .speechBefore = {EC_WORD_JOY, EC_WORD_BRAG, EC_WORD_GETS, EC_WORD_HEY_QUES, EC_WORD_DASH, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_WOW, EC_WORD_LISTENS, EC_WORD_LISTENS, EC_WORD_UNCLE, EC_WORD_STRONG, EC_WORD_WITHOUT},
        .speechLose = {EC_WORD_UH_OH, EC_WORD_DISAPPOINTED, EC_WORD_BRAG, EC_WORD_JOKING, EC_WORD_NEGATIVE, EC_WORD_HEY_QUES},
        .monSet = gBattleFrontierTrainerMons_Peter
    },
    [FRONTIER_TRAINER_DEV] = {
        .facilityClass = FACILITY_CLASS_HIKER,
        .trainerName = __("タイガ$$$$$"),
        .speechBefore = {EC_WORD_OH_KAY, EC_WORD_CURRENT, EC_WORD_FROM, EC_MOVE(ROLLOUT), EC_WORD_ARE, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_WON, EC_WORD_SHE_IS, EC_WORD_NAP, EC_WORD_THOSE_WERE, EC_POKEMON_NATIONAL(GRAVELER), EC_WORD_LOLLING},
        .speechLose = {EC_WORD_WON, EC_WORD_DAUGHTER, EC_MOVE(ROCK_THROW), EC_WORD_THOSE_WERE, EC_POKEMON_NATIONAL(GRAVELER), EC_WORD_LOLLING},
        .monSet = gBattleFrontierTrainerMons_Dev
    },
    [FRONTIER_TRAINER_COREY] = {
        .facilityClass = FACILITY_CLASS_HIKER,
        .trainerName = __("センゴ$$$$$"),
        .speechBefore = {EC_WORD_TEACHES, EC_WORD_GIVE, EC_WORD_WITHOUT, EC_WORD_INSIDE, EC_WORD_TOUGHNESS, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_OKAY, EC_WORD_TOUGHNESS, EC_WORD_LOOKS, EC_WORD_GIMME, EC_MOVE(BRICK_BREAK), EC_WORD_AWESOME},
        .speechLose = {EC_WORD_UH_OH, EC_WORD_ALMOST, EC_WORD_EXCL_EXCL, EC_MOVE2(FRUSTRATION), EC_WORD_AWAY, EC_WORD_AWAY},
        .monSet = gBattleFrontierTrainerMons_Corey
    },
    [FRONTIER_TRAINER_ANDRE] = {
        .facilityClass = FACILITY_CLASS_KINDLER,
        .trainerName = __("ショウキチ$$$"),
        .speechBefore = {EC_WORD_BESIDE, EC_WORD_HOWEVER, EC_WORD_FLAME_BODY, EC_WORD_WERE, EC_WORD_DASH_DASH_DASH, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_HOHOHO, EC_WORD_FIRE, EC_WORD_DANCE, EC_WORD_SPIRALING, EC_WORD_SHAKY, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_WHOAH, EC_MOVE2(ERUPTION), EC_WORD_IS, EC_POKEMON(LOUDRED), EC_WORD_EXCL_EXCL, EC_EMPTY_WORD},
        .monSet = gBattleFrontierTrainerMons_Andre
    },
    [FRONTIER_TRAINER_FERRIS] = {
        .facilityClass = FACILITY_CLASS_KINDLER,
        .trainerName = __("チカシ$$$$$"),
        .speechBefore = {EC_WORD_SHE, EC_WORD_NO_1, EC_WORD_STRONG, EC_WORD_UNCLE, EC_WORD_SHALLOW, EC_WORD_EXCL_EXCL},
        .speechWin = {EC_WORD_NO_1, EC_WORD_STRONG, EC_WORD_UNCLE, EC_WORD_WERE, EC_WORD_DIDN_T, EC_WORD_EVER},
        .speechLose = {EC_WORD_PLACE, EC_WORD_NO_1, EC_WORD_STRONG, EC_WORD_UNCLE, EC_WORD_WERE, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Ferris
    },
    [FRONTIER_TRAINER_ALIVIA] = {
        .facilityClass = FACILITY_CLASS_PARASOL_LADY,
        .trainerName = __("ヨシミ$$$$$"),
        .speechBefore = {EC_WORD_MISS, EC_WORD_MEET_YOU, EC_WORD_WITHOUT, EC_WORD_TWIRLING, EC_WORD_GIGGLE, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_EASY, EC_WORD_MAYBE, EC_WORD_EVER, EC_WORD_HOHOHO, EC_WORD_TWIRLING, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS},
        .speechLose = {EC_WORD_EEK, EC_WORD_ANGRY, EC_EMPTY_WORD, EC_WORD_TWIRLING, EC_WORD_SPIRALING, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Alivia
    },
    [FRONTIER_TRAINER_PAIGE] = {
        .facilityClass = FACILITY_CLASS_PARASOL_LADY,
        .trainerName = __("マイ$$$$$$"),
        .speechBefore = {EC_WORD_TOGETHER, EC_WORD_ENJOY, EC_WORD_MATCH, EC_WORD_HI, EC_WORD_BEGINNING, EC_WORD_DASH},
        .speechWin = {EC_WORD_HI, EC_WORD_THOSE_WERE, EC_WORD_UNTIL, EC_WORD_APPRECIATE, EC_WORD_THANKS, EC_WORD_EXCL_EXCL},
        .speechLose = {EC_WORD_HI, EC_WORD_BESIDE, EC_WORD_UNTIL, EC_WORD_YOU, EC_WORD_TRY, EC_WORD_EVER},
        .monSet = gBattleFrontierTrainerMons_Paige
    },
    [FRONTIER_TRAINER_ANYA] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = __("ナオミ$$$$$"),
        .speechBefore = {EC_WORD_PRETEND, EC_WORD_PRETEND, EC_WORD_FASHION, EC_WORD_JOKING, EC_WORD_DISLIKE, EC_WORD_WITHOUT},
        .speechWin = {EC_WORD_SISTER, EC_WORD_FASHION, EC_WORD_IS, EC_WORD_NONE, EC_WORD_JOKING, EC_WORD_USELESS},
        .speechLose = {EC_WORD_PRETEND, EC_WORD_PRETEND, EC_WORD_ELLIPSIS, EC_WORD_CHALLENGE, EC_WORD_SLIDE, EC_WORD_IS_IT_QUES},
        .monSet = gBattleFrontierTrainerMons_Anya
    },
    [FRONTIER_TRAINER_DAWN] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = __("ユカ$$$$$$"),
        .speechBefore = {EC_WORD_GO_EASY, EC_WORD_NATURAL, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .speechWin = {EC_MOVE(CHARM), EC_WORD_HEY_QUES, EC_WORD_EXCL_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_IF_I_WIN, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_NEXT, EC_WORD_GO, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Dawn
    },
    [FRONTIER_TRAINER_ABBY] = {
        .facilityClass = FACILITY_CLASS_AROMA_LADY,
        .trainerName = __("マリカ$$$$$"),
        .speechBefore = {EC_WORD_REFRESHING, EC_WORD_TRAINER, EC_WORD_MRS, EC_WORD_ADORE, EC_WORD_WITHOUT, EC_EMPTY_WORD},
        .speechWin = {EC_WORD_HIGHS, EC_MOVE(SWEET_SCENT), EC_WORD_FABULOUS, EC_WORD_KID, EC_WORD_KID, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_ALMOST, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_GRASS, EC_WORD_SAID, EC_WORD_EXCL_EXCL},
        .monSet = gBattleFrontierTrainerMons_Abby
    },
    [FRONTIER_TRAINER_GRETEL] = {
        .facilityClass = FACILITY_CLASS_AROMA_LADY,
        .trainerName = __("ヤスコ$$$$$"),
        .speechBefore = {EC_WORD_PREPOSTEROUS, EC_WORD_TRAINER, EC_WORD_QUES, EC_WORD_HERS, EC_WORD_CASE, EC_WORD_WITHOUT},
        .speechWin = {EC_WORD_NATURALLY, EC_WORD_NATURALLY, EC_WORD_EXCL_EXCL, EC_WORD_SMELL, EC_WORD_BYE_BYE, EC_EMPTY_WORD},
        .speechLose = {EC_WORD_INCREDIBLE, EC_WORD_BUT, EC_WORD_ACCEPT, EC_WORD_ANYWHERE, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_CONGRATS},
        .monSet = gBattleFrontierTrainerMons_Gretel
    }
};
