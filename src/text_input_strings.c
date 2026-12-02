#include "global.h"

#define TEXT_INPUT_EASY_CHAT __attribute__((section(".rodata.text_input_easy_chat"), aligned(1)))

// Easy Chat keyboard
TEXT_INPUT_EASY_CHAT const u8 gText_EasyChatKeyboard_Hiragana1[] = _("あいうえお　なにぬねの　やゆよ　わ");
TEXT_INPUT_EASY_CHAT const u8 gText_EasyChatKeyboard_Hiragana2[] = _("かきくけこ　はひふへほ　そのた");
TEXT_INPUT_EASY_CHAT const u8 gText_EasyChatKeyboard_Hiragana3[] = _("さしすせそ　まみむめも");
TEXT_INPUT_EASY_CHAT const u8 gText_EasyChatKeyboard_Hiragana4[] = _("たちつてと　らりるれろ");

// Naming Screen keyboard. JP second rows retain the native EOS/newline/space/EOS suffix.
