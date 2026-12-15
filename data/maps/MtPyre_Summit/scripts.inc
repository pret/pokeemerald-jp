MtPyre_Summit_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtPyre_Summit_OnTransition
	.byte 0

MtPyre_Summit_OnTransition:
	call_if_eq VAR_MT_PYRE_STATE, 2, MtPyre_Summit_EventScript_SetArchieMaxiePositions
	end

MtPyre_Summit_EventScript_SetArchieMaxiePositions::
	setobjectxyperm LOCALID_MT_PYRE_SUMMIT_MAXIE, 23, 6
	setobjectxyperm LOCALID_MT_PYRE_SUMMIT_ARCHIE, 22, 6
	end

MtPyre_Summit_EventScript_TeamAquaTrigger0::
	lockall
	setvar VAR_0x8008, 0
	goto MtPyre_Summit_EventScript_TeamAquaExits
	end

MtPyre_Summit_EventScript_TeamAquaTrigger1::
	lockall
	setvar VAR_0x8008, 1
	goto MtPyre_Summit_EventScript_TeamAquaExits
	end

MtPyre_Summit_EventScript_TeamAquaTrigger2::
	lockall
	setvar VAR_0x8008, 2
	goto MtPyre_Summit_EventScript_TeamAquaExits
	end

MtPyre_Summit_EventScript_TeamAquaExits::
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	applywaitmovement LOCALID_PLAYER, Common_Movement_FaceUp
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, Common_Movement_WalkInPlaceFasterDown
	delay 50
	call_if_eq VAR_0x8008, 0, MtPyre_Summit_EventScript_ArchieFacePlayer0
	call_if_eq VAR_0x8008, 1, MtPyre_Summit_EventScript_ArchieFacePlayer1
	call_if_eq VAR_0x8008, 2, MtPyre_Summit_EventScript_ArchieFacePlayer2
	msgbox MtPyre_Summit_Text_ArchieWeGotTheOrbLetsGo, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_MT_PYRE_SUMMIT_ARCHIE
	removeobject LOCALID_MT_PYRE_SUMMIT_GRUNT_1
	removeobject LOCALID_MT_PYRE_SUMMIT_GRUNT_2
	removeobject LOCALID_MT_PYRE_SUMMIT_GRUNT_3
	removeobject LOCALID_MT_PYRE_SUMMIT_GRUNT_4
	setflag FLAG_HIDE_MT_PYRE_SUMMIT_ARCHIE
	setflag FLAG_HIDE_MT_PYRE_SUMMIT_TEAM_AQUA
	fadedefaultbgm
	fadescreen FADE_FROM_BLACK
	delay 20
	setvar VAR_MT_PYRE_STATE, 1
	call_if_eq VAR_0x8008, 0, MtPyre_Summit_EventScript_OldLadyApproachPlayer0
	call_if_eq VAR_0x8008, 1, MtPyre_Summit_EventScript_OldLadyApproachPlayer1
	call_if_eq VAR_0x8008, 2, MtPyre_Summit_EventScript_OldLadyApproachPlayer2
	msgbox MtPyre_Summit_Text_BothOrbsTakenMagmaLeftThis, MSGBOX_DEFAULT
	giveitem ITEM_MAGMA_EMBLEM
	setflag FLAG_RECEIVED_RED_OR_BLUE_ORB
	setflag FLAG_HIDE_JAGGED_PASS_MAGMA_GUARD
	releaseall
	end

MtPyre_Summit_EventScript_ArchieFacePlayer0::
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, MtPyre_Summit_Movement_ArchieFacePlayer0
	return

@ Archie is already facing player
MtPyre_Summit_EventScript_ArchieFacePlayer1::
	return

MtPyre_Summit_EventScript_ArchieFacePlayer2::
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, MtPyre_Summit_Movement_ArchieFacePlayer2
	return

MtPyre_Summit_EventScript_OldLadyApproachPlayer0::
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_OLD_LADY, MtPyre_Summit_Movement_OldLadyApproachPlayer0
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	return

MtPyre_Summit_EventScript_OldLadyApproachPlayer1::
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_OLD_LADY, MtPyre_Summit_Movement_OldLadyApproachPlayer1
	return

MtPyre_Summit_EventScript_OldLadyApproachPlayer2::
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_OLD_LADY, MtPyre_Summit_Movement_OldLadyApproachPlayer2
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	return

MtPyre_Summit_Movement_OldLadyApproachPlayer0:
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

MtPyre_Summit_Movement_OldLadyApproachPlayer1:
	walk_down
	step_end

MtPyre_Summit_Movement_OldLadyApproachPlayer2:
	walk_down
	walk_down
	walk_in_place_faster_right
	step_end

MtPyre_Summit_Movement_ArchieFacePlayer0:
	walk_left
	walk_in_place_faster_down
	step_end

MtPyre_Summit_Movement_ArchieFacePlayer2:
	walk_right
	walk_in_place_faster_down
	step_end

MtPyre_Summit_EventScript_OldMan::
	lock
	faceplayer
	goto_if_set FLAG_SOOTOPOLIS_ARCHIE_MAXIE_LEAVE, MtPyre_Summit_EventScript_OldManAfterRayquaza
	msgbox MtPyre_Summit_Text_WillYouHearOutMyTale, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, MtPyre_Summit_EventScript_OldManTale
	call_if_eq VAR_RESULT, NO, MtPyre_Summit_EventScript_DeclineOldManTale
	release
	end

MtPyre_Summit_EventScript_OldManAfterRayquaza::
	msgbox MtPyre_Summit_Text_HearTheNewLegendOfHoenn, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, MtPyre_Summit_EventScript_OldManNewTale
	call_if_eq VAR_RESULT, NO, MtPyre_Summit_EventScript_DeclineOldManTale
	release
	end

MtPyre_Summit_EventScript_OldManTale::
	msgbox MtPyre_Summit_Text_GroudonKyogreTale, MSGBOX_DEFAULT
	return

MtPyre_Summit_EventScript_DeclineOldManTale::
	msgbox MtPyre_Summit_Text_WellThatTooIsFine, MSGBOX_DEFAULT
	return

MtPyre_Summit_EventScript_OldManNewTale::
	msgbox MtPyre_Summit_Text_HoennTrioTale, MSGBOX_DEFAULT
	return

MtPyre_Summit_EventScript_OldLady::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_RED_OR_BLUE_ORB, MtPyre_Summit_EventScript_OldLadyAfterOrbsReturned
	call_if_ge VAR_MT_PYRE_STATE, 3, MtPyre_Summit_EventScript_OldLadyOrbsReturned
	goto_if_set FLAG_KYOGRE_ESCAPED_SEAFLOOR_CAVERN, MtPyre_Summit_EventScript_OldLadyLegendariesAwake
	msgbox MtPyre_Summit_Text_OrbsHaveBeenTaken, MSGBOX_DEFAULT
	release
	end

MtPyre_Summit_EventScript_OldLadyOrbsReturned::
	msgbox MtPyre_Summit_Text_ThoseTwoMenReturnedOrbs, MSGBOX_DEFAULT
	setflag FLAG_RETURNED_RED_OR_BLUE_ORB
	release
	end

MtPyre_Summit_EventScript_OldLadyLegendariesAwake::
	msgbox MtPyre_Summit_Text_GroudonKyogreAwakened, MSGBOX_DEFAULT
	release
	end

MtPyre_Summit_EventScript_OldLadyAfterOrbsReturned::
	msgbox MtPyre_Summit_Text_SuperAncientPokemonTaughtUs, MSGBOX_DEFAULT
	release
	end

MtPyre_Summit_EventScript_ArchieMaxieTrigger0::
	lockall
	setvar VAR_0x8008, 0
	goto MtPyre_Summit_EventScript_ArchieMaxieReturnOrbs
	end

MtPyre_Summit_EventScript_ArchieMaxieTrigger1::
	lockall
	setvar VAR_0x8008, 1
	goto MtPyre_Summit_EventScript_ArchieMaxieReturnOrbs
	end

MtPyre_Summit_EventScript_ArchieMaxieTrigger2::
	lockall
	setvar VAR_0x8008, 2
	goto MtPyre_Summit_EventScript_ArchieMaxieReturnOrbs
	end

MtPyre_Summit_EventScript_ArchieMaxieReturnOrbs::
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	delay 60
	call_if_eq VAR_0x8008, 0, MtPyre_Summit_EventScript_ArchieMaxieBeginExit0
	call_if_eq VAR_0x8008, 1, MtPyre_Summit_EventScript_ArchieMaxieBeginExit1
	call_if_eq VAR_0x8008, 2, MtPyre_Summit_EventScript_ArchieMaxieBeginExit2
	playse SE_PIN
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_MAXIE, Common_Movement_ExclamationMark
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_MAXIE, Common_Movement_Delay48
	delay 30
	call_if_eq VAR_0x8008, 0, MtPyre_Summit_EventScript_MaxieApproachPlayer0
	call_if_eq VAR_0x8008, 1, MtPyre_Summit_EventScript_MaxieApproachPlayer1
	call_if_eq VAR_0x8008, 2, MtPyre_Summit_EventScript_MaxieApproachPlayer2
	msgbox MtPyre_Summit_Text_MaxieSilence, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8008, 0, MtPyre_Summit_EventScript_MaxieApproachArchie0
	call_if_eq VAR_0x8008, 1, MtPyre_Summit_EventScript_MaxieApproachArchie1
	call_if_eq VAR_0x8008, 2, MtPyre_Summit_EventScript_MaxieApproachArchie2
	delay 30
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, MtPyre_Summit_Movement_ArchieExit
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, MtPyre_Summit_Movement_MaxieExit
	waitmovement 0
	removeobject LOCALID_MT_PYRE_SUMMIT_ARCHIE
	removeobject LOCALID_MT_PYRE_SUMMIT_MAXIE
	setvar VAR_MT_PYRE_STATE, 3
	releaseall
	end

MtPyre_Summit_EventScript_ArchieMaxieBeginExit0::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_PlayerWatchArchieMaxieExit0
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, MtPyre_Summit_Movement_ArchieExit
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, MtPyre_Summit_Movement_MaxieExit
	waitmovement 0
	return

MtPyre_Summit_EventScript_ArchieMaxieBeginExit1::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_PlayerWatchArchieMaxieExit1
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, MtPyre_Summit_Movement_ArchieExit
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, MtPyre_Summit_Movement_MaxieExit
	waitmovement 0
	return

MtPyre_Summit_EventScript_ArchieMaxieBeginExit2::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_PlayerWatchArchieMaxieExit2
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, MtPyre_Summit_Movement_ArchieExit
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, MtPyre_Summit_Movement_MaxieExit
	waitmovement 0
	return

MtPyre_Summit_EventScript_MaxieApproachPlayer0::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_PlayerFaceMaxie0
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, MtPyre_Summit_Movement_ArchieWatchMaxie
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, MtPyre_Summit_Movement_MaxieApproachPlayer0
	waitmovement 0
	return

MtPyre_Summit_EventScript_MaxieApproachPlayer1::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_PlayerFaceMaxie
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, MtPyre_Summit_Movement_ArchieWatchMaxie
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, MtPyre_Summit_Movement_MaxieApproachPlayer1
	waitmovement 0
	return

MtPyre_Summit_EventScript_MaxieApproachPlayer2::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_PlayerFaceMaxie
	applymovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, MtPyre_Summit_Movement_ArchieWatchMaxie
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, MtPyre_Summit_Movement_MaxieApproachPlayer2
	waitmovement 0
	return

MtPyre_Summit_EventScript_MaxieApproachArchie0::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_PlayerWatchMaxie
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, MtPyre_Summit_Movement_MaxieApproachArchie0
	waitmovement 0
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, Common_Movement_WalkInPlaceFasterRight
	return

MtPyre_Summit_EventScript_MaxieApproachArchie1::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_PlayerWatchMaxie
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, MtPyre_Summit_Movement_MaxieApproachArchie1
	waitmovement 0
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, Common_Movement_WalkInPlaceFasterRight
	return

MtPyre_Summit_EventScript_MaxieApproachArchie2::
	applymovement LOCALID_PLAYER, MtPyre_Summit_Movement_PlayerWatchMaxie
	applymovement LOCALID_MT_PYRE_SUMMIT_MAXIE, MtPyre_Summit_Movement_MaxieApproachArchie2
	waitmovement 0
	applywaitmovement LOCALID_MT_PYRE_SUMMIT_ARCHIE, Common_Movement_WalkInPlaceFasterRight
	return

MtPyre_Summit_Movement_PlayerFaceMaxie0:
	delay_16
	delay_16
	walk_in_place_faster_right
	step_end

MtPyre_Summit_Movement_PlayerFaceMaxie:
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

MtPyre_Summit_Movement_ArchieExit:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtPyre_Summit_Movement_MaxieExit:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

MtPyre_Summit_Movement_PlayerWatchArchieMaxieExit0:
	delay_16
	delay_8
	walk_left
	walk_in_place_faster_right
	delay_16
	walk_in_place_faster_down
	step_end

MtPyre_Summit_Movement_PlayerWatchArchieMaxieExit1:
	delay_16
	delay_8
	walk_right
	walk_in_place_faster_left
	delay_16
	walk_in_place_faster_down
	step_end

MtPyre_Summit_Movement_PlayerWatchArchieMaxieExit2:
	delay_16
	delay_8
	walk_in_place_faster_left
	delay_16
	walk_in_place_faster_down
	step_end

MtPyre_Summit_Movement_MaxieApproachPlayer0:
	walk_up
	walk_up
	walk_up
	walk_left
	step_end

MtPyre_Summit_Movement_MaxieApproachPlayer1:
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_right
	step_end

MtPyre_Summit_Movement_MaxieApproachPlayer2:
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_right
	step_end

MtPyre_Summit_Movement_ArchieWatchMaxie:
	delay_16
	walk_in_place_faster_up
	step_end

MtPyre_Summit_Movement_PlayerWatchMaxie:
	delay_16
	walk_in_place_faster_down
	step_end

MtPyre_Summit_Movement_MaxieApproachArchie0:
	walk_down
	walk_right
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

MtPyre_Summit_Movement_MaxieApproachArchie1:
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

MtPyre_Summit_Movement_MaxieApproachArchie2:
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_left
	step_end

MtPyre_Summit_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_MT_PYRE_1, MtPyre_Summit_Text_Grunt1Intro, MtPyre_Summit_Text_Grunt1Defeat
	msgbox MtPyre_Summit_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_Summit_EventScript_Grunt2::
	trainerbattle_single TRAINER_GRUNT_MT_PYRE_2, MtPyre_Summit_Text_Grunt2Intro, MtPyre_Summit_Text_Grunt2Defeat
	msgbox MtPyre_Summit_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_Summit_EventScript_Grunt3::
	trainerbattle_single TRAINER_GRUNT_MT_PYRE_3, MtPyre_Summit_Text_Grunt3Intro, MtPyre_Summit_Text_Grunt3Defeat
	msgbox MtPyre_Summit_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_Summit_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_MT_PYRE_4, MtPyre_Summit_Text_Grunt4Intro, MtPyre_Summit_Text_Grunt4Defeat
	msgbox MtPyre_Summit_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

MtPyre_Summit_Text_Grunt1Intro:
	.string "くっそー！　マグマだんの　れんちゅうに\n"
	.string "さきを　こされて　しまったが\p"
	.string "オレたちだって　まけちゃ　いないぜ！$"

MtPyre_Summit_Text_Grunt1Defeat:
	.string "おまえ⋯⋯　にげていった　マグマだんが\n"
	.string "もどって　きたのかと　おもったんだよ$"

MtPyre_Summit_Text_Grunt1PostBattle:
	.string "たしかに　おまえは　つよいな⋯⋯\n"
	.string "だけど　おれたちは　たくさん　いるんだぞ！$"

MtPyre_Summit_Text_Grunt2Intro:
	.string "おっ　ざんねん　だったな！\p"
	.string "もうすこし　はやく　ここにくれば\n"
	.string "あの　よわっちょろい　マグマだんとの\l"
	.string "しょうぶで　すんだ　はずなのに\p"
	.string "いまごろ　きた　おかげで\n"
	.string "つよい　オレたちが　あいてだぜ！$"

MtPyre_Summit_Text_Grunt2Defeat:
	.string "うーむ⋯⋯　マグマだんに\n"
	.string "あいてを　させれば　よかった⋯⋯$"

MtPyre_Summit_Text_Grunt2PostBattle:
	.string "なにも　しらないくせに\n"
	.string "オレたちの　じゃまを　するんじゃないぜ！$"

MtPyre_Summit_Text_Grunt3Intro:
	.string "おまえ⋯⋯　えんとつやまで　あったな！\p"
	.string "どっちの　だんいん　でもないのに\n"
	.string "なぜ　こんな　ところに　いるんだ！？$"

MtPyre_Summit_Text_Grunt3Defeat:
	.string "ぐぐぐ⋯⋯\n"
	.string "じゃまを　するなら　マグマだんに　しろ⋯⋯$"

MtPyre_Summit_Text_Grunt3PostBattle:
	.string "まあいいさ　じかんは　かせげた！\p"
	.string "リーダーの　もくてきの　もの\n"
	.string "うばえた　はずだぜ！$"

MtPyre_Summit_Text_Grunt4Intro:
	.string "あっ　わかった！\n"
	.string "あんた　マグマだんに　はいろうと　したけど\l"
	.string "いれて　もらえなかったんでしょ！\p"
	.string "はん！　うちら　アクアだんに　だって\n"
	.string "いれてやんないよ！$"

MtPyre_Summit_Text_Grunt4Defeat:
	.string "そうしたら　アクアだんに　いれて\n"
	.string "やらない　ことも　ないよ⋯⋯$"

MtPyre_Summit_Text_Grunt4PostBattle:
	.string "リーダーと　あたしたち　だんいんとの\n"
	.string "みごとな　コンビネーション　ってわけさ！$"

MtPyre_Summit_Text_ArchieWeGotTheOrbLetsGo:
	.string "アオギリ“マグマだんの　マツブサに\n"
	.string "さきを　こされて　しまったが\l"
	.string "われわれも　ようじは　すませたぜ！\p"
	.string "おくりびやまに　まつられて　いた\n"
	.string "べにいろのたま⋯⋯\l"
	.string "たしかに　アオギリが　いただいた！\p"
	.string "ふふふ⋯⋯\n"
	.string "これで　われわれの　もくてきも\l"
	.string "はたせると　いうものだ⋯⋯\p"
	.string "さあ！\n"
	.string "ここは　ひきあげるぞ！$"

MtPyre_Summit_Text_BothOrbsTakenMagmaLeftThis:
	.string "ああ　なんという　ことだ⋯⋯！\p"
	.string "あいいろのたま　だけではなく\n"
	.string "べにいろのたま　までもが\l"
	.string "うばわれて　しまうとは⋯⋯\p"
	.string "あいいろのたまと　べにいろのたまが\n"
	.string "はなればなれに　なって　しまうなど\l"
	.string "けっして　あっては　ならないこと⋯⋯\p"
	.string "あの　おとこたちは　ふたつのたまで\n"
	.string "いったい　なにを　するきなのか⋯⋯\p"
	.string "⋯⋯　⋯⋯　⋯⋯\n"
	.string "⋯⋯　⋯⋯　⋯⋯\p"
	.string "そういえば　さいしょに　あらわれて\n"
	.string "あいいろのたまを　うばって　いった\l"
	.string "マグマだん　とやらが\l"
	.string "こんなものを　おとしていった⋯⋯\p"
	.string "これが　なんなのか　わたしには　わからん\p"
	.string "おまえさん　よかったら　こいつを\n"
	.string "もらって　おくれ⋯⋯\p"
	.string "もしかすると　なにかの　やくに\n"
	.string "たつのでは　ないだろうか⋯⋯！$"

MtPyre_Summit_Text_OrbsHaveBeenTaken:
	.string "あやしげな　ふたりの　おとこに　うばわれた\n"
	.string "あいいろのたまと　べにいろのたま⋯⋯\p"
	.string "ふたつが　はなればなれ　では\n"
	.string "きっと　よくないことが　おこる⋯⋯$"

MtPyre_Summit_Text_GroudonKyogreAwakened:
	.string "なんと⋯⋯\n"
	.string "グラードンと　カイオーガが\l"
	.string "めざめて　しまったと　いうのか⋯⋯\p"
	.string "かつて　2ひきの　ポケモンの\n"
	.string "いかりを　しずめたのが\l"
	.string "あいいろのたまと　べにいろのたまだと\l"
	.string "そう　いわれておる⋯⋯\p"
	.string "そして　そのたまの　しんの　もちぬしが\n"
	.string "どこかに　いると　いうのだが⋯⋯\p"
	.string "それが　ひと　なのか\n"
	.string "あるいは　ポケモン　なのか\p"
	.string "こればっかりは\n"
	.string "だれにも　わからんのだよ⋯⋯$"

MtPyre_Summit_Text_ThoseTwoMenReturnedOrbs:
	.string "ふたつのたまを　うばった　おとこたちが\n"
	.string "みずから　かえしに　くるとは⋯⋯\p"
	.string "あの　ふたり⋯⋯\n"
	.string "あんがい　わるいやつでは　ないのかもな$"

MtPyre_Summit_Text_SuperAncientPokemonTaughtUs:
	.string "だいちと　うみと　おおぞらの　けしん⋯⋯\p"
	.string "それが　ちょうこだいポケモンの\n"
	.string "しょうたい　とも　いわれておる⋯⋯\p"
	.string "わしら　にんげんや　ポケモンに\n"
	.string "いのちが　あるように\l"
	.string "この　せかいだって　いきている⋯⋯\p"
	.string "ちょうこだいポケモンは　わしたちに\n"
	.string "そのことを　おしえて　くれたのさ⋯⋯$"

MtPyre_Summit_Text_WillYouHearOutMyTale:
	.string "おくりびやまは　ポケモンの　たましいを\n"
	.string "なぐさめる　ための　ところ⋯⋯\p"
	.string "ここは　たかい　ばしょに　あって\n"
	.string "ホウエンを　みわたす　ことが　できるから\l"
	.string "ポケモンたちの　たましいも\l"
	.string "やすらぎを　おぼえるの　じゃろう⋯⋯\p"
	.string "おまえさんが　ここに　きたのも\n"
	.string "なにかの　えん⋯⋯\p"
	.string "ホウエンちほうに　つたわる　はなしを\n"
	.string "きいて　いきなされ⋯⋯$"

MtPyre_Summit_Text_GroudonKyogreTale:
	.string "とおい　とおい　おおむかしの　こと⋯⋯\p"
	.string "せかいでは　りくと　うみの　ポケモンが\n"
	.string "はげしい　たたかいを　くりひろげていた\p"
	.string "りくの　ポケモンは\n"
	.string "だいちを　もりあげ　じめんを　ひろげ\p"
	.string "うみの　ポケモンは\n"
	.string "あらなみを　おこして　うみを　ひろげた\p"
	.string "2ひきの　たたかいは　おわることなく\n"
	.string "この　せかいは　もえさかる　ほのおと\l"
	.string "ふきあれる　あらしで　うめつくされた\p"
	.string "それを　しずめたのが\n"
	.string "あいいろのたま　と　べにいろのたま⋯⋯\p"
	.string "ふたつの　たまから　ひろがる　ひかりが\n"
	.string "2ひきの　いかりを　しずめた\p"
	.string "そして　おとなしくなった　2ひきは\n"
	.string "かいてい　ふかく　もぐっていき\l"
	.string "やがて　そのすがたを　けしたのじゃ⋯⋯$"

MtPyre_Summit_Text_WellThatTooIsFine:
	.string "そうかね⋯⋯\n"
	.string "まあ　それも　よいじゃろう⋯⋯$"

MtPyre_Summit_Text_MaxieSilence:
	.string "マツブサ“{PLAYER}⋯⋯\p"
	.string "⋯⋯　⋯⋯　⋯⋯\n"
	.string "⋯⋯　⋯⋯　⋯⋯$"

MtPyre_Summit_Text_HearTheNewLegendOfHoenn:
	.string "ホウエンに　のこされた　いいつたえを\n"
	.string "かたりつぐのが　わたしの　やくめ\p"
	.string "そして　いま\n"
	.string "ルネで　おこった　じけんは　まくを　とじ\l"
	.string "いいつたえは　また　ぬりかえられた⋯⋯\p"
	.string "あらたな　ホウエンの　いいつたえを\n"
	.string "きいて　いきなされ⋯⋯$"

MtPyre_Summit_Text_HoennTrioTale:
	.string "とおい　とおい　おおむかしの　こと⋯⋯\p"
	.string "せかいでは　りくと　うみの　ポケモンが\n"
	.string "はげしい　たたかいを　くりひろげていた\p"
	.string "りくの　ポケモンは\n"
	.string "だいちを　もりあげ　じめんを　ひろげ\p"
	.string "うみの　ポケモンは\n"
	.string "あらなみを　おこして　うみを　ひろげた\p"
	.string "2ひきの　たたかいは　おわることなく\n"
	.string "この　せかいは　もえさかる　ほのおと\l"
	.string "ふきあれる　あらしで　うめつくされた\p"
	.string "そのとき！\n"
	.string "あらしの　なかから　まいおりて　きたのが\l"
	.string "おおぞらの　ポケモン⋯⋯\p"
	.string "その　みどりに　かがやく　ポケモンは\n"
	.string "2ひきの　いかりを　しずめると\l"
	.string "また　どこかへと　とびさって　いった\p"
	.string "どこか　とおい\n"
	.string "そらの　かなたへ⋯⋯$"
