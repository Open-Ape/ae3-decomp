#include "game/entity/LightHandlerEntity.h"
#include "m2c_ee_packed.h"

/* matching device: -fno-optimize-sibling-calls keeps the final call and epilogue. */
extern "C" {
extern const char D_007192D0[], LightHandlerEntity_vtable[];
void Entity_construct_base(LightHandlerEntity *, const char *, s32, const LightHandlerEntitySettings *, s32);
void func_004E1768(LightHandlerEntityColor *);
void func_0038A8C0(void *, f32);
void Timer_set(f32 *, f32);
void func_0038A5D0(void *, s128);
void func_0038A498(void *, f32, f32);
}

extern "C" void LightHandlerEntity_construct(LightHandlerEntity *self, const LightHandlerEntitySettings *settings)
{
    Entity_construct_base(self, D_007192D0, sizeof(LightHandlerEntity), settings, 5);
    *(const void **)self = LightHandlerEntity_vtable;
    self->settings = *settings;
    self->started = 0;
    {
        LightHandlerEntityColor *p = self->firstColors;
        s32 count = 1;
        do {
            func_004E1768(p++);
        } while (--count != -1);
    }
    {
        LightHandlerEntityColor *p = self->secondColors;
        s32 count = 1;
        do {
            func_004E1768(p++);
        } while (--count != -1);
    }
    /* matching device: keep the zero shared by the state and timer calls in f20. */
    register f32 zero asm("$f20") = 0.0f;
    self->first = 0;
    func_0038A8C0(&self->blend, zero);
    self->owner = self;
    Timer_set(&self->time, zero);
    /* matching device: pack the four scalar lanes in EE registers. */
    func_0038A5D0(&self->blend, m2c_ee_ppacw(m2c_ee_ppacw_bits(zero, zero),
                                            m2c_ee_ppacw_bits(zero, 1.0f)));
    func_0038A498(&self->blend, zero, 3.0f);
}
