#include "game.h"

/* Loads the text table of a language (0..3) into g_textBuf and g_textStrings. Other values load nothing. */
void Text_LoadLanguage(s32 language)
{
    if (language < 0 || language > 3) {
        return;
    }
    TextTable_Load(g_languageTextFiles[language], &g_textBuf, g_textStrings, 0x00019000u, TEXT_STRING_COUNT);
}
