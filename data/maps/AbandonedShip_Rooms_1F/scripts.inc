AbandonedShip_Rooms_1F_MapScripts::
	.byte 0

AbandonedShip_Rooms_1F_EventScript_Gentleman::
	msgbox AbandonedShip_Rooms_1F_Text_TakingALookAround, MSGBOX_NPC
	end

AbandonedShip_Rooms_1F_EventScript_Demetrius::
	trainerbattle_single TRAINER_DEMETRIUS, AbandonedShip_Rooms_1F_Text_DemetriusIntro, AbandonedShip_Rooms_1F_Text_DemetriusDefeat
	msgbox AbandonedShip_Rooms_1F_Text_DemetriusPostBattle, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Rooms_1F_EventScript_Thalia::
	trainerbattle_single TRAINER_THALIA_1, AbandonedShip_Rooms_1F_Text_ThaliaIntro, AbandonedShip_Rooms_1F_Text_ThaliaDefeat, AbandonedShip_Rooms_1F_EventScript_RegisterThalia
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, AbandonedShip_Rooms_1F_EventScript_ThaliaRematch
	msgbox AbandonedShip_Rooms_1F_Text_ThaliaPostBattle, MSGBOX_DEFAULT
	release
	end

AbandonedShip_Rooms_1F_EventScript_RegisterThalia::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox AbandonedShip_Rooms_1F_Text_ThaliaRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_THALIA_1
	release
	end

AbandonedShip_Rooms_1F_EventScript_ThaliaRematch::
	trainerbattle_rematch TRAINER_THALIA_1, AbandonedShip_Rooms_1F_Text_ThaliaRematchIntro, AbandonedShip_Rooms_1F_Text_ThaliaRematchDefeat
	msgbox AbandonedShip_Rooms_1F_Text_ThaliaPostRematch, MSGBOX_AUTOCLOSE
	end

AbandonedShip_Rooms_1F_Text_TakingALookAround:
	.string "こういった　ふねは　めずらしいので\n"
	.string "けんがく　しておるのですよ\p"
	.string "フムフム⋯⋯\n"
	.string "ほかにも　へやが　ありそうですな$"

AbandonedShip_Rooms_1F_Text_ThaliaIntro:
	.string "あら　こんな　ところまで　きて\n"
	.string "キミも　ものずきね！$"

AbandonedShip_Rooms_1F_Text_ThaliaDefeat:
	.string "ものずき　だけじゃ　なくて\n"
	.string "つよいのか⋯⋯$"

AbandonedShip_Rooms_1F_Text_ThaliaPostBattle:
	.string "となりのへやの　おじさん\n"
	.string "けんがく　だなんて　あやしいわ\p"
	.string "わたしに　きが　あるんじゃない　かしら$"

AbandonedShip_Rooms_1F_Text_ThaliaRegister:
	.string "つよい　トレーナーの　キミを\n"
	.string "きねんに　とうろく　させて　ちょうだいね！$"

AbandonedShip_Rooms_1F_Text_ThaliaRematchIntro:
	.string "こんな　ところまで　なんども　きて\n"
	.string "ほんとに　ものずきね　キミって！$"

AbandonedShip_Rooms_1F_Text_ThaliaRematchDefeat:
	.string "ちょっと　つよすぎない？$"

AbandonedShip_Rooms_1F_Text_ThaliaPostRematch:
	.string "あの　おじさん　ぜったい\n"
	.string "わたしの　ことを　みているのよ！\l"
	.string "わざとらしすぎるわ！$"

AbandonedShip_Rooms_1F_Text_DemetriusIntro:
	.string "わーっ！\n"
	.string "みつかった⋯⋯　って　あれ？$"

AbandonedShip_Rooms_1F_Text_DemetriusDefeat:
	.string "なんだ\n"
	.string "かあちゃん　じゃ　なかったのか$"

AbandonedShip_Rooms_1F_Text_DemetriusPostBattle:
	.string "かあちゃんに　しかられて\n"
	.string "ここまで　にげて　きたんだ\l"
	.string "ボクが　ここに　いるのは　ないしょだぞ！$"
