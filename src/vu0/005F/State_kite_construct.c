#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
void EntityState_construct_base(void *, const void *);
void Timer_set(f32 *, f32);
extern M2C_UNK State_kite_vtable;
extern M2C_UNK D_0071B190;

typedef float v4sf __attribute__((vector_size(16)));
/* matching device: use the constant VU vector. */
register v4sf unit asm("vf0");

void State_kite_construct(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));

    *(Name *)(sp) = Octaword_fromText((const char *)&D_0071B190);
    EntityState_construct_base(arg0, sp);
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &State_kite_vtable;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    Timer_set((f32 *)(arg0 + 0x48), 0.0f);
    M2C_FIELD(arg0, v4sf *, 0x70) = unit;
    M2C_FIELD(arg0, _Bool *, 0x4C) = 0;
    M2C_FIELD(arg0, s128 *, 0x60) = 0;
    M2C_FIELD(arg0, s128 *, 0x50) = 0;
}
