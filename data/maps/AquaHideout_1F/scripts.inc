AquaHideout_1F_MapScripts::
	.byte 0

@ The below two entrance guards give hints about what to do to progress the story
AquaHideout_1F_EventScript_HideoutEntranceGrunt1::
	lock
	faceplayer
	goto_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, AquaHideout_1F_EventScript_SlateportHint1
	goto_if_set FLAG_RECEIVED_RED_OR_BLUE_ORB, AquaHideout_1F_EventScript_MagmaHideoutHint1
	msgbox AquaHideout_1F_Text_OurBossIsSnatchingSomething, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_MagmaHideoutHint1::
	msgbox AquaHideout_1F_Text_WhereMightMagmaHideoutBe, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_SlateportHint1::
	msgbox AquaHideout_1F_Text_BossWentToJackASubmarine, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_HideoutEntranceGrunt2::
	lock
	faceplayer
	goto_if_set FLAG_GROUDON_AWAKENED_MAGMA_HIDEOUT, AquaHideout_1F_EventScript_SlateportHint2
	goto_if_set FLAG_RECEIVED_RED_OR_BLUE_ORB, AquaHideout_1F_EventScript_MagmaHideoutHint2
	msgbox AquaHideout_1F_Text_BossIsOnRoute122, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_MagmaHideoutHint2::
	msgbox AquaHideout_1F_Text_TeamMagmaAtMtChimney, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_SlateportHint2::
	msgbox AquaHideout_1F_Text_BossIsInSlateportCity, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_AQUA_HIDEOUT_1, AquaHideout_1F_Text_Grunt1Intro, AquaHideout_1F_Text_Grunt1Defeat, AquaHideout_1F_EventScript_Grunt1Defeated
	msgbox AquaHideout_1F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

AquaHideout_1F_EventScript_Grunt1Defeated::
	msgbox AquaHideout_1F_Text_Grunt1PostBattle, MSGBOX_DEFAULT
	release
	end

AquaHideout_1F_Text_OurBossIsSnatchingSomething:
	.string "なんだ　なんだ！\n"
	.string "おれたち　アクアだんに　なんの　ようだ！\p"
	.string "リーダーだったら　いま　だいじな　ものを\n"
	.string "ぶんどりに　でかけていて　るすだぞ！\p"
	.string "⋯⋯どこに　いったのか　だって？\p"
	.string "わはははっ！　そんな　だいじな　ことを\n"
	.string "おしえられる　わけ　ないだろうが！$"

AquaHideout_1F_Text_WhereMightMagmaHideoutBe:
	.string "なんだ　なんだ！\n"
	.string "おまえは　マグマだんの　したっぱか！？\p"
	.string "マグマだんめ　アジトで　すごいポケモンを\n"
	.string "めざめさせる　つもり　らしいな！\p"
	.string "えーい！　アジトは\n"
	.string "いったい　どこに　あるって　いうんだ！$"

AquaHideout_1F_Text_BossWentToJackASubmarine:
	.string "なんだ　なんだ！\n"
	.string "おれたち　アクアだんに　なんの　ようだ！\p"
	.string "リーダーだったら　いま　せんすいていを\n"
	.string "ぶんどりに　でかけていて　るすだぞ！\p"
	.string "⋯⋯どこに　いったのか　だって？\p"
	.string "わはははっ！　そんな　だいじな　ことを\n"
	.string "おしえられる　わけ　ないだろうが！$"

AquaHideout_1F_Text_BossIsOnRoute122:
	.string "なんだ　なんだ！\n"
	.string "おれたち　アクアだんに　なんの　ようだ！\p"
	.string "リーダーは　いま　122ばん　すいどうの\n"
	.string "おくりびやまに　むかっていて　るすだぞ！\p"
	.string "⋯⋯なにしに　いったのか　だって？\p"
	.string "わはははっ！　そんな　だいじな　ことを\n"
	.string "おしえられる　わけ　ないだろうが！$"

AquaHideout_1F_Text_TeamMagmaAtMtChimney:
	.string "なんだ　なんだ！\n"
	.string "おまえは　マグマだんの　したっぱか！？\p"
	.string "えんとつやまには　マグマだんが　ねらう\n"
	.string "すごい　ポケモンが　いるらしいな！\p"
	.string "えーい！　そいつは\n"
	.string "いったい　どんな　ポケモン　なんだ！$"

AquaHideout_1F_Text_BossIsInSlateportCity:
	.string "なんだ　なんだ！\n"
	.string "おれたち　アクアだんに　なんの　ようだ！\p"
	.string "リーダーは　いま　カイナシティに\n"
	.string "むかっていて　るすだぞ！\p"
	.string "⋯⋯なにしに　いったのか　だって？\p"
	.string "わはははっ！　そんな　だいじな　ことを\n"
	.string "おしえられる　わけ　ないだろうが！$"

AquaHideout_1F_Text_Grunt1Intro:
	.string "ややや！\n"
	.string "あやしい　じんぶつを　はっけーん！$"

AquaHideout_1F_Text_Grunt1Defeat:
	.string "うーむ　まけちまったかー！$"

AquaHideout_1F_Text_Grunt1PostBattle:
	.string "しょうぶには　まけたが\n"
	.string "おれは　やくめを　はたしたのだ⋯⋯$"
