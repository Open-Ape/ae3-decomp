#include "game/entity/MGSItemanEntity.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

extern "C" {
s128 simd_Vector_make(f32, f32, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
s32 Model_setMatrix(void *, Matrix *);
void shadow_addBelow(u128, s32, f32, f32);
void MGSItemanEntity_preDraw(MGSItemanEntity *self);
}

static inline void SetRotation(Matrix &m, f32 a)
{
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    v4si r0 = (v4si)simd_Vector_make(c, 0.0f, -s, 0.0f), r1 = (v4si)simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = (v4si)simd_Vector_make(s, 0.0f, c, 0.0f), r3 = (v4si)simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = (u128)r0;
    m.r[1].q = (u128)r1;
    m.r[2].q = (u128)r2;
    m.r[3].q = (u128)r3;
}

void MGSItemanEntity_preDraw(MGSItemanEntity *self)
{
    MGSItemanItem *first = self->items;
    if (!first) return;
    MGSItemanItem *p = first;

    for (;;) {
        Matrix m;
        if (!(p->flags & 0x8000)) {
            SetRotation(m, p->angle);
            m.r[3].q = Q(__builtin_mips5900_vadd(15, p->position, p->offset, p->position));
            Model_setMatrix(p->model, &m);
            shadow_addBelow(Q(__builtin_mips5900_vadd(15, p->position, p->offset, p->position)), 0, 3.0f, 80.0f);
        }
        MGSItemanItem *n = p->next;
        if (!n) break;
        p = n;
    }
}
