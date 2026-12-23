#include "common.h"

typedef char *va_list;
#define va_start(ap, last) (ap = ((va_list)__builtin_next_arg(last) - (__builtin_args_info(2) < 8 ? (8 - __builtin_args_info(2)) * 8 : 0)))
#define va_end(ap)

s32 DIntr(void);
s32 EIntr(void);
s32 _sceSnprintf(void *out, void *arg, u32 size, const char *fmt, va_list ap);
extern void kprintf_char(void);

void kprintf(const char *fmt, ...)
{
    va_list ap;
    s32 buf[4];
    s32 old;

    buf[0] = 0;
    old = DIntr();
    va_start(ap, fmt);
    _sceSnprintf(kprintf_char, buf, 0xFFFFFFFF, fmt, ap);
    if (old) {
        EIntr();
    }
    va_end(ap);
}
