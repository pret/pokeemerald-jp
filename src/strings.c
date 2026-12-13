#include "global.h"
#include "strings.h"
#include "battle_pyramid_bag.h"
#include "item_menu.h"
#include "constants/songs.h"

const u8 gText_ExpandedPlaceholder_Empty[] __attribute__((aligned(1), used)) = _("");
const u8 gText_ExpandedPlaceholder_Kun[] __attribute__((aligned(1), used)) = _("くん");
const u8 gText_ExpandedPlaceholder_Chan[] __attribute__((aligned(1), used)) = _("ちゃん");
const u8 gText_ExpandedPlaceholder_Sapphire[] __attribute__((aligned(1), used)) = _("サファイア");
const u8 gText_ExpandedPlaceholder_Ruby[] __attribute__((aligned(1), used)) = _("ルビー");
const u8 gText_ExpandedPlaceholder_Emerald[] __attribute__((aligned(1), used)) = _("エメラルド");
const u8 gText_ExpandedPlaceholder_Aqua[] __attribute__((aligned(1), used)) = _("アクア");
const u8 gText_ExpandedPlaceholder_Magma[] __attribute__((aligned(1), used)) = _("マグマ");
const u8 gText_ExpandedPlaceholder_Archie[] __attribute__((aligned(1), used)) = _("アオギリ");
const u8 gText_ExpandedPlaceholder_Maxie[] __attribute__((aligned(1), used)) = _("マツブサ");
const u8 gText_ExpandedPlaceholder_Kyogre[] __attribute__((aligned(1), used)) = _("カイオーガ");
const u8 gText_ExpandedPlaceholder_Groudon[] __attribute__((aligned(1), used)) = _("グラードン");
const u8 gText_ExpandedPlaceholder_Brendan[] __attribute__((aligned(1), used)) = _("ユウキ");
const u8 gText_ExpandedPlaceholder_May[] __attribute__((aligned(1), used)) = _("ハルカ");

const u8 gText_EggNickname[] __attribute__((aligned(1), used)) = _("タマゴ");
const u8 gText_Pokemon[] __attribute__((aligned(1), used)) = _("ポケモン");
const u8 gText_ProfBirchMatchCallName[] __attribute__((aligned(1), used)) = _("オダマキ");

// Font 0 renders the JP character-transform hint as ゛゜大小.

const u8 gText_MainMenuNewGame[] = _("さいしょから　はじめる");
const u8 gText_MainMenuContinue[] = _("つづきから　はじめる");
const u8 gText_MainMenuOption[] = _("せっていを　かえる");
const u8 gText_MainMenuMysteryGift[] = _("ふしぎな　おくりもの");
const u8 gText_MainMenuMysteryGift2[] = _("ふしぎな　もらいもの");
const u8 gText_MainMenuMysteryEvents[] = _("ふしぎな　できごと");
const u8 gText_WirelessNotConnected[] = _(
    "ワイヤレスアダプタ　が\n"
    "つながっていません");
const u8 gText_MysteryGiftCantUse[] = _(
    "ワイヤレスアダプタ　を　さしたまま\n"
    "ふしぎなもらいもの　は　できません");
const u8 gText_MysteryEventsCantUse[] = _(
    "ワイヤレスアダプタ　を　さしたまま\n"
    "ふしぎなできごと　は　できません");
const u8 gText_UpdatingSaveExternalData[] = _(
    "がいぶデータにより　レポートを　こうしんします\n"
    "しばらく　おまちください"); // Unused
const u8 gText_SaveFileUpdated[] = _("レポートが　こうしんされました！"); // Unused

const u8 gText_SaveFileCorrupted[] = _(
    "レポートが　せいかくに　かかれていないので\n"
    "そのまえのレポートを　よみます！");
const u8 gText_SaveFileErased[] = _("レポートの　ないようが　きえてしまった！");
const u8 gJPText_No1MSubCircuit[] = _("1Mサブきばんが　ささっていません！");
const u8 gText_BatteryRunDry[] = _(
    "でんちぎれの　ために\n"
    "とけいが　うごかなくなりました\p"
    "とけいに　かんけいする　できごとは　おきませんが\n"
    "ゲームを　つづけて　あそぶことは　できます");
const u8 gText_Player[] = _("しゅじんこう"); // Unused
const u8 gText_Pokedex[] = _("ポケモンずかん"); // Unused
const u8 gText_Time[] = _("プレイじかん");
const u8 gText_Badges[] = _("もっているバッジ"); // Unused
const u8 gText_AButton[] = _("エーボタン"); // Unused
const u8 gText_BButton[] = _("ビーボタン"); // Unused
const u8 gText_RButton[] = _("アールボタン"); // Unused
const u8 gText_LButton[] = _("エルボタン"); // Unused
const u8 gText_Start[] = _("スタートボタン"); // Unused
const u8 gText_Select[] = _("セレクトボタン"); // Unused
const u8 gText_ControlPad[] = _("じゅうじボタン"); // Unused
const u8 gText_LButtonRButton[] = _("Lボタン　Rボタン"); // Unused
const u8 gText_Controls[] ALIGNED(4) = _("そうさ　せつめい"); // Unused
const u8 gText_PickOk[] ALIGNED(4) = _("{DPAD_UPDOWN}えらぶ　{A_BUTTON}けってい"); // Unused
const u8 gText_Next[] ALIGNED(4) = _("{A_BUTTON}つぎ"); // Unused
const u8 gText_NextBack[] ALIGNED(4) = _("{A_BUTTON}つぎ　{B_BUTTON}もどる"); // Unused
const u8 gText_PickNextCancel[] ALIGNED(4) = _("{DPAD_UPDOWN}えらぶ　{A_BUTTON}つぎ　{B_BUTTON}おわる");
const u8 gText_PickCancel[] ALIGNED(4) = _("{DPAD_UPDOWN}えらぶ　{A_BUTTON}{B_BUTTON}おわる");
const u8 gText_AButtonExit[] ALIGNED(4) = _("{A_BUTTON}おわる");
const u8 gText_BirchBoy[] = _("おとこ");
const u8 gText_BirchGirl[] = _("おんな");
const u8 gText_DefaultName_Itsuo[] = __("イツオ$$$");
const u8 gText_DefaultName_Gyoku[] = __("ギョク$$$");
const u8 gText_DefaultName_Kei[] = __("ケイ$$$$");
const u8 gText_DefaultName_Shuusaku[] = _("シュウサク");
const u8 gText_DefaultName_Seigo[] = __("セイゴ$$$");
const u8 gText_DefaultName_Daisaku[] = __("ダイサク$$");
const u8 gText_DefaultName_Takahito[] = __("タカヒト$$");
const u8 gText_DefaultName_Tatsuya[] = __("タツヤ$$$");
const u8 gText_DefaultName_Daniel[] = __("ダニエル$$");
const u8 gText_DefaultName_Teruki[] = __("テルキ$$$");
const u8 gText_DefaultName_Tom[] = __("トム$$$$");
const u8 gText_DefaultName_Tomoya[] = __("トモヤ$$$");
const u8 gText_DefaultName_Hitoshi[] = __("ヒトシ$$$");
const u8 gText_DefaultName_Hiroaki[] = __("ヒロアキ$$");
const u8 gText_DefaultName_Yukihiko[] = __("ユキヒコ$$");
const u8 gText_DefaultName_Raldo[] = __("ラルド$$$");
const u8 gText_DefaultName_Rikuya[] = __("リクヤ$$$");
const u8 gText_DefaultName_Richard[] = _("リチャード");
const u8 gText_DefaultName_Ryuu[] = __("リュウ$$$");
const u8 gText_DefaultName_Ryouta[] = __("リョウタ$$");
const u8 gText_DefaultName_Aiko[] = __("アイコ$$$");
const u8 gText_DefaultName_Ayana[] = __("アヤナ$$$");
const u8 gText_DefaultName_Ann[] = __("アン$$$$");
const u8 gText_DefaultName_Emii[] = _("エミィ");
const u8 gText_DefaultName_Kaori[] = __("カオリ$$$");
const u8 gText_DefaultName_Karen[] = __("カレン$$$");
const u8 gText_DefaultName_Kyouko[] = __("キョウコ$$");
const u8 gText_DefaultName_Sae[] = __("サエ$$$$");
const u8 gText_DefaultName_Sui[] = __("スイ$$$$");
const u8 gText_DefaultName_Juri[] = __("ジュリ$$$");
const u8 gText_DefaultName_Chiemi[] = __("チエミ$$$");
const u8 gText_DefaultName_Chiyoko[] = __("チヨコ$$$");
const u8 gText_DefaultName_Teruko[] = __("テルコ$$$");
const u8 gText_DefaultName_Nanae[] = __("ナナエ$$$");
const u8 gText_DefaultName_Hina[] = __("ヒナ$$$$");
const u8 gText_DefaultName_Makiko[] = __("マキコ$$$");
const u8 gText_DefaultName_Misako[] = __("ミサコ$$$");
const u8 gText_DefaultName_Mutsumi[] = __("ムツミ$$$");
const u8 gText_DefaultName_Monica[] = __("モニカ$$$");
const u8 gText_DefaultName_Yuume[] = __("ユウメ$$$");

const u8 gText_ThisIsAPokemon[] = _(
    "ポケットモンスター\n"
    "⋯⋯すなわち　ポケモン{PAUSE 96}\p");

const u8 gText_5MarksPokemon[] = _("？？？？？ポケモン");

const u8 gText_UnkHeight[] = _("？？？,？m");

const u8 gText_UnkWeight[] = _("？？？,？kg");

const u8 gText_EmptyPkmnCategory[] = _("　　　　　ポケモン");

const u8 gText_EmptyHeight[] = _("　　　,　m");

const u8 gText_EmptyWeight[] = _("　　　,　kg");

const u8 gText_EmptyPokedexInfo1[] = _("の");

const u8 gText_CryOf[] = _("なきごえ");

const u8 gText_EmptyPokedexInfo2[] = _("と");

const u8 gText_SizeComparedTo[] = _("の　おおきさくらべ");

const u8 gText_PokedexRegistration[] = _("ポケモンずかんの　とうろく　かんりょう！");

const u8 gText_SearchingPleaseWait[] = _("けんさくを　しています⋯⋯");

const u8 gText_SearchCompleted[] = _("けんさくが　しゅうりょう　しました！");

const u8 gText_NoMatchingPkmnWereFound[] = _("がいとう　する　ポケモンは　いませんでした⋯⋯");

const u8 gText_SearchForPkmnBasedOnParameters[] = _(
    "じょうけんを　していして\n"
    "ポケモンの　けんさくを　します");

const u8 gText_SwitchPokedexListings[] = _("ずかんリストの　ならびを　きりかえます");

const u8 gText_ReturnToPokedex[] = _("ずかんに　もどります");

const u8 gText_SelectPokedexMode[] = _("ずかんモードを　してい　します");

const u8 gText_SelectPokedexListingMode[] = _("ずかんの　ならびを　してい　します");

const u8 gText_ListByFirstLetter[] = _(
    "なまえの　さいしょの　もじを　してい　します\n"
    "　/みつけたポケモンのみ");

const u8 gText_ListByBodyColor[] = _(
    "からだの　いろを　してい　します\n"
    "　/みつけたポケモンのみ");

const u8 gText_ListByType[] = _(
    "タイプを　してい　します\n"
    "　/つかまえたポケモンのみ");

const u8 gText_ExecuteSearchSwitch[] = _("けんさく/きりかえを　じっこうします");

const u8 gText_DexHoennTitle[] = _("ホウエン　ずかん");

const u8 gText_DexNatTitle[] = _("ぜんこく　ずかん");

const u8 gText_DexSortNumericalTitle[] = _("ばんごう　じゅん");

const u8 gText_DexSortAtoZTitle[] = _("ごじゅうおん　じゅん");

const u8 gText_DexSortHeaviestTitle[] = _("おもい　じゅん");

const u8 gText_DexSortLightestTitle[] = _("かるい　じゅん");

const u8 gText_DexSortTallestTitle[] = _("たかい　じゅん");

const u8 gText_DexSortSmallestTitle[] = _("ひくい　じゅん");

const u8 gText_DexSearchAlphaABC[] = _("あいうえお");

const u8 gText_DexSearchAlphaDEF[] = _("かきくけこ");

const u8 gText_DexSearchAlphaGHI[] = _("さしすせそ");

const u8 gText_DexSearchAlphaJKL[] = _("たちつてと");

const u8 gText_DexSearchAlphaMNO[] = _("なにぬねの");

const u8 gText_DexSearchAlphaPQR[] = _("はひふへほ");

const u8 gText_DexSearchAlphaSTU[] = _("まみむめも");

const u8 gText_DexSearchAlphaVWX[] = _("らりるれろ");

const u8 gText_DexSearchAlphaYZ[] = _("やゆよわをん");

const u8 gText_DexSearchColorRed[] = _("あか");

const u8 gText_DexSearchColorBlue[] = _("あお");

const u8 gText_DexSearchColorYellow[] = _("きいろ");

const u8 gText_DexSearchColorGreen[] = _("みどり");

const u8 gText_DexSearchColorBlack[] = _("くろ");

const u8 gText_DexSearchColorBrown[] = _("ちゃいろ");

const u8 gText_DexSearchColorPurple[] = _("むらさき");

const u8 gText_DexSearchColorGray[] = _("はいいろ");

const u8 gText_DexSearchColorWhite[] = _("しろ");

const u8 gText_DexSearchColorPink[] = _("ピンク");

const u8 gText_DexHoennDescription[] = _("ホウエンちほう　ばん　ポケモンずかん");

const u8 gText_DexNatDescription[] = _("ぜんこく　ばん　ポケモンずかん");

const u8 gText_DexSortNumericalDescription[] = _(
    "ポケモンを\n"
    "ばんごうじゅんで　ひょうじ　します");

const u8 gText_DexSortAtoZDescription[] = _(
    "みつけたポケモンの　なまえを\n"
    "ごじゅうおんじゅんで　ひょうじ　します");

const u8 gText_DexSortHeaviestDescription[] = _(
    "つかまえたポケモンを\n"
    "おもい　じゅんばんで　ひょうじ　します");

const u8 gText_DexSortLightestDescription[] = _(
    "つかまえたポケモンを\n"
    "かるい　じゅんばんで　ひょうじ　します");

const u8 gText_DexSortTallestDescription[] = _(
    "つかまえたポケモンを\n"
    "しんちょうのたかい　じゅんばんで　ひょうじ　します");

const u8 gText_DexSortSmallestDescription[] = _(
    "つかまえたポケモンを\n"
    "しんちょうのひくい　じゅんばんで　ひょうじ　します");

const u8 gText_DexEmptyString[] = _("");

const u8 gText_DexSearchDontSpecify[] = _("してい　しない");

const u8 gText_DexSearchTypeNone[] = _("なし");
const u8 gText_SelectorArrow[] = _("▶");
const u8 gText_EmptySpace[] = _("　"); // Unused

const u8 gText_WelcomeToHOF[] = _("でんどういり　おめでとう！");
const u8 gText_HOFDexRating[] = _(
    "みつけた　ポケモン　{STR_VAR_1}！\n"
    "つかまえた　ポケモン　{STR_VAR_2}！\p"
    "オダマキはかせの\n"
    "ポケモンずかん　ひょうか！\p"
    "オダマキ“どれどれ\p");
const u8 gText_HOFDexSaving[] = _(
    "ここまでの　レポートを　かきしるしています！\n"
    "でんげんを　きらないでください");
const u8 gText_HOFCorrupted[] = _("でんどういりの　きろくが　こわれています！");
// This JP-only leading space has no terminator and precedes the referenced text.
const u8 gHofNumberLeadingSpace[] = {0x00};
const u8 gText_HOFNumber[] = _("だい{STR_VAR_1}かい　でんどういり！");
const u8 gText_LeagueChamp[] = _("リーグ　チャンピオン！　おめでとう！");
const u8 gText_HOFUnusedEmpty[] = _("");
const u8 gText_Number[] = _("No,");
const u8 gText_Level[] = _("Lv");
const u8 gText_IdNumberSlash[] = _("IDNo,/"); // Unused

const u8 gText_Name[] = _("なまえ");
const u8 gText_IDNumber[] = _("IDNo,");
const u8 gText_BirchInTrouble[] = _(
    "オダマキはかせが　ピンチだ！\n"
    "ポケモンを　だして　たすけてあげよう！");
const u8 gText_ConfirmStarterChoice[] = _("このポケモンにしますか？");
const u8 gText_Pokemon4[] = _("ポケモン");
const u8 gText_FlyToWhere[] = _("どこへ　とびますか？");
const u8 gMenuText_Use[] = _("つかう");
const u8 gMenuText_Toss[] = _("すてる");
const u8 gMenuText_Register[] = _("とうろく");
const u8 gMenuText_Give[] = _("もたせる");
const u8 gMenuText_CheckTag[] = _("タグをみる");

const u8 gMenuText_Confirm[] = _("けってい");
const u8 gMenuText_Walk[] = _("おりる");
const u8 gText_Cancel[] = _("もどる");
const u8 gText_Cancel2[] = _("やめる");
const u8 gMenuText_Show[] = _("みせる");
const u8 gText_EmptyString2[] = _("");
const u8 gText_Cancel7[] = _("キャンセル"); // Unused
const u8 gText_Item[] = _("もちもの");
const u8 gText_Mail[] = _("メール");
const u8 gText_Take[] = _("あずかる");
const u8 gText_Store[] = _("あずける");
const u8 gMenuText_Check[] = _("みる");
const u8 gText_None[] = _("なし");
const u8 gMenuText_Deselect[] = _("かいじょ");
const u8 gText_ThreeMarks[] = _("？？？");
const u8 gText_FiveMarks[] = _("？？？？？");
const u8 gText_Slash[] = _("/");
const u8 gText_OneDash[] = _("ー");
const u8 gText_TwoDashes[] = _("ーー");
const u8 gText_ThreeDashes[] = _("ーーー");
const u8 gText_MaleSymbol[] = _("♂");
const u8 gText_FemaleSymbol[] = _("♀");
const u8 gText_LevelSymbol[] = _("{LV_2}");
// The JP text has no CLEAR control after the NO symbol.
const u8 gText_NumberClear01[] = _("{NO}");
const u8 gText_PlusSymbol[] = _("{PLUS}"); // Unused
const u8 gText_RightArrow[] = _("{RIGHT_ARROW_2}"); // Unused
const u8 gText_IDNumber2[] = _("{ID}{NO}");
const u8 gText_Space[] = _("　");
const u8 gText_SelectorArrow2[] = _("▶");
const u8 gText_GoBackPrevMenu[] = _("まえに　もどります！");
const u8 gText_WhatWouldYouLike[] = _("なにを　しますか？");
const u8 gMenuText_Give2[] = _("あげる");
const u8 gText_xVar1[] = _("×{STR_VAR_1}");

const u8 gText_Berry2[] = _("のみ");

const u8 gText_Coins[] = _("{STR_VAR_1}まい");

const u8 gText_CloseBag[] = _("バッグをとじる");

const u8 gText_Var1IsSelected[] = _(
    "{STR_VAR_1}を\n"
    "どうしますか？");

const u8 gText_CantWriteMail[] = _(
    "ここで　メールを\n"
    "かくことは　できません！");

const u8 gText_NoPokemon[] = _("ポケモンが　いませんよ！");

const u8 gText_MoveVar1Where[] = _(
    "{STR_VAR_1}を\n"
    "どこに　いれますか？");

const u8 gText_Var1CantBeHeld[] = _(
    "{STR_VAR_1}を\n"
    "もたせることは　できません！");

const u8 gText_Var1CantBeHeldHere[] = _(
    "ここでは　{STR_VAR_1}を\n"
    "もたせることは　できません！");

const u8 gText_DepositHowManyVar1[] = _(
    "{STR_VAR_1}　を\n"
    "いくつ　あずけますか？");

const u8 gText_DepositedVar2Var1s[] = _(
    "{STR_VAR_1}　を\n"
    "{STR_VAR_2}コ　あずけました");

const u8 gText_NoRoomForItems[] = _(
    "これいじょう\n"
    "あずけられません！");

const u8 gText_CantStoreImportantItems[] = _(
    "たいせつな　どうぐは\n"
    "パソコンに　\n"
    "いれられません！");

const u8 gText_TooImportantToToss[] = _(
    "これは　とても\n"
    "たいせつなモノ　なので\n"
    "すてられません！");

const u8 gText_TossHowManyVar1s[] = _(
    "{STR_VAR_1}を\n"
    "いくつ　すてますか？");

const u8 gText_ThrewAwayVar2Var1s[] = _(
    "{STR_VAR_1}を\n"
    "{STR_VAR_2}コ　すてました");

const u8 gText_ConfirmTossItems[] = _(
    "{STR_VAR_1}を\n"
    "{STR_VAR_2}コ　すてても\n"
    "よろしいですか？");

const u8 gText_DadsAdvice[] = _(
    "おとうさんの　ことば⋯⋯\n"
    "{PLAYER}！　こういうものには\l"
    "つかいどきが　あるんだ！{PAUSE_UNTIL_PRESS}");

const u8 gText_CantDismountBike[] = _("ここでは　おりられない！{PAUSE_UNTIL_PRESS}");

const u8 gText_ItemFinderNearby[] = _(
    "おっ！\n"
    "マシンが　はんのう　しているぞ！\p"
    "ちかくに　どうぐが　うまってる！{PAUSE_UNTIL_PRESS}");

const u8 gText_ItemFinderOnTop[] = _(
    "マシンが　あしもとで\n"
    "すごく　はんのう　しているぞ！{PAUSE_UNTIL_PRESS}");

const u8 gText_ItemFinderNothing[] = _(
    "⋯⋯　⋯⋯　ふう！\n"
    "⋯⋯　なんにも　はんのう　しない{PAUSE_UNTIL_PRESS}");

const u8 gText_CoinCase[] = _(
    "あなたの　コイン\n"
    "{STR_VAR_1}まい{PAUSE_UNTIL_PRESS}");

const u8 gText_BootedUpTM[] = _("わざマシンを　きどうした！");

const u8 gText_BootedUpHM[] = _("ひでんマシンを　きどうした！");

const u8 gText_TMHMContainedVar1[] = _(
    "なかには　{STR_VAR_1}が\n"
    "きろくされていた！\p"
    "{STR_VAR_1}を\n"
    "ポケモンに　おぼえさせますか？");

const u8 gText_PlayerUsedVar2[] = _(
    "{PLAYER}は\n"
    "{STR_VAR_2}を　つかった！{PAUSE_UNTIL_PRESS}");

const u8 gText_RepelEffectsLingered[] = _(
    "まだ　まえに　つかった　スプレーの\n"
    "こうかが　のこってます！{PAUSE_UNTIL_PRESS}");

const u8 gText_UsedVar2WildLured[] = _(
    "{PLAYER}は\n"
    "{STR_VAR_2}を　つかった！\p"
    "ポケモンと\n"
    "そうぐう　しやすくなった！{PAUSE_UNTIL_PRESS}");

const u8 gText_UsedVar2WildRepelled[] = _(
    "{PLAYER}は\n"
    "{STR_VAR_2}を　つかった！\p"
    "ポケモンと\n"
    "そうぐう　しにくくなった！{PAUSE_UNTIL_PRESS}");

const u8 gText_BoxFull[] = _("ボックスが　いっぱい　です！{PAUSE_UNTIL_PRESS}");

const u8 gText_PowderQty[] = _("こなの　りょう　{STR_VAR_1}{PAUSE_UNTIL_PRESS}");

const u8 gText_TheField[] = _("フィールド");
const u8 gText_TheBattle[] = _("せんとう");
const u8 gText_ThePokemonList[] = _("ポケモンリスト");
const u8 gText_TheShop[] = _("ショップ");
const u8 gText_ThePC[] = _("パソコン");

const u8 *const gBagMenu_ReturnToStrings[] =
{
    [ITEMMENULOCATION_FIELD]               = gText_TheField,
    [ITEMMENULOCATION_BATTLE]              = gText_TheBattle,
    [ITEMMENULOCATION_PARTY]               = gText_ThePokemonList,
    [ITEMMENULOCATION_SHOP]                = gText_TheShop,
    [ITEMMENULOCATION_BERRY_TREE]          = gText_TheField,
    [ITEMMENULOCATION_BERRY_BLENDER_CRUSH] = gText_TheField,
    [ITEMMENULOCATION_ITEMPC]              = gText_ThePC,
    [ITEMMENULOCATION_FAVOR_LADY]          = gText_TheField,
    [ITEMMENULOCATION_QUIZ_LADY]           = gText_TheField,
    [ITEMMENULOCATION_APPRENTICE]          = gText_TheField,
    [ITEMMENULOCATION_WALLY]               = gText_TheBattle,
    [ITEMMENULOCATION_PCBOX]               = gText_ThePC
};

const u8 *const gPyramidBagMenu_ReturnToStrings[] =
{
    [PYRAMIDBAG_LOC_FIELD]       = gText_TheField,
    [PYRAMIDBAG_LOC_BATTLE]      = gText_TheBattle,
    [PYRAMIDBAG_LOC_PARTY]       = gText_ThePokemonList,
    [PYRAMIDBAG_LOC_CHOOSE_TOSS] = gText_TheField
};

const u8 gText_ReturnToVar1[] = _("{B_COPY_VAR_1}へ\nもどります");
const u8 gText_ItemsPocket[] = _("　ど　う　ぐ　　");
const u8 gText_PokeBallsPocket[] = _("モンスターボール");
const u8 gText_TMHMPocket[] = _("　わざマシン　　");
const u8 gText_BerriesPocket[] = _("　き　の　み　　");
const u8 gText_KeyItemsPocket[] = _("たいせつなもの　");
const u8 gText_NumberItem_TMBerry[] = _("{NO}{STR_VAR_1}{STR_VAR_2}");
const u8 gText_NumberItem_HM[] = _("　　{STR_VAR_1}{STR_VAR_2}");
const u8 gText_SizeSlash[] = _("おおきさ");
const u8 gText_FirmSlash[] = _("かたさ");
const u8 gText_Var1DotVar2[] = _("{STR_VAR_1},{STR_VAR_2}cm");
const u8 gBerryFirmnessString_VerySoft[] = _("とても　やわらかい");
const u8 gBerryFirmnessString_Soft[] = _("やわらかい");
const u8 gBerryFirmnessString_Hard[] = _("かたい");
const u8 gBerryFirmnessString_VeryHard[] = _("とても　かたい");
const u8 gBerryFirmnessString_SuperHard[] = _("とてつもなく　かたい");

const u8 gText_NumberVar1Var2[] = _("{NO}{STR_VAR_1}　{STR_VAR_2}");
const u8 gText_BerryTag[] = _("きのみのタグ");

const u8 gText_RedPokeblock[] = _("あかいポロック");
const u8 gText_BluePokeblock[] = _("あおいポロック");
const u8 gText_PinkPokeblock[] = _("ももいろポロック");
const u8 gText_GreenPokeblock[] = _("みどりのポロック");
const u8 gText_YellowPokeblock[] = _("きいろのポロック");
const u8 gText_PurplePokeblock[] = _("むらさきポロック");
const u8 gText_IndigoPokeblock[] = _("こんいろポロック");
const u8 gText_BrownPokeblock[] = _("ちゃいろポロック");
const u8 gText_LiteBluePokeblock[] = _("そらいろポロック");
const u8 gText_OlivePokeblock[] = _("きみどりポロック");
const u8 gText_GrayPokeblock[] = _("はいいろポロック");
const u8 gText_BlackPokeblock[] = _("くろいポロック");
const u8 gText_WhitePokeblock[] = _("しろいポロック");
const u8 gText_GoldPokeblock[] = _("きんいろポロック");

const u8 gText_Spicy[] = _("からい");
const u8 gText_Dry[] = _("しぶい");
const u8 gText_Sweet[] = _("あまい");
const u8 gText_Bitter[] = _("にがい");
const u8 gText_Sour[] = _("すっぱい");
const u8 gText_Tasty[] = _("うまい"); // Unused
const u8 gText_Feel[] = _("こまかさ"); // Unused
const u8 gText_StowCase[] = _("ケースをしまう");
const u8 gText_LvVar1[] = _("{LV_2}{STR_VAR_1}");
const u8 gText_ThrowAwayVar1[] = _(
    "{STR_VAR_1}を\n"
    "すてても　よろしいですか？");
const u8 gText_Var1ThrownAway[] = _(
    "{STR_VAR_1}を\n"
    "すてました");
const u8 gText_Var1AteTheVar2[] = _(
    "{STR_VAR_1}は　{STR_VAR_2}を\n"
    "たべた！{PAUSE_UNTIL_PRESS}");
const u8 gText_Var1HappilyAteVar2[] = _(
    "{STR_VAR_1}は　{STR_VAR_2}を\n"
    "よろこんで　たべた！{PAUSE_UNTIL_PRESS}");
const u8 gText_Var1DisdainfullyAteVar2[] = _(
    "{STR_VAR_1}は　{STR_VAR_2}を\n"
    "いやそうに　たべた！{PAUSE_UNTIL_PRESS}");

const u8 gText_ShopBuy[] = _("かいに　きた");
const u8 gText_ShopSell[] = _("うりに　きた");
const u8 gText_ShopQuit[] = _("なんでもないです");

const u8 gText_InBagVar1[] = _("もってるかず　{STR_VAR_1}コ");

const u8 gText_QuitShopping[] = _("かいもの　を　やめます");

const u8 gText_Var1CertainlyHowMany[] = _(
    "{STR_VAR_1}　を\n"
    "いくつ　おかいあげに　なりますか？");

const u8 gText_Var1CertainlyHowMany2[] = _(
    "{STR_VAR_1}　‘{STR_VAR_2}'　を\n"
    "いくつ　おかいあげに　なりますか？");

const u8 gText_Var1AndYouWantedVar2[] = _(
    "{STR_VAR_1}を　{STR_VAR_2}コで\n"
    "{STR_VAR_3}¥　おかいあげですか？");

const u8 gText_Var1IsItThatllBeVar2[] = _(
    "{STR_VAR_1}　だね！\n"
    "{STR_VAR_2}¥　だけど　かうかい？");

const u8 gText_YouWantedVar1ThatllBeVar2[] = _(
    "{STR_VAR_1}　ですね！\n"
    "{STR_VAR_2}¥　だけど　かいますか？");

const u8 gText_HereYouGoThankYou[] = _(
    "はい　まいど！\n"
    "ありがとう　ございます");

const u8 gText_ThankYouIllSendItHome[] = _(
    "どうも　ありがとう！\n"
    "じたくの　パソコンに　おくって　おきますね！");

const u8 gText_ThanksIllSendItHome[] = _(
    "どうも　ありがとう！\n"
    "じたくの　パソコンに　おくって　おくね！");

const u8 gText_YouDontHaveMoney[] = _("おかねが　たりないですよ！{PAUSE_UNTIL_PRESS}");

const u8 gText_NoMoreRoomForThis[] = _(
    "それ　いじょう\n"
    "もちきれない　ですよ！{PAUSE_UNTIL_PRESS}");

const u8 gText_SpaceForVar1Full[] = _(
    "{STR_VAR_1}　を\n"
    "いれる　ばしょが　いっぱいです{PAUSE_UNTIL_PRESS}");

const u8 gText_AnythingElseICanHelp[] = _(
    "その　ほかに　わたしどもで\n"
    "なにか　おちからに　なれることは？");

const u8 gText_CanIHelpWithAnythingElse[] = _(
    "その　ほかに\n"
    "なにか　ちからに　なれることは？");

const u8 gText_ThrowInPremierBall[] = _(
    "プレミアボール　1コ\n"
    "おまけ　しておきますね！{PAUSE_UNTIL_PRESS}");

const u8 gText_CantBuyKeyItem[] = _(
    "{STR_VAR_2}を\n"
    "かいとるわけには　いきません！{PAUSE_UNTIL_PRESS}");

const u8 gText_HowManyToSell[] = _(
    "{STR_VAR_2}を\n"
    "いくつ　うりますか？");

const u8 gText_ICanPayVar1[] = _(
    "{STR_VAR_1}¥で　ひきとらせて　いただきます\n"
    "よろしいですか？");

const u8 gText_TurnedOverVar1ForVar2[] = _(
    "{STR_VAR_2}　を　わたして\n"
    "{STR_VAR_1}¥　うけとった！");

const u8 gText_PokedollarVar1[] = _("{STR_VAR_1}¥");

const u8 gText_Shift[] = _("いれかえる");
const u8 gText_SendOut[] = _("せんとうにだす");
const u8 gText_Switch2[] = _("ならびかえ");
const u8 gText_Summary5[] = _("つよさをみる");
const u8 gText_Moves[] = _("つかえるわざ");
const u8 gText_Enter[] = _("さんかする");
const u8 gText_NoEntry[] = _("さんかしない");
const u8 gText_Take2[] = _("メールを　とる");
const u8 gText_Read2[] = _("メールを　よむ");
const u8 gText_Trade4[] = _("こうかんする");

const u8 gText_HP3[] = _("たいりょく");

const u8 gText_SpAtk3[] = _("とくこう");

const u8 gText_SpDef3[] = _("とくぼう");

const u8 gText_WontHaveEffect[] = _("つかっても　こうかがないよ{PAUSE_UNTIL_PRESS}");

const u8 gText_CantBeUsedOnPkmn[] = _(
    "そのポケモンには\n"
    "つかえません！{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnCantSwitchOut[] = _(
    "{STR_VAR_1}を　もどすことが\n"
    "できない！{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnAlreadyInBattle[] = _(
    "{STR_VAR_1}は　すでに\n"
    "せんとうに　でています{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnAlreadySelected[] = _(
    "{STR_VAR_1}は　すでに\n"
    "せんたく　されています{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnHasNoEnergy[] = _(
    "{STR_VAR_1}は　たたかうための\n"
    "げんきが　のこっていません！{PAUSE_UNTIL_PRESS}");

const u8 gText_CantSwitchWithAlly[] = _(
    "{STR_VAR_1}の　ポケモンは　じぶんの\n"
    "ポケモンと　いれかえることは　できません！{PAUSE_UNTIL_PRESS}");

const u8 gText_EggCantBattle[] = _(
    "タマゴを\n"
    "せんとうに　だすことは　できません！{PAUSE_UNTIL_PRESS}");

const u8 gText_CantUseUntilNewBadge[] = _(
    "あたらしい　バッジを　てにするまで\n"
    "まだ　つかえません{PAUSE_UNTIL_PRESS}");

const u8 gText_NoMoreThanVar1Pkmn[] = _(
    "さんか　できる　ポケモンは\n"
    "{STR_VAR_1}ひき　まで　です！{PAUSE_UNTIL_PRESS}");

const u8 gText_SendMailToPC[] = _(
    "とった　メールを　パソコンに\n"
    "てんそうしますか？");

const u8 gText_MailSentToPC[] = _(
    "メールを　パソコンに\n"
    "てんそうしました{PAUSE_UNTIL_PRESS}");

const u8 gText_PCMailboxFull[] = _(
    "パソコンの　メールボックスが\n"
    "いっぱいです！{PAUSE_UNTIL_PRESS}");

const u8 gText_MailMessageWillBeLost[] = _(
    "メールを　とると　メッセージが\n"
    "きえてしまいますが　よろしいですか？");

const u8 gText_RemoveMailBeforeItem[] = _(
    "メールを　はずさないと\n"
    "どうぐは　もてません！{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnWasGivenItem[] = _(
    "{STR_VAR_1}に\n"
    "{STR_VAR_2}を　もたせた！{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnAlreadyHoldingItemSwitch[] = _(
    "{STR_VAR_1}は　すでに\n"
    "{STR_VAR_2}を　もっています\p"
    "もっている　どうぐを\n"
    "とりかえますか？");

const u8 gText_PkmnNotHolding[] = _(
    "{STR_VAR_1}は　なにも\n"
    "どうぐを　もって　いません！{PAUSE_UNTIL_PRESS}");

const u8 gText_ReceivedItemFromPkmn[] = _(
    "{STR_VAR_1}から\n"
    "{STR_VAR_2}を　あずかりました！{PAUSE_UNTIL_PRESS}");

const u8 gText_MailTakenFromPkmn[] = _(
    "ポケモンから　メールを\n"
    "とりました！{PAUSE_UNTIL_PRESS}");

const u8 gText_SwitchedPkmnItem[] = _(
    "{STR_VAR_2}を　あずかって\n"
    "あらたに　{STR_VAR_1}を　もたせました！{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnHoldingItemCantHoldMail[] = _(
    "すでに　どうぐを　もっているので\n"
    "メールを　もたせることが　できません{PAUSE_UNTIL_PRESS}");

const u8 gText_MailTransferredFromMailbox[] = _("ボックスから　メールを　うつしました{PAUSE_UNTIL_PRESS}");

const u8 gText_BagFullCouldNotRemoveItem[] = _(
    "バッグが　いっぱいで\n"
    "ポケモンの　どうぐを　うけとれません！{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnLearnedMove3[] = _(
    "{STR_VAR_1}は　あたらしく\n"
    "{STR_VAR_2}を　おぼえた！");

const u8 gText_PkmnCantLearnMove[] = _(
    "{STR_VAR_1}と　{STR_VAR_2}は\n"
    "あいしょうが　わるかった！\p"
    "{STR_VAR_2}は　おぼえられない！{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnNeedsToReplaceMove[] = _(
    "{STR_VAR_1}は　あたらしく\n"
    "{STR_VAR_2}を　おぼえたい⋯⋯！\p"
    "しかし　{STR_VAR_1}は　わざを　4つ\n"
    "おぼえるので　せいいっぱいだ！\p"
    "{STR_VAR_2}の　かわりに\n"
    "ほかの　わざを　わすれさせますか？");

const u8 gText_StopLearningMove2[] = _(
    "それでは⋯⋯　{STR_VAR_2}を\n"
    "おぼえるのを　あきらめますか？");

const u8 gText_MoveNotLearned[] = _(
    "{STR_VAR_1}は　{STR_VAR_2}を\n"
    "おぼえずに　おわった！{PAUSE_UNTIL_PRESS}");

const u8 gText_WhichMoveToForget[] = _(
    "どの　わざを\n"
    "わすれさせたい？{PAUSE_UNTIL_PRESS}");

const u8 gText_12PoofForgotMove[] = _(
    "1　{PAUSE 15}2の　{PAUSE 15}⋯{PAUSE 15}⋯{PAUSE 15}⋯　{PAUSE 15}{PLAY_SE 56}　ポカン！\p"
    "{STR_VAR_1}は　{STR_VAR_2}の\n"
    "つかいかたを　きれいに　わすれた！\p"
    "そして⋯⋯！{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnAlreadyKnows[] = _(
    "{STR_VAR_1}は　すでに\n"
    "{STR_VAR_2}を　おぼえています{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnHPRestoredByVar2[] = _(
    "{STR_VAR_1}の　たいりょくが\n"
    "{STR_VAR_2}　かいふくした{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnCuredOfPoison[] = _(
    "{STR_VAR_1}の　どくは\n"
    "きれい　さっぱり　なくなった！{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnCuredOfParalysis[] = _(
    "{STR_VAR_1}の　からだの\n"
    "しびれが　とれた{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnWokeUp2[] = _(
    "{STR_VAR_1}は\n"
    "めを　さました{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnBurnHealed[] = _(
    "{STR_VAR_1}の\n"
    "やけどが　なおった{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnThawedOut[] = _(
    "{STR_VAR_1}の　からだの\n"
    "こおりが　とけた{PAUSE_UNTIL_PRESS}");

const u8 gText_PPWasRestored[] = _(
    "わざポイントが\n"
    "かいふくした！{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnRegainhedHealth[] = _(
    "{STR_VAR_1}は\n"
    "げんきを　とりもどした！{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnBecameHealthy[] = _(
    "{STR_VAR_1}は\n"
    "けんこうになった！{PAUSE_UNTIL_PRESS}");

const u8 gText_MovesPPIncreased[] = _(
    "{STR_VAR_1}の\n"
    "わざポイントが　ふえた！{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnElevatedToLvVar2[] = _(
    "{STR_VAR_1}の\n"
    "レベルが　{STR_VAR_2}になった！");

const u8 gText_PkmnBaseVar2StatIncreased[] = _(
    "{STR_VAR_1}の　{STR_VAR_2}の\n"
    "きそ　ポイントが　あがった！{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnFriendlyBaseVar2Fell[] = _(
    "{STR_VAR_1}が　ちょっと　なついた！\n"
    "{STR_VAR_2}の　きそポイントが　さがった！{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnAdoresBaseVar2Fell[] = _(
    "{STR_VAR_1}は　さいこうに　なついている！\n"
    "{STR_VAR_2}の　きそポイントが　さがった！{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnFriendlyBaseVar2CantFall[] = _(
    "{STR_VAR_1}は　ちょっと　なついた！\n"
    "{STR_VAR_2}の　きそポイントは　もうさがらない！{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnSnappedOutOfConfusion[] = _(
    "{STR_VAR_1}の\n"
    "こんらんが　とけた{PAUSE_UNTIL_PRESS}");

const u8 gText_PkmnGotOverInfatuation[] = _(
    "{STR_VAR_1}の\n"
    "メロメロが　とけた{PAUSE_UNTIL_PRESS}");

const u8 gText_ThrowAwayItem[] = _(
    "{STR_VAR_1}を\n"
    "すてても　よろしいですか");

const u8 gText_ItemThrownAway[] = _(
    "{STR_VAR_1}を\n"
    "すてました{PAUSE_UNTIL_PRESS}");

const u8 gText_TeachWhichPokemon2[] = _("どのポケモンに　おぼえさせますか？");

const u8 gText_ChoosePokemon[] = _("ポケモンを　えらんで　ください");

const u8 gText_MoveToWhere[] = _("どこに　いどうしますか？");

const u8 gText_TeachWhichPokemon[] = _("どのポケモンに　おしえますか？");

const u8 gText_UseOnWhichPokemon[] = _("どのポケモンに　つかいますか？");

const u8 gText_GiveToWhichPokemon[] = _("どのポケモンに　もたせますか？");

const u8 gText_DoWhatWithPokemon[] = _("{STR_VAR_1}を　どうする？");

const u8 gText_NothingToCut[] = _("きれるものが　ありません！");

const u8 gText_CantSurfHere[] = _("ここでは　のれません");

const u8 gText_AlreadySurfing[] = _("すでに　なみのり　しています");

const u8 gText_CantUseHere[] = _("ここでは　つかえません");

const u8 gText_RestoreWhichMove[] = _("どれを　かいふくする？");

const u8 gText_BoostPP[] = _("どれを　ふやす？");

const u8 gText_DoWhatWithItem[] = _("もちものを　どうしますか？");

const u8 gText_NoPokemonForBattle[] = _("これでは　たたかえません！");

const u8 gText_ChoosePokemon2[] = _("どのポケモンを　あずけますか？");

const u8 gText_NotEnoughHp[] = _("たいりょくが　たりません⋯⋯");

const u8 gText_PokemonAreNeeded[] = _("{STR_VAR_1}ひき　そろっていません");

const u8 gText_PokemonCantBeSame[] = _("おなじ　ポケモンが　います！");

const u8 gText_NoIdenticalHoldItems[] = _("おなじ　どうぐを　もってます");

const u8 gText_CurrentIsTooFast[] = _("ながれが　はやくて　ダメだ！");

const u8 gText_DoWhatWithMail[] = _("メールを　どうしますか？");

const u8 gText_ChoosePokemonCancel[] = _("ポケモンか　もどるを　せんたく");

const u8 gText_ChoosePokemonConfirm[] = _("ポケモンを　えらんで　けってい");

const u8 gText_EnjoyCycling[] = _("サイクリングを　たのしもう！");

const u8 gText_InUseAlready_PM[] = _("すでに　つかっています！");

const u8 gText_AlreadyHoldingOne[] = _(
    "{STR_VAR_1}は\n"
    "{STR_VAR_2}を　もっています");

const u8 gText_NoUse[] = _("つかえません");

// JP labels an eligible but unselected party member as not participating, unlike US "ABLE".
const u8 gText_NotParticipating[] = _("さんかしない");

const u8 gText_First_PM[] = _("いちばんめ");

const u8 gText_Second_PM[] = _("にばんめ");

const u8 gText_Third_PM[] = _("さんばんめ");

const u8 gText_Able2[] = _("でられます");

const u8 gText_NotAble[] = _("でられません");

const u8 gText_Able3[] = _("おぼえられる！");

const u8 gText_NotAble2[] = _("おぼえられない");

const u8 gText_Learned[] = _("もうおぼえてる");

const u8 gText_Have[] = _("もっている");

const u8 gText_DontHave[] = _("もっていない");

const u8 gText_Fourth[] = _("よんばんめ");

const u8 gText_PkmnCantParticipate[] = _("その　ポケモンは　さんか　できません{PAUSE_UNTIL_PRESS}");

const u8 gText_CancelParticipation[] = _("さんかを　やめますか？");

const u8 gText_CancelBattle[] = _("たいせんを　やめますか？");

const u8 gText_ReturnToWaitingRoom[] = _("ひかえしつに　もどりますか？");

const u8 gText_CancelChallenge[] = _("ちょうせんを　やめますか？");

const u8 gText_EscapeFromHere[] = _(
    "ここを　だっしゅつ　して\n"
    "{STR_VAR_1}に　もどる？");

const u8 gText_ReturnToHealingSpot[] = _(
    "さいごに　やすんだ\n"
    "{STR_VAR_1}に　テレポートする？");

const u8 gText_PauseUntilPress[] = _("{PAUSE_UNTIL_PRESS}");

const u8 gJPText_AreYouSureYouWantToSpinTradeMon[] = _(
    "{STR_VAR_1}を　ぐるぐるこうかんに\n"
    "だして　よろしいですか？");

ALIGNED(4) const u8 gText_OnlyPkmnForBattle[] = _(
    "そのポケモンを　こうかんすると\n"
    "せんとうできなくなっちゃうよ！");

const u8 gText_PkmnCantBeTradedNow[] = _(
    "その　ポケモンは　いま\n"
    "こうかんに　だせません");

const u8 gText_EggCantBeTradedNow[] = _(
    "タマゴは　いま\n"
    "こうかんに　だせません");

const u8 gText_OtherTrainersPkmnCantBeTraded[] = _(
    "あいての　ポケモンとは\n"
    "いまは　こうかん　できません");

const u8 gText_OtherTrainerCantAcceptPkmn[] = _(
    "　いまは　そのポケモンを　\n"
    "あいては　うけとることが　できません");

const u8 gText_CantTradeWithTrainer[] = _(
    "その　あいてとは　いまは　\n"
    "こうかん　できません");

const u8 gText_NotPkmnOtherTrainerWants[] = _(
    "　　　あいての　ほしがっている　タイプの\n"
    "ポケモンでは　ありません");

const u8 gText_ThatIsntAnEgg[] = _("　それは　タマゴでは　ありません");

const u8 gText_Register[] = _("とうろくする");

const u8 gText_Attack3[] = _("こうげき");

const u8 gText_Defense3[] = _("ぼうぎょ");

const u8 gText_SpAtk4[] = _("とくこう");

const u8 gText_SpDef4[] = _("とくぼう");

const u8 gText_Speed2[] = _("すばやさ");

const u8 gText_HP4[] = _("HP");

const u8 gText_Remaining[] = _("あと");

const u8 gText_OTSlash[] = _("おや/");

const u8 gText_RentalPkmn[] = _("レンタルポケモン");

const u8 gText_TypeSlash[] = _("タイプ/");

const u8 gText_Power[] = _("いりょく");

const u8 gText_Accuracy2[] = _("めいちゅう");

const u8 gText_Appeal[] = _("アピール");

const u8 gText_Jam[] = _("ぼうがい");

const u8 gText_Status[] = _("じょうたい");

const u8 gText_ExpPoints[] = _("げんざいのけいけんち");

const u8 gText_NextLv[] = _("レベルアップまで");

const u8 gText_RibbonsVar1[] = _("げんざい　{STR_VAR_1}こ");

// The following empty string supplies the EOS for this JP nature suffix.
const u8 gText_NatureAdjectiveEnding[] = __("な");
const u8 gText_EmptyString5[] = _("");
const u8 gText_Events[] = _("イベント");

const u8 gText_Switch[] = _("いれかえ");

const u8 gText_PkmnInfo[] = _("ポケモンじょうほう");

const u8 gText_PkmnSkills[] = _("ポケモンのうりょく");

const u8 gText_BattleMoves[] = _("たたかうわざ");

const u8 gText_ContestMoves[] = _("コンテストわざ");

const u8 gText_Info[] = _("きりかえ");

const u8 gText_EggWillTakeALongTime[] = _(
    "この　タマゴは\n"
    "うまれるまで　かなり　かかりそう");

const u8 gText_EggWillTakeSomeTime[] = _(
    "なにが　うまれて　くるのかな？\n"
    "うまれる　まで　まだまだ　かかりそう");

const u8 gText_EggWillHatchSoon[] = _(
    "ときどき　うごいて　いるようだ\n"
    "うまれる　まで　もうちょっと　かな？");

const u8 gText_EggAboutToHatch[] = _(
    "なかから　おとが　きこえてくる\n"
    "もうすぐ　うまれそう！");

const u8 gText_HMMovesCantBeForgotten2[] = _(
    "それは　たいせつなわざです\n"
    "わすれさせることは　できません！");

const u8 gText_XNatureMetAtYZ[] = _(
    "{DYNAMIC 0}{DYNAMIC 2}{DYNAMIC 1}{DYNAMIC 5}せいかく　{LV_2}{DYNAMIC 0}{DYNAMIC 3}{DYNAMIC 1}のとき\n"
    "{DYNAMIC 0}{DYNAMIC 4}{DYNAMIC 1}で　であった");

const u8 gText_XNatureHatchedAtYZ[] = _(
    "{DYNAMIC 0}{DYNAMIC 2}{DYNAMIC 1}{DYNAMIC 5}せいかく　{LV_2}{DYNAMIC 0}{DYNAMIC 3}{DYNAMIC 1}のとき\n"
    "{DYNAMIC 0}{DYNAMIC 4}{DYNAMIC 1}で　かえった");

const u8 gText_XNatureObtainedInTrade[] = _(
    "{DYNAMIC 0}{DYNAMIC 2}{DYNAMIC 1}{DYNAMIC 5}せいかく\n"
    "つうしんこうかんに　よって　であった");

const u8 gText_XNatureFatefulEncounter[] = _(
    "{DYNAMIC 0}{DYNAMIC 2}{DYNAMIC 1}{DYNAMIC 5}せいかく　{LV_2}{DYNAMIC 0}{DYNAMIC 3}{DYNAMIC 1}のとき\n"
    "うんめいてきな　であいを　した");

const u8 gText_XNatureProbablyMetAt[] = _(
    "{DYNAMIC 0}{DYNAMIC 2}{DYNAMIC 1}{DYNAMIC 5}せいかく　{LV_2}{DYNAMIC 0}{DYNAMIC 3}{DYNAMIC 1}のとき\n"
    "{DYNAMIC 0}{DYNAMIC 4}{DYNAMIC 1}で　あったようだ");

const u8 gText_XNature[] = _("{DYNAMIC 0}{DYNAMIC 2}{DYNAMIC 1}{DYNAMIC 5}せいかく");

const u8 gText_XNatureMetSomewhereAt[] = _(
    "{DYNAMIC 0}{DYNAMIC 2}{DYNAMIC 1}{DYNAMIC 5}せいかく　{LV_2}{DYNAMIC 0}{DYNAMIC 3}{DYNAMIC 1}のとき\n"
    "どこかで　であった");

const u8 gText_XNatureHatchedSomewhereAt[] = _(
    "{DYNAMIC 0}{DYNAMIC 2}{DYNAMIC 1}{DYNAMIC 5}せいかく　{LV_2}{DYNAMIC 0}{DYNAMIC 3}{DYNAMIC 1}のとき\n"
    "どこかで　かえった");

const u8 gText_OddEggFoundByCouple[] = _(
    "そだてや　ふうふ　から　もらった\n"
    "ふしぎな　ポケモンのタマゴ");

const u8 gText_PeculiarEggNicePlace[] = _(
    "ステキな　ばしょで　てにいれた\n"
    "ふしぎな　ふしぎな　ポケモンのタマゴ");

const u8 gText_PeculiarEggTrade[] = _(
    "つうしんこうかんで　てにいれた\n"
    "ふしぎな　ポケモンのタマゴ");

const u8 gText_EggFromHotSprings[] = _(
    "おんせんばあさん　から　もらった\n"
    "ふしぎな　ポケモンのタマゴ");

const u8 gText_EggFromTraveler[] = _(
    "たびの　おじさん　から　もらった\n"
    "ふしぎな　ポケモンのタマゴ");

const u8 gText_ApostropheSBase[] = _("　きち");

const u8 gText_OkayToDeleteFromRegistry[] = _(
    "{STR_VAR_1}　の　とうろくを\n"
    "かいじょ　しても　よろしい　ですか？");

const u8 gText_RegisteredDataDeleted[] = _("とうろくを　かいじょ　しました{PAUSE_UNTIL_PRESS}");

const u8 gText_NoRegistry[] = _("とうろく　リストは　ありません{PAUSE_UNTIL_PRESS}");
const u8 gText_DelRegist[] = _("とうろく　かいじょ");

const u8 gText_Var3Var1SlashVar2[] = _("{STR_VAR_3}{STR_VAR_1}/{STR_VAR_2}");

const u8 gText_Decorate[] = _("グッズを　おく");

const u8 gText_PutAway[] = _("グッズを　もどす");

const u8 gText_Toss2[] = _("グッズを　すてる");

const u8 gText_Color161Shadow161[] = _("{COLOR 161}{SHADOW 161}");

const u8 gText_PutOutSelectedDecorItem[] = _("えらんだ　グッズを　へやに　おきます！");

const u8 gText_StoreChosenDecorInPC[] = _("えらんだ　グッズを　パソコンに　もどします！");

const u8 gText_ThrowAwayUnwantedDecors[] = _("いらなくなった　グッズを　すてます！");

const u8 gText_NoDecorations[] = _("グッズは　ありません！{PAUSE_UNTIL_PRESS}");

const u8 gText_Desk[] = _("つくえ");

const u8 gText_Chair[] = _("いす");

const u8 gText_Plant[] = _("はちうえ");

const u8 gText_Ornament[] = _("おきもの");

const u8 gText_Mat[] = _("マット");

const u8 gText_Poster[] = _("ポスター");

const u8 gText_Doll[] = _("ぬいぐるみ");

const u8 gText_Cushion[] = _("クッション");

const u8 gText_Gold[] = _("きん");

const u8 gText_Silver[] = _("ぎん");

const u8 gText_PlaceItHere[] = _("ここに　おきますか？");

const u8 gText_CantBePlacedHere[] = _("ここには　おけません！");

const u8 gText_CancelDecorating[] = _("おくのを　やめますか？");

const u8 gText_InUseAlready[] = _("すでに　おかれて　います！");

const u8 gText_NoMoreDecorations[] = _(
    "これいじょう　おけません\n"
    "ひみつきちに　おけるのは　{STR_VAR_1}こ　までです");

const u8 gText_NoMoreDecorations2[] = _(
    "これいじょう　おけません\n"
    "へやに　おけるのは　{STR_VAR_1}こ　までです");

const u8 gText_MustBePlacedOnDesk[] = _(
    "ここには　おけません！\n"
    "つくえの　うえなどに　おいてください！");

const u8 gText_CantPlaceInRoom[] = _(
    "この　グッズは\n"
    "じぶんの　へやには　おけません！");
const u8 gText_CantThrowAwayInUse[] = _(
    "このグッズは　おかれて　いるので\n"
    "すてる　ことが　できません！");
const u8 gText_DecorationWillBeDiscarded[] = _(
    "{STR_VAR_1}　は　なくなりますが\n"
    "よろしい　ですか？");
const u8 gText_DecorationThrownAway[] = _("グッズを　すてました！");
const u8 gText_StopPuttingAwayDecorations[] = _("もどすのを　やめますか？");
const u8 gText_NoDecorationHere[] = _("ここに　グッズは　ありません！");
const u8 gText_ReturnDecorationToPC[] = _("このグッズを　パソコンに　もどしますか？");
const u8 gText_DecorationReturnedToPC[] = _("グッズを　パソコンに　もどしました！");
const u8 gText_NoDecorationsInUse[] = _("グッズは　おかれて　いません！{PAUSE_UNTIL_PRESS}");
const u8 gText_Tristan[] = _("ヒロミ");
const u8 gText_Philip[] = _("ユウリ");
const u8 gText_Dennis[] = _("ヨシオ");
const u8 gText_Roberto[] = _("サダハル");
const u8 gText_TurnOff[] = _("せつぞくを　きる");
const u8 gText_Decoration[] = _("もようがえ");
const u8 gText_ItemStorage[] = _("どうぐ　あずかり");

const u8 gText_Mailbox[] = _("メールボックス");
const u8 gText_DepositItem[] = _("どうぐを　あずける");
const u8 gText_WithdrawItem[] = _("どうぐを　ひきだす");
const u8 gText_TossItem[] = _("どうぐを　すてる");
const u8 gText_StoreItemsInPC[] = _(
    "パソコン　に\n"
    "どうぐを　あずけます");
const u8 gText_TakeOutItemsFromPC[] = _(
    "パソコン　から\n"
    "どうぐを　ひきだします");
const u8 gText_ThrowAwayItemsInPC[] = _(
    "パソコン　に　あずけている\n"
    "どうぐを　すてます");
const u8 gText_NoItems[] = _("なにも　ありません！{PAUSE_UNTIL_PRESS}");
const u8 gText_NoRoomInBag[] = _(
    "これいじょう\n"
    "バッグに　はいりません");
const u8 gText_WithdrawHowManyItems[] = _(
    "{STR_VAR_1}を\n"
    "いくつ　ひきだしますか？");
const u8 gText_WithdrawXItems[] = _(
    "{STR_VAR_1}を\n"
    "{STR_VAR_2}コ　ひきだしました");
const u8 gText_Read[] = _("ないようを　よむ");
const u8 gText_MoveToBag[] = _("バッグに　もどす");
const u8 gText_Give2[] = _("ポケモンに　もたせる");
const u8 gText_NoMailHere[] = _("メールは　1つうも　ありません{PAUSE_UNTIL_PRESS}");
const u8 gText_WhatToDoWithVar1sMail[] = _(
    "{STR_VAR_1}　の\n"
    "メールを　どうしますか？");
const u8 gText_MessageWillBeLost[] = _(
    "ないようは　きえてしまいますが\n"
    "よろしいですか？");
const u8 gText_BagIsFull[] = _("バッグが　いっぱいです！{PAUSE_UNTIL_PRESS}");
const u8 gText_MailToBagMessageErased[] = _(
    "ないようを　けした　メールを\n"
    "バッグに　いれました{PAUSE_UNTIL_PRESS}");

const u8 gText_Dad[] = _("パパ");
const u8 gText_Mom[] = _("ママ");
const u8 gText_Wallace[] = _("ミクリ");
const u8 gText_Steven[] = _("ダイゴ");
const u8 gText_Brawly[] = _("トウキ");
const u8 gText_Winona[] = _("ナギ");
const u8 gText_Phoebe[] = _("フヨウ");
const u8 gText_Glacia[] = _("プリム");

const u8 gText_Petalburg[] = _("トウカ");
const u8 gText_Slateport[] = _("カイナ");
const u8 gText_Littleroot[] = _("ミシロ");
const u8 gText_Lilycove[] = _("ミナモ");
const u8 gText_Dewford[] = _("ムロ");
const u8 gText_Enter2[] = _("さんか　する");
const u8 gText_Info2[] = _("せつめいをきく");
const u8 gText_WhatsAContest[] = _("ポケモンコンテストって？");
const u8 gText_TypesOfContests[] = _("コンテストの　しゅるい");
const u8 gText_Ranks[] = _("ランクに　ついて");
const u8 gText_Judging[] = _("しんさいんに　ついて");
const u8 gText_CoolnessContest[] = _("かっこよさコンテスト");
const u8 gText_BeautyContest[] = _("うつくしさコンテスト");
const u8 gText_CutenessContest[] = _("かわいさコンテスト");
const u8 gText_SmartnessContest[] = _("かしこさコンテスト");
const u8 gText_ToughnessContest[] = _("たくましさコンテスト");
const u8 gText_Decoration2[] = _("もようがえ");
const u8 gText_PackUp[] = _("ひっこし");
const u8 gText_Count[] = _("カウント");
const u8 gText_Registry[] = _("とうろく　リスト");
const u8 gText_Information[] = _("とうろく　せつめい");
const u8 gText_Mach[] = _("マッハ");
const u8 gText_Acro[] = _("ダート");
const u8 gText_Psn[] = _("どく");
const u8 gText_Par[] = _("まひ");
const u8 gText_Slp[] = _("ねむり");
const u8 gText_Brn[] = _("やけど");
const u8 gText_Frz[] = _("こおり");
const u8 gText_Toxic[] = _("どくどく");
const u8 gText_Ok3[] = _("ふつう");
const u8 gText_Quit[] = _("よむのを　やめる");
const u8 gText_SawIt[] = _("みました");
const u8 gText_NotYet[] = _("これから");
const u8 gText_Yes[] = _("はい");
const u8 gText_No[] = _("いいえ");
const u8 gText_Info4[] = _("せつめい");
const u8 gText_SingleBattle[] = _("シングルバトル");
const u8 gText_DoubleBattle[] = _("ダブルバトル");
const u8 gText_MultiBattle[] = _("マルチバトル");
const u8 gText_MrBriney[] = _("ハギ");
const u8 gText_Challenge[] = _("ちょうせんする");
const u8 gText_Info3[] = _("せつめいをきく");
const u8 gText_Lv50[] = _("レベル50");
const u8 gText_OpenLevel[] = _("オープンレベル");
const u8 gText_FreshWaterAndPrice[] = _("おいしいみず　200¥");
const u8 gText_SodaPopAndPrice[] = _("サイコソーダ　300¥");
const u8 gText_LemonadeAndPrice[] = _("ミックスオレ　350¥");
const u8 gText_HowToRide[] = _("はしりかた");
const u8 gText_HowToTurn[] = _("まがるコツ");
const u8 gText_SandySlopes[] = _("すなのさか");
const u8 gText_Wheelies[] = _("ウイリー");
const u8 gText_BunnyHops[] = _("ダニエル");
const u8 gText_Jump[] = _("ジャンプ");
const u8 gText_Satisfied[] = _("まんぞく");
const u8 gText_Dissatisfied[] = _("ふまん");
const u8 gText_DeepSeaTooth[] = _("しんかいのキバ");
const u8 gText_DeepSeaScale[] = _("しんかいのウロコ");
const u8 gText_BlueFlute2[] = _("あおいビードロ");
const u8 gText_YellowFlute2[] = _("きいろビードロ");
const u8 gText_RedFlute2[] = _("あかいビードロ");
const u8 gText_WhiteFlute2[] = _("しろいビードロ");
const u8 gText_BlackFlute2[] = _("くろいビードロ");
const u8 gText_GlassChair[] = _("ガラスのいす");
const u8 gText_GlassDesk[] = _("ガラスのつくえ");
const u8 gText_TreeckoDollAndPrice[] = _("キモリドール　　　1000まい");
const u8 gText_TorchicDollAndPrice[] = _("アチャモドール　　1000まい");
const u8 gText_MudkipDollAndPrice[] = _("ミズゴロウドール　1000まい");
const u8 gText_50CoinsAndPrice[] = _("　50まい　　1000¥");
const u8 gText_500CoinsAndPrice[] = _("500まい　10000¥");
const u8 gText_Excellent2[] = _("ばつぐん");
const u8 gText_NotSoGood[] = _("あんまり");
const u8 gText_RedShard[] = _("あかいかけら");
const u8 gText_YellowShard[] = _("きいろいかけら");
const u8 gText_BlueShard[] = _("あおいかけら");
const u8 gText_GreenShard[] = _("みどりのかけら");
const u8 gText_BattleFrontier[] = _("バトルフロンティア");
const u8 gText_Right[] = _("みぎ");
const u8 gText_Left[] = _("ひだり");
const u8 gText_TM32AndPrice[] = _("わざマシン32　　1500まい");
const u8 gText_TM29AndPrice[] = _("わざマシン29　　3500まい");
const u8 gText_TM35AndPrice[] = _("わざマシン35　　4000まい");
const u8 gText_TM24AndPrice[] = _("わざマシン24　　4000まい");
const u8 gText_TM13AndPrice[] = _("わざマシン13　　4000まい");
const u8 gText_Cool[] = _("かっこよさ");
const u8 gText_Beauty[] = _("うつくしさ");
const u8 gText_Cute[] = _("かわいさ");
const u8 gText_Smart[] = _("かしこさ");
const u8 gText_Tough[] = _("たくましさ");
const u8 gText_Normal[] = _("ノーマル");
const u8 gText_Super[] = _("スーパー");
const u8 gText_Hyper[] = _("ハイパー");
const u8 gText_Master[] = _("マスター");
const u8 gText_Cool2[] = _("かっこいい");
const u8 gText_Beauty2[] = _("うつくしい");
const u8 gText_Cute2[] = _("かわいい");
const u8 gText_Smart2[] = _("かしこそうな");
const u8 gText_Tough2[] = _("たくましい");
const u8 gText_Items[] = _("どうぐ");
const u8 gText_Key_Items[] = _("たいせつなもの");
const u8 gText_Poke_Balls[] = _("ボール");
const u8 gText_TMs_Hms[] = _("わざマシン");
const u8 gText_Berries2[] = _("きのみ");
const u8 gText_SomeonesPC[] = _("だれかのパソコン");
const u8 gText_LanettesPC[] = _("マユミのパソコン");
const u8 gText_PlayersPC[] = _("{PLAYER}のパソコン");
const u8 gText_HallOfFame[] = _("でんどういり");
const u8 gText_LogOff[] = _("スイッチをきる");
const u8 gText_Opponent[] = _("たいせん　あいて");
const u8 gText_Tourney_Tree[] = _("トーナメントひょう");
const u8 gText_ReadyToStart[] = _("じゅんび　かんりょう");
const u8 gText_NormalRank[] = _("ノーマルランク");
const u8 gText_SuperRank[] = _("スーパーランク");
const u8 gText_HyperRank[] = _("ハイパーランク");
const u8 gText_MasterRank[] = _("マスターランク");
const u8 gText_Single2[] = _("シングル");
const u8 gText_Double2[] = _("ダブル");
const u8 gText_Multi[] = _("マルチ");
const u8 gText_MultiLink[] = _("つうしん　マルチ");
const u8 gText_BattleBag[] = _("バトルバッグ");
const u8 gText_HeldItem[] = _("もたせたどうぐ");
const u8 gText_LinkContest[] = _("つうしんコンテスト");
const u8 gText_AboutE_Mode[] = _("エメラルドモードについて");
const u8 gText_AboutG_Mode[] = _("グローバルモードについて");
const u8 gText_E_Mode[] = _("エメラルドモード");
const u8 gText_G_Mode[] = _("グローバルモード");
const u8 gText_MenuOptionPokedex[] = _("ずかん");
const u8 gText_MenuOptionPokemon[] = _("ポケモン");
const u8 gText_MenuOptionBag[] = _("バッグ");
const u8 gText_MenuOptionPokenav[] = _("ポケナビ");
const u8 gText_Blank[] = _("　　　　　"); // JP uses five full-width spaces here.
const u8 gText_MenuOptionSave[] = _("レポート");
const u8 gText_MenuOptionOption[] = _("せってい");
const u8 gText_MenuOptionExit[] = _("とじる");
const u8 gText_5BP[] = _("　5BP");
const u8 gText_10BP[] = _("10BP");
const u8 gText_15BP[] = _("15BP");
const u8 gText_RedTent[] = _("あかいテント");
const u8 gText_BlueTent[] = _("あおいテント");
const u8 gText_SouthernIsland[] = _("みなみのことう");
const u8 gText_BirthIsland[] = _("たんじょうのしま");
const u8 gText_FarawayIsland[] = _("さいはてのことう");
const u8 gText_NavelRock[] = _("へそのいわ");
const u8 gText_ClawFossil[] = _("ツメのかせき");
const u8 gText_RootFossil[] = _("ねっこのかせき");
const u8 gText_No4[] = _("いいえ　");
const u8 gText_IllBattleNow[] = _("これからしょうぶだ！");
const u8 gText_IWon[] = _("しょうぶにかった！");
const u8 gText_ILost[] = _("しょうぶにまけた！");
const u8 gText_IWontTell[] = _("おしえない");
const u8 gText_TradeCenter[] = _("トレードセンター");
const u8 gText_Colosseum[] = _("コロシアム");
const u8 gText_RecordCorner[] = _("レコードコーナー");
const u8 gText_BerryCrush3[] = _("きのみクラッシュ");
const u8 gText_EmptyLinkService[] = _("ぐるぐるこうかん"); // JP retains the Spin Trade menu text.
const u8 gText_PokemonJump[] = _("ミニポケモンでジャンプ");
const u8 gText_DodrioBerryPicking[] = _("ドードリオのきのみどり");
const u8 gText_BecomeLeader[] = _("リーダーになる");
const u8 gText_JoinGroup[] = _("グループにはいる");
const u8 gText_TwoStyles[] = _("2つのコース");
const u8 gText_Lv50_3[] = _("レベル50");
const u8 gText_OpenLevel2[] = _("オープンレベル");
const u8 gText_MonTypeAndNo[] = _("ポケモンのしゅるいとかず");
const u8 gText_HoldItems[] = _("もたせるどうぐ");
const u8 gText_Symbols2[] = _("シンボル");
const u8 gText_Record3[] = _("たいせんのきろく");
const u8 gText_BattlePts[] = _("バトルポイント");
const u8 gText_TowerInfo[] = _("タワーについて");
const u8 gText_BattleMon[] = _("つれていくポケモン");
const u8 gText_BattleSalon[] = _("バトルサロン");
const u8 gText_MultiLink2[] = _("つうしんマルチ");
const u8 gText_BattleRules[] = _("バトルでの　ちゅうい");
const u8 gText_JudgeMind[] = _("はんてい‘こころ’");
const u8 gText_JudgeSkill[] = _("はんてい‘わざ’");
const u8 gText_JudgeBody[] = _("はんてい‘からだ’");
const u8 gText_Matchup[] = _("くみあわせ");
const u8 gText_TourneyTree[] = _("トーナメントひょう");
const u8 gText_DoubleKO[] = _("ダブルノックアウト");
const u8 gText_BasicRules[] = _("きほんルール");
const u8 gText_SwapPartners[] = _("トレード　あいて");
const u8 gText_SwapNumber[] = _("トレード　かいすう");
const u8 gText_SwapNotes[] = _("トレード　ちゅうい");
const u8 gText_OpenLevel3[] = _("オープンレベル");
const u8 gText_BattleBasics[] = _("たたかいのきほん");
const u8 gText_PokemonNature[] = _("ポケモンのせいかく");
const u8 gText_PokemonMoves[] = _("ポケモンのわざ");
const u8 gText_Underpowered[] = _("ちからをはっきできない");
const u8 gText_WhenInDanger[] = _("ピンチになったら");
const u8 gText_PyramidPokemon[] = _("ピラミッドの　ポケモン");
const u8 gText_PyramidTrainers[] = _("ピラミッドの　トレーナー");
const u8 gText_PyramidMaze[] = _("ピラミッドの　めいろ");
const u8 gText_BattleBag2[] = _("バトルバッグ");
const u8 gText_PokenavAndBag[] = _("ポケナビと　バッグ");
const u8 gText_HeldItems[] = _("もたせた　どうぐ");
const u8 gText_PokemonOrder[] = _("ポケモンの　じゅんばん");
const u8 gText_BattlePokemon[] = _("でてくるポケモン");
const u8 gText_BattleTrainers[] = _("たたかう　トレーナー");
const u8 gText_GoOn[] = _("つづける");
const u8 gText_Record2[] = _("きろくする");
const u8 gText_Rest[] = _("やすむ");
const u8 gText_Retire[] = _("リタイア");

const u8 gText_99TimesPlus[] = _("99かい　いじょう");
const u8 gText_1MinutePlus[] = _("1ぷん　いじょう");
const u8 gText_SpaceSeconds[] = _("びょう");
const u8 gText_SpaceTimes[] = _("かい");
// JP uses a comma as the decimal separator.
const u8 gText_Dot[] = _(","); // Unused
const u8 gText_BigGuy[] = _("おにいちゃん");
const u8 gText_BigGirl[] = _("おねえちゃん");
const u8 gText_Son[] = _("むすこ");
const u8 gText_Daughter[] = _("むすめ");
const u8 gText_BlueFlute[] = _("あおいビードロ");
const u8 gText_YellowFlute[] = _("きいろビードロ");
const u8 gText_RedFlute[] = _("あかいビードロ");
const u8 gText_WhiteFlute[] = _("しろいビードロ");
const u8 gText_BlackFlute[] = _("くろいビードロ");
const u8 gText_PrettyChair[] = _("きれいなイス");
const u8 gText_PrettyDesk[] = _("きれいなつくえ");
const u8 gText_1F[] = _("1かい");
const u8 gText_2F[] = _("2かい");
const u8 gText_3F[] = _("3かい");
const u8 gText_4F[] = _("4かい");
const u8 gText_5F[] = _("5かい");
const u8 gText_6F[] = _("6かい");
const u8 gText_7F[] = _("7かい");
const u8 gText_8F[] = _("8かい");
const u8 gText_9F[] = _("9かい");
const u8 gText_10F[] = _("10かい");
const u8 gText_11F[] = _("11かい");
const u8 gText_B1F[] = _("ビ1かい");
const u8 gText_B2F[] = _("ビ2かい");
const u8 gText_B3F[] = _("ビ3かい");
const u8 gText_B4F[] = _("ビ4かい");
const u8 gText_Rooftop[] = _("おくじょう");

const u8 gText_ElevatorNowOn[] = _("げんざいのフロア");

const u8 gText_BP[] = _("BP");
const u8 gText_EnergyPowder50[] = _("ちからのこな　　{FONT_SMALL}　　50");
const u8 gText_EnergyRoot80[] = _("ちからのねっこ　{FONT_SMALL}　　80");
const u8 gText_HealPowder50[] = _("ばんのうごな　　{FONT_SMALL}　　50");
const u8 gText_RevivalHerb300[] = _("ふっかつそう　　{FONT_SMALL}　300");
const u8 gText_Protein1000[] = _("タウリン　　　　{FONT_SMALL}1000");
const u8 gText_Iron1000[] = _("ブロムヘキシン　{FONT_SMALL}1000");
const u8 gText_Carbos1000[] = _("インドメタシン　{FONT_SMALL}1000");
const u8 gText_Calcium1000[] = _("リゾチウム　　　{FONT_SMALL}1000");
const u8 gText_Zinc1000[] = _("キトサン　　　　{FONT_SMALL}1000");
const u8 gText_HPUp1000[] = _("マックスアップ　{FONT_SMALL}1000");
const u8 gText_PPUp3000[] = _("ポイントアップ　{FONT_SMALL}3000");
const u8 gText_RankingHall[] = _("ランキングホール");
const u8 gText_ExchangeService[] = _("ひきかえサービス");
const u8 gText_LilycoveCity[] = _("ミナモシティ");
const u8 gText_SlateportCity[] = _("カイナシティ");
const u8 gText_CaveOfOrigin[] = _("めざめのほこら");
const u8 gText_MtPyre[] = _("おくりびやま");
const u8 gText_SkyPillar[] = _("そらのはしら");
const u8 gText_DontRemember[] = _("おぼえていない");

const u8 gText_Exit[] = _("やめる");
const u8 gText_ExitFromBox[] = _("ボックスを　しゅうりょうしますか？　");
const u8 gText_WhatDoYouWantToDo[] = _("このボックスを　どうしますか？");
const u8 gText_PleasePickATheme[] = _("どの　テーマにしますか？");
const u8 gText_PickTheWallpaper[] = _("どの　かべがみにしますか？");
const u8 gText_PkmnIsSelected[] = _("{DYNAMIC 0}を　どうしますか？");
const u8 gText_JumpToWhichBox[] = _("どの　ボックスに　ジャンプしますか？");
const u8 gText_DepositInWhichBox[] = _("どの　ボックスに　あずけますか？");
const u8 gText_PkmnWasDeposited[] = _("{DYNAMIC 0}を　あずけました");
const u8 gText_BoxIsFull2[] = _("このボックスは　いっぱいだ！");
const u8 gText_ReleaseThisPokemon[] = _("ほんとうに　にがしますか？");
const u8 gText_PkmnWasReleased[] = _("{DYNAMIC 0}を　そとに　にがしてあげた");
const u8 gText_ByeByePkmn[] = _("ばいばい　{DYNAMIC 0}！");
const u8 gText_MarkYourPkmn[] = _("マーキングしてください");
const u8 gText_ThatsYourLastPkmn[] = _("たたかうポケモンが　いなくなります！");
const u8 gText_YourPartysFull[] = _("てもちが　いっぱいです！");
const u8 gText_YoureHoldingAPkmn[] = _("ポケモンを　つかんだままですよ！");
const u8 gText_WhichOneWillYouTake[] = _("つれていく　ポケモンを　えらんで！");
const u8 gText_YouCantReleaseAnEgg[] = _("タマゴを　にがすことは　できません！");
const u8 gText_ContinueBoxOperations[] = _("ボックスそうさを　つづけますか？");
const u8 gText_PkmnCameBack[] = _("{DYNAMIC 0}は　かえってきた！");
const u8 gText_WasItWorriedAboutYou[] = _("しんぱい　だったのかな⋯⋯");
const u8 gText_FourEllipsesExclamation[] = _("⋯⋯⋯⋯⋯！");
const u8 gText_PleaseRemoveTheMail[] = _("メールを　はずして　ください！");
const u8 gText_GiveToAPkmn[] = _("どうぐを　もたせますか？");
const u8 gText_PlacedItemInBag[] = _("{DYNAMIC 0}を　バッグへいれた！");
const u8 gText_BagIsFull2[] = _("バッグが　いっぱいです！");
const u8 gText_PutItemInBag[] = _("どうぐを　バッグに　いれますか？");
const u8 gText_ItemIsNowHeld[] = _("{DYNAMIC 0}を　もたせた！");
const u8 gText_ChangedToNewItem[] = _("{DYNAMIC 0}と　とりかえた！");
const u8 gText_MailCantBeStored[] = _("メールを　あずかることは　できません！");
const u8 gPCText_Cancel[] = _("やめる　　　");
const u8 gPCText_Store[] = _("あずける　　");
const u8 gPCText_Withdraw[] = _("つれていく　");
const u8 gPCText_Shift[] = _("いれかえる　");
const u8 gPCText_Move[] = _("つかむ　　　");
const u8 gPCText_Place[] = _("ここにおく　");
const u8 gPCText_Summary[] = _("ようすをみる");
const u8 gPCText_Release[] = _("にがす　　　");
const u8 gPCText_Mark[] = _("マーキング　");
const u8 gPCText_Name[] = _("なまえ　　　");
const u8 gPCText_Jump[] = _("ジャンプ");
const u8 gPCText_Wallpaper[] = _("かべがみ　　");
const u8 gPCText_Take[] = _("あずかる");
const u8 gPCText_Give[] = _("もたせる");
const u8 gPCText_Switch[] = _("とりかえる");
const u8 gPCText_Bag[] = _("バッグへ");
const u8 gPCText_Info[] = _("せつめい");
const u8 gPCText_Scenery1[] = _("ふうけい1");
const u8 gPCText_Scenery2[] = _("ふうけい2");
const u8 gPCText_Scenery3[] = _("ふうけい3");
const u8 gPCText_Etcetera[] = _("エトセトラ");
const u8 gPCText_Friends[] = _("だいすき");
const u8 gPCText_Forest[] = _("もり");
const u8 gPCText_City[] = _("シティ");
const u8 gPCText_Desert[] = _("さばく");
const u8 gPCText_Savanna[] = _("サバンナ");
const u8 gPCText_Crag[] = _("いわやま");
const u8 gPCText_Volcano[] = _("かざん");
const u8 gPCText_Snow[] = _("ゆきやま");
const u8 gPCText_Cave[] = _("どうくつ");
const u8 gPCText_Beach[] = _("うみべ");
const u8 gPCText_Seafloor[] = _("かいてい");
const u8 gPCText_River[] = _("かわ");
const u8 gPCText_Sky[] = _("そら");
const u8 gPCText_PolkaDot[] = _("みずたま");
const u8 gPCText_Pokecenter[] = _("ポケセン");
const u8 gPCText_Machine[] = _("きかい");
const u8 gPCText_Simple[] = _("シンプル");
const u8 gText_WhatWouldYouLikeToDo[] = _("なにを　しますか？");
const u8 gText_WithdrawPokemon[] = _("ポケモンを　つれていく");
const u8 gText_DepositPokemon[] = _("ポケモンを　あずける　");
const u8 gText_MovePokemon[] = _("ボックスを　せいりする");
const u8 gText_MoveItems[] = _("どうぐせいり");
const u8 gText_SeeYa[] = _("さようなら");
const u8 gText_WithdrawMonDescription[] = _(
    "ボックスに　あずけている　ポケモンを　\n"
    "てもちに　くわえる　ことが　できます　");
const u8 gText_DepositMonDescription[] = _(
    "てもちの　ポケモンを　　　　　　　　　\n"
    "ボックスに　あずける　ことが　できます");
const u8 gText_MoveMonDescription[] = _(
    "ボックスに　あずけている　ポケモンや　\n"
    "てもちの　ポケモンを　せいり　できます");
const u8 gText_MoveItemsDescription[] = _(
    "ポケモンが　もっている　どうぐを\n"
    "せいり　できます");
const u8 gText_SeeYaDescription[] = _(
    "ひとつ　まえの　メニューに　もどります\n"
    "　　　　　　　　　　　　　　　　　　　");
const u8 gText_JustOnePkmn[] = _(
    "てもちポケモンが　1ひきしかいません！\n"
    "　　　　　　　　　　　　　　　　　　　");
const u8 gText_PartyFull[] = _(
    "てもちポケモンが　いっぱいです！　　　\n"
    "　　　　　　　　　　　　　　　　　　　");
const u8 gText_Box[] = _("ボックス");
const u8 gText_CheckMapOfHoenn[] = _("ホウエンちほうの　マップを　みます");
const u8 gText_CheckPokemonInDetail[] = _("ポケモンを　くわしく　しらべます");
const u8 gText_CallRegisteredTrainer[] = _("とうろくした　ひとを　よびだします");
const u8 gText_CheckObtainedRibbons[] = _("てにいれた　きねんリボンを　みます");
const u8 gText_PutAwayPokenav[] = _("ポケナビを　しまいます");
const u8 gText_NoRibbonWinners[] = _("リボンを　もっている　ポケモンが　いません");
const u8 gText_NoTrainersRegistered[] = _("トレーナーが　とうろく　されていません");
const u8 gText_CheckPartyPokemonInDetail[] = _("てもちポケモンを　くわしく　しらべます");
const u8 gText_CheckAllPokemonInDetail[] = _("すべてのポケモンを　くわしく　しらべます");
const u8 gText_ReturnToPokenavMenu[] = _("ポケナビの　メニューに　もどります");
const u8 gText_FindCoolPokemon[] = _("かっこいい　ポケモンを　みつけます");
const u8 gText_FindBeautifulPokemon[] = _("うつくしい　ポケモンを　みつけます");
const u8 gText_FindCutePokemon[] = _("かわいい　ポケモンを　みつけます");
const u8 gText_FindSmartPokemon[] = _("かしこい　ポケモンを　みつけます");
const u8 gText_FindToughPokemon[] = _("たくましい　ポケモンを　みつけます");
const u8 gText_ReturnToConditionMenu[] = _("コンディションの　メニューに　もどります");
const u8 gText_NumberRegistered[] = _("とうろく　にんずう");
const u8 gText_NumberOfBattles[] = _("たいせん　かいすう");
const u8 gText_Detail[] = _("しょうさい");
const u8 gText_Call2[] = _("よびだす");
const u8 gText_UnusedExit[] = _("やめる");
const u8 gText_CantCallOpponentHere[] = _(
    "ここでは　あいてを　よびだす　ことが\n"
    "できないようだ");
const u8 gText_PokenavMatchCall_Strategy[] = _("さくせん");
const u8 gText_PokenavMatchCall_TrainerPokemon[] = _("もってる　ポケモン");
const u8 gText_PokenavMatchCall_SelfIntroduction[] = _("じこしょうかい");
const u8 gText_Pokenav_ClearButtonList[] = _("　　　　　　　　　　　　　　　　");
const u8 gText_PokenavMap_ZoomedOutButtons[] = _("{A_BUTTON}かくだい　{B_BUTTON}もどる");
const u8 gText_PokenavMap_ZoomedInButtons[] = _("{A_BUTTON}ぜんたい　{B_BUTTON}もどる");
const u8 gText_PokenavCondition_MonListButtons[] = _("{A_BUTTON}コンディションをみる　{B_BUTTON}もどる");
const u8 gText_PokenavCondition_MonStatusButtons[] = _("{A_BUTTON}マーキング　{B_BUTTON}もどる");
const u8 gText_PokenavCondition_MarkingButtons[] = _("{A_BUTTON}マークをえらぶ　{B_BUTTON}やめる");
const u8 gText_PokenavMatchCall_TrainerListButtons[] = _("{A_BUTTON}メニュー　{B_BUTTON}もどる");
const u8 gText_PokenavMatchCall_CallMenuButtons[] = _("{A_BUTTON}けってい　{B_BUTTON}もどる");
const u8 gText_PokenavMatchCall_CheckTrainerButtons[] = _("{B_BUTTON}もどる");
const u8 gText_PokenavRibbons_MonListButtons[] = _("{A_BUTTON}リボンをみる　{B_BUTTON}もどる");
const u8 gText_PokenavRibbons_RibbonListButtons[] = _("{A_BUTTON}しょうさい　{B_BUTTON}もどる");
const u8 gText_PokenavRibbons_RibbonCheckButtons[] = _("{B_BUTTON}もどる");

const u8 gText_NatureSlash[] = _("せいかく/");
const u8 gText_TrainerCloseBy[] = _(
    "ちかくに　いるみたいだから\n"
    "ちょくせつ　あって　はなそう！");
const u8 gText_InParty[] = _("てもちポケモン");
const u8 gText_Number2[] = _("ばんめ");
const u8 gText_Ribbons[] = _("リボン");
const u8 gText_PokemonMaleLv[] = _("{DYNAMIC 0}　{COLOR_HIGHLIGHT_SHADOW 5 1 6}♂{COLOR_HIGHLIGHT_SHADOW 2 1 3}/{LV_2}{DYNAMIC 1}");
const u8 gText_PokemonFemaleLv[] = _("{DYNAMIC 0}　{COLOR_HIGHLIGHT_SHADOW 7 1 8}♀{COLOR_HIGHLIGHT_SHADOW 2 1 3}/{LV_2}{DYNAMIC 1}");
const u8 gText_PokemonNoGenderLv[] = _("{DYNAMIC 0}　　/{LV_2}{DYNAMIC 1}");
const u8 gText_Unknown[] = _("ふめい");
const u8 gText_Call[] = _("よびだし");
const u8 gText_Check[] = _("しょうさい");
const u8 gText_Cancel6[] = _("もどる");
const u8 gText_NumberIndex[] = _("{DYNAMIC 0}ばんめ");
const u8 gText_RibbonsF700[] = _("リボン　{DYNAMIC 0}こ");
const u8 gText_PokemonMaleLv2[] = _("{DYNAMIC 0}　{COLOR_HIGHLIGHT_SHADOW 5 1 6}♂{COLOR_HIGHLIGHT_SHADOW 2 1 3}/{LV_2}{DYNAMIC 1}　{DYNAMIC 2}こ");
const u8 gText_PokemonFemaleLv2[] = _("{DYNAMIC 0}　{COLOR_HIGHLIGHT_SHADOW 7 1 8}♀{COLOR_HIGHLIGHT_SHADOW 2 1 3}/{LV_2}{DYNAMIC 1}　{DYNAMIC 2}こ");
const u8 gText_PokemonNoGenderLv2[] = _("{DYNAMIC 0}　　/{LV_2}{DYNAMIC 1}　{DYNAMIC 2}こ");

const u8 gText_CombineFourWordsOrPhrases[] = _("4つの　ことばを　くみあわせて");
const u8 gText_AndMakeYourProfile[] = _("プロフィールを　つくろう！");
// The JP UI combines the two US prompts into one EOS-terminated string.
const u8 gText_CombineSixWordsAndMakeAMessage[] = _("6つの　ことばで　メッセージを　つくろう！");
// JP-only input constraint; the English UI has no corresponding text entry.
const u8 gText_SevenCharacterWordsPerLine[] = _("7もじの　ことばは　1ぎょうに　2つまで！");
const u8 gText_FindWordsThatDescribeYour[] = _("いまの　きもちに　ぴったりあう");
const u8 gText_FeelingsRightNow[] = _("ことばを　みつけよう！");
const u8 gText_WithFourPhrases[] = _("4つの　ことばで"); // Unused
const u8 gText_CombineNineWordsOrPhrases[] = _("9つの　ことばを　くみあわせて");
const u8 gText_AndMakeAMessage2[] = _("メッセージを　つくろう！");
const u8 gText_ChangeJustOneWordOrPhrase[] = _("ことばを　1つだけ　いれかえて");
const u8 gText_AndImproveTheBardsSong[] = _("オヤジのうたを　よくして　あげよう！");
const u8 gText_YourProfile[] = _("プロフィールは");
const u8 gText_YourFeelingAtTheBattlesStart[] = _("たいせんが　はじまるときの　きもちは");
const u8 gText_WhatYouSayIfYouWin[] = _("たいせんに　かったときの　あいさつは");
const u8 gText_WhatYouSayIfYouLose[] = _("たいせんに　まけたときの　あいさつは");
const u8 gText_TheAnswer[] = _("こたえは");
const u8 gText_TheMailMessage[] = _("メールに　のせる　メッセージは");
const u8 gText_TheMailSalutation[] = _("はがきに　のせる　あいさつは"); // Unused
const u8 gText_TheBardsSong2[] = _("あたらしい　うたは");
const u8 gText_CombineTwoWordsOrPhrases[] = _("2つの　ことばを　くみあわせて");
const u8 gText_AndMakeATrendySaying[] = _("はやらせたい　ことばを　つくろう！");
const u8 gText_TheTrendySaying[] = _("はやらせたい　ことばは");
const u8 gText_IsAsShownOkay[] = _("これで　いいですか？");
const u8 gText_CombineTwoWordsOrPhrases2[] = _("2つの　ことばを　くみあわせて");
const u8 gText_ToTeachHerAGoodSaying[] = _("いい　ことばを　おしえてあげよう！");
const u8 gText_FindWordsWhichFit[] = _("トレーナーの　イメージに");
const u8 gText_TheTrainersImage[] = _("ぴったりの　ことばを　みつけよう！");
const u8 gText_TheImage[] = _("イメージは");
const u8 gText_OutOfTheListedChoices[] = _("ことばの　なかから");
const u8 gText_SelectTheAnswerToTheQuiz[] = _("クイズの　こたえを　えらぼう！");
const u8 gText_AndCreateAQuiz[] = _("クイズを　つくろう！");
const u8 gText_PickAWordOrPhraseAnd[] = _("ことばの　なかから　ひとつを　えらんで");
const u8 gText_SetTheQuizAnswer[] = _("クイズの　こたえを　つくろう！");
const u8 gText_TheAnswerColon[] = _("こたえは");
const u8 gText_TheQuizColon[] = _("クイズは"); // Unused
const u8 gText_ApprenticePhrase[] = _("でしの　きめゼリフは");
// Easy Chat prompts retain the JP text boundaries and original ROM order.
const u8 gText_QuitEditing[] = _("へんしゅうを　やめますか？");
const u8 gText_StopGivingPkmnMail[] = _("メールを　もたせるのを　やめますか？");
const u8 gText_AndFillOutTheQuestionnaire[] = _("ショップの　アンケートに　こたえよう！");
const u8 gText_LetsReplyToTheInterview[] = _("インタビューに　こたえよう！");
const u8 gText_AllTextBeingEditedWill[] = _("へんしゅうちゅうの　ことばを");
const u8 gText_BeDeletedThatOkay[] = _("ぜんぶ　けしても　いいですか？");
const u8 gText_QuitEditing2[] = _("へんしゅうを　やめますか？"); // Unused
const u8 gText_EditedTextWillNotBeSaved[] = _("へんしゅうした　ことばは　ほぞん"); // Unused
const u8 gText_IsThatOkay[] = _("されませんが　いいですか？"); // Unused
const u8 gText_PleaseEnterPhraseOrWord[] = _("なにか　ことばを　いれてください！"); // Unused
const u8 gText_EntireTextCantBeDeleted[] = _("ことばを　ぜんぶ　けすことは　できません！");
const u8 gText_OnlyOnePhrase[] = _("かえられる　ことばは　1つ　までです！");
const u8 gText_OriginalSongWillBeUsed[] = _("うたを　もとに　もどします！");
const u8 gText_ThatsTrendyAlready[] = _("それは　もう　はやっています！"); // Unused
const u8 gText_CombineTwoWordsOrPhrases3[] = _("2つの　ことばを　くみあわせてください！");
const u8 gText_QuitGivingInfo[] = _("ことばを　おしえるのを　やめますか？"); // Unused
const u8 gText_StopGivingPkmnMail2[] = _("メールを　もたせるのを　やめますか？"); // Unused
const u8 gText_CreateAQuiz2[] = _("もんだいを　つくってください！"); // Unused
const u8 gText_SetTheAnswer[] = _("こたえを　えらんでください！"); // Unused
const u8 gText_CancelSelection[] = _("もとにもどして　いいですか？"); // Unused
const u8 gText_Profile[] = _("プロフィール");
const u8 gText_AtTheBattlesStart[] = _("たいせんが　はじまるとき");
const u8 gText_UponWinningABattle[] = _("たいせんに　かったとき");
const u8 gText_UponLosingABattle[] = _("たいせんに　まけたとき");
const u8 gText_TheBardsSong[] = _("オヤジのうた");
const u8 gText_WhatsHipAndHappening[] = _("はやっている　ものは？");
const u8 gText_Interview[] = _("インタビュー");
const u8 gText_GoodSaying[] = _("いい　ことば");
const u8 gText_FansQuestion[] = _("ファンのしつもん");
const u8 gJPText_WhatIsTheQuizAnswer[] = _("クイズの　こたえは？"); // Unused
const u8 gText_ApprenticesPhrase[] = _("でしの　きめゼリフ");
const u8 gText_Questionnaire[] = _("アンケート");

// JP stores the kana keyboard between the Easy Chat prompts.
const u8 gText_EasyChatKeyboard_Hiragana1[] = _("あいうえお　なにぬねの　やゆよ　わ");
const u8 gText_EasyChatKeyboard_Hiragana2[] = _("かきくけこ　はひふへほ　そのた");
const u8 gText_EasyChatKeyboard_Hiragana3[] = _("さしすせそ　まみむめも");
const u8 gText_EasyChatKeyboard_Hiragana4[] = _("たちつてと　らりるれろ");

// The remaining Easy Chat prompts follow immediately in the JP ROM.
const u8 gText_YouCannotQuitHere[] = _("ここでは　とちゅうで");
const u8 gText_SectionMustBeCompleted[] = _("やめることは　できません！");
const u8 gText_F700sQuiz[] = _("{DYNAMIC 0}さんの　クイズ");
const u8 gText_Lady[] = _("おねえ");
const u8 gText_AfterYouHaveReadTheQuiz[] = _("もんだいを　よんだら");
const u8 gText_QuestionPressTheAButton[] = _("Aボタンを　おしてね！");
const u8 gText_TheQuizAnswerIs[] = _("クイズの　こたえは？");
const u8 gText_LikeToQuitQuiz[] = _("クイズの　チャレンジを");
const u8 gText_ChallengeQuestionMark[] = _("あきらめますか？");
const u8 gText_IsThisQuizOK[] = _("クイズは　これで　いいですか？");
const u8 gText_CreateAQuiz[] = _("もんだいを　つくってください！");
const u8 gText_SelectTheAnswer[] = _("こたえを　えらんでください！");
const u8 gText_LyricsCantBeDeleted[] = _("かしを　けすことは　できません！");
const u8 gText_PokemonLeague[] = _("ポケモン　リーグ");
const u8 gText_PokemonCenter[] = _("ポケモンセンター");
const u8 gText_GetsAPokeBlockQuestion[] = _("に　ポロックを　あげますか？");
const u8 gText_Coolness[] = _("かっこよさ");
const u8 gText_Beauty3[] = _("うつくしさ");
const u8 gText_Cuteness[] = _("かわいさ");
const u8 gText_Smartness[] = _("かしこさ");
const u8 gText_Toughness[] = _("たくましさ");

const u8 gText_WasEnhanced[] = _("に　みがきが　かかった！");

const u8 gText_NothingChanged[] = _("なにも　かわらなかった！");

const u8 gText_WontEatAnymore[] = _("もう　これいじょう　たべない　みたい⋯");

const u8 gText_SaveFailedCheckingBackup[] = _(
    "レポートの　かきこみに　しっぱいしました\n"
    "バックアップカートリッジの　けんさをします\n"
    "しばらくおまちください{COLOR 4}“1ふんほど　かかります”");

const u8 gText_BackupMemoryDamaged[] = _(
    "バックアップきのうの　こしょう　または　じゅみょうが\n"
    "きました。セーブすることは　できませんが　このまま\n"
    "ゲームを　あそぶことはできます");

const u8 gText_GamePlayCannotBeContinued[] = _(
    "{COLOR 4}“このまま　ぼうけんをつづけることは　できません\n"
    "タイトルに　もどります”");

const u8 gText_CheckCompleted[] = _(
    "けんさが　しゅうりょうしました！\n"
    "もういちど　レポートを　かきこみます\n"
    "しばらくおまちください");

const u8 gText_SaveCompleteGameCannotContinue[] = _(
    "レポートの　かきこみは　しゅうりょうしました\n"
    "{COLOR 4}“このまま　ぼうけんをつづけることは　できません\n"
    "タイトルに　もどります”");

const u8 gText_SaveCompletePressA[] = _(
    "レポートの　かきこみは　しゅうりょうしました\n"
    "{COLOR 4}“Aボタンを　おしてください”");

const u8 gText_Ferry[] = _("れんらくせん");

const u8 gText_SecretBase[] = _("ひみつきち");

const u8 gText_Hideout[] = _("アジト");

const u8 gText_ResetRTCConfirmCancel[] = _(
    "RTCを　リセットします\n"
    "Aで　けってい　Bで　キャンセル");

const u8 gText_PresentTime[] = _("げんざいの　ゲームない　じかん");

const u8 gText_PreviousTime[] = _("ぜんかいの　ゲームない　じかん");

const u8 gText_PleaseResetTime[] = _("じかんを　さいせってい　してください");

const u8 gText_ClockHasBeenReset[] = _(
    "じかんを　さいせってい　しました！\n"
    "レポートを　かいています　おまちください");

const u8 gText_SaveCompleted[] = _("レポートを　かきこみました！");

const u8 gText_SaveFailed[] = _(
    "レポートの　かきこみに\n"
    "しっぱい　しました⋯");

const u8 gText_NoSaveFileCantSetTime[] = _(
    "レポートが　ないので\n"
    "じかんの　せっていは　できません！");

const u8 gText_InGameClockUsable[] = _(
    "ゲームない　じかんの　しゅうせい　システムが\n"
    "つかえる　ように　なりました！");

const u8 gText_Slots[] = _("スロット");

const u8 gText_Roulette[] = _("ルーレット");

const u8 gText_Good[] = _("いい");

const u8 gText_VeryGood[] = _("おいしい");

const u8 gText_Excellent[] = _("さいこう");

const u8 gText_SoSo[] = _("いまいち");

const u8 gText_Bad[] = _("まずい");

const u8 gText_TheWorst[] = _("さいあく");

const u8 gText_Spicy2[] = _("から");

const u8 gText_Dry2[] = _("しぶ");

const u8 gText_Sweet2[] = _("あま");

const u8 gText_Bitter2[] = _("にが");

const u8 gText_Sour2[] = _("すっぱ");

const u8 gText_Single[] = _("シングル");

const u8 gText_Double[] = _("ダブル");

const u8 gText_Jackpot[] = _("とく");
const u8 gText_0Pts[] = _("　　0てん");
const u8 gText_10Pts[] = _("　10てん");
const u8 gText_20Pts[] = _("　20てん");
const u8 gText_30Pts[] = _("　30てん");
const u8 gText_40Pts[] = _("　40てん");
const u8 gText_50Pts[] = _("　50てん");
const u8 gText_60Pts[] = _("　60てん");
const u8 gText_70Pts[] = _("　70てん");
const u8 gText_80Pts[] = _("　80てん");
const u8 gText_90Pts[] = _("　90てん");
const u8 gText_100Pts[] = _("100てん");
const u8 gText_QuestionMark[] = _("　　？");

const u8 gText_KissPoster16BP[] = _("キッスポスター　　　16BP");
const u8 gText_KissCushion32BP[] = _("キッスクッション　　32BP");
const u8 gText_SmoochumDoll32BP[] = _("ムチュールドール　　32BP");
const u8 gText_TogepiDoll48BP[] = _("トゲピードール　　　48BP");
const u8 gText_MeowthDoll48BP[] = _("ニャースドール　　　48BP");
const u8 gText_ClefairyDoll48BP[] = _("ピッピドール　　　　48BP");
const u8 gText_DittoDoll48BP[] = _("メタモンドール　　　48BP");
const u8 gText_CyndaquilDoll80BP[] = _("ヒノアラシドール　　80BP");
const u8 gText_ChikoritaDoll80BP[] = _("チコリータドール　　80BP");
const u8 gText_TotodileDoll80BP[] = _("ワニノコドール　　　80BP");
const u8 gText_LaprasDoll128BP[] = _("ラプラスドール　　128BP");
const u8 gText_SnorlaxDoll128BP[] = _("カビゴンドール　　128BP");
const u8 gText_VenusaurDoll256BP[] = _("フシギバナドール　256BP");
const u8 gText_CharizardDoll256BP[] = _("リザードンドール　256BP");
const u8 gText_BlastoiseDoll256BP[] = _("カメックスドール　256BP");

const u8 gText_Protein1BP[] = _("タウリン　　　　　　　1BP");
const u8 gText_Calcium1BP[] = _("リゾチウム　　　　　　1BP");
const u8 gText_Iron1BP[] = _("ブロムヘキシン　　　　1BP");
const u8 gText_Zinc1BP[] = _("キトサン　　　　　　　1BP");
const u8 gText_Carbos1BP[] = _("インドメタシン　　　　1BP");
const u8 gText_HpUp1BP[] = _("マックスアップ　　　　1BP");

const u8 gText_Leftovers48BP[] = _("たべのこし　　　　　48BP");
const u8 gText_WhiteHerb48BP[] = _("しろいハーブ　　　　48BP");
const u8 gText_QuickClaw48BP[] = _("せんせいのツメ　　　48BP");
const u8 gText_MentalHerb48BP[] = _("メンタルハーブ　　　48BP");
const u8 gText_BrightPowder64BP[] = _("ひかりのこな　　　　64BP");
const u8 gText_ChoiceBand64BP[] = _("こだわりハチマキ　　64BP");
const u8 gText_KingsRock64BP[] = _("おうじゃのしるし　　64BP");
const u8 gText_FocusBand64BP[] = _("きあいのハチマキ　　64BP");
const u8 gText_ScopeLens64BP[] = _("ピントレンズ　　　　64BP");

const u8 gText_Softboiled16BP[] = _("タマゴうみ　　　　16BP");
const u8 gText_SeismicToss24BP[] = _("ちきゅうなげ　　　24BP");
const u8 gText_DreamEater24BP[] = _("ゆめくい　　　　　24BP");
const u8 gText_MegaPunch24BP[] = _("メガトンパンチ　　24BP");
const u8 gText_MegaKick48BP[] = _("メガトンキック　　48BP");
const u8 gText_BodySlam48BP[] = _("のしかかり　　　　48BP");
const u8 gText_RockSlide48BP[] = _("いわなだれ　　　　48BP");
const u8 gText_Counter48BP[] = _("カウンター　　　　48BP");
const u8 gText_ThunderWave48BP[] = _("でんじは　　　　　48BP");
const u8 gText_SwordsDance48BP[] = _("つるぎのまい　　　48BP");
const u8 gText_DefenseCurl16BP[] = _("まるくなる　　　　16BP");
const u8 gText_Snore24BP[] = _("いびき　　　　　　24BP");
const u8 gText_MudSlap24BP[] = _("どろかけ　　　　　24BP");
const u8 gText_Swift24BP[] = _("スピードスター　　24BP");
const u8 gText_IcyWind24BP[] = _("こごえるかぜ　　　24BP");
const u8 gText_Endure48BP[] = _("こらえる　　　　　48BP");
const u8 gText_PsychUp48BP[] = _("じこあんじ　　　　48BP");
const u8 gText_IcePunch48BP[] = _("れいとうパンチ　　48BP");
const u8 gText_ThunderPunch48BP[] = _("かみなりパンチ　　48BP");
const u8 gText_FirePunch48BP[] = _("ほのおのパンチ　　48BP");

const u8 gText_PkmnFainted_FldPsn[] = _(
    "{STR_VAR_1}は\n"
    "ちからつきた\p");

const u8 gText_Marco[] = _("コウジ");

const u8 gText_TrainerCardName[] = _("なまえ");
const u8 gText_TrainerCardIDNo[] = _("IDNo,");
const u8 gText_TrainerCardMoney[] = _("おこづかい");
const u8 gText_PokeDollar[] = _("¥"); // Unused
const u8 gText_TrainerCardPokedex[] = _("ポケモンずかん");
const u8 gText_EmptyString6[] = _("ひき"); // JP Trainer Card caught-Pokémon suffix.
const u8 gText_Colon2[] = _(":");
const u8 gText_Points[] = _("てん"); // Unused

const u8 gText_TrainerCardTime[] = _("プレイじかん");
const u8 gJPText_BattlePoints[] = _("ゲームポイント"); // Unused
const u8 gText_Var1sTrainerCard[] = _("のトレーナーカード");
const u8 gText_HallOfFameDebut[] = _("はじめてのでんどういり　");
const u8 gText_LinkBattles[] = _("つうしんたいせん");
const u8 gText_LinkCableBattles[] = _("ケーブルたいせん");

const u8 gText_WinsLosses[] = _("かち　　　　　まけ");
const u8 gText_PokemonTrades[] = _("ポケモンつうしんこうかん");
const u8 gText_UnionTradesAndBattles[] = _("ユニオンたいせんとこうかん");
const u8 gText_BerryCrush[] = _("きのみクラッシュ");
const u8 gText_WaitingTrainerFinishReading[] = _(
    "あいてが　カードを　みおわるのを\n"
    "まっています");
const u8 gText_PokeblocksWithFriends[] = _("ともだちと　つくった　ポロック");
const u8 gText_NumPokeblocks[] = _("{STR_VAR_1}{COLOR 2}{SHADOW 3}こ");
const u8 gText_WonContestsWFriends[] = _("ともだちとコンテスト　ゆうしょう");
const u8 gText_BattlePtsWon[] = _("かちとった　バトルポイント");
const u8 gText_NumBP[] = _("{STR_VAR_1}{COLOR 2}{SHADOW 3}BP");

// Japanese Trainer Cards combine this header with its two column labels.
const u8 gJPText_BattleTowerWinsStraightHeader[] = _("バトルタワー　　かち　　　　　　かちぬき");

const u8 gText_WinsStraight[] = _("{STR_VAR_1}　　　　　　{STR_VAR_2}");
const u8 gText_BattleTower[] = _("バトルタワー");
const u8 gText_BattleDome[] = _("バトルドーム");
const u8 gText_BattlePalace[] = _("バトルパレス");
const u8 gText_BattleFactory[] = _("バトルファクトリー");
const u8 gText_BattleArena[] = _("バトルアリーナ");
const u8 gText_BattlePike[] = _("バトルチューブ");
const u8 gText_BattlePyramid[] = _("バトルピラミッド");
ALIGNED(4) const u8 gText_FacilitySingle[] = _("{STR_VAR_1}　シングル");
const u8 gText_FacilityDouble[] = _("{STR_VAR_1}　ダブル");
ALIGNED(4) const u8 gText_FacilityMulti[] = _("{STR_VAR_1}　マルチ");
ALIGNED(4) const u8 gText_FacilityLink[] = _("{STR_VAR_1}　つうしん");
const u8 gText_Facility[] = _("{STR_VAR_1}");

const u8 gText_Give[] = _("もたせるべき");
const u8 gText_NoNeed[] = _("もたせない");
const u8 gText_ColorLightShadowDarkGray[] = _("{COLOR 3}{SHADOW 2}");
const u8 gText_ColorBlue[] = _("{COLOR 8}");

// The final 0xFF is the COLOR parameter and also the StringCopy terminator.
// __() is required here so that charmap_jp does not append a second EOS.
const u8 gText_ColorTransparent[] = __("{HIGHLIGHT 0}{COLOR 255}");

const u8 gText_CDot[] = _("C,");
const u8 gText_BDot[] = _("B,");
const u8 gText_AnnouncingResults[] = _("けっか　はっぴょう！");
const u8 gText_PreliminaryResults[] = _("1じしんさの　けっか！");
const u8 gText_Round2Results[] = _("2じしんさの　けっか！");
const u8 gText_ContestantsMonWon[] = _("ゆうしょう！　{STR_VAR_1}の　{STR_VAR_2}！");
const u8 gText_CommunicationStandby[] = _("つうしんたいきちゅう");
const u8 gText_ColorDarkGray[] = _("{COLOR 0x02}");
const u8 gText_ColorDynamic6WhiteDynamic5[] = _("{COLOR_HIGHLIGHT_SHADOW 0x0F 0x01 0x0E}");

const u8 gText_HealthboxNickname[] = _("{HIGHLIGHT DARK_GRAY}");
const u8 gText_EmptySpace2[] = _("　");
const u8 gText_HealthboxGender_Male[] = _("{COLOR DYNAMIC_COLOR2}♂");
const u8 gText_HealthboxGender_Female[] = _("{COLOR DYNAMIC_COLOR1}♀");
const u8 gText_HealthboxGender_None[] = _("{COLOR DYNAMIC_COLOR2}");

// Union Room Chat keyboard
const u8 gText_UnionRoomChatKeyboard_Hiragana1[] = _("あいうえお");
const u8 gText_UnionRoomChatKeyboard_Hiragana2[] = _("かきくけこ");
const u8 gText_UnionRoomChatKeyboard_Hiragana3[] = _("さしすせそ");
const u8 gText_UnionRoomChatKeyboard_Hiragana4[] = _("たちつてと");
const u8 gText_UnionRoomChatKeyboard_Hiragana5[] = _("なにぬねの");
const u8 gText_UnionRoomChatKeyboard_Hiragana6[] = _("はひふへほ");
const u8 gText_UnionRoomChatKeyboard_Hiragana7[] = _("まみむめも");
const u8 gText_UnionRoomChatKeyboard_Hiragana8[] = _("やゆよ！？");
const u8 gText_UnionRoomChatKeyboard_Hiragana9[] = _("らりるれろ");
const u8 gText_UnionRoomChatKeyboard_Hiragana10[] = _("わをんー　");
const u8 gText_UnionRoomChatKeyboard_Katakana1[] = _("アイウエオ");
const u8 gText_UnionRoomChatKeyboard_Katakana2[] = _("カキクケコ");
const u8 gText_UnionRoomChatKeyboard_Katakana3[] = _("サシスセソ");
const u8 gText_UnionRoomChatKeyboard_Katakana4[] = _("タチツテト");
const u8 gText_UnionRoomChatKeyboard_Katakana5[] = _("ナニヌネノ");
const u8 gText_UnionRoomChatKeyboard_Katakana6[] = _("ハヒフヘホ");
const u8 gText_UnionRoomChatKeyboard_Katakana7[] = _("マミムメモ");
const u8 gText_UnionRoomChatKeyboard_Katakana8[] = _("ヤユヨ！？");
const u8 gText_UnionRoomChatKeyboard_Katakana9[] = _("ラリルレロ");
const u8 gText_UnionRoomChatKeyboard_Katakana10[] = _("ワヲンー　");
const u8 gText_UnionRoomChatKeyboard_ABCDE[] = _("ABCDE");
const u8 gText_UnionRoomChatKeyboard_FGHIJ[] = _("FGHIJ");
const u8 gText_UnionRoomChatKeyboard_KLMNO[] = _("KLMNO");
const u8 gText_UnionRoomChatKeyboard_PQRST[] = _("PQRST");
const u8 gText_UnionRoomChatKeyboard_UVWXY[] = _("UVWXY");
const u8 gText_UnionRoomChatKeyboard_Z[] = _("Z·⋯　　");
const u8 gText_UnionRoomChatKeyboard_01234Upper[] = _("01234");
const u8 gText_UnionRoomChatKeyboard_56789Upper[] = _("56789");

// Union Room Chat keyboard emojis
const u8 gText_UnionRoomChatKeyboard_Emoji1[] = _("{EMOJI_MISCHIEVOUS}{EMOJI_HAPPY}{EMOJI_ANGRY}{EMOJI_SURPRISED}{EMOJI_BIGANGER}");
const u8 gText_UnionRoomChatKeyboard_Emoji2[] = _("{EMOJI_BIGSMILE}{EMOJI_EVIL}{EMOJI_NEUTRAL}{EMOJI_TIRED}{EMOJI_SHOCKED}");
const u8 gText_UnionRoomChatKeyboard_Emoji3[] = _("{EMOJI_LEAF}{EMOJI_FIRE}{EMOJI_WATER}{EMOJI_BOLT}{EMOJI_BALL}");
const u8 gText_UnionRoomChatKeyboard_Emoji4[] = _("♂♀{EMOJI_LEFT_PAREN}{EMOJI_RIGHT_PAREN}{EMOJI_TILDE}");
const u8 gText_UnionRoomChatKeyboard_Emoji5[] = _("{EMOJI_LEFT_EYE}{EMOJI_RIGHT_EYE}{EMOJI_SMALLWHEEL}{EMOJI_SPHERE}{EMOJI_IRRITATED}");
const u8 gText_UnionRoomChatKeyboard_Emoji6[] = _("{EMOJI_SPIRAL}{EMOJI_BIGWHEEL}{EMOJI_TONGUE}{EMOJI_ACUTE}{EMOJI_GRAVE}");
const u8 gText_UnionRoomChatKeyboard_Emoji7[] = _("{EMOJI_RIGHT_FIST}{EMOJI_LEFT_FIST}{EMOJI_TRIANGLE_OUTLINE}{EMOJI_UNION}{EMOJI_GREATER_THAN}");
const u8 gText_UnionRoomChatKeyboard_Emoji8[] = _("{EMOJI_CIRCLE}{EMOJI_TRIANGLE}{EMOJI_SQUARE}{EMOJI_HEART}{EMOJI_MOON}");
const u8 gText_UnionRoomChatKeyboard_Emoji9[] = _("{EMOJI_NOTE}{EMOJI_PLUS}{EMOJI_MINUS}{EMOJI_EQUALS}{EMOJI_PIPE}");
const u8 gText_UnionRoomChatKeyboard_Emoji10[] = _("{EMOJI_HIGHBAR}{UNDERSCORE}{EMOJI_SEMICOLON}:　");

const u8 gText_Hiragana[] = _("ひらがな");
const u8 gText_Katakana[] = _("カタカナ");
const u8 gText_ABC[] = _("ABC");
const u8 gText_Symbols[] = _("きごう");
const u8 gText_Register2[] = _("とうろく");
const u8 gText_Exit2[] = _("とじる");
const u8 gText_QuitChatting[] = _("チャットを　やめますか？");
const u8 gText_RegisterTextWhere[] = _("どこに　とうろくしますか？");
const u8 gText_RegisterTextHere[] = _("ここに　とうろくしますか？");
const u8 gText_InputText[] = _("ことばを　いれて　ください！");
const u8 gText_F700JoinedChat[] = _("{DYNAMIC 0}さんが　さんかしました！");
const u8 gText_F700LeftChat[] = _("{DYNAMIC 0}さんが　ぬけました");
const u8 gJPText_PlayersXPokemon[] = _("{DYNAMIC 0}の{DYNAMIC 1}ひきめ:");
const u8 gJPText_PlayersXPokmonDoesNotExist[] = _("{DYNAMIC 0}の{DYNAMIC 1}ひきめは　いません");
const u8 gText_ExitingChat[] = _(
    "さんかしゃが　いなくなったので\n"
    "しゅうりょうします！");
const u8 gText_LeaderLeftEndingChat[] = _(
    "リーダーの　{DYNAMIC 0}さんが\n"
    "ぬけたので　かいさんします！");
const u8 gText_RegisteredTextChangedOKToSave[] = _(
    "とうろくが　かわりました\n"
    "ポケモンレポートに　かきこみますか？");
const u8 gText_AlreadySavedFile_Chat[] = _(
    "まえに　かかれた　レポートに\n"
    "うえから　かいても　いいですか？");
const u8 gText_SavingDontTurnOff_Chat[] = _(
    "ポケモンレポートに　かきこんでいます\n"
    "でんげんを　きらないで　ください");
const u8 gText_PlayerSavedGame_Chat[] = _(
    "{DYNAMIC 0}　は\n"
    "レポートに　しっかり　かきのこした！");
const u8 gText_IfLeaderLeavesChatEnds[] = _(
    "リーダーが　やめると　かいさん\n"
    "になりますが　よろしいですか？");
const u8 gText_Hello[] = _("こんにちは");
const u8 gText_Pokemon2[] = _("ポケモン");
const u8 gText_Trade[] = _("こうかん");
const u8 gText_Battle[] = _("たいせん");
const u8 gText_Lets[] = _("しよう！");
const u8 gText_Ok[] = _("OK！");
const u8 gText_Sorry[] = _("ごめん⋯");
const u8 gText_YaySmileEmoji[] = _("わーい{EMOJI_BIGSMILE}");
const u8 gText_ThankYou[] = _("サンキュー");
const u8 gText_ByeBye[] = _("バイバイ！");
const u8 gText_MatchCallSteven_Strategy[] = _("あいての　じゃくてんを　つく！");
const u8 gText_MatchCallSteven_Pokemon[] = _("さいきょうの　はがねポケモン");
const u8 gText_MatchCallSteven_Intro1_BeforeMeteorFallsBattle[] = _("めずらしい　いしの　ためなら");
const u8 gText_MatchCallSteven_Intro2_BeforeMeteorFallsBattle[] = _("たきだって　のぼって　いくよ");
const u8 gText_MatchCallSteven_Intro1_AfterMeteorFallsBattle[] = _("けっきょく　ボクが　いちばん");
const u8 gText_MatchCallSteven_Intro2_AfterMeteorFallsBattle[] = _("つよくて　すごいんだよね");
const u8 gText_MatchCallBrendan_Strategy[] = _("ポケモンの　ちしきで　しょうぶ");
const u8 gText_MatchCallBrendan_Pokemon[] = _("いろんな　ポケモンを　つかうぜ");
const u8 gText_MatchCallBrendan_Intro1[] = _("とうさんより　すごい　ポケモン");
const u8 gText_MatchCallBrendan_Intro2[] = _("はかせに　なって　みせるさ！");
const u8 gText_MatchCallMay_Strategy[] = _("しょうぶは　とくいじゃないかも");
const u8 gText_MatchCallMay_Pokemon[] = _("どんな　ポケモンでも　つかうわ");
const u8 gText_MatchCallMay_Intro1[] = _("ポケモン　つれて　おとうさんの");
const u8 gText_MatchCallMay_Intro2[] = _("けんきゅうを　おてつだい！");

const u8 gText_HatchedFromEgg[] = _(
    "タマゴが　かえって\n"
    "{STR_VAR_1}が　うまれた！");
const u8 gText_NicknameHatchPrompt[] = _(
    "うまれた　{STR_VAR_1}に\n"
    "ニックネームを　つけますか？");

ALIGNED(4) const u8 gText_ReadyPickBerry[] = _(
    "きのみクラッシュを　はじめます\n"
    "つかう　きのみを　えらんでください\p");
ALIGNED(4) const u8 gText_WaitForAllChooseBerry[] = _(
    "ほかの　メンバーが　きのみを\n"
    "えらぶまで　おまちください");
ALIGNED(4) const u8 gText_EndedWithXUnitsPowder[] = _(
    "{PAUSE_MUSIC}{PLAY_BGM MUS_LEVEL_UP}サラサラな　こなが\n"
    "{STR_VAR_1}　できた！{RESUME_MUSIC}\p"
    "ごうけいで　こなの　りょうが\n"
    "{STR_VAR_2}　になった！\p");
ALIGNED(4) const u8 gText_RecordingGameResults[] = _(
    "ゲームの　けっかを\n"
    "ポケモンレポートに　かきこんでいます\l"
    "しばらく　おまちください");
ALIGNED(4) const u8 gText_PlayBerryCrushAgain[] = _(
    "きのみクラッシュで　もういちど\n"
    "あそびますか？");
ALIGNED(4) const u8 gText_YouHaveNoBerries[] = _(
    "つかう　きのみが　ありません\n"
    "ゲームを　しゅうりょうします");
ALIGNED(4) const u8 gText_MemberDroppedOut[] = _(
    "ぬけた　メンバーが　いるので\n"
    "ゲームを　しゅうりょうします");
ALIGNED(4) const u8 gText_TimesUpNoGoodPowder[] = _(
    "じかんぎれ　です\p"
    "よいこな　が\n"
    "できあがり　ませんでした\p");
ALIGNED(4) const u8 gText_CommunicationStandby2[] = _("つうしんたいきちゅう");
ALIGNED(4) const u8 gText_1DotBlueF700[] = _("1,{COLOR 8}{SHADOW 9}{DYNAMIC 0}");
ALIGNED(4) const u8 gText_1DotF700[] = _("1,{DYNAMIC 0}");
ALIGNED(4) const u8 gText_SpaceTimes2[] = _("かい");
ALIGNED(4) const u8 gText_XDotY[] = _("{STR_VAR_1},{STR_VAR_2}");
ALIGNED(4) const u8 gText_Var1Berry[] = _("{STR_VAR_1}のみ");
ALIGNED(4) const u8 gText_TimeColon[] = _("じかん");
ALIGNED(4) const u8 gText_PressingSpeed[] = _("おすはやさ");
ALIGNED(4) const u8 gText_Silkiness[] = _("サラサラぐあい");
ALIGNED(4) const u8 gText_StrVar1[] = _("{STR_VAR_1}");
ALIGNED(4) const u8 gText_SpaceMin[] = _("ふん");
ALIGNED(4) const u8 gText_XDotY2[] = _("{STR_VAR_1},{STR_VAR_2}");
ALIGNED(4) const u8 gText_SpaceSec[] = _("びょう");
ALIGNED(4) const u8 gText_XDotY3[] = _("{STR_VAR_1},{STR_VAR_2}");
ALIGNED(4) const u8 gText_TimesPerSec[] = _("かい/びょう");
ALIGNED(4) const u8 gText_Var1Percent[] = _("{STR_VAR_1}パーセント");
ALIGNED(4) const u8 gText_PressesRankings[] = _("おした　かいすう　ランキング");
ALIGNED(4) const u8 gText_CrushingResults[] = _("つぶした　けっか");
ALIGNED(4) const u8 gText_NeatnessRankings[] = _("ていねいさ　ランキング");
ALIGNED(4) const u8 gText_CoopRankings[] = _("たすけあい　ランキング");
ALIGNED(4) const u8 gText_PressingPowerRankings[] = _("おすつよさ　ランキング");
// JP also aligns the final two ranking labels; the last slot has three zero pad bytes.
ALIGNED(4) const u8 gText_BerryCrush2[] = _("きのみクラッシュ");
ALIGNED(4) const u8 gText_PressingSpeedRankings[16] = _("おすはやさ　ランキング！");

const u8 gText_Var1Players[] = _("{STR_VAR_1}にんよう");
const u8 gText_SymbolsEarned[] = _("てにいれた　シンボル");
const u8 gText_BattleRecord[] = _("たいせんの　きろく");
const u8 gText_BattlePoints[] = _("バトルポイント");
const u8 gText_UnusedCancel[] = _("とじる");
const u8 gText_EmptyString7[] = _("");
const u8 gText_CheckFrontierMap[] = _("バトルフロンティアの　マップを　みます");
const u8 gText_CheckTrainerCard[] = _("トレーナーカードを　みます");
const u8 gText_ViewRecordedBattle[] = _("きろくした　たいせんを　みます");
const u8 gText_PutAwayFrontierPass[] = _("フロンティアパスを　とじます");
const u8 gText_CurrentBattlePoints[] = _("いま　たまっている　バトルポイントです");
const u8 gText_CollectedSymbols[] = _("ここに　シンボルを　あつめます");
const u8 gText_BattleTowerAbilitySymbol[] = _("バトルタワー　アビリティシンボル");
const u8 gText_BattleDomeTacticsSymbol[] = _("バトルドーム　タクティクスシンボル");
const u8 gText_BattlePalaceSpiritsSymbol[] = _("バトルパレス　スピリットシンボル");
const u8 gText_BattleArenaGutsSymbol[] = _("バトルアリーナ　ガッツシンボル");
const u8 gText_BattleFactoryKnowledgeSymbol[] = _("バトルファクトリー　ノウレッジシンボル");
const u8 gText_BattlePikeLuckSymbol[] = _("バトルチューブ　ラックシンボル");
const u8 gText_BattlePyramidBraveSymbol[] = _("バトルピラミッド　ブレイブシンボル");
const u8 gText_ThereIsNoBattleRecord[] = _("げんざい　たいせんきろくは　ありません");
const u8 gText_BattleTower3[] = _("バトルタワー");
const u8 gText_BattleDome2[] = _("バトルドーム");
const u8 gText_BattlePalace2[] = _("バトルパレス");
const u8 gText_BattleArena2[] = _("バトルアリーナ");
const u8 gText_BattleFactory2[] = _("バトルファクトリー");
const u8 gText_BattlePike2[] = _("バトルチューブ");
const u8 gText_BattlePyramid2[] = _("バトルピラミッド");
const u8 gText_BattleTowerDesc[] = _(
    "かちぬき　ひたすら　うえを　めざす。\n"
    "さいのうを　ためされる。");
const u8 gText_BattleDomeDesc[] = _(
    "トーナメントを　かちぬく。\n"
    "せんじゅつを　ためされる。");
const u8 gText_BattlePalaceDesc[] = _(
    "しょうぶを　みまもる。\n"
    "ポケモンとの　きずなを　ためされる。");
const u8 gText_BattleArenaDesc[] = _(
    "つよい　ポケモンの　チームで　しょうりする。\n"
    "とうしを　ためされる。");
const u8 gText_BattleFactoryDesc[] = _(
    "レンタルポケモンで　しょうりする。\n"
    "ちしきを　ためされる。");
const u8 gText_BattlePikeDesc[] = _(
    "3つの　みちから　1つえらび　かちすすむ。\n"
    "うんを　ためされる。");
const u8 gText_BattlePyramidDesc[] = _(
    "ちょうじょうを　めざし　ぼうけんする。\n"
    "ゆうきを　ためされる。");

const u8 gText_ContinueMenuPlayer[] = _("しゅじんこう　{STR_VAR_1}");
const u8 gText_ContinueMenuTime[] = _("プレイじかん　{STR_VAR_1}:{STR_VAR_2}");
const u8 gText_ContinueMenuPokedex[] = _("ポケモンずかん　{STR_VAR_1}ひき");
const u8 gText_ContinueMenuBadges[] = _("もっているバッジ　{STR_VAR_1}こ");
const u8 gText_Powder[] = _("きのみのこな");
const u8 gText_BerryPickingRecords[] = _("ドードリオのきのみどりの　きろく");
const u8 gText_BerriesPicked[] = _("きのみをとった　かいすう");
const u8 gText_BestScore[] = _("さいこう　とくてん");
const u8 gText_BerriesInRowFivePlayers[] = _(
    "5にんで　きのみを\n"
    "つづけてとった　かいすう");
const u8 gText_BerryPickingResults[] = _("きのみの　けっか　はっぴょう！！");
const u8 gText_10P30P50P50P[] = _("10P　　30P　　50P　　{EMOJI_MINUS}50P");
const u8 gText_AnnouncingRankings[] = _("じゅんいの　はっぴょう！！");
const u8 gText_AnnouncingPrizes[] = _("しょうひんの　はっぴょう！！");
const u8 gText_1Colon[] = _("1:");
const u8 gText_2Colon[] = _("2:");
const u8 gText_3Colon[] = _("3:");
const u8 gText_4Colon[] = _("4:");
const u8 gText_5Colon[] = _("5:");
const u8 gText_FirstPlacePrize[] = _(
    "1ばんに　なった　ひとに\n"
    "{DYNAMIC 0}を　プレゼント！！");
const u8 gText_CantHoldAnyMore[] = _("{DYNAMIC 0}は　いっぱいです⋯");
const u8 gText_FilledStorageSpace[] = _("{DYNAMIC 0}が　いっぱいになってしまった！");
const u8 gText_WantToPlayAgain[] = _("もういちど　あそびますか？");
const u8 gText_SomeoneDroppedOut[] = _(
    "だれかが　ぬけました\n"
    "つうしんを　しゅうりょう　します");
const u8 gText_SpacePoints[] = _("てん");
const u8 gText_CommunicationStandby3[] = _("つうしん　たいきちゅうです");
const u8 gText_SpacePoints2[] = _("てん");
const u8 gText_SpaceTimes3[] = _("かい");
const u8 gText_PkmnJumpRecords[] = _("ミニポケモンでジャンプの　きろく");
const u8 gText_JumpsInARow[] = _("さいこう　ジャンプかいすう");
const u8 gText_BestScore2[] = _("さいこう　とくてん");
const u8 gText_ExcellentsInARow[] = _("れんぞく　EXCELLENT");
const u8 gText_AwesomeWonF701F700[] = _(
    "せいせきが　よかったので\n"
    "{DYNAMIC 0}を　{DYNAMIC 1}こ　プレゼント！");
const u8 gText_FilledStorageSpace2[] = _(
    "{DYNAMIC 0}が　いっぱいに\n"
    "なってしまった！");
const u8 gText_CantHoldMore[] = _("{DYNAMIC 0}は　いっぱいです⋯");
const u8 gText_WantToPlayAgain2[] = _("もういちど　あそびますか？");
const u8 gText_SomeoneDroppedOut2[] = _(
    "だれかがぬけました\n"
    "つうしんを　しゅうりょうします");
const u8 gText_CommunicationStandby4[] = _("つうしん　たいきちゅう");
const u8 gText_LinkContestResults[] = _("{PLAYER}の　つうしん　コンテスト　せいせき");
const u8 gText_1st[] = _("1い");
const u8 gText_2nd[] = _("2い");
const u8 gText_3rd[] = _("3い");
const u8 gText_4th[] = _("4い");
const u8 gText_Friend[] = _("someone");
const u8 gText_Pokemon3[] = _("pokemon");

const u8 gJPText_MysteryGift[] = _("ふしぎなもらいもの");
const u8 gJPText_DecideStop[] = _("{A_BUTTON}けってい　{B_BUTTON}やめる");
const u8 gJPText_ReceiveMysteryGiftWithEReader[] = _(
    "カードeリーダー{PLUS}　で\n"
    "ふしぎなもらいものを　よみこみます");
const u8 gJPText_SelectConnectFromEReaderMenu[] = _(
    "カードeリーダー{PLUS}の　メニューから\n"
    "‘つうしん’を　えらび");
const u8 gJPText_SelectConnectWithGBA[] = _(
    "‘ゲームボーイアドバンスとつうしん’\n"
    "を　せんたく　してください");
const u8 gJPText_SelectConnectAndPressA[] = _(
    "カードeリーダー{PLUS}の　‘つうしん’を\n"
    "えらんで　Aボタンを　おしてください"); // Unused
const u8 gJPText_LinkIsIncorrect[] = _("せつぞくが　まちがっています");
const u8 gJPText_CardReadingHasBeenHalted[] = _(
    "カードの　よみこみを\n"
    "ちゅうし　しました");
const u8 gJPText_UnableConnectWithEReader[] = _(
    "カードeリーダー{PLUS}と\n"
    "つうしん　できません"); // Unused
const u8 gJPText_Connecting[] = _("つうしん　ちゅう　です");
const u8 gJPText_ConnectionErrorCheckLink[] = _(
    "つうしん　エラーです\n"
    "せつぞくを　たしかめて　ください");
const u8 gJPText_ConnectionErrorTryAgain[] = _(
    "つうしん　エラーです\n"
    "はじめから　やりなおして　ください"); // Link error
const u8 gJPText_AllowEReaderToLoadCard[] = _(
    "カードeリーダー{PLUS}　に\n"
    "カードを　よみこませて　ください");
const u8 gJPText_ConnectionComplete[] = _("つうしん　しゅうりょう！");
const u8 gJPText_NewTrainerHasComeToHoenn[] = _(
    "あらたな　トレーナーが\n"
    "ホウエンに　やってきた！");
const u8 gJPText_PleaseWaitAMoment[] = _("しばらく　おまちください");
const u8 gJPText_WriteErrorUnableToSaveData[] = _(
    "かきこみ　エラー　です\n"
    "データが　ほぞん　できませんでした");

const u8 gText_Red[] = _("あか");
const u8 gText_Blue[] = _("あお");
