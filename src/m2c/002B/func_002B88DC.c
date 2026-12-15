#include "common.h"

typedef struct {
    s32 unk0;
    u8 init;
} S_002B88DC;

extern S_002B88DC D_006926F0;
extern u8 D_0074067C;

void func_002B861C(void);
void func_002B8778(void);
void func_0038BE60(S_002B88DC *, void (*)(void));

void func_002B88DC(void)
{
    S_002B88DC *s = &D_006926F0;

    if (!s->init) {
        s->init = 1;
    }
    if (D_0074067C) {
        func_0038BE60(s, func_002B861C);
    } else {
        func_0038BE60(s, func_002B8778);
    }
}
