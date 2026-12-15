MauvilleCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MauvilleCity_OnTransition
	.byte 0

MauvilleCity_OnTransition:
	setflag FLAG_VISITED_MAUVILLE_CITY
	clearflag FLAG_FORCE_MIRAGE_TOWER_VISIBLE
	clearflag FLAG_HIDE_SLATEPORT_MUSEUM_POPULATION
	setflag FLAG_SYS_TV_START
	clearflag FLAG_MAUVILLE_GYM_BARRIERS_STATE
	setvar VAR_MAUVILLE_GYM_STATE, 0
	call_if_set FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON, MauvilleCity_EventScript_MoveWattsonBackToGym
	end

MauvilleCity_EventScript_MoveWattsonBackToGym::
	clearflag FLAG_HIDE_MAUVILLE_GYM_WATTSON
	setflag FLAG_HIDE_MAUVILLE_CITY_WATTSON
	setflag FLAG_WATTSON_REMATCH_AVAILABLE
	return

MauvilleCity_EventScript_Boy::
	msgbox MauvilleCity_Text_NurseHurtMonBackToHealth, MSGBOX_NPC
	end

MauvilleCity_EventScript_Maniac::
	msgbox MauvilleCity_Text_AllSortsOfPeopleComeThrough, MSGBOX_NPC
	end

MauvilleCity_EventScript_Woman::
	msgbox MauvilleCity_Text_RydelVeryGenerous, MSGBOX_NPC
	end

MauvilleCity_EventScript_RichBoy::
	msgbox MauvilleCity_Text_PokemonCanJumpYouOnBike, MSGBOX_NPC
	end

MauvilleCity_EventScript_CitySign::
	msgbox MauvilleCity_Text_CitySign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_GymSign::
	msgbox MauvilleCity_Text_GymSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_BikeShopSign::
	msgbox MauvilleCity_Text_BikeShopSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_GameCornerSign::
	msgbox MauvilleCity_Text_GameCornerSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_SchoolKidM::
	lock
	faceplayer
	goto_if_set FLAG_TV_EXPLAINED, MauvilleCity_EventScript_TVExplained
	msgbox MauvilleCity_Text_ExplainTV, MSGBOX_DEFAULT
	setflag FLAG_TV_EXPLAINED
	release
	end

MauvilleCity_EventScript_TVExplained::
	msgbox MauvilleCity_Text_BeenCheckingOutTV, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_WallysUncle::
	lock
	faceplayer
	goto_if_set FLAG_DECLINED_WALLY_BATTLE_MAUVILLE, MauvilleCity_EventScript_UncleAskPlayerToBattleWally
	msgbox MauvilleCity_Text_UncleHesTooPeppy, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_MAUVILLE_WALLYS_UNCLE, Common_Movement_FaceOriginalDirection
	release
	end

MauvilleCity_EventScript_UncleAskPlayerToBattleWally::
	msgbox MauvilleCity_Text_UncleCanYouBattleWally, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_MAUVILLE_WALLYS_UNCLE, Common_Movement_FaceOriginalDirection
	release
	end

MauvilleCity_EventScript_Wally::
	lockall
	goto_if_set FLAG_DECLINED_WALLY_BATTLE_MAUVILLE, MauvilleCity_EventScript_WallyRequestBattleAgain
	applywaitmovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	msgbox MauvilleCity_Text_WallyWantToChallengeGym, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_UncleYourePushingIt, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_WallyWeCanBeatAnyone, MSGBOX_DEFAULT
	applywaitmovement LOCALID_MAUVILLE_WALLY, Common_Movement_FacePlayer
	playse SE_PIN
	applywaitmovement LOCALID_MAUVILLE_WALLY, Common_Movement_ExclamationMark
	applywaitmovement LOCALID_MAUVILLE_WALLY, Common_Movement_Delay48
	msgbox MauvilleCity_Text_WallyWillYouBattleMe, MSGBOX_YESNO
	goto MauvilleCity_EventScript_BattleWallyPrompt
	end

MauvilleCity_EventScript_BattleWallyPrompt::
	call_if_eq VAR_RESULT, YES, MauvilleCity_EventScript_BattleWally
	goto_if_eq VAR_RESULT, NO, MauvilleCity_EventScript_DeclineWallyBattle
	closemessage
	switch VAR_FACING
	case DIR_NORTH, MauvilleCity_EventScript_WallyAndUncleExitNorth
	case DIR_EAST, MauvilleCity_EventScript_WallyAndUncleExitEast
	end

MauvilleCity_EventScript_WallyAndUncleExitNorth::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitNorth1
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitNorth1
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitNorth1
	waitmovement 0
	applywaitmovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	delay 30
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerFaceUncleNorth
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleApproachPlayerNorth
	waitmovement 0
	msgbox MauvilleCity_Text_UncleVisitUsSometime, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitNorth2
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitNorth2
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitNorth2
	waitmovement 0
	goto MauvilleCity_EventScript_DefeatedWally
	end

MauvilleCity_EventScript_WallyAndUncleExitEast::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitEast1
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitEast1
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitEast1
	waitmovement 0
	applywaitmovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	delay 30
	applywaitmovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleApproachPlayerEast
	msgbox MauvilleCity_Text_UncleVisitUsSometime, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitEast2
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitEast2
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitEast2
	waitmovement 0
	goto MauvilleCity_EventScript_DefeatedWally
	end

MauvilleCity_EventScript_DefeatedWally::
	removeobject LOCALID_MAUVILLE_WALLY
	removeobject LOCALID_MAUVILLE_WALLYS_UNCLE
	clearflag FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLY
	clearflag FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLYS_UNCLE
	setflag FLAG_DEFEATED_WALLY_MAUVILLE
	setvar VAR_WALLY_CALL_STEP_COUNTER, 0
	setflag FLAG_ENABLE_FIRST_WALLY_POKENAV_CALL
	call_if_eq VAR_FACING, DIR_NORTH, MauvilleCity_EventScript_ScottApproachPlayerNorth
	call_if_eq VAR_FACING, DIR_EAST, MauvilleCity_EventScript_ScottApproachPlayerEast
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	msgbox MauvilleCity_Text_ScottYouDidntHoldBack, MSGBOX_DEFAULT
	closemessage
	addvar VAR_SCOTT_STATE, 1
	call_if_eq VAR_FACING, DIR_NORTH, MauvilleCity_EventScript_ScottExitNorth
	call_if_eq VAR_FACING, DIR_EAST, MauvilleCity_EventScript_ScottExitEast
	removeobject LOCALID_MAUVILLE_SCOTT
	releaseall
	end

MauvilleCity_EventScript_ScottApproachPlayerNorth::
	addobject LOCALID_MAUVILLE_SCOTT
	applywaitmovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottApproachPlayerNorth
	return

MauvilleCity_EventScript_ScottApproachPlayerEast::
	setobjectxyperm LOCALID_MAUVILLE_SCOTT, 12, 13
	addobject LOCALID_MAUVILLE_SCOTT
	applywaitmovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottApproachPlayerEast
	return

MauvilleCity_EventScript_ScottExitNorth::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchScottExitNorth
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottExitNorth
	waitmovement 0
	return

MauvilleCity_EventScript_ScottExitEast::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchScottExitEast
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottExitEast
	waitmovement 0
	return

MauvilleCity_EventScript_BattleWally::
	msgbox MauvilleCity_Text_WallyHereICome, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLY_MAUVILLE, MauvilleCity_Text_WallyDefeat
	applywaitmovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	msgbox MauvilleCity_Text_WallyIllGoBackToVerdanturf, MSGBOX_DEFAULT
	applywaitmovement LOCALID_MAUVILLE_WALLY, Common_Movement_FacePlayer
	msgbox MauvilleCity_Text_ThankYouNotEnoughToBattle, MSGBOX_DEFAULT
	applywaitmovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	msgbox MauvilleCity_Text_UncleNoNeedToBeDown, MSGBOX_DEFAULT
	return

MauvilleCity_EventScript_DeclineWallyBattle::
	setflag FLAG_DECLINED_WALLY_BATTLE_MAUVILLE
	msgbox MauvilleCity_Text_WallyMyUncleWontKnowImStrong, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_WallyRequestBattleAgain::
	applywaitmovement LOCALID_MAUVILLE_WALLY, Common_Movement_FacePlayer
	msgbox MauvilleCity_Text_WallyPleaseBattleMe, MSGBOX_YESNO
	goto MauvilleCity_EventScript_BattleWallyPrompt
	end

MauvilleCity_Movement_WallyExitNorth1:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	step_end

MauvilleCity_Movement_WallyExitEast1:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_WallyExitNorth2:
	delay_16
	delay_16
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	delay_8
	step_end

MauvilleCity_Movement_WallyExitEast2:
	delay_16
	delay_16
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	delay_8
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitNorth2:
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitEast2:
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchScottExitNorth:
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchScottExitEast:
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitEast1:
	delay_16
	walk_in_place_faster_down
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitNorth1:
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_WallysUncleExitNorth1:
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

MauvilleCity_Movement_WallysUncleExitEast1:
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_PlayerFaceUncleNorth:
	delay_16
	delay_8
	delay_4
	walk_in_place_faster_down
	step_end

MauvilleCity_Movement_WallysUncleApproachPlayerNorth:
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

MauvilleCity_Movement_WallysUncleApproachPlayerEast:
	walk_right
	walk_up
	step_end

MauvilleCity_Movement_WallysUncleExitNorth2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_WallysUncleExitEast2:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_ScottApproachPlayerNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_up
	step_end

MauvilleCity_Movement_ScottApproachPlayerEast:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	step_end

MauvilleCity_Movement_ScottExitNorth:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_ScottExitEast:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_EventScript_Wattson::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON, MauvilleCity_EventScript_ReceivedThunderbolt
	goto_if_eq VAR_NEW_MAUVILLE_STATE, 2, MauvilleCity_EventScript_CompletedNewMauville
	goto_if_set FLAG_GOT_BASEMENT_KEY_FROM_WATTSON, MauvilleCity_EventScript_BegunNewMauville
	msgbox MauvilleCity_Text_WattsonNeedFavorTakeKey, MSGBOX_DEFAULT
	giveitem ITEM_BASEMENT_KEY
	setflag FLAG_GOT_BASEMENT_KEY_FROM_WATTSON
	msgbox MauvilleCity_Text_WattsonWontBeChallenge, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_BegunNewMauville::
	msgbox MauvilleCity_Text_WattsonWontBeChallenge, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_CompletedNewMauville::
	msgbox MauvilleCity_Text_WattsonThanksTakeTM, MSGBOX_DEFAULT
	giveitem ITEM_TM_THUNDERBOLT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON
	msgbox MauvilleCity_Text_WattsonYoungTakeCharge, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_ReceivedThunderbolt::
	msgbox MauvilleCity_Text_WattsonYoungTakeCharge, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_RegisterWallyCall::
	lockall
	pokenavcall MauvilleCity_Text_WallyPokenavCall
	waitmessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox MauvilleCity_Text_RegisteredWally, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_WALLY_MATCH_CALL
	clearflag FLAG_ENABLE_FIRST_WALLY_POKENAV_CALL
	releaseall
	end
MauvilleCity_Text_UncleHesTooPeppy:
	.string "おじさん“このこは　ポケモンの　おかげで\n"
	.string "げんきに　なれたような　もんだけど\l"
	.string "ちょっと　げんきに　なりすぎ　なんだ⋯⋯$"

MauvilleCity_Text_WallyWantToChallengeGym:
	.string "ミツル“おじさん　おねがい　だから！\p"
	.string "じぶんが　どれくらい　つよくなったか\n"
	.string "このジムで　ためして　みたいんだ！\p"
	.string "ね　ね　いいでしょう！？$"

MauvilleCity_Text_UncleYourePushingIt:
	.string "おじさん“まあまあ　ミツルくん！\p"
	.string "たしかに　ポケモンと　いっしょに\n"
	.string "くらすように　なってから\l"
	.string "きみは　ずいぶん　げんきに　なった！\p"
	.string "だからって　いきなり　ポケモンジムに\n"
	.string "ちょうせん　なんて　むり　してないかい？$"

MauvilleCity_Text_WallyWeCanBeatAnyone:
	.string "ミツル“むり　なんか　してません\p"
	.string "ぼくと　ラルトスが　ちからを　あわせれば\n"
	.string "だれにだって　かてる　はずです！$"

MauvilleCity_Text_WallyWillYouBattleMe:
	.string "ミツル“あっ！　{PLAYER}さん！\p"
	.string "ぼく　あれから　つよくなったんだ！\p"
	.string "それを　{PLAYER}さんにも\n"
	.string "おじさんにも　わかって　もらいたいんです！\p"
	.string "{PLAYER}さん　おねがいです！\n"
	.string "ぼくと　しょうぶ　してください$"

MauvilleCity_Text_WallyMyUncleWontKnowImStrong:
	.string "ミツル“{PLAYER}さんが\n"
	.string "ぼくと　しょうぶ　してくれないと⋯⋯\p"
	.string "おじさんに　ぼくが　つよくなったこと\n"
	.string "わかって　もらえないよ⋯⋯$"

MauvilleCity_Text_UncleCanYouBattleWally:
	.string "おじさん“{PLAYER}{KUN}とやら\n"
	.string "わるいけど　ミツルくんと\l"
	.string "しょうぶ　してあげて　くれないかな？\p"
	.string "このままだと　なにを　いっても\n"
	.string "きいて　もらえそうに　ないよ$"

MauvilleCity_Text_WallyPleaseBattleMe:
	.string "ミツル“{PLAYER}さん　おねがいです！\n"
	.string "ぼくと　しょうぶ　してください$"

MauvilleCity_Text_WallyHereICome:
	.string "ミツル“ありがとう　{PLAYER}さん\p"
	.string "それでは⋯⋯　いきますね！$"

MauvilleCity_Text_WallyDefeat:
	.string "ミツル“⋯⋯　⋯⋯　⋯⋯　⋯⋯\p"
	.string "⋯⋯　⋯⋯　⋯⋯　⋯⋯\p"
	.string "ぼくの　まけ　です⋯⋯$"

MauvilleCity_Text_WallyIllGoBackToVerdanturf:
	.string "ミツル“おじさん⋯⋯\n"
	.string "ぼく　シダケに　もどります$"

MauvilleCity_Text_ThankYouNotEnoughToBattle:
	.string "{PLAYER}さん　ありがとう\n"
	.string "やっぱり　トレーナーって　すごいんですね\p"
	.string "ただ　ポケモンを　もっていて\n"
	.string "たたかわせる　だけじゃ　ほんとうの　いみで\l"
	.string "トレーナーには　なれないんだ⋯⋯$"

MauvilleCity_Text_UncleNoNeedToBeDown:
	.string "おじさん“ミツルくん\n"
	.string "そんなに　しょげることは　ないよ\p"
	.string "これから　もっともっと\n"
	.string "つよくなれば　いいじゃないか！\p"
	.string "さあ　うちに　かえろう\n"
	.string "みんな　まってるよ$"

MauvilleCity_Text_UncleVisitUsSometime:
	.string "おじさん“なるほど　ミツルくんが\n"
	.string "ポケモンを　つかまえるのを\l"
	.string "みまもって　くれたのは　{PLAYER}{KUN}！\l"
	.string "きみ　だったんだね\p"
	.string "よかったら　シダケにも\n"
	.string "あそびに　きてくれないか？\l"
	.string "ミツルくん　きっと　よろこぶから$"

MauvilleCity_Text_WallyPokenavCall:
	.string "⋯⋯　⋯⋯　⋯⋯\n"
	.string "⋯⋯　⋯⋯　⋯⋯　ピッ！\p"
	.string "ミツル“あっ　{PLAYER}さん！\n"
	.string "あのね　おじさんが　ぼくのために\l"
	.string "ポケナビを　てにいれて　くれたんです！\p"
	.string "これで　いつでも　{PLAYER}さんと\n"
	.string "れんらくが　とれますね！\p"
	.string "⋯⋯　⋯⋯　⋯⋯\n"
	.string "⋯⋯　⋯⋯　⋯⋯　ツー$"

MauvilleCity_Text_RegisteredWally:
	.string "ミツルを\n"
	.string "ポケナビに　とうろく　した！$"

MauvilleCity_Text_ScottYouDidntHoldBack:
	.string "エニシダ“へへ⋯⋯\n"
	.string "いまの　しょうぶ　みていたよ！\p"
	.string "きみは　あの　ミツルくん　とかいう\n"
	.string "しょうねんと　ともだち　なんだろう？\p"
	.string "それなのに　てかげん　せずに　たたかい\n"
	.string "みごとに　うちまかした⋯⋯\p"
	.string "うん！　それでこそ　ほんとうの\n"
	.string "ポケモン　しょうぶ　と　いうものだ！\p"
	.string "わたしは　そういう　トレーナーが\n"
	.string "だいすきだなー！\p"
	.string "⋯⋯　⋯⋯　⋯⋯\n"
	.string "これからも　おうえん　しているよ！$"

MauvilleCity_Text_WattsonNeedFavorTakeKey:
	.string "テッセン“おお　{PLAYER}{KUN}\n"
	.string "げんきそうに　しておるのう\l"
	.string "わっはははは！　いいこと　じゃよ！\p"
	.string "よしっ！　きめた！\n"
	.string "{PLAYER}{KUN}に　おねがいを　するぞい！\p"
	.string "じつは　この　キンセツには\n"
	.string "ニューキンセツ　という　ちかとしが　ある\p"
	.string "で　{PLAYER}{KUN}　には\n"
	.string "そこの　はつでんそうちの　スイッチを\l"
	.string "きってきて　ほしいんじゃよ！\p"
	.string "さいきん　はつでんそうちが\n"
	.string "ぼうそうぎみで　なにかと　あぶないからのう\p"
	.string "ほら　これが　ニューキンセツの\n"
	.string "とびらを　あける　カギじゃ！$"

MauvilleCity_Text_WattsonWontBeChallenge:
	.string "テッセン“なーに\n"
	.string "おまえさんなら　だいじょうぶ　じゃ\p"
	.string "ちなみに　ニューキンセツの　いりぐちは\n"
	.string "110ばんどうろで　なみのりを　して\l"
	.string "すぐの　ところに　あるからのう\p"
	.string "では　よろしく　たのんだぞ！\n"
	.string "わっはははは！$"

MauvilleCity_Text_WattsonThanksTakeTM:
	.string "テッセン“わっはははは！\p"
	.string "さすがは　{PLAYER}{KUN}！　おまえさんに\n"
	.string "たのんで　せいかい　じゃったよ！\p"
	.string "これは　おれいじゃ\n"
	.string "10まんボルトの　わざマシン\l"
	.string "えんりょせずに　もっていくが　いいぞ！$"

MauvilleCity_Text_WattsonYoungTakeCharge:
	.string "テッセン“わっはははは！\p"
	.string "わかものの　たのもしい　すがたを　みるのは\n"
	.string "よろこばしい　こと　じゃな！$"

MauvilleCity_Text_NurseHurtMonBackToHealth:
	.string "ポケモンしょうぶを　するのも　いいけど\p"
	.string "もしも　じぶんの　ポケモンが\n"
	.string "たたかいで　きずついたり　したなら\l"
	.string "やさしく　いたわって　あげなきゃね！$"

MauvilleCity_Text_AllSortsOfPeopleComeThrough:
	.string "この　まちは　とうざい　なんぼく　に\n"
	.string "みちが　つうじて　いるから\l"
	.string "いろんな　ひとが　やってきます！$"

MauvilleCity_Text_RydelVeryGenerous:
	.string "あなた　サイクルショップ　には\n"
	.string "もう　いってみた？\p"
	.string "あそこの　ごしゅじんの　カゼノさんは\n"
	.string "すごく　きまえが　いいのよね！$"

MauvilleCity_Text_PokemonCanJumpYouOnBike:
	.string "じてんしゃに　のっていても\n"
	.string "やせいの　ポケモンは　とびだしてくるよ！$"

MauvilleCity_Text_CitySign:
	.string "ここは　キンセツ　シティ\n"
	.string "あかるく　かがやく　たのしい　まち$"

MauvilleCity_Text_GymSign:
	.string "キンセツ　シティ　ポケモンジム\n"
	.string "リーダー　テッセン\l"
	.string "あっかるい　でんげき　オヤジ！$"

MauvilleCity_Text_BikeShopSign:
	.string "じゃりみち　はしれば　こころも　はずむ！\n"
	.string "‘サイクルショップ　カゼノ’$"

MauvilleCity_Text_GameCornerSign:
	.string "だれもが　あそべる　すてきな　スポット！\n"
	.string "‘キンセツ　ゲームコーナー’$"

MauvilleCity_Text_ExplainTV:
	.string "ねえ　きみ\n"
	.string "テレビって　チェック　してるかい？\p"
	.string "さいきんに　なって　おもしろい\n"
	.string "ばんぐみが　きゅうに　ふえたんだぜ！\p"
	.string "いいよね　テレビって\n"
	.string "いきなり　ともだちの　ことが\l"
	.string "しょうかい　されたり\p"
	.string "しらない　うちに　じぶんが\n"
	.string "テレビに　でていたり　するんだよ\p"
	.string "こんど　ぼくも　テレビに\n"
	.string "うつんない　かなー\p"
	.string "きみも　こんどから\n"
	.string "ちゃんと　チェックを　してみなよ！$"

MauvilleCity_Text_BeenCheckingOutTV:
	.string "やあ！\n"
	.string "テレビは　ちゃんと　チェック　してる？$"
