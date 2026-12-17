SootopolisCity_House2_MapScripts::
	.byte 0

SootopolisCity_House2_EventScript_ExpertF::
	lock
	faceplayer
	msgbox SootopolisCity_House2_Text_DidYouKnowAboutMtPyreOrbs, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, SootopolisCity_House2_EventScript_KnowAboutOrbs
	call_if_eq VAR_RESULT, NO, SootopolisCity_House2_EventScript_DontKnowAboutOrbs
	release
	end

SootopolisCity_House2_EventScript_KnowAboutOrbs::
	msgbox SootopolisCity_House2_Text_YesTwoOrbsSideBySide, MSGBOX_DEFAULT
	return

SootopolisCity_House2_EventScript_DontKnowAboutOrbs::
	msgbox SootopolisCity_House2_Text_OughtToVisitAndSee, MSGBOX_DEFAULT
	return

SootopolisCity_House2_Text_DidYouKnowAboutMtPyreOrbs:
	.string "おくりびやま⋯⋯\p"
	.string "ちょうじょうに　ふたつのたまが\n"
	.string "おかれて　いるのは　ごぞんじ　ですか⋯⋯？$"

SootopolisCity_House2_Text_YesTwoOrbsSideBySide:
	.string "そう⋯⋯　ふたつのたまが\n"
	.string "となりあわせに　おかれている　ようすは\l"
	.string "なにか　こころが　やすらぎますよ⋯⋯$"

SootopolisCity_House2_Text_OughtToVisitAndSee:
	.string "そうですか⋯⋯\n"
	.string "いちど　いかれては　どうでしょう⋯⋯$"
