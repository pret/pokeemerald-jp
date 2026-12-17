#ifndef GUARD_DATA_BARD_MUSIC_CHARACTERS_H
#define GUARD_DATA_BARD_MUSIC_CHARACTERS_H

#define NUM_BARD_CHARACTERS (CHAR_BLACK_TRIANGLE + 1)

// agbcc reads the two halfwords separately in GetWordPhonemes.
static const union
{
    struct BardSoundTemplate sounds[NUM_BARD_CHARACTERS];
    s16 values[NUM_BARD_CHARACTERS * 2];
} sBardSoundsByChar = {
    .sounds = {
        [CHAR_SPACE]              = { .songId = BARD_STOP, .volume = 0x0100 },

        [CHAR_HIRAGANA_A]         = { .songId = SE_A, .volume = 0x0100 },       // あ
        [CHAR_HIRAGANA_I]         = { .songId = SE_I, .volume = 0x0100 },       // い
        [CHAR_HIRAGANA_U]         = { .songId = SE_U, .volume = 0x0100 },       // う
        [CHAR_HIRAGANA_E]         = { .songId = SE_E, .volume = 0x0100 },       // え
        [CHAR_HIRAGANA_O]         = { .songId = SE_O, .volume = 0x0100 },       // お
        [CHAR_HIRAGANA_KA]        = { .songId = SE_A, .volume = 0x0100 },       // か
        [CHAR_HIRAGANA_KI]        = { .songId = SE_I, .volume = 0x0100 },       // き
        [CHAR_HIRAGANA_KU]        = { .songId = SE_U, .volume = 0x0100 },       // く
        [CHAR_HIRAGANA_KE]        = { .songId = SE_E, .volume = 0x0100 },       // け
        [CHAR_HIRAGANA_KO]        = { .songId = SE_O, .volume = 0x0100 },       // こ
        [CHAR_HIRAGANA_SA]        = { .songId = SE_A, .volume = 0x0100 },       // さ
        [CHAR_HIRAGANA_SHI]       = { .songId = SE_I, .volume = 0x0100 },       // し
        [CHAR_HIRAGANA_SU]        = { .songId = SE_U, .volume = 0x0100 },       // す
        [CHAR_HIRAGANA_SE]        = { .songId = SE_E, .volume = 0x0100 },       // せ
        [CHAR_HIRAGANA_SO]        = { .songId = SE_O, .volume = 0x0100 },       // そ
        [CHAR_HIRAGANA_TA]        = { .songId = SE_A, .volume = 0x0100 },       // た
        [CHAR_HIRAGANA_CHI]       = { .songId = SE_I, .volume = 0x0100 },       // ち
        [CHAR_HIRAGANA_TSU]       = { .songId = SE_U, .volume = 0x0100 },       // つ
        [CHAR_HIRAGANA_TE]        = { .songId = SE_E, .volume = 0x0100 },       // て
        [CHAR_HIRAGANA_TO]        = { .songId = SE_O, .volume = 0x0100 },       // と
        [CHAR_HIRAGANA_NA]        = { .songId = SE_A, .volume = 0x0100 },       // な
        [CHAR_HIRAGANA_NI]        = { .songId = SE_I, .volume = 0x0100 },       // に
        [CHAR_HIRAGANA_NU]        = { .songId = SE_U, .volume = 0x0100 },       // ぬ
        [CHAR_HIRAGANA_NE]        = { .songId = SE_E, .volume = 0x0100 },       // ね
        [CHAR_HIRAGANA_NO]        = { .songId = SE_O, .volume = 0x0100 },       // の
        [CHAR_HIRAGANA_HA]        = { .songId = SE_A, .volume = 0x0100 },       // は
        [CHAR_HIRAGANA_HI]        = { .songId = SE_I, .volume = 0x0100 },       // ひ
        [CHAR_HIRAGANA_FU]        = { .songId = SE_U, .volume = 0x0100 },       // ふ
        [CHAR_HIRAGANA_HE]        = { .songId = SE_E, .volume = 0x0100 },       // へ
        [CHAR_HIRAGANA_HO]        = { .songId = SE_O, .volume = 0x0100 },       // ほ
        [CHAR_HIRAGANA_MA]        = { .songId = SE_A, .volume = 0x0100 },       // ま
        [CHAR_HIRAGANA_MI]        = { .songId = SE_I, .volume = 0x0100 },       // み
        [CHAR_HIRAGANA_MU]        = { .songId = SE_U, .volume = 0x0100 },       // む
        [CHAR_HIRAGANA_ME]        = { .songId = SE_E, .volume = 0x0100 },       // め
        [CHAR_HIRAGANA_MO]        = { .songId = SE_O, .volume = 0x0100 },       // も
        [CHAR_HIRAGANA_YA]        = { .songId = SE_A, .volume = 0x0100 },       // や
        [CHAR_HIRAGANA_YU]        = { .songId = SE_U, .volume = 0x0100 },       // ゆ
        [CHAR_HIRAGANA_YO]        = { .songId = SE_O, .volume = 0x0100 },       // よ
        [CHAR_HIRAGANA_RA]        = { .songId = SE_A, .volume = 0x0100 },       // ら
        [CHAR_HIRAGANA_RI]        = { .songId = SE_I, .volume = 0x0100 },       // り
        [CHAR_HIRAGANA_RU]        = { .songId = SE_U, .volume = 0x0100 },       // る
        [CHAR_HIRAGANA_RE]        = { .songId = SE_E, .volume = 0x0100 },       // れ
        [CHAR_HIRAGANA_RO]        = { .songId = SE_O, .volume = 0x0100 },       // ろ
        [CHAR_HIRAGANA_WA]        = { .songId = SE_A, .volume = 0x0100 },       // わ
        [CHAR_HIRAGANA_WO]        = { .songId = SE_O, .volume = 0x0100 },       // を
        [CHAR_HIRAGANA_N]         = { .songId = SE_N, .volume = 0x0100 },       // ん
        [CHAR_HIRAGANA_SMALL_A]   = { .songId = SE_A, .volume = 0x00C0 },       // ぁ
        [CHAR_HIRAGANA_SMALL_I]   = { .songId = SE_I, .volume = 0x00C0 },       // ぃ
        [CHAR_HIRAGANA_SMALL_U]   = { .songId = SE_U, .volume = 0x00C0 },       // ぅ
        [CHAR_HIRAGANA_SMALL_E]   = { .songId = SE_E, .volume = 0x00C0 },       // ぇ
        [CHAR_HIRAGANA_SMALL_O]   = { .songId = SE_O, .volume = 0x00C0 },       // ぉ
        [CHAR_HIRAGANA_SMALL_YA]  = { .songId = SE_A, .volume = 0x00C0 },       // ゃ
        [CHAR_HIRAGANA_SMALL_YU]  = { .songId = SE_U, .volume = 0x00C0 },       // ゅ
        [CHAR_HIRAGANA_SMALL_YO]  = { .songId = SE_O, .volume = 0x00C0 },       // ょ
        [CHAR_HIRAGANA_GA]        = { .songId = SE_A, .volume = 0x0100 },       // が
        [CHAR_HIRAGANA_GI]        = { .songId = SE_I, .volume = 0x0100 },       // ぎ
        [CHAR_HIRAGANA_GU]        = { .songId = SE_U, .volume = 0x0100 },       // ぐ
        [CHAR_HIRAGANA_GE]        = { .songId = SE_E, .volume = 0x0100 },       // げ
        [CHAR_HIRAGANA_GO]        = { .songId = SE_O, .volume = 0x0100 },       // ご
        [CHAR_HIRAGANA_ZA]        = { .songId = SE_A, .volume = 0x0100 },       // ざ
        [CHAR_HIRAGANA_JI]        = { .songId = SE_I, .volume = 0x0100 },       // じ
        [CHAR_HIRAGANA_ZU]        = { .songId = SE_U, .volume = 0x0100 },       // ず
        [CHAR_HIRAGANA_ZE]        = { .songId = SE_E, .volume = 0x0100 },       // ぜ
        [CHAR_HIRAGANA_ZO]        = { .songId = SE_O, .volume = 0x0100 },       // ぞ
        [CHAR_HIRAGANA_DA]        = { .songId = SE_A, .volume = 0x0100 },       // だ
        [CHAR_HIRAGANA_DI]        = { .songId = SE_I, .volume = 0x0100 },       // ぢ
        [CHAR_HIRAGANA_DU]        = { .songId = SE_U, .volume = 0x0100 },       // づ
        [CHAR_HIRAGANA_DE]        = { .songId = SE_E, .volume = 0x0100 },       // で
        [CHAR_HIRAGANA_DO]        = { .songId = SE_O, .volume = 0x0100 },       // ど
        [CHAR_HIRAGANA_BA]        = { .songId = SE_A, .volume = 0x0100 },       // ば
        [CHAR_HIRAGANA_BI]        = { .songId = SE_I, .volume = 0x0100 },       // び
        [CHAR_HIRAGANA_BU]        = { .songId = SE_U, .volume = 0x0100 },       // ぶ
        [CHAR_HIRAGANA_BE]        = { .songId = SE_E, .volume = 0x0100 },       // べ
        [CHAR_HIRAGANA_BO]        = { .songId = SE_O, .volume = 0x0100 },       // ぼ
        [CHAR_HIRAGANA_PA]        = { .songId = SE_A, .volume = 0x0100 },       // ぱ
        [CHAR_HIRAGANA_PI]        = { .songId = SE_I, .volume = 0x0100 },       // ぴ
        [CHAR_HIRAGANA_PU]        = { .songId = SE_U, .volume = 0x0100 },       // ぷ
        [CHAR_HIRAGANA_PE]        = { .songId = SE_E, .volume = 0x0100 },       // ぺ
        [CHAR_HIRAGANA_PO]        = { .songId = SE_O, .volume = 0x0100 },       // ぽ
        [CHAR_HIRAGANA_SMALL_TSU] = { .songId = BARD_STOP, .volume = 0x0100 },  // っ

        [CHAR_KATAKANA_A]         = { .songId = SE_A, .volume = 0x0100 },       // ア
        [CHAR_KATAKANA_I]         = { .songId = SE_I, .volume = 0x0100 },       // イ
        [CHAR_KATAKANA_U]         = { .songId = SE_U, .volume = 0x0100 },       // ウ
        [CHAR_KATAKANA_E]         = { .songId = SE_E, .volume = 0x0100 },       // エ
        [CHAR_KATAKANA_O]         = { .songId = SE_O, .volume = 0x0100 },       // オ
        [CHAR_KATAKANA_KA]        = { .songId = SE_A, .volume = 0x0100 },       // カ
        [CHAR_KATAKANA_KI]        = { .songId = SE_I, .volume = 0x0100 },       // キ
        [CHAR_KATAKANA_KU]        = { .songId = SE_U, .volume = 0x0100 },       // ク
        [CHAR_KATAKANA_KE]        = { .songId = SE_E, .volume = 0x0100 },       // ケ
        [CHAR_KATAKANA_KO]        = { .songId = SE_O, .volume = 0x0100 },       // コ
        [CHAR_KATAKANA_SA]        = { .songId = SE_A, .volume = 0x0100 },       // サ
        [CHAR_KATAKANA_SHI]       = { .songId = SE_I, .volume = 0x0100 },       // シ
        [CHAR_KATAKANA_SU]        = { .songId = SE_U, .volume = 0x0100 },       // ス
        [CHAR_KATAKANA_SE]        = { .songId = SE_E, .volume = 0x0100 },       // セ
        [CHAR_KATAKANA_SO]        = { .songId = SE_O, .volume = 0x0100 },       // ソ
        [CHAR_KATAKANA_TA]        = { .songId = SE_A, .volume = 0x0100 },       // タ
        [CHAR_KATAKANA_CHI]       = { .songId = SE_I, .volume = 0x0100 },       // チ
        [CHAR_KATAKANA_TSU]       = { .songId = SE_U, .volume = 0x0100 },       // ツ
        [CHAR_KATAKANA_TE]        = { .songId = SE_E, .volume = 0x0100 },       // テ
        [CHAR_KATAKANA_TO]        = { .songId = SE_O, .volume = 0x0100 },       // ト
        [CHAR_KATAKANA_NA]        = { .songId = SE_A, .volume = 0x0100 },       // ナ
        [CHAR_KATAKANA_NI]        = { .songId = SE_I, .volume = 0x0100 },       // ニ
        [CHAR_KATAKANA_NU]        = { .songId = SE_U, .volume = 0x0100 },       // ヌ
        [CHAR_KATAKANA_NE]        = { .songId = SE_E, .volume = 0x0100 },       // ネ
        [CHAR_KATAKANA_NO]        = { .songId = SE_O, .volume = 0x0100 },       // ノ
        [CHAR_KATAKANA_HA]        = { .songId = SE_A, .volume = 0x0100 },       // ハ
        [CHAR_KATAKANA_HI]        = { .songId = SE_I, .volume = 0x0100 },       // ヒ
        [CHAR_KATAKANA_FU]        = { .songId = SE_U, .volume = 0x0100 },       // フ
        [CHAR_KATAKANA_HE]        = { .songId = SE_E, .volume = 0x0100 },       // ヘ
        [CHAR_KATAKANA_HO]        = { .songId = SE_O, .volume = 0x0100 },       // ホ
        [CHAR_KATAKANA_MA]        = { .songId = SE_A, .volume = 0x0100 },       // マ
        [CHAR_KATAKANA_MI]        = { .songId = SE_I, .volume = 0x0100 },       // ミ
        [CHAR_KATAKANA_MU]        = { .songId = SE_U, .volume = 0x0100 },       // ム
        [CHAR_KATAKANA_ME]        = { .songId = SE_E, .volume = 0x0100 },       // メ
        [CHAR_KATAKANA_MO]        = { .songId = SE_O, .volume = 0x0100 },       // モ
        [CHAR_KATAKANA_YA]        = { .songId = SE_A, .volume = 0x0100 },       // ヤ
        [CHAR_KATAKANA_YU]        = { .songId = SE_U, .volume = 0x0100 },       // ユ
        [CHAR_KATAKANA_YO]        = { .songId = SE_O, .volume = 0x0100 },       // ヨ
        [CHAR_KATAKANA_RA]        = { .songId = SE_A, .volume = 0x0100 },       // ラ
        [CHAR_KATAKANA_RI]        = { .songId = SE_I, .volume = 0x0100 },       // リ
        [CHAR_KATAKANA_RU]        = { .songId = SE_U, .volume = 0x0100 },       // ル
        [CHAR_KATAKANA_RE]        = { .songId = SE_E, .volume = 0x0100 },       // レ
        [CHAR_KATAKANA_RO]        = { .songId = SE_O, .volume = 0x0100 },       // ロ
        [CHAR_KATAKANA_WA]        = { .songId = SE_A, .volume = 0x0100 },       // ワ
        [CHAR_KATAKANA_WO]        = { .songId = SE_O, .volume = 0x0100 },       // ヲ
        [CHAR_KATAKANA_N]         = { .songId = SE_N, .volume = 0x0100 },       // ン
        [CHAR_KATAKANA_SMALL_A]   = { .songId = SE_A, .volume = 0x00C0 },       // ァ
        [CHAR_KATAKANA_SMALL_I]   = { .songId = SE_I, .volume = 0x00C0 },       // ィ
        [CHAR_KATAKANA_SMALL_U]   = { .songId = SE_U, .volume = 0x00C0 },       // ゥ
        [CHAR_KATAKANA_SMALL_E]   = { .songId = SE_E, .volume = 0x00C0 },       // ェ
        [CHAR_KATAKANA_SMALL_O]   = { .songId = SE_O, .volume = 0x00C0 },       // ォ
        [CHAR_KATAKANA_SMALL_YA]  = { .songId = SE_A, .volume = 0x00C0 },       // ャ
        [CHAR_KATAKANA_SMALL_YU]  = { .songId = SE_U, .volume = 0x00C0 },       // ュ
        [CHAR_KATAKANA_SMALL_YO]  = { .songId = SE_O, .volume = 0x00C0 },       // ョ
        [CHAR_KATAKANA_GA]        = { .songId = SE_A, .volume = 0x0100 },       // ガ
        [CHAR_KATAKANA_GI]        = { .songId = SE_I, .volume = 0x0100 },       // ギ
        [CHAR_KATAKANA_GU]        = { .songId = SE_U, .volume = 0x0100 },       // グ
        [CHAR_KATAKANA_GE]        = { .songId = SE_E, .volume = 0x0100 },       // ゲ
        [CHAR_KATAKANA_GO]        = { .songId = SE_O, .volume = 0x0100 },       // ゴ
        [CHAR_KATAKANA_ZA]        = { .songId = SE_A, .volume = 0x0100 },       // ザ
        [CHAR_KATAKANA_JI]        = { .songId = SE_I, .volume = 0x0100 },       // ジ
        [CHAR_KATAKANA_ZU]        = { .songId = SE_U, .volume = 0x0100 },       // ズ
        [CHAR_KATAKANA_ZE]        = { .songId = SE_E, .volume = 0x0100 },       // ゼ
        [CHAR_KATAKANA_ZO]        = { .songId = SE_O, .volume = 0x0100 },       // ゾ
        [CHAR_KATAKANA_DA]        = { .songId = SE_A, .volume = 0x0100 },       // ダ
        [CHAR_KATAKANA_DI]        = { .songId = SE_I, .volume = 0x0100 },       // ヂ
        [CHAR_KATAKANA_DU]        = { .songId = SE_U, .volume = 0x0100 },       // ヅ
        [CHAR_KATAKANA_DE]        = { .songId = SE_E, .volume = 0x0100 },       // デ
        [CHAR_KATAKANA_DO]        = { .songId = SE_O, .volume = 0x0100 },       // ド
        [CHAR_KATAKANA_BA]        = { .songId = SE_A, .volume = 0x0100 },       // バ
        [CHAR_KATAKANA_BI]        = { .songId = SE_I, .volume = 0x0100 },       // ビ
        [CHAR_KATAKANA_BU]        = { .songId = SE_U, .volume = 0x0100 },       // ブ
        [CHAR_KATAKANA_BE]        = { .songId = SE_E, .volume = 0x0100 },       // ベ
        [CHAR_KATAKANA_BO]        = { .songId = SE_O, .volume = 0x0100 },       // ボ
        [CHAR_KATAKANA_PA]        = { .songId = SE_A, .volume = 0x0100 },       // パ
        [CHAR_KATAKANA_PI]        = { .songId = SE_I, .volume = 0x0100 },       // ピ
        [CHAR_KATAKANA_PU]        = { .songId = SE_U, .volume = 0x0100 },       // プ
        [CHAR_KATAKANA_PE]        = { .songId = SE_E, .volume = 0x0100 },       // ペ
        [CHAR_KATAKANA_PO]        = { .songId = SE_O, .volume = 0x0100 },       // ポ
        [CHAR_KATAKANA_SMALL_TSU] = { .songId = BARD_STOP, .volume = 0x0100 },  // ッ

        [CHAR_0]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_1]                  = { .songId = SE_I, .volume = 0x0100 },
        [CHAR_2]                  = { .songId = SE_I, .volume = 0x0100 },
        [CHAR_3]                  = { .songId = SE_A, .volume = 0x0100 },
        [CHAR_4]                  = { .songId = SE_I, .volume = 0x0100 },
        [CHAR_5]                  = { .songId = SE_O, .volume = 0x0100 },
        [CHAR_6]                  = { .songId = SE_O, .volume = 0x0100 },
        [CHAR_7]                  = { .songId = SE_A, .volume = 0x0100 },
        [CHAR_8]                  = { .songId = SE_A, .volume = 0x0100 },
        [CHAR_9]                  = { .songId = SE_U, .volume = 0x0100 },
        [CHAR_EXCL_MARK]          = { .songId = BARD_STOP, .volume = 0x0100 },
        [CHAR_QUESTION_MARK]      = { .songId = BARD_STOP, .volume = 0x0100 },
        [CHAR_PERIOD]             = { .songId = BARD_STOP, .volume = 0x0100 },
        [CHAR_HYPHEN]             = { .songId = BARD_HOLD, .volume = 0x0100 },  // ー
        [CHAR_BULLET]             = { .songId = BARD_STOP, .volume = 0x0100 },
        [CHAR_ELLIPSIS]           = { .songId = BARD_REST, .volume = 0x0100 },
        [CHAR_DBL_QUOTE_LEFT]     = { .songId = BARD_STOP, .volume = 0x0100 },
        [CHAR_DBL_QUOTE_RIGHT]    = { .songId = BARD_STOP, .volume = 0x0100 },
        [CHAR_SGL_QUOTE_LEFT]     = { .songId = BARD_STOP, .volume = 0x0100 },
        [CHAR_SGL_QUOTE_RIGHT]    = { .songId = BARD_STOP, .volume = 0x0100 },
        [CHAR_MALE]               = { .songId = BARD_STOP, .volume = 0x0100 },
        [CHAR_FEMALE]             = { .songId = BARD_STOP, .volume = 0x0100 },
        [CHAR_CURRENCY]           = { .songId = SE_A, .volume = 0x0100 },
        [CHAR_COMMA]              = { .songId = BARD_STOP, .volume = 0x0100 },
        [CHAR_MULT_SIGN]          = { .songId = BARD_STOP, .volume = 0x0100 },
        [CHAR_SLASH]              = { .songId = BARD_STOP, .volume = 0x0100 },

        [CHAR_A]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_B]                  = { .songId = SE_I, .volume = 0x0100 },
        [CHAR_C]                  = { .songId = SE_I, .volume = 0x0100 },
        [CHAR_D]                  = { .songId = SE_I, .volume = 0x0100 },
        [CHAR_E]                  = { .songId = SE_I, .volume = 0x0100 },
        [CHAR_F]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_G]                  = { .songId = SE_I, .volume = 0x0100 },
        [CHAR_H]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_I]                  = { .songId = SE_A, .volume = 0x0100 },
        [CHAR_J]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_K]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_L]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_M]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_N]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_O]                  = { .songId = SE_O, .volume = 0x0100 },
        [CHAR_P]                  = { .songId = SE_I, .volume = 0x0100 },
        [CHAR_Q]                  = { .songId = SE_U, .volume = 0x0100 },
        [CHAR_R]                  = { .songId = SE_A, .volume = 0x0100 },
        [CHAR_S]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_T]                  = { .songId = SE_I, .volume = 0x0100 },
        [CHAR_U]                  = { .songId = SE_U, .volume = 0x0100 },
        [CHAR_V]                  = { .songId = SE_U, .volume = 0x0100 },
        [CHAR_W]                  = { .songId = SE_A, .volume = 0x0100 },
        [CHAR_X]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_Y]                  = { .songId = SE_A, .volume = 0x0100 },
        [CHAR_Z]                  = { .songId = SE_E, .volume = 0x0100 },

        [CHAR_a]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_b]                  = { .songId = SE_I, .volume = 0x0100 },
        [CHAR_c]                  = { .songId = SE_I, .volume = 0x0100 },
        [CHAR_d]                  = { .songId = SE_I, .volume = 0x0100 },
        [CHAR_e]                  = { .songId = SE_I, .volume = 0x0100 },
        [CHAR_f]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_g]                  = { .songId = SE_I, .volume = 0x0100 },
        [CHAR_h]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_i]                  = { .songId = SE_A, .volume = 0x0100 },
        [CHAR_j]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_k]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_l]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_m]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_n]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_o]                  = { .songId = SE_O, .volume = 0x0100 },
        [CHAR_p]                  = { .songId = SE_I, .volume = 0x0100 },
        [CHAR_q]                  = { .songId = SE_U, .volume = 0x0100 },
        [CHAR_r]                  = { .songId = SE_A, .volume = 0x0100 },
        [CHAR_s]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_t]                  = { .songId = SE_I, .volume = 0x0100 },
        [CHAR_u]                  = { .songId = SE_U, .volume = 0x0100 },
        [CHAR_v]                  = { .songId = SE_U, .volume = 0x0100 },
        [CHAR_w]                  = { .songId = SE_A, .volume = 0x0100 },
        [CHAR_x]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_y]                  = { .songId = SE_A, .volume = 0x0100 },
        [CHAR_z]                  = { .songId = SE_E, .volume = 0x0100 },
        [CHAR_BLACK_TRIANGLE]     = { .songId = BARD_STOP, .volume = 0x0100 },
    },
};

#endif // GUARD_DATA_BARD_MUSIC_CHARACTERS_H
