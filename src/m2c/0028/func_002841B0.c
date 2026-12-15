#include "common.h"

typedef struct { u8 pad[0x338]; s64 d338; s32 i340; u8 pad2[0x10]; u8 b354; u8 pad3[3]; s32 i358; s32 i35C; } S;
extern S *D_00649DC0;
void func_00284A28(void *, s32, s32, s32, s32, s64, s32, u8);
void func_0028469C(S *, s32, s32, s32, s32, s64, u8);

void func_002841B0(u8 x) {
    S *p = D_00649DC0;
    p->b354 = x;
    func_00284A28((u8 *)p + 0xD8, p->i358, p->i35C, p->i358, p->i35C, p->d338, p->i340, x);
    func_0028469C(p, p->i358, p->i35C, 0, 0, p->d338, x);
}
