#include "common.h"
#include "m2c_macros.h"

void Octaword_fromText(void *, void *);
void EntityState_construct_base(void *, void *);
void Timer_set(void *, f32);
extern M2C_UNK LaserState_vtable;
extern M2C_UNK D_00718C68;

void LaserState_construct(void *arg0) {
    u8 sp[32];
    Octaword_fromText(sp, &D_00718C68);
    EntityState_construct_base(arg0, sp);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &LaserState_vtable;
    Timer_set(arg0 + 0x40, 0.0f);
    Timer_set(arg0 + 0x4C, 0.0f);
    Timer_set(arg0 + 0x50, 0.0f);
    M2C_FIELD(arg0, s32 *, 0x5C) = 0;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s8 *, 0x48) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 1;
}
