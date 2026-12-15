#include "common.h"

typedef struct { u8 pad[0xB2]; s16 hB2; u8 pad2[0xC]; f32 fC0; u8 pad3[0x74]; f32 f138; } S;
void func_00163C08(S *);

void func_00163C14(S *p, s32 m) {
    if (m == 1) {
        p->hB2 = m;
        p->f138 = p->fC0 + 1.0f;
    } else if (m == 2) {
        p->hB2 = 0;
    } else if (m == 3) {
        func_00163C08(p);
    }
}
