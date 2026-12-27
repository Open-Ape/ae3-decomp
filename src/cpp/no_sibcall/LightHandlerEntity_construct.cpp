#include "game/entity/LightHandlerEntity.h"
#include "m2c_ee_packed.h"

/* matching device: -fno-optimize-sibling-calls keeps the final call and epilogue. */
extern "C" {
extern const char D_007192D0[], LightHandlerEntity_vtable[];
void Entity_construct_base(LightHandlerEntity *, const char *, s32, const LightHandlerEntitySettings *, s32);
void LightParam_construct(LightHandlerEntityColor *);
void ValueInterface_constructX(void *, f32);
void Timer_set(f32 *, f32);
void ValueInterface_reqImm(void *, s128);
void ValueInterface_reqDstX(void *, f32, f32);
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
            LightParam_construct(p++);
        } while (--count != -1);
    }
    {
        LightHandlerEntityColor *p = self->secondColors;
        s32 count = 1;
        do {
            LightParam_construct(p++);
        } while (--count != -1);
    }
    /* matching device: keep the zero shared by the state and timer calls in f20. */
    register f32 zero asm("$f20") = 0.0f;
    self->first = 0;
    ValueInterface_constructX(&self->blend, zero);
    self->owner = self;
    Timer_set(&self->time, zero);
    /* matching device: pack the four scalar lanes in EE registers. */
    ValueInterface_reqImm(&self->blend, m2c_ee_ppacw(m2c_ee_ppacw_bits(zero, zero),
                                            m2c_ee_ppacw_bits(zero, 1.0f)));
    ValueInterface_reqDstX(&self->blend, zero, 3.0f);
}
