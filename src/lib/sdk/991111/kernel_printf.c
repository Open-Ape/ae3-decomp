#include "common.h"

typedef char *va_list;
#define va_start(ap, last) (ap = ((va_list)__builtin_next_arg(last) - (__builtin_args_info(2) < 8 ? (8 - __builtin_args_info(2)) * 8 : 0)))

s32 DIntr(void);
s32 enableInterrupts(void) __asm__("func_0043FBF0");
typedef s32 (*OutputChar)(void *state, s32 *remaining, int ch);
s32 _sceSnprintf(OutputChar out, void *arg, u32 size, const char *fmt, va_list ap);
extern s32 consoleChar(void *state, s32 *remaining, int ch) __asm__("func_00438638");

s32 snprintf_char(void *state, s32 *remaining, int ch)
{
    char **out = state;
    if (!*remaining)
        return 1;
    if (ch < 256) {
        if (*remaining == 1)
            ch = 0;
        *(*out)++ = ch;
        --*remaining;
        return 1;
    }
    **out = 0;
    return 0;
}

s32 sceSnprintf(char *buffer, u32 size, const char *format, ...)
{
    va_list args;
    char *out = buffer;
    va_start(args, format);
    return _sceSnprintf(snprintf_char, &out, size, format, args);
}

void sceVprintf(const char *format, va_list args)
{
    s32 state[4];
    int intr;
    state[0] = 0;
    intr = DIntr();
    _sceSnprintf(consoleChar, state, 0xffffffffu, format, args);
    if (intr)
        enableInterrupts();
}
