#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

void Entity_construct_base();
void EntityHandle_constructOrEmpty(void *, void *);
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
extern M2C_UNK boss_Drag_vtable;
extern M2C_UNK D_006BD2E0;
extern M2C_UNK D_006BDEC8;

/* matching device: allow scalar inputs to ppacw */
#define EE_ppacw(a, b) m2c_ee_ppacw_bits(a, b)
void boss_Drag_construct(void *arg0, void *arg1, s32 arg2, f32 fparg0) {
    Name key;
    s128 temp_t7;
    s128 temp_t7_2;

    key = Octaword_fromText((const char *)&D_006BD2E0);
    Entity_construct_base(arg0, &D_006BDEC8, 4, &key, 1);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &boss_Drag_vtable;
    EntityHandle_constructOrEmpty(arg0 + 0x58, arg1);
    M2C_FIELD(arg0, s32 *, 0x60) = arg2;
    temp_t7 = EE_ppacw(0, 0);
    temp_t7_2 = EE_ppacw(temp_t7, temp_t7);
    M2C_FIELD(arg0, f32 *, 0x64) = fparg0;
    M2C_FIELD(arg0, s128 *, 0x70) = temp_t7_2;
}
