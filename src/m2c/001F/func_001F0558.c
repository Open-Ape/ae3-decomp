#include "common.h"

typedef struct { u8 pad[8]; s32 h8; s32 hC; u8 pad2[4]; } T;
typedef struct { s32 h0; const char *h4; s32 h8; s32 hC; } S;
void *_Znwj(u32);
void func_001F0430(T *, s32);
void func_001F04C4(T *, const char *, u32);
u32 strlen(const char *);

T *func_001F0558(S *s) {
    T *t = _Znwj(20);
    func_001F0430(t, s->h0);
    if (s->h4 != NULL) {
        func_001F04C4(t, s->h4, strlen(s->h4));
    } else {
        func_001F04C4(t, NULL, 0);
    }
    {
        /* matching device: bind the first loaded word to t6. */
        register s32 c asm("t6") = s->hC;
        /* matching device: keep the first load ahead of the second. */
        __asm__("" : "+r"(c));
        s32 b = s->h8;
        t->hC = c;
        t->h8 = b;
    }
    return t;
}
