#include "common.h"

/* Layouts inferred from the matrix copies, the two byte flags and the virtual calls. */
struct Matrix { u128 rows[4]; };
struct Params {
    Matrix a, b;
    f32 y, x;
    bool first, second;
};
struct Object {
    u8 pad[0x10];
    Matrix a, b;
    f32 x, y;
    u8 gap[8];
    u8 data[256];
    s32 state;
};
struct Target {
    virtual void slot0();
    virtual void slot4();
    virtual void set(s32, s32);
    virtual void reset(s32);
};
struct Manager {
    virtual void slot0();
    virtual void slot4();
    virtual Target *find(u128);
};
extern "C" {
s32 func_00207F84(void);
Manager *func_00221644(void);
void func_0026CC74(u8);
void func_0026CF50(f32);
void func_002ABCA0(void *, f32, f32);
void func_002B8354(void *, f32, f32);
void func_002C32F8(u8);
void func_004DAE44(Params *);
void func_004DB1D8(void *, Params *);
extern void *D_006A3318;
extern void *D_006A331C;
extern u128 D_006DFE20;

void func_004DA8C8(Object *self)
{
    self->state = 0;
    func_0026CF50(0.5f);
    if (!func_00207F84()) {
        func_002ABCA0(D_006A3318, 0.0f, 1.0f);
        func_002B8354(D_006A331C, 0.0f, 1.0f);
    } else {
        func_002C32F8(0);
    }
    const bool enabled = true;
    func_0026CC74(enabled);
    Target *target = func_00221644()->find(D_006DFE20);
    target->set(1, 0);
    target->reset(0);
    Params params;
    func_004DAE44(&params);
    params.first = params.second = enabled;
    params.a = self->a;
    params.b = self->b;
    params.x = self->x;
    params.y = self->y;
    func_004DB1D8(self->data, &params);
}
}
