CaveOfOrigin_B1F_MapScripts::
	.byte 0

CaveOfOrigin_B1F_EventScript_Wallace::
	lock
	faceplayer
	msgbox CaveOfOrigin_B1F_Text_WallaceStory, MSGBOX_DEFAULT
	closemessage
	applywaitmovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_WalkInPlaceFasterUp
	delay 60
	playse SE_PIN
	applywaitmovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_ExclamationMark
	applywaitmovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_Delay48
	delay 30
	applywaitmovement LOCALID_CAVE_OF_ORIGIN_WALLACE, Common_Movement_FacePlayer
	message CaveOfOrigin_B1F_Text_WhereIsRayquaza
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_WheresRayquaza

CaveOfOrigin_B1F_EventScript_WheresRayquaza::
	multichoice 0, 0, MULTI_WHERES_RAYQUAZA, FALSE
	switch VAR_RESULT
	case 0, CaveOfOrigin_B1F_EventScript_AtCaveOfOrigin
	case 1, CaveOfOrigin_B1F_EventScript_AtMtPyre
	case 2, CaveOfOrigin_B1F_EventScript_AtSkyPillar
	case 3, CaveOfOrigin_B1F_EventScript_DontRemember
	goto CaveOfOrigin_B1F_EventScript_DontRemember
	end

CaveOfOrigin_B1F_EventScript_AtCaveOfOrigin::
	message CaveOfOrigin_B1F_Text_ButWereInCaveOfOrigin
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_WheresRayquaza

CaveOfOrigin_B1F_EventScript_AtMtPyre::
	message CaveOfOrigin_B1F_Text_OldLadyDidntMentionThat
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_WheresRayquaza

CaveOfOrigin_B1F_EventScript_DontRemember::
	message CaveOfOrigin_B1F_Text_CantYouRememberSomehow
	waitmessage
	goto CaveOfOrigin_B1F_EventScript_WheresRayquaza

CaveOfOrigin_B1F_EventScript_AtSkyPillar::
	msgbox CaveOfOrigin_B1F_Text_WellHeadToSkyPillar, MSGBOX_DEFAULT
	closemessage
	playse SE_EXIT
	fadescreenspeed FADE_TO_BLACK, 4
	setflag FLAG_WALLACE_GOES_TO_SKY_PILLAR
	setvar VAR_SOOTOPOLIS_CITY_STATE, 3
	removeobject LOCALID_CAVE_OF_ORIGIN_WALLACE
	clearflag FLAG_HIDE_SKY_PILLAR_WALLACE
	fadescreen FADE_FROM_BLACK
	release
	end

CaveOfOrigin_B1F_Text_WallaceStory:
	.string "そうか　きみが　{PLAYER}{KUN}⋯⋯\n"
	.string "きみの　かつやくは　きいているよ\p"
	.string "わたしの　なまえは　ミクリ\n"
	.string "ルネの　ジムリーダーを　していたけれど\l"
	.string "ちょっと　わけが　あってね\p"
	.string "いまは　ししょうの　アダンさんに\n"
	.string "ジムのことは　おまかせして　いるのさ\p"
	.string "⋯⋯　⋯⋯　⋯⋯\n"
	.string "⋯⋯　⋯⋯　⋯⋯\p"
	.string "いま　このまちで　あばれている\n"
	.string "グラードンと　カイオーガは\l"
	.string "ちょうこだい　ポケモンと　いわれている\p"
	.string "けれど　ちょうこだい　ポケモンは\n"
	.string "あの2ひき　だけじゃ　なかった⋯⋯\l"
	.string "どこかに　もう1ひき\p"
	.string "そう⋯⋯　レックウザと　よばれる\n"
	.string "ちょうこだい　ポケモンが　いるんだよ\p"
	.string "とおい　むかしに\n"
	.string "あの2ひきの　たたかいを　しずめたのも\l"
	.string "レックウザ　だと　いわれている\p"
	.string "だが　レックウザが　どこに　いるかは\n"
	.string "わたしにも　わからない⋯⋯$"

CaveOfOrigin_B1F_Text_WhereIsRayquaza:
	.string "ミクリ“{PLAYER}{KUN}　ひょっとして\n"
	.string "きみは　レックウザが　どこに　いるか\l"
	.string "しっているのかい？\p"
	.string "よかったら　おしえて　くれないか⋯⋯$"

CaveOfOrigin_B1F_Text_ButWereInCaveOfOrigin:
	.string "ミクリ“めざめのほこらか⋯⋯\p"
	.string "って　それは　ここのこと　じゃないか\n"
	.string "たのむよ　しっかり　してくれ！\p"
	.string "レックウザが　どこに　いるか\n"
	.string "もういちど　かんがえて　みてくれ⋯⋯$"

CaveOfOrigin_B1F_Text_OldLadyDidntMentionThat:
	.string "ミクリ“おくりびやまか⋯⋯\p"
	.string "しかし　このまえ　オババさまに\n"
	.string "あったときは　なにも　いってなかった\p"
	.string "あのひとが　わたしに\n"
	.string "うそを　つくとも　おもえないし⋯⋯\p"
	.string "{PLAYER}{KUN}　もういちど\n"
	.string "よく　かんがえて　くれないか⋯⋯$"

CaveOfOrigin_B1F_Text_CantYouRememberSomehow:
	.string "ミクリ“えっ　おぼえてない　って！？\n"
	.string "うーん　それは　こまったな⋯⋯\p"
	.string "なんとか\n"
	.string "おもいだして　もらえない　だろうか⋯⋯$"

CaveOfOrigin_B1F_Text_WellHeadToSkyPillar:
	.string "ミクリ“そらのはしら⋯⋯？\p"
	.string "そうか！　そらのはしら　だったか！\p"
	.string "よし　{PLAYER}{KUN}\n"
	.string "こうしては　いられない\l"
	.string "いますぐ　そらのはしらへ　いくぞ！$"
