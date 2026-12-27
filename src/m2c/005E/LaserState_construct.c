#include "common.h"
#include "m2c_macros.h"
#include "game/objects/LaserState.h"

void Octaword_fromText(void *, void *);
void EntityState_construct_base(void *, void *);
void Timer_set(void *, f32);
extern M2C_UNK LaserState_vtable;
extern M2C_UNK D_00718C68;

void LaserState_construct(LaserState *self) {
    u8 sp[32];
    Octaword_fromText(sp, &D_00718C68);
    EntityState_construct_base(self, sp);
    self->vtable = &LaserState_vtable;
    Timer_set((u8 *)self + 0x40, 0.0f);
    Timer_set(&self->unknown_4C, 0.0f);
    Timer_set(&self->clock, 0.0f);
    self->count = 0;
    self->unknown_44 = 0;
    self->unknown_48 = 0;
    self->frame = 0;
    self->unknown_54 = 1;
}
