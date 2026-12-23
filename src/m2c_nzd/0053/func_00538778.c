#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { s128 a, b; } Key;

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: keep Z and W packed ahead of the XY constants */
    s128 zw;
    v4si xy;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw((v4si)zw, xy);
}

typedef struct {
    s32 obj[5];
    s32 f14;
    u8 b18, b19;
    s32 idx;
    s32 n;
} Self;

void *func_0038AA78(void *, s32);
s32 func_00362178(Key *);
void func_0029D914(s32, s32, v4si, f32);
extern char D_00699D38[];
extern Key D_006F3D80, D_006F3DA0, D_006F3DC0, D_006F3DE0;

static inline u8 Dir(s32 d)
{
    return (s32)func_0038AA78(D_00699D38, 4) == d;
}

void func_00538778(Self *self)
{
    Key k;
    func_0029D914(self->obj[self->idx], 0, Vec4(0, 0.02f, 0, 0), 0.08f);
    if (Dir(1) && !self->b18) {
        k = D_006F3D80;
        func_00362178(&k);
        self->b19 = 0;
        self->b18 = 1;
        self->f14 = 60 / self->n;
        if (self->n - 1 == self->idx)
            self->idx = 0;
        else
            self->idx++;
    } else {
        u8 on = 1;
        if (Dir(2) && !self->b18) {
            k = D_006F3DA0;
            func_00362178(&k);
            self->b18 = on;
            self->b19 = on;
            self->f14 = 60 / self->n;
            if (self->idx == 0)
                self->idx = self->n - 1;
            else
                self->idx--;
        } else {
            u8 selected = 1;
            if (Dir(4) && !self->b18) {
                k = D_006F3DC0;
                func_00362178(&k);
                self->b19 = 0;
                self->b18 = selected;
                self->f14 = 60 / self->n;
                if (self->n - 1 == self->idx)
                    self->idx = 0;
                else
                    self->idx++;
            } else {
                u8 on = 1;
                if (Dir(3) && !self->b18) {
                    k = D_006F3DE0;
                    func_00362178(&k);
                    self->b18 = on;
                    self->b19 = on;
                    self->f14 = 60 / self->n;
                    if (self->idx == 0)
                        self->idx = self->n - 1;
                    else
                        self->idx--;
                }
            }
        }
    }
}
