#include "common.h"

typedef struct { u8 pad[0x5EC]; u8 a5EC[0x14]; f32 f600; f32 f604; s32 h608; u8 pad2[8]; void *h614; u8 pad3[0x54]; u8 a66C[4]; } S;
extern f32 D_00635488;
extern u8 D_00733B50[];
void func_00180A5C(void *, s32);
void func_0018B5E8(void *, s32);
void func_0018953C(S *, s32);

void func_001A18AC(void *a, void *b, S *p) {
    f32 v;
    func_00180A5C(p->a66C, 2);
    v = D_00635488;
    p->f604 = v;
    p->f600 = v;
    p->h614 = D_00733B50;
    p->h608 = 30;
    func_0018B5E8(p->a5EC, 3);
    func_0018953C(p, 8);
}
