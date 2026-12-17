JaggedPass_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, JaggedPass_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, JaggedPass_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, JaggedPass_OnLoad
	.byte 0

JaggedPass_OnResume:
	setstepcallback STEP_CB_ASH
	call_if_eq VAR_JAGGED_PASS_STATE, 0, JaggedPass_EventScript_CheckHasMagmaEmblem
	end

JaggedPass_EventScript_CheckHasMagmaEmblem::
	checkitem ITEM_MAGMA_EMBLEM
	goto_if_eq VAR_RESULT, TRUE, JaggedPass_EventScript_SetReadyToOpenHideout
	return

JaggedPass_EventScript_SetReadyToOpenHideout::
	setvar VAR_JAGGED_PASS_STATE, 1
	return

JaggedPass_OnTransition:
	call_if_eq VAR_JAGGED_PASS_ASH_WEATHER, 1, JaggedPass_EventScript_SetWeatherAsh
	end

JaggedPass_EventScript_SetWeatherAsh::
	setweather WEATHER_VOLCANIC_ASH
	doweather
	return

JaggedPass_OnLoad:
	goto_if_le VAR_JAGGED_PASS_STATE, 1, JaggedPass_EventScript_ConcealHideoutEntrance
	end

JaggedPass_EventScript_ConcealHideoutEntrance::
	setmetatile 16, 17, METATILE_Lavaridge_RockWall, TRUE
	setmetatile 16, 18, METATILE_Lavaridge_RockWall, TRUE
	end

JaggedPass_EventScript_OpenMagmaHideout::
	lockall
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	msgbox JaggedPass_Text_BoulderShakingInResponseToEmblem, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, 1   @ vertical pan
	setvar VAR_0x8005, 1   @ horizontal pan
	setvar VAR_0x8006, 16  @ num shakes
	setvar VAR_0x8007, 3   @ shake delay
	special ShakeCamera
	waitstate
	playse SE_EFFECTIVE
	setmetatile 16, 17, METATILE_Lavaridge_CaveEntrance_Top, TRUE
	setmetatile 16, 18, METATILE_Lavaridge_CaveEntrance_Bottom, FALSE
	special DrawWholeMapView
	delay 30
	setvar VAR_JAGGED_PASS_STATE, 2
	waitse
	releaseall
	end

JaggedPass_EventScript_MagmaHideoutGuard::
	lockall
	goto_if_set FLAG_BEAT_MAGMA_GRUNT_JAGGED_PASS, JaggedPass_EventScript_GuardDefeated
	waitse
	playse SE_PIN
	applywaitmovement LOCALID_MAGMA_HIDEOUT_GUARD, Common_Movement_ExclamationMark
	applywaitmovement LOCALID_MAGMA_HIDEOUT_GUARD, Common_Movement_Delay48
	applywaitmovement LOCALID_MAGMA_HIDEOUT_GUARD, Common_Movement_FacePlayer
	msgbox JaggedPass_Text_GruntIntro, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_GRUNT_JAGGED_PASS, JaggedPass_Text_GruntDefeat
	setflag FLAG_BEAT_MAGMA_GRUNT_JAGGED_PASS
	applywaitmovement LOCALID_MAGMA_HIDEOUT_GUARD, Common_Movement_FaceOriginalDirection
	releaseall
	end

JaggedPass_EventScript_GuardDefeated::
	applywaitmovement LOCALID_MAGMA_HIDEOUT_GUARD, Common_Movement_FacePlayer
	msgbox JaggedPass_Text_GoWhereverYouWant, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_MAGMA_HIDEOUT_GUARD, Common_Movement_FaceOriginalDirection
	releaseall
	end

JaggedPass_EventScript_Eric::
	trainerbattle_single TRAINER_ERIC, JaggedPass_Text_EricIntro, JaggedPass_Text_EricDefeat
	msgbox JaggedPass_Text_EricPostBattle, MSGBOX_AUTOCLOSE
	end

JaggedPass_EventScript_Diana::
	trainerbattle_single TRAINER_DIANA_1, JaggedPass_Text_DianaIntro, JaggedPass_Text_DianaDefeat, JaggedPass_EventScript_RegisterDiana
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, JaggedPass_EventScript_DianaRematch
	msgbox JaggedPass_Text_DianaPostBattle, MSGBOX_DEFAULT
	release
	end

JaggedPass_EventScript_RegisterDiana::
	special PlayerFaceTrainerAfterBattle
	msgbox JaggedPass_Text_DianaRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_DIANA_1
	release
	end

JaggedPass_EventScript_DianaRematch::
	trainerbattle_rematch TRAINER_DIANA_1, JaggedPass_Text_DianaRematchIntro, JaggedPass_Text_DianaRematchDefeat
	msgbox JaggedPass_Text_DianaPostRematch, MSGBOX_AUTOCLOSE
	end

JaggedPass_EventScript_Ethan::
	trainerbattle_single TRAINER_ETHAN_1, JaggedPass_Text_EthanIntro, JaggedPass_Text_EthanDefeat, JaggedPass_EventScript_RegisterEthan
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, JaggedPass_EventScript_EthanRematch
	msgbox JaggedPass_Text_EthanPostBattle, MSGBOX_DEFAULT
	release
	end

JaggedPass_EventScript_RegisterEthan::
	special PlayerFaceTrainerAfterBattle
	msgbox JaggedPass_Text_EthanRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_ETHAN_1
	release
	end

JaggedPass_EventScript_EthanRematch::
	trainerbattle_rematch TRAINER_ETHAN_1, JaggedPass_Text_EthanRematchIntro, JaggedPass_Text_EthanRematchDefeat
	msgbox JaggedPass_Text_EthanPostRematch, MSGBOX_AUTOCLOSE
	end

JaggedPass_EventScript_Julio::
	trainerbattle_single TRAINER_JULIO, JaggedPass_Text_JulioIntro, JaggedPass_Text_JulioDefeat
	msgbox JaggedPass_Text_JulioPostBattle, MSGBOX_AUTOCLOSE
	end

JaggedPass_EventScript_Autumn::
	trainerbattle_single TRAINER_AUTUMN, JaggedPass_Text_AutumnIntro, JaggedPass_Text_AutumnDefeat
	msgbox JaggedPass_Text_AutumnPostBattle, MSGBOX_AUTOCLOSE
	end

JaggedPass_Text_EricIntro:
	.string "えんとつやまの　デコボコさんどう\n"
	.string "まさに　わたしが　もとめていた　やま！\l"
	.string "この　デコボコした　ところが　たまらん！$"

JaggedPass_Text_EricDefeat:
	.string "まけて　くやしいぞ！$"

JaggedPass_Text_EricPostBattle:
	.string "たしかに　ポケモンでは　まけた⋯⋯\p"
	.string "だが　やまを　あいする　きもちなら\n"
	.string "わたしの　ほうが　まさっているだろ！$"

JaggedPass_Text_DianaIntro:
	.string "ここは　きがるに　のぼって　いけないもの\n"
	.string "ちょっと　ピクニックむき　じゃないわ$"

JaggedPass_Text_DianaDefeat:
	.string "あーん　もう！\n"
	.string "したが　デコボコだから⋯⋯$"

JaggedPass_Text_DianaPostBattle:
	.string "こんな　デコボコしたところ\n"
	.string "じてんしゃで　じょうずに　のぼっていく\l"
	.string "ひとも　いるのよ！$"

JaggedPass_Text_DianaRegister:
	.string "また　ここに　くることって　あるかな？\n"
	.string "そしたら　わたしと　しょうぶしてね！$"

JaggedPass_Text_DianaRematchIntro:
	.string "どんな　みちも　ピクニックは　たのしい！\n"
	.string "ポケモンも　いっしょ　だしね！$"

JaggedPass_Text_DianaRematchDefeat:
	.string "まけたのは\n"
	.string "したが　デコボコだからよ！$"

JaggedPass_Text_DianaPostRematch:
	.string "まけたことは　さっさと　わすれて\n"
	.string "この　デコボコみちを　たのしんじゃお！$"

JaggedPass_Text_EthanIntro:
	.string "この　デコボコさんどうは　あるきにくい！\n"
	.string "ポケモンを　きたえるのに　むいてるよ！$"

JaggedPass_Text_EthanDefeat:
	.string "あしばを　きにしてる　うちに\n"
	.string "おわっちゃった　かんじだ⋯⋯$"

JaggedPass_Text_EthanPostBattle:
	.string "ぼくも　ダートじてんしゃ　もっていれば\n"
	.string "だんさを　とびこえて　いけるのにな$"

JaggedPass_Text_EthanRegister:
	.string "もうちょっと　デコボコに　なれたら\n"
	.string "こんどこそ　かつぞ！\l"
	.string "ぼくを　ポケナビに　とうろく　しといてよ$"

JaggedPass_Text_EthanRematchIntro:
	.string "デコボコに　なれちゃったから\n"
	.string "ちかごろだと　うたいながら　のぼるのさ！$"

JaggedPass_Text_EthanRematchDefeat:
	.string "やっぱり　デコボコだと\n"
	.string "たたかいにくいよ⋯⋯$"

JaggedPass_Text_EthanPostRematch:
	.string "ぼくも　キンセツで　カゼノさんから\n"
	.string "ダートじてんしゃ　もらおうかな$"

JaggedPass_Text_GruntIntro:
	.string "うわっ！？　⋯⋯なんだ　おまえ！\p"
	.string "オレが\n"
	.string "　　こんな\l"
	.string "　　　　ところで\l"
	.string "なにを\l"
	.string "　　してるか\l"
	.string "　　　　なんて\l"
	.string "おまえにゃ　カンケー\l"
	.string "な　い　だ　ろ　が！$"

JaggedPass_Text_GruntDefeat:
	.string "うぐぐ⋯⋯\p"
	.string "はやく\n"
	.string "　　アジトに\l"
	.string "　　　　にげこめば\l"
	.string "　　　　　　よかった⋯⋯$"

JaggedPass_Text_GoWhereverYouWant:
	.string "わかった　わかった！\n"
	.string "キミが　つよいのは　みとめて　やるよ！\p"
	.string "オレのことは　きにせず\n"
	.string "すきな　ところへ　いきな！$"

JaggedPass_Text_BoulderShakingInResponseToEmblem:
	.string "あ！　マグマのしるしに　はんのうして⋯⋯\n"
	.string "おおきな　いわが⋯⋯\l"
	.string "ブルブルと　しんどう　している！$"

JaggedPass_Text_JulioIntro:
	.string "じてんしゃで　いっきに\n"
	.string "おりて　くると　こわいぃぃ！$"

JaggedPass_Text_JulioDefeat:
	.string "ガッタガタ$"

JaggedPass_Text_JulioPostBattle:
	.string "じてんしゃが　おもいっきり\n"
	.string "バウンド　して　おしりが　イタイ⋯⋯$"

JaggedPass_Text_AutumnIntro:
	.string "まいにち　ここを　のぼっているわ\n"
	.string "パワーには　じしん　あるんだから！$"

JaggedPass_Text_AutumnDefeat:
	.string "んー　おっかしいな⋯⋯$"

JaggedPass_Text_AutumnPostBattle:
	.string "すこし　のぼった　ところにある\n"
	.string "おかしな　でっぱりは　なにかしら⋯⋯？$"
