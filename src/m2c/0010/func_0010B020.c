#include "common.h"

typedef struct { u8 pad[4]; u8 b4; u8 pad2[3]; f32 f8; u8 pad3[4]; u8 a10[4]; } S;
extern f32 D_00635488;
void func_0010CD14(void *);
void func_0010CD9C(void *);

void func_0010B020(S *p) {
    if (p->b4 == 1) {
        p->f8 += D_00635488;
        if (2.5f <= p->f8) {
            func_0010CD14(p->a10);
            p->f8 = 0.0f;
        }
    } else {
        func_0010CD9C(p->a10);
    }
}
