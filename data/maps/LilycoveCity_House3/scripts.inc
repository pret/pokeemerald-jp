LilycoveCity_House3_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LilycoveCity_House3_OnTransition
	.byte 0

LilycoveCity_House3_OnTransition:
	random 4
	copyvar VAR_TEMP_1, VAR_RESULT
	end

LilycoveCity_House3_EventScript_PokefanF::
	lock
	faceplayer
	msgbox LilycoveCity_House3_Text_LearnFromMasterOfPokeblocks, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LilycoveCity_House3_EventScript_DeclinePokeblockLearn
	msgbox LilycoveCity_House3_Text_ExplainPokeblocks, MSGBOX_DEFAULT
	closemessage
	applywaitmovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_House3_EventScript_DeclinePokeblockLearn::
	msgbox LilycoveCity_House3_Text_OhAreYouSure, MSGBOX_DEFAULT
	closemessage
	applywaitmovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_House3_EventScript_Man::
	lock
	faceplayer
	msgbox LilycoveCity_House3_Text_HappyToHaveQuadruplets, MSGBOX_DEFAULT
	closemessage
	applywaitmovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	release
	end

LilycoveCity_House3_EventScript_GameBoyKid1::
	lock
	faceplayer
	switch VAR_TEMP_1
	case 0, LilycoveCity_House3_EventScript_WereDoingMultiBattle
	case 1, LilycoveCity_House3_EventScript_WereMixingRecords
	case 2, LilycoveCity_House3_EventScript_WereBlendingBerries
	case 3, LilycoveCity_House3_EventScript_WereDoingContest
	end

LilycoveCity_House3_EventScript_GameBoyKid2::
	lock
	faceplayer
	switch VAR_TEMP_1
	case 0, LilycoveCity_House3_EventScript_WereDoingMultiBattle
	case 1, LilycoveCity_House3_EventScript_WereMixingRecords
	case 2, LilycoveCity_House3_EventScript_WereBlendingBerries
	case 3, LilycoveCity_House3_EventScript_WereDoingContest
	end

LilycoveCity_House3_EventScript_GameBoyKid3::
	lock
	faceplayer
	switch VAR_TEMP_1
	case 0, LilycoveCity_House3_EventScript_WereDoingMultiBattle
	case 1, LilycoveCity_House3_EventScript_WereMixingRecords
	case 2, LilycoveCity_House3_EventScript_WereBlendingBerries
	case 3, LilycoveCity_House3_EventScript_WereDoingContest
	end

LilycoveCity_House3_EventScript_GameBoyKid4::
	lock
	faceplayer
	switch VAR_TEMP_1
	case 0, LilycoveCity_House3_EventScript_WereDoingMultiBattle
	case 1, LilycoveCity_House3_EventScript_WereMixingRecords
	case 2, LilycoveCity_House3_EventScript_WereBlendingBerries
	case 3, LilycoveCity_House3_EventScript_WereDoingContest
	end

LilycoveCity_House3_EventScript_WereDoingMultiBattle::
	msgbox LilycoveCity_House3_Text_GoingToWinMultiBattles, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House3_EventScript_WereMixingRecords::
	msgbox LilycoveCity_House3_Text_LikeMixingAtRecordCorner, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House3_EventScript_WereBlendingBerries::
	msgbox LilycoveCity_House3_Text_MakePokeblocksWithBerryBlender, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House3_EventScript_WereDoingContest::
	msgbox LilycoveCity_House3_Text_GoingToEnterContest, MSGBOX_DEFAULT
	release
	end

LilycoveCity_House3_Text_LearnFromMasterOfPokeblocks:
	.string "あら　あら　あら！　あなた　わかいのに\n"
	.string "ひとりたび？　えらいわねえー！\l"
	.string "うちのこ　たちにも　みならわせたいわあ\p"
	.string "おばさんは　ポロックめいじん！\n"
	.string "ちょいと　ほんきを　だせば\l"
	.string "すごく　いい　ポロックを　つくれるのよー！\p"
	.string "ポロックめいじんの　おばさんが\n"
	.string "いろいろと　おしえてあげようか？$"

LilycoveCity_House3_Text_OhAreYouSure:
	.string "あらあ　そう？\n"
	.string "なんでも　じぶん　ひとりだけで\l"
	.string "がんばろうと　しちゃ　ダメよー！$"

LilycoveCity_House3_Text_ExplainPokeblocks:
	.string "あらあ　すなおな　いいコねえー！\n"
	.string "じゃ　ちょっとながいけど　ききなさいよ\p"
	.string "いい？\p"
	.string "ポロックには　なめらかさって　もんが　あるの\n"
	.string "ポロックを　みれば　わかるでしょ？\l"
	.string "この　すうじが　ひくいほど　なめらかなの！\l"
	.string "ここ　まちがっちゃ　ダメよ！\p"
	.string "なめらかさの　すうじが　ひくくて\n"
	.string "レベルが　たかいのが　いい　ポロック！\l"
	.string "いい　ポロックは　たくさん\l"
	.string "ポケモンが　たべて　くれるんだから！\p"
	.string "それと　いい？\p"
	.string "なめらかな　ポロックが　つくりたかったら\n"
	.string "けちらないで　いろんな　しゅるいの\l"
	.string "きのみで　つくってみるのよ！\l"
	.string "まぜた　きのみによって　なめらかさが\l"
	.string "ちがって　くるんだから！\p"
	.string "それと　いい？\p"
	.string "なるべく　おおぜいで　つくったほうが\n"
	.string "なめらかな　ポロックが　できるのよ！\l"
	.string "だれでも　いいから　おねがいして\l"
	.string "いっしょに　つくって　もらいなさいよ！\p"
	.string "さてと　このくらい　おぼえて　おけば\n"
	.string "あなたも　いちにんまえに　なれるわよ！\p"
	.string "だいすきな　ポケモンと　なめらか　ポロック\n"
	.string "そして　なかよし　かぞくが　いれば\l"
	.string "このよは　しあわせ！\l"
	.string "あなたも　がんばりなさいな！$"

LilycoveCity_House3_Text_HappyToHaveQuadruplets:
	.string "よつごが　うまれた　ときは\n"
	.string "すごく　ビックリ　したが\l"
	.string "みんなで　なかよく　あそんでいる　すがたを\l"
	.string "みていると　しあわせ　きぶんに　なるよ！$"

LilycoveCity_House3_Text_GoingToWinMultiBattles:
	.string "マルチバトル　してるけど\n"
	.string "ぼくが　かつに　きまってるぜ！$"

LilycoveCity_House3_Text_LikeMixingAtRecordCorner:
	.string "レコードコーナーで　まぜまくる！\n"
	.string "って　なにが　まざってるんだ？$"

LilycoveCity_House3_Text_MakePokeblocksWithBerryBlender:
	.string "きのみブレンダーで\n"
	.string "とびっきりの　ポロック　つくっちゃうぜ！$"

LilycoveCity_House3_Text_GoingToEnterContest:
	.string "ポケモンの　たくましさ　じまん　したいから\n"
	.string "みんなで　コンテスト　してるんだ！$"
