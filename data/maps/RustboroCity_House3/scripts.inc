RustboroCity_House3_MapScripts::
	.byte 0

RustboroCity_House3_EventScript_OldMan::
	msgbox RustboroCity_House3_Text_IGivePerfectlySuitedNicknames, MSGBOX_NPC
	end

RustboroCity_House3_EventScript_OldWoman::
	msgbox RustboroCity_House3_Text_NamingPikachuPekachu, MSGBOX_NPC
	end

@ Misspelling on purpose, see nickname
RustboroCity_House3_EventScript_Pekachu::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	msgbox RustboroCity_House3_Text_Pekachu, MSGBOX_DEFAULT
	waitmoncry
	release
	end

RustboroCity_House3_Text_IGivePerfectlySuitedNicknames:
	.string "じぶんの　ポケモンには\n"
	.string "ぴったりの　ニックネームを　つけるんじゃ\l"
	.string "いわゆる　おりじなりてぃ　じゃ！$"

RustboroCity_House3_Text_NamingPikachuPekachu:
	.string "だからって　ピカチュウに\n"
	.string "‘ペカチュウ’って　つけても\l"
	.string "ほとんど　かわって　ないでしょうに⋯⋯\p"
	.string "まあ　わかりやすいのも\n"
	.string "ニックネームには　だいじ　ですけどねぇ$"

RustboroCity_House3_Text_Pekachu:
	.string "ペカチュウ“ぺかー！$"
