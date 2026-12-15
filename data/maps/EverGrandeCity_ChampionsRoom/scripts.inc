EverGrandeCity_ChampionsRoom_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EverGrandeCity_ChampionsRoom_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, EverGrandeCity_ChampionsRoom_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EverGrandeCity_ChampionsRoom_OnFrame
	.byte 0

EverGrandeCity_ChampionsRoom_OnTransition:
	call Common_EventScript_SetupRivalGfxId
	end

EverGrandeCity_ChampionsRoom_OnWarp:
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_ChampionsRoom_EventScript_PlayerTurnNorth
	.2byte 0

EverGrandeCity_ChampionsRoom_EventScript_PlayerTurnNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

EverGrandeCity_ChampionsRoom_OnFrame:
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_ChampionsRoom_EventScript_EnterRoom
	.2byte 0

EverGrandeCity_ChampionsRoom_EventScript_EnterRoom::
	lockall
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkUp4
	delay 40
	applywaitmovement LOCALID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerApproachWallace
	setvar VAR_TEMP_1, 1
	goto EverGrandeCity_ChampionsRoom_EventScript_Wallace
	releaseall
	end

EverGrandeCity_ChampionsRoom_Movement_PlayerApproachWallace:
	walk_up
	walk_up
	step_end

EverGrandeCity_ChampionsRoom_EventScript_Wallace::
	playbgm MUS_ENCOUNTER_CHAMPION, FALSE
	msgbox EverGrandeCity_ChampionsRoom_Text_IntroSpeech, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLACE, EverGrandeCity_ChampionsRoom_Text_Defeat
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
	end

EverGrandeCity_ChampionsRoom_EventScript_Defeated::
	playse SE_DOOR
	setmetatile 6, 1, METATILE_EliteFour_OpenDoorChampion_Frame, FALSE
	setmetatile 6, 2, METATILE_EliteFour_OpenDoorChampion_Opening, FALSE
	special DrawWholeMapView
	msgbox EverGrandeCity_ChampionsRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
	closemessage
	playse SE_DOOR
	checkplayergender
	call_if_eq VAR_RESULT, MALE, EverGrandeCity_ChampionsRoom_EventScript_PlayMayMusic
	call_if_eq VAR_RESULT, FEMALE, EverGrandeCity_ChampionsRoom_EventScript_PlayBrendanMusic
	addobject LOCALID_CHAMPIONS_ROOM_RIVAL
	call EverGrandeCity_ChampionsRoom_EventScript_RivalApproachPlayer
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, EverGrandeCity_ChampionsRoom_EventScript_MayAdvice
	goto_if_eq VAR_RESULT, FEMALE, EverGrandeCity_ChampionsRoom_EventScript_BrendanAdvice
	end

EverGrandeCity_ChampionsRoom_EventScript_PlayMayMusic::
	playbgm MUS_ENCOUNTER_MAY, FALSE
	return

EverGrandeCity_ChampionsRoom_EventScript_PlayBrendanMusic::
	playbgm MUS_ENCOUNTER_BRENDAN, FALSE
	return

EverGrandeCity_ChampionsRoom_EventScript_MayAdvice::
	msgbox EverGrandeCity_ChampionsRoom_Text_MayAdvice, MSGBOX_DEFAULT
	delay 40
	playse SE_PIN
	applywaitmovement LOCALID_CHAMPIONS_ROOM_RIVAL, Common_Movement_ExclamationMark
	applywaitmovement LOCALID_CHAMPIONS_ROOM_RIVAL, Common_Movement_Delay48
	call EverGrandeCity_ChampionsRoom_EventScript_RivalLookBackAndForth
	msgbox EverGrandeCity_ChampionsRoom_Text_MayItsAlreadyOver, MSGBOX_DEFAULT
	goto EverGrandeCity_ChampionsRoom_EventScript_BirchArrivesExitForHoF
	end

EverGrandeCity_ChampionsRoom_EventScript_BrendanAdvice::
	msgbox EverGrandeCity_ChampionsRoom_Text_BrendanAdvice, MSGBOX_DEFAULT
	delay 40
	playse SE_PIN
	applywaitmovement LOCALID_CHAMPIONS_ROOM_RIVAL, Common_Movement_ExclamationMark
	applywaitmovement LOCALID_CHAMPIONS_ROOM_RIVAL, Common_Movement_Delay48
	call EverGrandeCity_ChampionsRoom_EventScript_RivalLookBackAndForth
	msgbox EverGrandeCity_ChampionsRoom_Text_BrendanYouveWon, MSGBOX_DEFAULT
	goto EverGrandeCity_ChampionsRoom_EventScript_BirchArrivesExitForHoF
	end

EverGrandeCity_ChampionsRoom_EventScript_BirchArrivesExitForHoF::
	closemessage
	addobject LOCALID_CHAMPIONS_ROOM_BIRCH
	applywaitmovement LOCALID_CHAMPIONS_ROOM_BIRCH, EverGrandeCity_ChampionsRoom_Movement_BirchArrives
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	msgbox EverGrandeCity_ChampionsRoom_Text_BirchArriveRatePokedex, MSGBOX_DEFAULT
	call ProfBirch_EventScript_RatePokedex
	msgbox EverGrandeCity_ChampionsRoom_Text_BirchCongratulations, MSGBOX_DEFAULT
	applywaitmovement LOCALID_CHAMPIONS_ROOM_WALLACE, Common_Movement_WalkInPlaceFasterUp
	delay 20
	applywaitmovement LOCALID_CHAMPIONS_ROOM_WALLACE, Common_Movement_WalkInPlaceFasterDown
	msgbox EverGrandeCity_ChampionsRoom_Text_WallaceComeWithMe, MSGBOX_DEFAULT
	closemessage
	delay 30
	applymovement LOCALID_CHAMPIONS_ROOM_WALLACE, EverGrandeCity_ChampionsRoom_Movement_WallaceExitStart
	applymovement LOCALID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerExitStart
	applymovement LOCALID_CHAMPIONS_ROOM_BIRCH, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_CHAMPIONS_ROOM_RIVAL, EverGrandeCity_ChampionsRoom_Movement_RivalFollows
	waitmovement 0
	delay 20
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	msgbox EverGrandeCity_ChampionsRoom_Text_WallaceWaitOutside, MSGBOX_DEFAULT
	checkplayergender
	call_if_eq VAR_RESULT, MALE, EverGrandeCity_ChampionsRoom_EventScript_MayCongratulations
	call_if_eq VAR_RESULT, FEMALE, EverGrandeCity_ChampionsRoom_EventScript_BrendanCongratulations
	closemessage
	applymovement LOCALID_CHAMPIONS_ROOM_WALLACE, EverGrandeCity_ChampionsRoom_Movement_WallaceExit
	applymovement LOCALID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerExit
	waitmovement 0
	setflag FLAG_HIDE_PETALBURG_GYM_GREETER
	warp MAP_EVER_GRANDE_CITY_HALL_OF_FAME, 7, 16
	waitstate
	releaseall
	end

EverGrandeCity_ChampionsRoom_EventScript_MayCongratulations::
	msgbox EverGrandeCity_ChampionsRoom_Text_MayCongratulations, MSGBOX_DEFAULT
	return

EverGrandeCity_ChampionsRoom_EventScript_BrendanCongratulations::
	msgbox EverGrandeCity_ChampionsRoom_Text_BrendanCongratulations, MSGBOX_DEFAULT
	return

EverGrandeCity_ChampionsRoom_EventScript_RivalApproachPlayer::
	applywaitmovement LOCALID_CHAMPIONS_ROOM_RIVAL, EverGrandeCity_ChampionsRoom_Movement_RivalApproachPlayer
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	return

EverGrandeCity_ChampionsRoom_EventScript_RivalLookBackAndForth::
	applywaitmovement LOCALID_CHAMPIONS_ROOM_RIVAL, EverGrandeCity_ChampionsRoom_Movement_RivalLookBackAndForth
	return

EverGrandeCity_ChampionsRoom_Movement_PlayerExitStart:
	walk_up
	walk_up
	step_end

EverGrandeCity_ChampionsRoom_Movement_PlayerExit:
	walk_up
	delay_16
	walk_up
	delay_8
	set_invisible
	step_end

EverGrandeCity_ChampionsRoom_Movement_RivalApproachPlayer:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_up
	walk_in_place_faster_right
	step_end

EverGrandeCity_ChampionsRoom_Movement_RivalLookBackAndForth:
	walk_in_place_faster_up
	delay_16
	walk_in_place_faster_right
	delay_16
	walk_in_place_faster_up
	delay_8
	walk_in_place_faster_right
	delay_16
	step_end

EverGrandeCity_ChampionsRoom_Movement_RivalFollows:
	walk_right
	walk_up
	step_end

EverGrandeCity_ChampionsRoom_Movement_WallaceExitStart:
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

EverGrandeCity_ChampionsRoom_Movement_WallaceExit:
	walk_up
	delay_8
	set_invisible
	step_end

EverGrandeCity_ChampionsRoom_Movement_BirchArrives:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_up
	walk_in_place_faster_left
	step_end

EverGrandeCity_ChampionsRoom_Text_IntroSpeech:
	.string "ミクリ“ようこそ　{PLAYER}{KUN}\p"
	.string "ルネシティで　おこった　だいじけんを\n"
	.string "きみが　ひとりで　かいけつ　したのは\l"
	.string "なかなか　みごと　だったよ\p"
	.string "⋯⋯おっと！\p"
	.string "きみひとりの　ちからで\n"
	.string "かいけつ　したわけでは　なかったな\p"
	.string "きみと⋯⋯　きみの　ポケモンが\n"
	.string "ちからを　あわせたからこそ\l"
	.string "こんなんを　のりこえ　られたんだ\p"
	.string "わたしたち　トレーナーは\n"
	.string "いろんな　どうぐを　あたえたり\l"
	.string "いろんな　わざを　おしえたり　して\l"
	.string "ポケモンを　そだてている⋯⋯\p"
	.string "けれど　わたしたち　じしんも\n"
	.string "ポケモンから　たくさんの　ことを\l"
	.string "おしえられて　いるのさ\p"
	.string "そして　ここは⋯⋯\n"
	.string "その　せいかを　ぶつけあう　ばしょ\p"
	.string "さあ！\p"
	.string "ホウエンで　いちばん　かれいに\n"
	.string "ポケモンと　おどれるのは　だれなのか！\p"
	.string "いま　ここで　みせて　もらおう！$"

EverGrandeCity_ChampionsRoom_Text_Defeat:
	.string "チャンピオンである\n"
	.string "わたしを　うちまかす　とは⋯⋯\p"
	.string "なんと　ワンダフル！\n"
	.string "にくらしいほど　エレガント！\l"
	.string "だけど　とっても　グロリアス！\p"
	.string "さすがだよ　{PLAYER}{KUN}！\p"
	.string "きみは　ほんとうに　すばらしい\n"
	.string "ポケモン　トレーナーだ！$"

EverGrandeCity_ChampionsRoom_Text_PostBattleSpeech:
	.string "ミクリ“きみが　くりだしてきた\n"
	.string "ポケモンの　かずかず⋯⋯\p"
	.string "ときに　はるかぜの　ように　まい\n"
	.string "あるいは　いなづまの　ように　さす\p"
	.string "そんな　ポケモンたちを\n"
	.string "かろやかに　あやつる　きみの　すがた\p"
	.string "この　わたしで　さえも\n"
	.string "ほれぼれ　するほど　だったよ！\p"
	.string "この　ポケモンリーグで\n"
	.string "みごと　ちょうてんに　たった　きみこそ\l"
	.string "ホウエンちほうの　あたらしい⋯⋯$"

EverGrandeCity_ChampionsRoom_Text_MayAdvice:
	.string "ハルカ“{PLAYER}{KUN}！\p"
	.string "チャンピオンに　ちょうせん　するまえに\n"
	.string "アドバイス⋯⋯！$"

EverGrandeCity_ChampionsRoom_Text_MayItsAlreadyOver:
	.string "ハルカ“あれ？　あれれ？\p"
	.string "{PLAYER}{KUN}⋯⋯\n"
	.string "ひょっとして⋯⋯\l"
	.string "もう　おわっちゃった⋯⋯？$"

EverGrandeCity_ChampionsRoom_Text_BrendanAdvice:
	.string "ユウキ“{PLAYER}！\p"
	.string "チャンピオンに　ちょうせん　するまえに\n"
	.string "オレが　アドバイス　してやろうか⋯⋯$"

EverGrandeCity_ChampionsRoom_Text_BrendanYouveWon:
	.string "ユウキ“{PLAYER}⋯⋯\p"
	.string "おまえ　ひょっとして\n"
	.string "チャンピオンに　かったのか？$"

EverGrandeCity_ChampionsRoom_Text_BirchArriveRatePokedex:
	.string "オダマキ“ほれみろ　{RIVAL}！\p"
	.string "{PLAYER}{KUN}なら　しんぱい　いらんと\n"
	.string "わたしが　いったとおり　だろう！\p"
	.string "⋯⋯　⋯⋯　⋯⋯\n"
	.string "{PLAYER}{KUN}　とうとう　やりとげたな\p"
	.string "きみが　トウカ　ジムの　おとうさんに\n"
	.string "かちぬいたと　きいた　ときに\l"
	.string "もしや⋯⋯　とは　おもったが\p"
	.string "まさか　ほんとうに　チャンピオンに\n"
	.string "なってしまうとは　な！\p"
	.string "⋯⋯おお　そうだ！\p"
	.string "きみの　ポケモンずかんは　どうなった？\n"
	.string "わたしに　みせて　ごらん！$"

EverGrandeCity_ChampionsRoom_Text_BirchCongratulations:
	.string "オダマキ“とにかく　おめでとう！\p"
	.string "さあ　むねをはって　おくの　へやに\n"
	.string "いってくるが　いいよ！$"

EverGrandeCity_ChampionsRoom_Text_WallaceComeWithMe:
	.string "ミクリ“{PLAYER}{KUN}\p"
	.string "⋯⋯いや　あらためて　よびなおそう\p"
	.string "あたらしい　チャンピオン！\p"
	.string "さあ　わたしに　ついて　きたまえ$"

EverGrandeCity_ChampionsRoom_Text_WallaceWaitOutside:
	.string "ミクリ“もうしわけ　ないが⋯⋯\p"
	.string "ここから　さきの　へやは\n"
	.string "チャンピオンに　なった　トレーナー　だけが\l"
	.string "はいることの　できる　ばしょ\p"
	.string "きみは　そこで　オダマキはかせと\n"
	.string "いっしょに　まっていて　くれたまえ$"

EverGrandeCity_ChampionsRoom_Text_MayCongratulations:
	.string "ハルカ“⋯⋯がーん！\p"
	.string "⋯⋯　⋯⋯　⋯⋯\n"
	.string "⋯⋯　⋯⋯　⋯⋯\p"
	.string "なーんてね　いいの　いいの！\n"
	.string "だって　そういう　きまり　だもんね！\p"
	.string "{PLAYER}{KUN}！\n"
	.string "ほんとうに　おめでとう！！$"

EverGrandeCity_ChampionsRoom_Text_BrendanCongratulations:
	.string "ユウキ“⋯⋯えーっ！\n"
	.string "⋯⋯　⋯⋯　⋯⋯\n"
	.string "⋯⋯　⋯⋯　⋯⋯\p"
	.string "ま　しかたないか\n"
	.string "そういう　きまり　だもんな\p"
	.string "{PLAYER}！　よかったな\n"
	.string "おめでとう！！$"
