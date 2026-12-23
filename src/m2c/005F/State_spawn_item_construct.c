#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
void EntityState_construct_base();
void Timer_set(void *, f32);
extern M2C_UNK State_spawn_item_vtable;
extern M2C_UNK D_0071B3C8;

void State_spawn_item_construct(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    *(Name *)sp = Octaword_fromText((const char *)&D_0071B3C8);
    EntityState_construct_base(arg0, sp);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &State_spawn_item_vtable;
    Timer_set(arg0 + 0x40, 0.0f);
    Timer_set(arg0 + 0x44, 0.0f);
    M2C_FIELD(arg0, s32 *, 0x50) = 0;
    M2C_FIELD(arg0, s32 *, 0x48) = 0;
    M2C_FIELD(arg0, _Bool *, 0x4C) = 0;
    M2C_FIELD(arg0, f32 *, 0x54) = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x5C) = 0.6f;
    M2C_FIELD(arg0, f32 *, 0x58) = 0.23333332f;
    /* matching device: preserve the neighboring load and store order. */
    __asm__ volatile("" ::: "memory");
}
