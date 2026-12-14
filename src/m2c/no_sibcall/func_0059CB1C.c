#include "common.h"

void func_00335818(s32, u128, f32);
s32 func_00343800(void *);
void func_0034CB08(void *);
void _ZdlPv(void *);

extern s32 D_00697208;
extern u8 D_006B2F90[];

typedef struct {
    u8 pad[0x240];
    f32 f240, f244;
    u8 pad248[4];
    f32 f24C, f250, f254;
} Body;

typedef struct {
    void *vtable;
    u8 pad[0x1C];
    Body *body;
} Object;

void func_0059CB1C(Object *self)
{
    f32 zero = 0.0f;
    Body *b;
    s32 g = D_00697208;
    self->vtable = D_006B2F90;
    func_00335818(g, 0, zero);
    b = self->body;
    if (func_00343800(b) == 0) {
        b->f24C = zero;
        b->f254 = zero;
        b->f250 = zero;
        b->f244 = zero;
        b->f240 = zero;

    }
    func_0034CB08(self);
    _ZdlPv(self);
}




