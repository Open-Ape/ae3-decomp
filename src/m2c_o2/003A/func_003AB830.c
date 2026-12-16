#include "common.h"

typedef struct { u128 pos, quat; f32 scale[4]; } Transform;
typedef struct { u128 row[4]; } Matrix;

void func_003ACA70(Matrix *, const u128 *, const u128 *);
void func_003BD338(u128 *, const u128 *, f32);

void func_003AB830(Transform *first, Matrix *matrices, const u16 *indices)
{
    f32 unit = 1.0f;
    s32 n = *indices;
    if (n) {
        Transform *p = first;
        const u16 *next = indices + 1;
        s32 count = n;
        do {
            u32 i = *next++;
            if (i != 0xFFFF) {
                Matrix *m = matrices + i;
                func_003ACA70(m, &p->quat, &p->pos);
                if (p->scale[0] != unit)
                    func_003BD338(&m->row[0], &m->row[0], p->scale[0]);
                if (p->scale[1] != unit)
                    func_003BD338(&m->row[1], &m->row[1], p->scale[1]);
                if (p->scale[2] != unit)
                    func_003BD338(&m->row[2], &m->row[2], p->scale[2]);
            }
            ++p;
        } while (--count);
    }
}
