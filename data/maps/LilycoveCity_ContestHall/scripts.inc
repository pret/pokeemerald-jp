@ All the LOCALID constants used in this file are essentially redundant.
@ They're all used to have the NPC the player talked to turn back so they're facing
@ their original direction (because they're watching/participating in the contests).
@ They could all be substituted for VAR_LAST_TALKED.
LilycoveCity_ContestHall_MapScripts::
	.byte 0

LilycoveCity_ContestHall_EventScript_Boy1::
	msgbox LilycoveCity_ContestHall_Text_TodayWonSmartnessContest, MSGBOX_NPC
	end

LilycoveCity_ContestHall_EventScript_Boy2::
	msgbox LilycoveCity_ContestHall_Text_EnteredBunchOfContests, MSGBOX_NPC
	end

LilycoveCity_ContestHall_EventScript_Girl::
	msgbox LilycoveCity_ContestHall_Text_ManWhoWonEarlierHadPokeblocks, MSGBOX_NPC
	end

LilycoveCity_ContestHall_EventScript_Sailor::
	msgbox LilycoveCity_ContestHall_Text_IsntThisPlaceHumongous, MSGBOX_NPC
	end

LilycoveCity_ContestHall_EventScript_SmartContestMC::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_GiveItBestSmartAppeal, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_SMART_MC, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestJudge::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_AreYouEnjoyingThisContest, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_SMART_JUDGE, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestant1::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_EnteredWrongContest, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_SMART_CONTESTANT_1, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestant2::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_RaisedMonToBeSmart, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_SMART_CONTESTANT_2, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestant3::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_IfMonPullsSmartMoveNext, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_SMART_CONTESTANT_3, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestant4::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_DontAppreciateCuteLeechLife, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_SMART_CONTESTANT_4, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestAudience1::
	msgbox LilycoveCity_ContestHall_Text_YoureBeautifulGrandpa, MSGBOX_SIGN
	end

LilycoveCity_ContestHall_EventScript_SmartContestAudience2::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_AllSeemToUseDifferentMoves, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_SMART_AUDIENCE_2, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestAudience3::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_PokemonSmarterThanTrainers, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_SMART_AUDIENCE_3, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_SmartContestAudience4::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_StillLoveSmartnessContests, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_SMART_AUDIENCE_4, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestMC::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_AreYouEnteringBeautyContest, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_BEAUTY_MC, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestJudge::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_EveryPokemonPristineBeauty, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_BEAUTY_JUDGE, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestant1::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_EyesWillBeGluedToMyBeauty, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_BEAUTY_CONTESTANT_1, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestant2::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_OverdidGrooming, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_BEAUTY_CONTESTANT_2, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestant3::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_JudgeWontSeeAuroraBeam, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_BEAUTY_CONTESTANT_3, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestant4::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_PokemonLooksLikeYoungerMe, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_BEAUTY_CONTESTANT_4, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestAudience1::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_WinBeautyContestMakesMeHappy, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_BEAUTY_AUDIENCE_1, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestAudience2::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_GanderAtAllThosePrettyPokemon, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_BEAUTY_AUDIENCE_2, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyContestAudience3::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_CantWinOnBeautyAlone, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_BEAUTY_AUDIENCE_3, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestMC::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_InTheMiddleOfContest, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_CUTE_MC, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestJudge::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_SuchCharmingCuteAppeals, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_CUTE_JUDGE, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestant1::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_MyAzurillWasDistracted, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_CUTE_CONTESTANT_1, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestant2::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_NeverWonBattleButContest, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_CUTE_CONTESTANT_2, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestant3::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_PetalDanceIsMarvel, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_CUTE_CONTESTANT_3, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestant4::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_MyMonAppealSoMuchCuter, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_CUTE_CONTESTANT_4, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestAudience1::
	lockall
	applywaitmovement LOCALID_CUTE_AUDIENCE_1, Common_Movement_FacePlayer
	msgbox LilycoveCity_ContestHall_Text_MyChildIsInContest, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_CUTE_AUDIENCE_1, Common_Movement_FaceOriginalDirection
	delay 25
	msgbox LilycoveCity_ContestHall_Text_ComeOnDear, MSGBOX_DEFAULT
	releaseall
	end

LilycoveCity_ContestHall_EventScript_CuteContestAudience2::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_WantCuteMonOfMyOwn, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_CUTE_AUDIENCE_2, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_CuteContestAudience3::
	lock
	faceplayer
	msgbox LilycoveCity_ContestHall_Text_ThatGirlThereIsCutest, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_CUTE_AUDIENCE_3, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_ContestHall_EventScript_BeautyStageSign::
	msgbox LilycoveCity_ContestHall_Text_BeautyContestStage, MSGBOX_SIGN
	end

LilycoveCity_ContestHall_EventScript_CuteStageSign::
	msgbox LilycoveCity_ContestHall_Text_CuteContestStage, MSGBOX_SIGN
	end

LilycoveCity_ContestHall_EventScript_SmartStageSign::
	msgbox LilycoveCity_ContestHall_Text_SmartContestStage, MSGBOX_SIGN
	end

LilycoveCity_ContestHall_Text_TodayWonSmartnessContest:
	.string "うつくしさ　コンテストで\n"
	.string "ゆうしょうした　この　ポケモンを\l"
	.string "きょうは　かしこさ　コンテストで\l"
	.string "ゆうしょう　させたんだぜ！\p"
	.string "ああ　じぶんの　さいのうが　こわい⋯⋯$"

LilycoveCity_ContestHall_Text_EnteredBunchOfContests:
	.string "なんども　コンテストに　でていて\n"
	.string "なんとなく　わかって　きたんだけど\p"
	.string "たとえば　かっこいいコンテストで\n"
	.string "かっこいいわざを　だすと　うけるけど\l"
	.string "かしこいアピールや　かわいいアピールは\l"
	.string "なぜか　うけが　わるいんだよな⋯⋯$"

LilycoveCity_ContestHall_Text_ManWhoWonEarlierHadPokeblocks:
	.string "さっき　ゆうしょう　した　おにいさん\n"
	.string "すっごい　たくさんの　しゅるいの\l"
	.string "ポロックを　もってた！\p"
	.string "あれだけ　もってれば\n"
	.string "ゆうしょう　できるのかな？$"

LilycoveCity_ContestHall_Text_IsntThisPlaceHumongous:
	.string "かーっ　ひろいね　ここは！\n"
	.string "いなかの　コンテスト　かいじょう　とは\l"
	.string "きんちょうかんが　ちがうね！$"

LilycoveCity_ContestHall_Text_GiveItBestSmartAppeal:
	.string "しかい“はあい　かしこい　ポケモンと\n"
	.string "そして　トレーナーの　みなさーん！\l"
	.string "がんばってくださーーい！\l"
	.string "レッツ！　アピール！！$"

LilycoveCity_ContestHall_Text_AreYouEnjoyingThisContest:
	.string "しんさいん“コンテスト　たのしんでますか？\p"
	.string "おともだちを　3にん　つれてくれば\n"
	.string "4にん　いっしょに　さんか　できますよ！$"

LilycoveCity_ContestHall_Text_EnteredWrongContest:
	.string "あわわわ⋯⋯\n"
	.string "でる　コンテスト　まちがえた⋯⋯\p"
	.string "たくましい　ポケモンを\n"
	.string "かしこさ　コンテストに⋯⋯\p"
	.string "よ　よしっ\n"
	.string "かしこそうな　いわくだき　たのむぞ！$"

LilycoveCity_ContestHall_Text_RaisedMonToBeSmart:
	.string "わしが　ながねん\n"
	.string "ちしきの　すべてを　かけて\l"
	.string "かしこく　そだてた　ポケモン！\p"
	.string "わかい　やつらの　ポケモン　なんぞに\n"
	.string "そう　やすやすと　まけたりは　せんぞ！\p"
	.string "ばあさん　みとるかー！？$"

LilycoveCity_ContestHall_Text_IfMonPullsSmartMoveNext:
	.string "よし！　おれの　ポケモンが\n"
	.string "このつぎに　かしこい　わざをだせば\l"
	.string "いっきに　かいじょうが　エキサイトするぞ！$"

LilycoveCity_ContestHall_Text_DontAppreciateCuteLeechLife:
	.string "やだあ！\p"
	.string "わたしの　ズバットちゃんの\n"
	.string "きゅうけつが　あんまり　すてきで\l"
	.string "つづけて　なんども　だしてたら\l"
	.string "なんか　がっかり　されちゃってるー！$"

LilycoveCity_ContestHall_Text_YoureBeautifulGrandpa:
	.string "キャー！　おじいさん　すてきー！$"

LilycoveCity_ContestHall_Text_AllSeemToUseDifferentMoves:
	.string "おなじ　ポケモンを　つかっていても\n"
	.string "トレーナーに　よって\l"
	.string "ぜんぜん　ちがう　わざで\l"
	.string "アピールして　くるんだよね\p"
	.string "それは　しょうぶと　いっしょだね！$"

LilycoveCity_ContestHall_Text_PokemonSmarterThanTrainers:
	.string "トレーナーより　ポケモンの　ほうが\n"
	.string "あたま　よさそうに　みえるなあ$"

LilycoveCity_ContestHall_Text_StillLoveSmartnessContests:
	.string "やっぱり　かしこさ　コンテストよ！\p"
	.string "ちせいてきな　みどりいろが\n"
	.string "うーん　クールだわー！$"

LilycoveCity_ContestHall_Text_AreYouEnteringBeautyContest:
	.string "しかい“あら？　あなたも\n"
	.string "うつくしさ　コンテストに　でるの？\l"
	.string "がんばってね！$"

LilycoveCity_ContestHall_Text_EveryPokemonPristineBeauty:
	.string "しんさいん“どの　ポケモンも\n"
	.string "じつに　うつくしい　ですなぁ！\p"
	.string "おもわず　さいてんを　わすれますよ！$"

LilycoveCity_ContestHall_Text_EyesWillBeGluedToMyBeauty:
	.string "こんなに　うつくしい　ポケモン\n"
	.string "ほかに　いないわよ　ねえ\p"
	.string "みんなの　めを　くぎづけに　しちゃうわ！$"

LilycoveCity_ContestHall_Text_OverdidGrooming:
	.string "うわーん！\p"
	.string "この　コンテストの　ために\n"
	.string "いっしょけんめい　けづくろい　したら\p"
	.string "やりすぎて　あたしの　ポケモン\n"
	.string "ボサボサに　なっちゃった！\p"
	.string "どうしよう⋯⋯$"

LilycoveCity_ContestHall_Text_JudgeWontSeeAuroraBeam:
	.string "この　まぶしすぎる　オーロラビームに\n"
	.string "しんさいんも　めを　あけられない！\p"
	.string "⋯⋯あれ？\n"
	.string "それじゃ　いみが　ないのか？$"

LilycoveCity_ContestHall_Text_PokemonLooksLikeYoungerMe:
	.string "この　きれいな　ポケモン\n"
	.string "あたしの　わかい　ころに　そっくり！\p"
	.string "って　いったら⋯⋯　とうちゃんが\n"
	.string "のんでた　おちゃを　ふきだしたよ\p"
	.string "あたし　なんか　へんなこと　いったかね？$"

LilycoveCity_ContestHall_Text_WinBeautyContestMakesMeHappy:
	.string "やっぱり　じょせいと　しては\p"
	.string "うつくしさコンテストで　かてると\n"
	.string "いつもより　ちょっぴり　うれしいのよねー！$"

LilycoveCity_ContestHall_Text_GanderAtAllThosePrettyPokemon:
	.string "うわっはっは！\p"
	.string "べっぴんな　ポケモンちゃん　が\n"
	.string "いっぱいだ⋯⋯\l"
	.string "こりゃ　はなやかで　ええのう！$"

LilycoveCity_ContestHall_Text_CantWinOnBeautyAlone:
	.string "ただ　うつくしい　だけじゃ\n"
	.string "なかなか　かてないわよ！\p"
	.string "あたしの　ポケモンみたいに\n"
	.string "おていれして　ツヤツヤ　じゃなきゃ！$"

LilycoveCity_ContestHall_Text_InTheMiddleOfContest:
	.string "しかい“あら　あらー！\n"
	.string "いまは　コンテスト　ちゅう　ですよー！\p"
	.string "うけつけで　エントリー　してから\n"
	.string "でて　くださーい！　ねっ！$"

LilycoveCity_ContestHall_Text_SuchCharmingCuteAppeals:
	.string "しんさいん“おお\n"
	.string "みんな　かわいい　アピールだなあ！\p"
	.string "おおっ　なんて　かわいい\n"
	.string "みずあそびの　アピールなんだろう！$"

LilycoveCity_ContestHall_Text_MyAzurillWasDistracted:
	.string "ああ　ぼくの　ルリリちゃんが\n"
	.string "ほかの　ポケモンに　きを　とられちゃった！$"

LilycoveCity_ContestHall_Text_NeverWonBattleButContest:
	.string "わたしの　ポケモンって　しょうぶだと\n"
	.string "1ども　かった　こと　ないけど\l"
	.string "コンテストは　おとくい　なのよ！$"

LilycoveCity_ContestHall_Text_PetalDanceIsMarvel:
	.string "ぼくの　ポケモンの　かれいな\n"
	.string "はなびらのまい⋯⋯\l"
	.string "だれにも　じゃまは　させないぞ！$"

LilycoveCity_ContestHall_Text_MyMonAppealSoMuchCuter:
	.string "どなたの　ポケモンも\n"
	.string "ほんとうに　かわいいわねえ\p"
	.string "でも　わたしの　ポケモンが\n"
	.string "かわいく　アピール　すれば⋯⋯\p"
	.string "きっと　もっと　かわいい　はずよ$"

LilycoveCity_ContestHall_Text_MyChildIsInContest:
	.string "うちのこが　コンテストに　でてるんですよ$"

LilycoveCity_ContestHall_Text_ComeOnDear:
	.string "ほらっ　がんばって！\n"
	.string "あなたの　ポケモンが　いちばんよっ！$"

LilycoveCity_ContestHall_Text_ThatGirlThereIsCutest:
	.string "ワシは　あの　おんなのこが\n"
	.string "いちばん　かわいいと　おもうな⋯⋯\p"
	.string "えっ？　ポケモンの　みためを\n"
	.string "くらべてるんか！？$"

LilycoveCity_ContestHall_Text_WantCuteMonOfMyOwn:
	.string "ああん　みてたら\n"
	.string "あの　ポケモン　ほしく　なっちゃった\l"
	.string "つかまえに　いこっと！$"

LilycoveCity_ContestHall_Text_BeautyContestStage:
	.string "うつくしさコンテスト　ステージ\n"
	.string "ビューティフル　ポケモンに　クラクラ！$"

LilycoveCity_ContestHall_Text_CuteContestStage:
	.string "かわいさコンテスト　ステージ\n"
	.string "キュートな　ポケモンに　ウキウキ！$"

LilycoveCity_ContestHall_Text_SmartContestStage:
	.string "かしこさコンテスト　ステージ\n"
	.string "インテリ　ポケモンに　トロトロ！$"
