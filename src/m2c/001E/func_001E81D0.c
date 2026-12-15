#include "common.h"

typedef struct { u8 pad[8]; char *h8; u8 pad2[0x10]; u8 b1C; } X;
typedef struct { u8 pad[0x14]; X *x; } S;
extern char D_0072BFB4;
void func_001EF664(S *, char *);
void func_001EF418(S *);

void func_001E81D0(S *p) {
    X *x = p->x;
    if (x->b1C == 0) {
        char *s = x->h8;
        s[((s32 *)s)[-3]] = D_0072BFB4;
        func_001EF664(p, x->h8);
        p->x->b1C = 1;
        func_001EF418(p);
    }
}
