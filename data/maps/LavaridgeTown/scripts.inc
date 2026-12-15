LavaridgeTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LavaridgeTown_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LavaridgeTown_OnFrame
	.byte 0

LavaridgeTown_OnTransition:
	setflag FLAG_VISITED_LAVARIDGE_TOWN
	call_if_set FLAG_WHITEOUT_TO_LAVARIDGE, LavaridgeTown_EventScript_ClearLavaridgeWhiteOut
	call_if_set FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, LavaridgeTown_EventScript_ShowMtChimneyTrainers
	call Common_EventScript_SetupRivalGfxId
	call Common_EventScript_SetupRivalOnBikeGfxId
	call_if_eq VAR_LAVARIDGE_TOWN_STATE, 1, LavaridgeTown_EventScript_CheckSetRivalPos
	call_if_eq VAR_LAVARIDGE_TOWN_STATE, 1, LavaridgeTown_EventScript_HideMapNamePopup
	end

LavaridgeTown_EventScript_ClearLavaridgeWhiteOut::
	clearflag FLAG_WHITEOUT_TO_LAVARIDGE
	return

LavaridgeTown_EventScript_CheckSetRivalPos::
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8004, 9, LavaridgeTown_EventScript_SetRivalPos
	return

LavaridgeTown_EventScript_SetRivalPos::
	setobjectxyperm LOCALID_LAVARIDGE_RIVAL, 11, 9
	setobjectxyperm LOCALID_LAVARIDGE_RIVAL_ON_BIKE, 9, 8
	setobjectmovementtype LOCALID_LAVARIDGE_RIVAL_ON_BIKE, MOVEMENT_TYPE_FACE_UP
	clearflag FLAG_HIDE_LAVARIDGE_TOWN_RIVAL
	return

LavaridgeTown_EventScript_ShowMtChimneyTrainers::
	clearflag FLAG_HIDE_MT_CHIMNEY_TRAINERS
	return

LavaridgeTown_EventScript_HideMapNamePopup::
	setflag FLAG_HIDE_MAP_NAME_POPUP
	return

LavaridgeTown_OnFrame:
	map_script_2 VAR_LAVARIDGE_TOWN_STATE, 1, LavaridgeTown_EventScript_RivalGiveGoGoggles
	.2byte 0

LavaridgeTown_EventScript_RivalGiveGoGoggles::
	lockall
	getplayerxy VAR_0x8008, VAR_0x8009
	call_if_eq VAR_0x8008, 9, LavaridgeTown_EventScript_RivalNoticePlayer
	call_if_ne VAR_0x8008, 9, LavaridgeTown_EventScript_RivalExitHerbShop
	delay 20
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LavaridgeTown_EventScript_PlayMayMusic
	call_if_eq VAR_RESULT, FEMALE, LavaridgeTown_EventScript_PlayBrendanMusic
	call_if_eq VAR_0x8008, 9, LavaridgeTown_EventScript_RivalApproachPlayer1
	call_if_ne VAR_0x8008, 9, LavaridgeTown_EventScript_RivalApproachPlayer2
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, LavaridgeTown_EventScript_MayGiveGoGoggles
	goto_if_eq VAR_RESULT, FEMALE, LavaridgeTown_EventScript_BrendanGiveGoGoggles
	end

LavaridgeTown_EventScript_MayGiveGoGoggles::
	msgbox LavaridgeTown_Text_MayNiceBadgesTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_GO_GOGGLES
	setflag FLAG_RECEIVED_GO_GOGGLES
	msgbox LavaridgeTown_Text_MayExplainGoGogglesChallengeDad, MSGBOX_DEFAULT
	goto LavaridgeTown_EventScript_RivalExit
	end

LavaridgeTown_EventScript_BrendanGiveGoGoggles::
	msgbox LavaridgeTown_Text_BrendanNiceBadgesTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_GO_GOGGLES
	setflag FLAG_RECEIVED_GO_GOGGLES
	msgbox LavaridgeTown_Text_BrendanExplainGoGogglesChallengeDad, MSGBOX_DEFAULT
	goto LavaridgeTown_EventScript_RivalExit
	end

LavaridgeTown_EventScript_RivalExit::
	closemessage
	removeobject LOCALID_LAVARIDGE_RIVAL
	addobject LOCALID_LAVARIDGE_RIVAL_ON_BIKE
	delay 30
	call_if_eq VAR_0x8008, 9, LavaridgeTown_EventScript_RivalExit1
	call_if_ne VAR_0x8008, 9, LavaridgeTown_EventScript_RivalExit2
	removeobject LOCALID_LAVARIDGE_RIVAL_ON_BIKE
	setvar VAR_LAVARIDGE_TOWN_STATE, 2
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

LavaridgeTown_EventScript_PlayMayMusic::
	playbgm MUS_ENCOUNTER_MAY, TRUE
	return

LavaridgeTown_EventScript_PlayBrendanMusic::
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	return

LavaridgeTown_EventScript_RivalNoticePlayer::
	applywaitmovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_WalkInPlaceFasterUp
	playse SE_PIN
	applywaitmovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_ExclamationMark
	applywaitmovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_Delay48
	return

LavaridgeTown_EventScript_RivalExitHerbShop::
	opendoor 12, 15
	waitdooranim
	addobject LOCALID_LAVARIDGE_RIVAL
	applywaitmovement LOCALID_LAVARIDGE_RIVAL, LavaridgeTown_Movement_RivalExitHerbShop
	closedoor 12, 15
	waitdooranim
	applywaitmovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_WalkInPlaceFasterLeft
	playse SE_PIN
	applywaitmovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_ExclamationMark
	applywaitmovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_Delay48
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	return

LavaridgeTown_EventScript_RivalApproachPlayer1::
	applywaitmovement LOCALID_LAVARIDGE_RIVAL, LavaridgeTown_Movement_RivalApproachPlayer1
	return

LavaridgeTown_EventScript_RivalApproachPlayer2::
	applywaitmovement LOCALID_LAVARIDGE_RIVAL, LavaridgeTown_Movement_RivalApproachPlayer2
	return

LavaridgeTown_EventScript_RivalExit1::
	applymovement LOCALID_PLAYER, LavaridgeTown_Movement_PlayerWatchRivalExit
	applymovement LOCALID_LAVARIDGE_RIVAL_ON_BIKE, LavaridgeTown_Movement_RivalExit1
	waitmovement 0
	return

LavaridgeTown_EventScript_RivalExit2::
	applywaitmovement LOCALID_LAVARIDGE_RIVAL_ON_BIKE, LavaridgeTown_Movement_RivalExit2
	return

LavaridgeTown_Movement_RivalExit2:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

LavaridgeTown_Movement_PlayerWatchRivalExit:
	delay_16
	delay_8
	walk_in_place_faster_right
	step_end

LavaridgeTown_Movement_RivalExit1:
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

LavaridgeTown_Movement_RivalApproachPlayer2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

LavaridgeTown_Movement_RivalApproachPlayer1:
	walk_left
	walk_left
	walk_up
	step_end

LavaridgeTown_Movement_RivalExitHerbShop:
	walk_down
	step_end

LavaridgeTown_EventScript_HotSpringsTrigger::
	specialvar VAR_RESULT, GetPlayerFacingDirection
	goto_if_eq VAR_RESULT, DIR_SOUTH, LavaridgeTown_EventScript_EnteredHotSprings
	end

LavaridgeTown_EventScript_EnteredHotSprings::
	incrementgamestat GAME_STAT_ENTERED_HOT_SPRINGS
	end

LavaridgeTown_EventScript_ExpertM::
	msgbox LavaridgeTown_Text_HotSpringsNeverRunDry, MSGBOX_NPC
	end

LavaridgeTown_EventScript_OldMan::
	msgbox LavaridgeTown_Text_PokemonNippedBackside, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_Twin::
	msgbox LavaridgeTown_Text_BatheInHotSpringsEveryDay, MSGBOX_NPC
	end

LavaridgeTown_EventScript_HotSpringsOldWoman1::
	msgbox LavaridgeTown_Text_IfPokemonInHotSprings, MSGBOX_NPC
	end

LavaridgeTown_EventScript_HotSpringsOldWoman2::
	msgbox LavaridgeTown_Text_HotSpringsClaims, MSGBOX_NPC
	end

LavaridgeTown_EventScript_ExpertF::
	msgbox LavaridgeTown_Text_OhYouLikeHotSprings, MSGBOX_NPC
	end

LavaridgeTown_EventScript_EggWoman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_LAVARIDGE_EGG, LavaridgeTown_EventScript_ReceivedEgg
	msgbox LavaridgeTown_Text_HaveEggWillYouTakeIt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_EventScript_DeclineEgg
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, LavaridgeTown_EventScript_NoRoomForEgg
	msgbox LavaridgeTown_Text_HopeYoullWalkPlentyWithEgg, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_LAVARIDGE_EGG
	playfanfare MUS_OBTAIN_ITEM
	message LavaridgeTown_Text_ReceivedTheEgg
	waitfanfare
	giveegg SPECIES_WYNAUT
	release
	end

LavaridgeTown_EventScript_ReceivedEgg::
	msgbox LavaridgeTown_Text_EverySoOftenEggFoundAtDayCare, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_NoRoomForEgg::
	msgbox LavaridgeTown_Text_NoRoomForThisEgg, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_DeclineEgg::
	msgbox LavaridgeTown_Text_AsYouWishThen, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_TownSign::
	msgbox LavaridgeTown_Text_TownSign, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_GymSign::
	msgbox LavaridgeTown_Text_GymSign, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_HerbShopSign::
	msgbox LavaridgeTown_Text_HerbShopSign, MSGBOX_SIGN
	end

LavaridgeTown_Text_MayNiceBadgesTakeThis:
	.string "ハルカ“{PLAYER}{KUN}！　ひさしぶり！\p"
	.string "あら？　あたしが　おんせんに\n"
	.string "はいったり　してる　あいだに\l"
	.string "フエンの　ジムバッジ　てに　いれたんだ！\p"
	.string "かなり　ポケモン　あつめてる　っていうか\n"
	.string "そだてて　いるんだね！\p"
	.string "じゃあ　これを　あげても\n"
	.string "だいじょうぶ　だよね$"

LavaridgeTown_Text_MayExplainGoGogglesChallengeDad:
	.string "ハルカ“その　ゴーゴーゴーグルが　あると\n"
	.string "111ばん　どうろの　さばくにも\l"
	.string "はいれるように　なるんだよ！\p"
	.string "それにしても　{PLAYER}{KUN}\n"
	.string "ポケモンジムに　ちょうせん　だなんて⋯⋯\p"
	.string "あたしに　まけたくない　からって\n"
	.string "がんばって　いるのね！\p"
	.string "じゃあ　あたし　トウカで　{PLAYER}{KUN}の\n"
	.string "おとうさんに　ちょうせん　しようかな？\p"
	.string "{PLAYER}{KUN}　じゃあ　またね！$"

LavaridgeTown_Text_BrendanNiceBadgesTakeThis:
	.string "ユウキ“{PLAYER}　ひさしぶり　だな\n"
	.string "ちょうしは　どう？\p"
	.string "ふうん⋯⋯\n"
	.string "バッジは　けっこう　あつめてるんだな\p"
	.string "じゃ\n"
	.string "こいつを　やろうかな？$"

LavaridgeTown_Text_BrendanExplainGoGogglesChallengeDad:
	.string "ユウキ“それを　もっていれば\n"
	.string "111ばん　どうろの　さばくに　はいれるよ\p"
	.string "さばくにしか　いない\n"
	.string "ポケモンも　いるはず　だから\l"
	.string "よかったら　いけば⋯⋯？\p"
	.string "オレは⋯⋯\n"
	.string "トウカの　ジムリーダー　センリさんに\l"
	.string "ちょうせん　してみようかな⋯⋯\p"
	.string "{PLAYER}の　とうさん\n"
	.string "{PLAYER}と　ちがって　つよそうだからな\p"
	.string "じゃな！$"

LavaridgeTown_Text_HaveEggWillYouTakeIt:
	.string "タマゴを　かえそうと　おもって\n"
	.string "すなぶろに　いれて　あたためていたが\l"
	.string "それだけ　じゃあ　だめらしいの⋯⋯\p"
	.string "なんでも　げんきな　ポケモンと　いっしょに\n"
	.string "つれてあるいた　ほうが　いいそうな⋯⋯\p"
	.string "おまえさん　トレーナー　じゃろ？\n"
	.string "しかも　げんきな　ポケモンを　つれておる\p"
	.string "どうかね？\n"
	.string "タマゴを　かえして　みるかね？$"

LavaridgeTown_Text_HopeYoullWalkPlentyWithEgg:
	.string "タマゴと　いっしょに\n"
	.string "たーっぷり　あるいて　おくれ！$"

LavaridgeTown_Text_ReceivedTheEgg:
	.string "{PLAYER}は\n"
	.string "タマゴを　もらった！$"

LavaridgeTown_Text_NoRoomForThisEgg:
	.string "あれ？　ポケモン　いっぱいで\n"
	.string "タマゴを　つれて　あるけないよ⋯⋯$"

LavaridgeTown_Text_AsYouWishThen:
	.string "そうかね⋯⋯\p"
	.string "まあ　タマゴを　かえしたく　なったら\n"
	.string "また　はなしかけて　おくれよ$"

LavaridgeTown_Text_EverySoOftenEggFoundAtDayCare:
	.string "ポケモンの　タマゴは\n"
	.string "ときどき　そだてやさんで　みつかる⋯⋯\p"
	.string "そんな　うわさを　きいたよ$"

LavaridgeTown_Text_HotSpringsNeverRunDry:
	.string "くめども　くめども　おゆが　でる\n"
	.string "ポットでも　ないのに　おゆが　でる\p"
	.string "⋯⋯ふしぎ　じゃろ？\p"
	.string "かざんが　ちかくに　あるところ　では\n"
	.string "ちかすいが　ようがんの　ねつで\l"
	.string "あたためられて　いるのじゃよ！$"

LavaridgeTown_Text_PokemonNippedBackside:
	.string "こうして　すなに　うまっていると\n"
	.string "はあぁ⋯⋯\p"
	.string "あたたかくって　イイキモチ⋯⋯\p"
	.string "⋯⋯ん？　イテテッ！\p"
	.string "しりを　ポケモンに　かまれた！$"

LavaridgeTown_Text_OhYouLikeHotSprings:
	.string "おや　あんた\n"
	.string "おんせんが　すき　なのかい？\p"
	.string "まだ　わかいのに　めずらしいねえ⋯⋯$"

LavaridgeTown_Text_BatheInHotSpringsEveryDay:
	.string "あたし　アスナさん　みたいに\n"
	.string "すてきで　つよい　ジムリーダーに　なるため\l"
	.string "まいにち　おんせんに　はいってるの！$"

LavaridgeTown_Text_IfPokemonInHotSprings:
	.string "おんせんに　ポケモン　いれると\n"
	.string "でんきぶろや　あわぶろ　はたまた\l"
	.string "ようがんぶろに　なって　すごそうだわ$"

LavaridgeTown_Text_HotSpringsClaims:
	.string "この　おんせんは⋯⋯\p"
	.string "しんけいつう　きんにくつう　それから\n"
	.string "れんあいのなやみ　おかねもうけ　などに\l"
	.string "こうかてき　なんだとさ⋯⋯$"

LavaridgeTown_Text_TownSign:
	.string "ここは　フエン　タウン\n"
	.string "ポケセン　おんせん　よいところ$"

LavaridgeTown_Text_GymSign:
	.string "フエン　タウン　ポケモンジム\n"
	.string "リーダー　アスナ\l"
	.string "やけど　しそうな　じょうねつの　ひと$"

LavaridgeTown_Text_HerbShopSign:
	.string "‘ポケモン　かんぽうやく’\n"
	.string "りょうやく　くちに　にがし！$"
