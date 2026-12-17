MtChimney_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, MtChimney_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, MtChimney_OnTransition
	.byte 0

MtChimney_OnTransition:
	setvar VAR_JAGGED_PASS_ASH_WEATHER, 1
	end

MtChimney_OnResume:
	setstepcallback STEP_CB_ASH
	end

MtChimney_EventScript_Archie::
	lock
	faceplayer
	call_if_unset FLAG_EVIL_LEADER_PLEASE_STOP, MtChimney_EventScript_ArchieGoStopTeamMagma
	call_if_set FLAG_EVIL_LEADER_PLEASE_STOP, MtChimney_EventScript_ArchieBusyFighting
	closemessage
	applywaitmovement LOCALID_MT_CHIMNEY_ARCHIE, Common_Movement_FaceOriginalDirection
	setflag FLAG_EVIL_LEADER_PLEASE_STOP
	release
	end

MtChimney_EventScript_ArchieGoStopTeamMagma::
	msgbox MtChimney_Text_ArchieGoStopTeamMagma, MSGBOX_DEFAULT
	return

MtChimney_EventScript_ArchieBusyFighting::
	msgbox MtChimney_Text_ArchieIHaveMyHandsFull, MSGBOX_DEFAULT
	return

MtChimney_EventScript_Maxie::
	lockall
	playbgm MUS_ENCOUNTER_MAGMA, FALSE
	msgbox MtChimney_Text_MeteoriteWillActivateVolcano, MSGBOX_DEFAULT
	applywaitmovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_FacePlayer
	playse SE_PIN
	applywaitmovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_ExclamationMark
	applywaitmovement LOCALID_MT_CHIMNEY_MAXIE, Common_Movement_Delay48
	msgbox MtChimney_Text_MaxieIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_MAXIE_MT_CHIMNEY, MtChimney_Text_MaxieDefeat
	msgbox MtChimney_Text_MaxieYouHaventSeenLastOfMagma, MSGBOX_DEFAULT
	closemessage
	delay 30
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MT_CHIMNEY_MAXIE
	removeobject LOCALID_MT_CHIMNEY_MAGMA_GRUNT_1
	removeobject LOCALID_MT_CHIMNEY_TABITHA
	removeobject LOCALID_MT_CHIMNEY_MAGMA_GRUNT_2
	setflag FLAG_HIDE_MT_CHIMNEY_TEAM_MAGMA
	fadescreen FADE_FROM_BLACK
	setobjectxyperm LOCALID_MT_CHIMNEY_ARCHIE, 10, 12
	addobject LOCALID_MT_CHIMNEY_ARCHIE
	call_if_eq VAR_FACING, DIR_EAST, MtChimney_EventScript_ArchieApproachPlayerEast
	call_if_eq VAR_FACING, DIR_NORTH, MtChimney_EventScript_ArchieApproachPlayerNorth
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	msgbox MtChimney_Text_ArchieThankYou, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_FACING, DIR_EAST, MtChimney_EventScript_ArchieExitEast
	call_if_eq VAR_FACING, DIR_NORTH, MtChimney_EventScript_ArchieExitNorth
	removeobject LOCALID_MT_CHIMNEY_ARCHIE
	setflag FLAG_HIDE_MT_CHIMNEY_TEAM_AQUA
	setflag FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY
	clearflag FLAG_HIDE_FALLARBOR_HOUSE_PROF_COZMO
	setflag FLAG_HIDE_METEOR_FALLS_1F_1R_COZMO
	clearflag FLAG_HIDE_MT_CHIMNEY_LAVA_COOKIE_LADY
	releaseall
	end

MtChimney_EventScript_ArchieApproachPlayerEast::
	applywaitmovement LOCALID_MT_CHIMNEY_ARCHIE, MtChimney_Movement_ArchieApproachPlayerEast
	return

MtChimney_EventScript_ArchieApproachPlayerNorth::
	applywaitmovement LOCALID_MT_CHIMNEY_ARCHIE, MtChimney_Movement_ArchieApproachPlayerNorth
	return

MtChimney_EventScript_ArchieExitEast::
	applywaitmovement LOCALID_MT_CHIMNEY_ARCHIE, MtChimney_Movement_ArchieExitEast
	return

MtChimney_EventScript_ArchieExitNorth::
	applywaitmovement LOCALID_MT_CHIMNEY_ARCHIE, MtChimney_Movement_ArchieExitNorth
	return

MtChimney_EventScript_LavaCookieLady::
	lock
	faceplayer
	showmoneybox 0, 0
	msgbox MtChimney_Text_LavaCookiesJust200, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtChimney_EventScript_DeclineLavaCookie
	checkmoney 200
	goto_if_eq VAR_RESULT, FALSE, MtChimney_EventScript_NotEnoughMoney
	msgbox MtChimney_Text_ThankYouDear, MSGBOX_DEFAULT
	checkitemspace ITEM_LAVA_COOKIE
	call_if_eq VAR_RESULT, TRUE, MtChimney_EventScript_RemoveMoney
	giveitem ITEM_LAVA_COOKIE
	goto_if_eq VAR_RESULT, FALSE, MtChimney_EventScript_BagIsFull
	hidemoneybox
	release
	end

MtChimney_EventScript_BagIsFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

MtChimney_EventScript_RemoveMoney::
	removemoney 200
	updatemoneybox
	return

MtChimney_EventScript_DeclineLavaCookie::
	msgbox MtChimney_Text_OhFineThen, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

MtChimney_EventScript_NotEnoughMoney::
	msgbox MtChimney_Text_YouveNotGotTheMoney, MSGBOX_DEFAULT
	hidemoneybox
	release
	end

MtChimney_Movement_ArchieApproachPlayerEast:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	step_end

MtChimney_Movement_ArchieExitEast:
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_ArchieApproachPlayerNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	step_end

MtChimney_Movement_ArchieExitNorth:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused1:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused2:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused3:
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused4:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused5:
	delay_16
	delay_16
	delay_16
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused6:
	delay_16
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused7:
	delay_16
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

MtChimney_Movement_Unused8:
	delay_16
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_down
	step_end

MtChimney_Movement_Unused9:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused10:
	walk_down
	step_end

MtChimney_Movement_Unused11:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused12:
	delay_16
	delay_16
	walk_in_place_faster_left
	delay_16
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused13:
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_left
	delay_16
	walk_down
	walk_down
	step_end

MtChimney_Movement_Unused14:
	lock_facing_direction
	walk_fast_left
	unlock_facing_direction
	face_right
	step_end

MtChimney_Movement_Unused15:
	walk_left
	walk_in_place_faster_right
	delay_16
	step_end

MtChimney_EventScript_BusyAquaGrunt1::
	msgbox MtChimney_Text_MagmaOutnumbersUs, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyAquaGrunt2::
	msgbox MtChimney_Text_LessHabitatForWaterPokemon, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyAquaGrunt3::
	msgbox MtChimney_Text_MagmasNameSimilar, MSGBOX_SIGN
	end

MtChimney_EventScript_Tabitha::
	trainerbattle_single TRAINER_TABITHA_MT_CHIMNEY, MtChimney_Text_TabithaIntro, MtChimney_Text_TabithaDefeat
	msgbox MtChimney_Text_TabithaPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_MT_CHIMNEY_2, MtChimney_Text_Grunt2Intro, MtChimney_Text_Grunt2Defeat
	msgbox MtChimney_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_BusyMagmaGrunt1::
	msgbox MtChimney_Text_TeamAquaAlwaysMessingWithPlans, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt2::
	msgbox MtChimney_Text_MeteoritesPackAmazingPower, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt3::
	msgbox MtChimney_Text_YouBetterNotMessWithUs, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt4::
	msgbox MtChimney_Text_AquasNameSimilar, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt5::
	msgbox MtChimney_Text_DouseThemInFire, MSGBOX_SIGN
	end

MtChimney_EventScript_BusyMagmaGrunt6::
	msgbox MtChimney_Text_KeepMakingMoreLand, MSGBOX_SIGN
	end

MtChimney_EventScript_MagmaPoochyena::
	msgbox MtChimney_Text_Bufoh, MSGBOX_SIGN
	end

MtChimney_EventScript_AquaPoochyena::
	msgbox MtChimney_Text_Bushaa, MSGBOX_SIGN
	end

MtChimney_EventScript_MeteoriteMachine::
	lockall
	goto_if_unset FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, MtChimney_EventScript_MachineOn
	goto_if_set FLAG_RECEIVED_METEORITE, MtChimney_EventScript_MachineOff
	msgbox MtChimney_Text_RemoveTheMeteorite, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MtChimney_EventScript_LeaveMeteoriteAlone
	msgbox MtChimney_Text_PlayerRemovedMeteorite, MSGBOX_DEFAULT
	giveitem ITEM_METEORITE
	setflag FLAG_RECEIVED_METEORITE
	releaseall
	end

MtChimney_EventScript_LeaveMeteoriteAlone::
	msgbox MtChimney_Text_PlayerLeftMeteorite, MSGBOX_DEFAULT
	releaseall
	end

MtChimney_EventScript_MachineOff::
	msgbox MtChimney_Text_MachineMakesNoResponse, MSGBOX_DEFAULT
	releaseall
	end

MtChimney_EventScript_MachineOn::
	msgbox MtChimney_Text_MeteoriteFittedOnMachine, MSGBOX_DEFAULT
	releaseall
	end

MtChimney_EventScript_RouteSign::
	msgbox MtChimney_Text_RouteSign, MSGBOX_SIGN
	end

MtChimney_EventScript_Shelby::
	trainerbattle_single TRAINER_SHELBY_1, MtChimney_Text_ShelbyIntro, MtChimney_Text_ShelbyDefeat, MtChimney_EventScript_DefeatedShelby
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MtChimney_EventScript_RematchShelby
	msgbox MtChimney_Text_ShelbyPostBattle, MSGBOX_DEFAULT
	release
	end

MtChimney_EventScript_DefeatedShelby::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox MtChimney_Text_ShelbyRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_SHELBY_1
	release
	end

MtChimney_EventScript_RematchShelby::
	trainerbattle_rematch TRAINER_SHELBY_1, MtChimney_Text_ShelbyRematchIntro, MtChimney_Text_ShelbyRematchDefeat
	msgbox MtChimney_Text_ShelbyPostRematch, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Melissa::
	trainerbattle_single TRAINER_MELISSA, MtChimney_Text_MelissaIntro, MtChimney_Text_MelissaDefeat
	msgbox MtChimney_Text_MelissaPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Sheila::
	trainerbattle_single TRAINER_SHEILA, MtChimney_Text_SheilaIntro, MtChimney_Text_SheilaDefeat
	msgbox MtChimney_Text_SheilaPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Shirley::
	trainerbattle_single TRAINER_SHIRLEY, MtChimney_Text_ShirleyIntro, MtChimney_Text_ShirleyDefeat
	msgbox MtChimney_Text_ShirleyPostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_MT_CHIMNEY_1, MtChimney_Text_Grunt1Intro, MtChimney_Text_Grunt1Defeat
	msgbox MtChimney_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

MtChimney_EventScript_Sawyer::
	trainerbattle_single TRAINER_SAWYER_1, MtChimney_Text_SawyerIntro, MtChimney_Text_SawyerDefeat, MtChimney_EventScript_SawyerDefeated
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, MtChimney_EventScript_SawyerRematch
	msgbox MtChimney_Text_SawyerPostBattle, MSGBOX_DEFAULT
	release
	end

MtChimney_EventScript_SawyerDefeated::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox MtChimney_Text_SawyerRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_SAWYER_1
	release
	end

MtChimney_EventScript_SawyerRematch::
	trainerbattle_rematch TRAINER_SAWYER_1, MtChimney_Text_SawyerRematchIntro, MtChimney_Text_SawyerRematchDefeat
	msgbox MtChimney_Text_SawyerPostRematch, MSGBOX_AUTOCLOSE
	end

MtChimney_Text_MeteoriteWillActivateVolcano:
	.string "いんせきに　ひめられた　ちから\p"
	.string "この　そうちで　ぞうふく　すれば\n"
	.string "たちまちの　うちに　えんとつやまの\l"
	.string "かざん　かつどうは　かっぱつになる⋯⋯\p"
	.string "その　エネルギーが\n"
	.string "かこうの　おくふかくに　はたらきかけ\l"
	.string "そして　ふふふ⋯⋯$"

MtChimney_Text_MaxieIntro:
	.string "マツブサ“ん？　だれだ　おまえは\p"
	.string "⋯⋯　⋯⋯　⋯⋯\n"
	.string "⋯⋯　⋯⋯　⋯⋯\p"
	.string "さいきん　アクアだんの　かつどうを\n"
	.string "じゃまする　こどもがいる　と\l"
	.string "アオギリの　やつが　ぼやいて　いたが\l"
	.string "それは　おまえの　ことか\p"
	.string "⋯⋯ふん！\n"
	.string "われわれ　マグマだんの　じゃまも\l"
	.string "してくれようって　わけだな！\p"
	.string "いいか？　いきものは　りくちに　あがり\n"
	.string "しんかを　くりかえしてきた\p"
	.string "そう　だいちこそが　すべてなのだ！\p"
	.string "だから　われわれ　マグマだんは\n"
	.string "だいちを　ふやすことで\l"
	.string "ひとと　ポケモンの　はってんを　めざす！\p"
	.string "そのために　ひつよう　なのが\n"
	.string "このやまに　ねむる　アイツ⋯⋯\p"
	.string "おっと！　そんなことまで\n"
	.string "おまえが　しる　ひつようは　なかったな\p"
	.string "そんなことより\n"
	.string "われわれの　じゃまを　したら　どうなるか\l"
	.string "おまえに　わからせて　やろう！$"

MtChimney_Text_MaxieDefeat:
	.string "なに！？\p"
	.string "この　マツブサとも　あろう　ものが\n"
	.string "ゆだん　したか！？$"

MtChimney_Text_MaxieYouHaventSeenLastOfMagma:
	.string "マツブサ“まあ　いい\n"
	.string "このばは　ひとまず　あきらめよう⋯⋯\p"
	.string "だが　マグマだんの　かつどうは\n"
	.string "これで　おわったわけでは　ないのだ！\p"
	.string "ふふふ⋯⋯\p"
	.string "いんせきなど　つかわなくとも\n"
	.string "あの　たまが　てにはいれば　ふふふ⋯⋯$"

MtChimney_Text_TabithaIntro:
	.string "ウヒョヒョ！\p"
	.string "おまえ　ここまで　きたのか！\p"
	.string "だけど　おそかったぜ\n"
	.string "りゅうせいのたきで　みつけた\l"
	.string "いんせきは　リーダーに　わたしたからな！$"

MtChimney_Text_TabithaDefeat:
	.string "ウヒョヒョ⋯⋯\p"
	.string "オレが　まけても　リーダーが　ちゃんと\n"
	.string "アイツを　めざめさせて⋯⋯$"

MtChimney_Text_TabithaPostBattle:
	.string "リーダー！　はやく！\n"
	.string "いんせきの　パワーを　アイツに！\p"
	.string "ウヒョヒョ⋯⋯！$"

MtChimney_Text_Grunt2Intro:
	.string "オレら　マグマだんは\n"
	.string "みんなの　ために　がんばってるんだ！\p"
	.string "だって　アイツの　ちからで\n"
	.string "だいちが　ふえれば　みんなも\l"
	.string "すむところが　ふえて　うれしいだろ？$"

MtChimney_Text_Grunt2Defeat:
	.string "あれー？\n"
	.string "オレ　まけたのー！？$"

MtChimney_Text_Grunt2PostBattle:
	.string "オレらの　リーダーは\n"
	.string "‘みんなが　よろこぶ　ことだ’って\l"
	.string "いってるんだ！\p"
	.string "なのに　なんで　みんな　ジャマするんだ？$"

MtChimney_Text_Grunt1Intro:
	.string "りくちが　ふえて　くれたら\n"
	.string "おおきな　マイホーム　だって　もてるわ！\p"
	.string "ようがんの　うえに　ひっこし　するのよ！$"

MtChimney_Text_Grunt1Defeat:
	.string "わたしの　マイホームの　ゆめが⋯⋯$"

MtChimney_Text_Grunt1PostBattle:
	.string "あんた　なんか　うみに　プカプカ\n"
	.string "うかんで　いれば　いいのよ！$"

MtChimney_Text_TeamAquaAlwaysMessingWithPlans:
	.string "アクアだんの　やつらめ⋯⋯\n"
	.string "いちいち　オレたちの　じゃまを　しやがって！$"

MtChimney_Text_MeteoritesPackAmazingPower:
	.string "いんせきには　すごい　パワーが　あるのだ！$"

MtChimney_Text_YouBetterNotMessWithUs:
	.string "オレたちの　じゃまを　するな！\p"
	.string "アイツを　ふっかつ　させるのは\n"
	.string "みんなの　ために　やってること　なんだ！$"

MtChimney_Text_AquasNameSimilar:
	.string "オレたちは　マグマだん！\p"
	.string "やつらは　アクアだん！\p"
	.string "にたような　なまえを　つけやがって\n"
	.string "いまいましい　やつらだ！$"

MtChimney_Text_DouseThemInFire:
	.string "よーし！\n"
	.string "ほのおを　ぶっかけてやれー！！$"

MtChimney_Text_KeepMakingMoreLand:
	.string "もっと　もっと　だいちを　ふやすぜ！！$"

MtChimney_Text_Bufoh:
	.string "ぶふぉー！！$"

MtChimney_Text_ArchieGoStopTeamMagma:
	.string "アオギリ“むむむ　{PLAYER}！\n"
	.string "やっぱり　ここにも　あらわれたか！\p"
	.string "ほら！　マグマだんの　れんちゅうが\n"
	.string "なにを　たくらんで　いるのか　みてみろ！\p"
	.string "やつらは　うばった　いんせきの　パワーを\n"
	.string "かざんに　ながしこもうと　しているんだ！\p"
	.string "そんなことを　したら\n"
	.string "かざんが　だいふんか　するじゃないか！$"

MtChimney_Text_ArchieIHaveMyHandsFull:
	.string "アオギリ“うーむ　むむむ！\p"
	.string "マツブサの　やつを　とめに　いきたいが\n"
	.string "さすがの　おれも\l"
	.string "3にん　どうじに　あいてを　していては\l"
	.string "てが　はなせない！$"

MtChimney_Text_ArchieThankYou:
	.string "アオギリ“{PLAYER}⋯⋯　たすかったよ\n"
	.string "おまえの　おかげで　マグマだんの\l"
	.string "はかいかつどうを　ふせぐことが　できた\p"
	.string "だが　おまえは⋯⋯\n"
	.string "どちらの　みかた　なんだ⋯⋯\p"
	.string "まあ　いい\p"
	.string "われわれは　ひきつづき\n"
	.string "マグマだんを　おいかけると　しよう！\p"
	.string "{PLAYER}　おまえとは　また\n"
	.string "どこかで　あうことに　なりそうだな⋯⋯$"

MtChimney_Text_MagmaOutnumbersUs:
	.string "くそう　マグマだんが　おおすぎる⋯⋯\n"
	.string "このままでは　まずいぞ！$"

MtChimney_Text_LessHabitatForWaterPokemon:
	.string "だいちを　ふやしたら\n"
	.string "みずポケモンが　すむ　ばしょが\l"
	.string "へってしまう　じゃねーか！$"

MtChimney_Text_MagmasNameSimilar:
	.string "オレたちは　アクアだん！\p"
	.string "やつらは　マグマだん！\p"
	.string "まぎらわしい　なまえを　つけやがって\n"
	.string "しゃくにさわる　やつらだ！$"

MtChimney_Text_Bushaa:
	.string "ぷしゃー！！$"

MtChimney_Text_LavaCookiesJust200:
	.string "えんとつやま　めいぶつ\n"
	.string "フエンせんべい　ひとつ　200えん！\l"
	.string "かって　おいきよ$"

MtChimney_Text_ThankYouDear:
	.string "どうも　ありがとね$"

MtChimney_Text_YouveNotGotTheMoney:
	.string "おやまあ　おかねが　なくちゃ\n"
	.string "ものは　かえないよ$"

MtChimney_Text_OhFineThen:
	.string "あら　そうかい$"

MtChimney_Text_MeteoriteFittedOnMachine:
	.string "なぞの　そうちに\n"
	.string "いんせきが　はめられている⋯⋯\p"
	.string "なにかの　エネルギーを\n"
	.string "ためている　さいちゅうの　ようだ$"

MtChimney_Text_RemoveTheMeteorite:
	.string "なぞの　そうちに\n"
	.string "いんせきが　はめられている⋯⋯\p"
	.string "いんせきを　とりますか？$"

MtChimney_Text_PlayerRemovedMeteorite:
	.string "{PLAYER}は　いんせきを\n"
	.string "そうちから　とりはずした！$"

MtChimney_Text_PlayerLeftMeteorite:
	.string "{PLAYER}は　いんせきを\n"
	.string "そのままに　しておいた$"

MtChimney_Text_MachineMakesNoResponse:
	.string "なぞの　そうち⋯⋯\n"
	.string "まったく　はんのう　しない⋯⋯$"

MtChimney_Text_RouteSign:
	.string "{DOWN_ARROW}　デコボコさんどう\n"
	.string "とおりぬけると　フエンタウン$"

MtChimney_Text_ShelbyIntro:
	.string "おんせんに　つかって\n"
	.string "リフレッシュ　してきたからねえ\l"
	.string "いまの　あたしゃあ　つよいよ！$"

MtChimney_Text_ShelbyDefeat:
	.string "おんや　まぁ\n"
	.string "たいした　もんだよ$"

MtChimney_Text_ShelbyPostBattle:
	.string "まけて　しもうたら\n"
	.string "たつじん　とは　いえないねえ$"

MtChimney_Text_ShelbyRegister:
	.string "マゴと　たたかってる　ようで　たのしかった\n"
	.string "よかったら　また　あいてを　しておくれ！$"

MtChimney_Text_ShelbyRematchIntro:
	.string "ポケモンと　こころを　ひとつに　できれば\n"
	.string "すばらしいことが　できそうじゃの$"

MtChimney_Text_ShelbyRematchDefeat:
	.string "おんや　まぁ\n"
	.string "たいした　もんだよ$"

MtChimney_Text_ShelbyPostRematch:
	.string "おまえさんの　こころと\n"
	.string "ポケモンの　こころは　ひとつ　なのかもな$"

MtChimney_Text_MelissaIntro:
	.string "なんだか　もえあがってきて\n"
	.string "たたかいたくて　たまらないのっ！$"

MtChimney_Text_MelissaDefeat:
	.string "あつい　たたかい　だったわ$"

MtChimney_Text_MelissaPostBattle:
	.string "えんとつやまの　あつさが\n"
	.string "おんなを　もえあがらせるの$"

MtChimney_Text_SheilaIntro:
	.string "せっかく　えんとつやまに　きたんだから\n"
	.string "ここでも　ポケモンを　たたかわせたいの！$"

MtChimney_Text_SheilaDefeat:
	.string "その　たたかいかた\n"
	.string "まさに　えんとつやま　だいふんか！$"

MtChimney_Text_SheilaPostBattle:
	.string "せっかく　えんとつやまに　きたんだから\n"
	.string "かんこう　だけじゃ　もったいないわ\p"
	.string "しょうぶも　たのしみたいし\n"
	.string "おみやげに　せんべい　かわなきゃ！$"

MtChimney_Text_ShirleyIntro:
	.string "おんせんに　はいったら\n"
	.string "ちょうし　バッチリ　なのよね！\l"
	.string "ぜったい　かてるわ！$"

MtChimney_Text_ShirleyDefeat:
	.string "うーん　ゆざめ　しちゃう$"

MtChimney_Text_ShirleyPostBattle:
	.string "もういちど　おんせんに　はいらなきゃ！\n"
	.string "あなたも　いっしょに　はいる？\p"
	.string "なんてねっ！$"

MtChimney_Text_SawyerIntro:
	.string "ここは　いい　やまだ！\n"
	.string "あっつい　おねいさんたちが　いっぱいだあ！$"

MtChimney_Text_SawyerDefeat:
	.string "おおっ　あんたも　あついねぇ！$"

MtChimney_Text_SawyerPostBattle:
	.string "いまから　あつい　おねいさんたちを　つれて\n"
	.string "フエンおんせん　でも　いこうかな$"

MtChimney_Text_SawyerRegister:
	.string "あつい　トレーナーは　すきだなあ！\n"
	.string "ポケナビに　とうろくしても　いいかい$"

MtChimney_Text_SawyerRematchIntro:
	.string "あっつい　おねいさん　たちに\n"
	.string "かこまれて　しあわせな　おれは　まけんぜ！$"

MtChimney_Text_SawyerRematchDefeat:
	.string "おおっ　やっぱり\n"
	.string "あんたの　ほうが　あついねぇ！$"

MtChimney_Text_SawyerPostRematch:
	.string "しかし　ほんとに　あついや⋯⋯\n"
	.string "ふく　いっぱい　きすぎちゃった　かな$"
