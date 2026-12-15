#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: ppacw asm helpers that build a vector constant from four floats in retail register order */
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Mtx_00180248 {
    v4si row[4];
};
struct Obj_00180248 {
    void *model;
    s32 *keep;
    s32 count;
    u8 unkC;
};

extern "C" s32 func_00276370(void *);
extern "C" Mtx_00180248 *func_002764E4(void *);

extern "C" void func_00180248(Obj_00180248 *self)
{
    if (self->unkC == 1 || self->model == 0) {
        return;
    }
    s32 n = func_00276370(self->model);
    Mtx_00180248 *m = func_002764E4(self->model);
    v4si zero = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    s32 j = 0;
    s32 i;
    for (i = 0; i < n; i++, m++) {
        if (i == self->keep[j]) {
            if (j < self->count - 1) {
                j++;
            }
        } else {
            m->row[0] = zero;
            m->row[1] = zero;
            m->row[2] = zero;
        }
    }
}
