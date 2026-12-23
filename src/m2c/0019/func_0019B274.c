#include "common.h"

typedef struct { u8 pad[0x494]; u8 a494[0x2D4]; s32 h768; u8 pad2[4]; u8 a770[0x88]; f32 f7F8; } X;
typedef struct { u8 pad[4]; X *x; } S;
void EntityHandle_assign(void *, s32);
void func_0018B5E8(void *, s32);
void func_0017C88C(X *, s32);

void func_0019B274(S *p) {
    X *x;
    EntityHandle_assign(p->x->a770, p->x->h768);
    x = p->x;
    x->f7F8 = 10.0f;
    func_0018B5E8(x->a494, 1);
    func_0017C88C(p->x, 3);
}
