#include "common.h"

typedef struct { u8 pad[0xB8]; u16 *hB8; } B;
typedef struct { u8 pad[0x18]; B *h18; } A;
extern u8 D_006DB890[];
u16 *func_001E1FE4(s32, void *);

void func_001E4D54(A *a, u16 *s) {
    s32 n = 0;
    u16 *orig = s;
    /* matching device: preserve the neighboring load and store order. */
    __asm__("" : "+r"(orig));
    u16 *d;
    B *b;
    s32 c;
    while (*s++) ++n;
    b = a->h18;
    b->hB8 = func_001E1FE4(n * 2 + 8, D_006DB890);
    d = a->h18->hB8;
    s = orig;
    c = *s;
    while (c != 0) {
        s++;
        *d = c;
        c = *s;
        d++;
    }
    *d = 0;
}
