#include "common.h"

typedef struct { u128 q[2]; } Name;
typedef struct { u8 pad[0x2C]; s32 h2C; u8 pad2[0x10]; Name n; u8 pad3[0x1A]; u8 b7A; u8 b7B; } S;
Name Octaword_fromText(const char *);

void func_0010D6D4(S *p, s32 a, const char *s, u8 b) {
    Name n;
    u128 q0, q1;
    p->h2C = a;
    n = Octaword_fromText(s);
    q1 = n.q[1];
    q0 = n.q[0];
    /* matching device: preserve the neighboring load and store order. */
    while (0) {}
    p->b7A = b;
    p->n.q[0] = q0;
    p->n.q[1] = q1;
    p->b7B = 0;
}
