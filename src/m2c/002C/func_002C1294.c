#include "common.h"

typedef struct { u8 pad[0x20]; s32 f20; u8 pad2[4]; s32 f28; } S;
void func_0038F028(void *, s32, f32);
void func_0038D9CC(void *, s32);

void func_002C1294(void *o, S *p) {
    int limit = 15;
    func_0038F028(o, p->f20, p->f28);
    if (++p->f28 > limit) {
        p->f28 = 0;
    }
    func_0038D9CC(o, 8);
}
