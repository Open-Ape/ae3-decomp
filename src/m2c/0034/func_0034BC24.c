#include "common.h"

typedef struct { const char *text[8]; } Texts;
extern const Texts D_007129C8;
int func_00350988(void);
void func_00349B2C(void *, const char *);

void func_0034BC24(u8 *self)
{
    Texts names = D_007129C8;
    if (func_00350988()) {
        const char *value = names.text[func_00350988()];
        if (value)
            func_00349B2C(*(u8 **)(self + 0x6C) + 0x3D0, value);
    }
}
