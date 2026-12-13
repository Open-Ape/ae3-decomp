#include "common.h"

typedef char *va_list;
typedef s32 (*OutputChar)(void *state, s32 *remaining, int ch);
s32 snprintf_char(void *state, s32 *remaining, int ch);
s32 _sceSnprintf(OutputChar out, void *arg, u32 size, const char *fmt, va_list ap);

s32 func_004386D8(char *buffer, u32 size, const char *format, va_list args)
{
    return _sceSnprintf(snprintf_char, &buffer, size, format, args);
}
