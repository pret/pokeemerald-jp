SootopolisCity_LotadAndSeedotHouse_MapScripts::
	.byte 0

SootopolisCity_LotadAndSeedotHouse_EventScript_SeedotBrother::
	special GetSeedotSizeRecordInfo
	lock
	faceplayer
	msgbox SootopolisCity_LotadAndSeedotHouse_Text_PleaseShowMeBigSeedot, MSGBOX_DEFAULT
	special ChoosePartyMon
	copyvar VAR_RESULT, VAR_0x8004
	goto_if_eq VAR_RESULT, PARTY_NOTHING_CHOSEN, SootopolisCity_LotadAndSeedotHouse_EventScript_CancelShowSeedot
	special CompareSeedotSize
	goto_if_eq VAR_RESULT, COMPARE_SIZE_INCORRECT_SPECIES, SootopolisCity_LotadAndSeedotHouse_EventScript_NotSeedot
	goto_if_eq VAR_RESULT, COMPARE_SIZE_SMALLER, SootopolisCity_LotadAndSeedotHouse_EventScript_SmallSeedot
	goto_if_eq VAR_RESULT, COMPARE_SIZE_LARGER, SootopolisCity_LotadAndSeedotHouse_EventScript_BigSeedot
	release
	end

SootopolisCity_LotadAndSeedotHouse_EventScript_CancelShowSeedot::
	msgbox SootopolisCity_LotadAndSeedotHouse_Text_DontHaveBigSeedot, MSGBOX_DEFAULT
	release
	end

SootopolisCity_LotadAndSeedotHouse_EventScript_NotSeedot::
	msgbox SootopolisCity_LotadAndSeedotHouse_Text_ThatsNotSeedot, MSGBOX_DEFAULT
	release
	end

SootopolisCity_LotadAndSeedotHouse_EventScript_SmallSeedot::
	msgbox SootopolisCity_LotadAndSeedotHouse_Text_SeenBiggerSeedot, MSGBOX_DEFAULT
	release
	end

SootopolisCity_LotadAndSeedotHouse_EventScript_BigSeedot::
	msgbox SootopolisCity_LotadAndSeedotHouse_Text_GoshMightBeBiggerThanLotad, MSGBOX_DEFAULT
	giveitem ITEM_ELIXIR
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_LotadAndSeedotHouse_EventScript_NoRoomForElixir1
	closemessage
	release
	end

SootopolisCity_LotadAndSeedotHouse_EventScript_NoRoomForElixir1::
	msgbox SootopolisCity_LotadAndSeedotHouse_Text_BagCrammedFull1, MSGBOX_DEFAULT
	release
	end

SootopolisCity_LotadAndSeedotHouse_EventScript_LotadBrother::
	special GetLotadSizeRecordInfo
	lock
	faceplayer
	msgbox SootopolisCity_LotadAndSeedotHouse_Text_PleaseShowMeBigLotad, MSGBOX_DEFAULT
	special ChoosePartyMon
	copyvar VAR_RESULT, VAR_0x8004
	goto_if_eq VAR_RESULT, PARTY_NOTHING_CHOSEN, SootopolisCity_LotadAndSeedotHouse_EventScript_CancelShowLotad
	special CompareLotadSize
	goto_if_eq VAR_RESULT, COMPARE_SIZE_INCORRECT_SPECIES, SootopolisCity_LotadAndSeedotHouse_EventScript_NotLotad
	goto_if_eq VAR_RESULT, COMPARE_SIZE_SMALLER, SootopolisCity_LotadAndSeedotHouse_EventScript_SmallLotad
	goto_if_eq VAR_RESULT, COMPARE_SIZE_LARGER, SootopolisCity_LotadAndSeedotHouse_EventScript_BigLotad
	release
	end

SootopolisCity_LotadAndSeedotHouse_EventScript_CancelShowLotad::
	msgbox SootopolisCity_LotadAndSeedotHouse_Text_DontHaveBigLotad, MSGBOX_DEFAULT
	release
	end

SootopolisCity_LotadAndSeedotHouse_EventScript_NotLotad::
	msgbox SootopolisCity_LotadAndSeedotHouse_Text_ThatsNotLotad, MSGBOX_DEFAULT
	release
	end

SootopolisCity_LotadAndSeedotHouse_EventScript_SmallLotad::
	msgbox SootopolisCity_LotadAndSeedotHouse_Text_SeenBiggerLotad, MSGBOX_DEFAULT
	release
	end

SootopolisCity_LotadAndSeedotHouse_EventScript_BigLotad::
	msgbox SootopolisCity_LotadAndSeedotHouse_Text_WowMightBeBiggerThanSeedot, MSGBOX_DEFAULT
	giveitem ITEM_ELIXIR
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_LotadAndSeedotHouse_EventScript_NoRoomForElixir2
	closemessage
	release
	end

SootopolisCity_LotadAndSeedotHouse_EventScript_NoRoomForElixir2::
	msgbox SootopolisCity_LotadAndSeedotHouse_Text_BagCrammedFull2, MSGBOX_DEFAULT
	release
	end

SootopolisCity_LotadAndSeedotHouse_EventScript_SeedotSizeRecord::
	special GetSeedotSizeRecordInfo
	lockall
	msgbox SootopolisCity_LotadAndSeedotHouse_Text_BiggestSeedotInHistory, MSGBOX_DEFAULT
	releaseall
	end

SootopolisCity_LotadAndSeedotHouse_EventScript_LotadSizeRecord::
	special GetLotadSizeRecordInfo
	lockall
	msgbox SootopolisCity_LotadAndSeedotHouse_Text_BiggestLotadInHistory, MSGBOX_DEFAULT
	releaseall
	end

SootopolisCity_LotadAndSeedotHouse_Text_PleaseShowMeBigSeedot:
	.string "きみ　タネボーって　ポケモン　しってる？\n"
	.string "ルネでは　めったに　みられないん　だけどね\p"
	.string "わし　おおきな　タネボーが\n"
	.string "めちゃめちゃ　だいすき　なのよ！\p"
	.string "おとうとは　ハスボーの　ほうが\n"
	.string "おおきいって　いうんだけど\p"
	.string "タネボーの　ほうが\n"
	.string "おおきいに　きまってる　よね！\p"
	.string "ん？　きみ　タネボー　もってるの？\n"
	.string "ちょ　ちょ　ちょっと⋯⋯\l"
	.string "おじさんに　みせて　おくれ！$"

SootopolisCity_LotadAndSeedotHouse_Text_GoshMightBeBiggerThanLotad:
	.string "{STR_VAR_2}cm！！\n"
	.string "おお！　こいつは　でかい！\p"
	.string "おとうとが　みた　でかい　ハスボーに\n"
	.string "まけない　おおきさ　かも！\p"
	.string "みせて　くれて　ありがとう\n"
	.string "おれいに　これを　あげるよ！$"

SootopolisCity_LotadAndSeedotHouse_Text_ReceivedPotion1:
	.string "{PLAYER}は\n"
	.string "きずぐすりを　もらった！$"

SootopolisCity_LotadAndSeedotHouse_Text_BagCrammedFull1:
	.string "ありゃ？\n"
	.string "きみ　もちもの　いっぱいだね$"

SootopolisCity_LotadAndSeedotHouse_Text_SeenBiggerSeedot:
	.string "{STR_VAR_2}cmか⋯⋯\p"
	.string "ううむ　わしは　これより　おおきい\n"
	.string "タネボーを　みたこと　あるな⋯⋯$"

SootopolisCity_LotadAndSeedotHouse_Text_ThatsNotSeedot:
	.string "おお　こいつは　なかなか⋯⋯　って\n"
	.string "これ　タネボーじゃ　ないよ！$"

SootopolisCity_LotadAndSeedotHouse_Text_DontHaveBigSeedot:
	.string "おおきい　タネボー　もってないの？\n"
	.string "それは　ざんねん⋯⋯\p"
	.string "こんど　おおきい　タネボー　みせてね$"

SootopolisCity_LotadAndSeedotHouse_Text_BiggestSeedotInHistory:
	.string "しじょう　さいだいの　タネボー！\n"
	.string "{STR_VAR_2}の　{STR_VAR_3}cmのやつ！\p"
	.string "ハスボーより　おおきい　タネボー\n"
	.string "いつでも　ぼしゅうちゅう！$"

SootopolisCity_LotadAndSeedotHouse_Text_PleaseShowMeBigLotad:
	.string "きみ　ハスボーって　ポケモン　しってる？\n"
	.string "ルネでは　めったに　みられないん　だけどね\p"
	.string "わし　おおきな　ハスボーが\n"
	.string "めちゃめちゃ　だいすき　なのよ！\p"
	.string "アニキは　タネボーの　ほうが\n"
	.string "おおきいって　いうんだけど\p"
	.string "ハスボーの　ほうが\n"
	.string "おおきいに　きまってる　よね！\p"
	.string "ん？　きみ　ハスボー　もってるの？\n"
	.string "ちょ　ちょ　ちょっと⋯⋯\l"
	.string "おじさんに　みせて　おくれ！$"

SootopolisCity_LotadAndSeedotHouse_Text_WowMightBeBiggerThanSeedot:
	.string "{STR_VAR_2}cm！！\n"
	.string "おお！　こいつは　でかい！\p"
	.string "あにきが　みた　でかい　タネボーに\n"
	.string "まけない　おおきさ　かも！\p"
	.string "みせて　くれて　ありがとう\n"
	.string "おれいに　これを　あげるよ！$"

SootopolisCity_LotadAndSeedotHouse_Text_ReceivedPotion2:
	.string "{PLAYER}は\n"
	.string "きずぐすりを　もらった！$"

SootopolisCity_LotadAndSeedotHouse_Text_BagCrammedFull2:
	.string "ありゃ？\n"
	.string "きみ　もちもの　いっぱいだね$"

SootopolisCity_LotadAndSeedotHouse_Text_SeenBiggerLotad:
	.string "{STR_VAR_2}cmか⋯⋯\p"
	.string "ううむ　わしは　これより　おおきい\n"
	.string "ハスボーを　みたこと　あるな⋯⋯$"

SootopolisCity_LotadAndSeedotHouse_Text_ThatsNotLotad:
	.string "おお　こいつは　なかなか⋯⋯　って\n"
	.string "これ　ハスボーじゃ　ないよ！$"

SootopolisCity_LotadAndSeedotHouse_Text_DontHaveBigLotad:
	.string "おおきい　ハスボー　もってないの？\n"
	.string "それは　ざんねん⋯⋯\p"
	.string "こんど　おおきい　ハスボー　みせてね$"

SootopolisCity_LotadAndSeedotHouse_Text_BiggestLotadInHistory:
	.string "しじょう　さいだいの　ハスボー！\n"
	.string "{STR_VAR_2}の　{STR_VAR_3}cmのやつ！\p"
	.string "タネボーより　おおきい　ハスボー\n"
	.string "いつでも　ぼしゅうちゅう！$"
