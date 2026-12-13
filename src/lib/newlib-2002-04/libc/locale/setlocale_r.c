/* Single-byte locale configuration from newlib locale.c. */
#include <locale.h>
#include <reent.h>
#include <string.h>

char *_setlocale_r(struct _reent *state, int category, const char *locale)
{
    if (locale) {
        if (strcmp(locale, "C") && strcmp(locale, ""))
            return 0;
        state->_current_category = category;
        state->_current_locale = locale;
    }
    return "C";
}
