#include "common.h"

typedef struct { u8 pad[4]; char *h4; char *h8; s32 hC; u8 pad2[0x134]; s32 h144; } S;
typedef struct { u8 pad[0x18]; S *h18; } A;
extern u8 D_0072BFB4;
extern u8 D_006DB830[];
s32 func_001E9000(char *, char *);
void func_00370560(s32, void *);

static inline void Term(char *s) { s[*(s32 *)(s - 0xC)] = D_0072BFB4; }

void func_001E49D8(A *a) {
    S *s = a->h18;
    if (s->h144 == 1) {
        S *t;
        Term(s->h8);
        char *h8;
        t = a->h18;
        h8 = s->h8;
        Term(t->h4);
        s->hC = func_001E9000(t->h4, h8);
        func_00370560(a->h18->hC, D_006DB830);
    }
}
