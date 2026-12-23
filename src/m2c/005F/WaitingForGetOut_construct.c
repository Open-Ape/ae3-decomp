#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

void Octaword_fromText(void *, void *);
void EntityState_construct_base(void *, void *);
extern M2C_UNK WaitingForGetOut_vtable;
extern M2C_UNK D_0071AEA8;

void WaitingForGetOut_construct(void *arg0, s32 arg1) {
    u8 sp[32];
    s128 temp_t5;
    s128 temp_t6;

    Octaword_fromText(sp, &D_0071AEA8);
    EntityState_construct_base(arg0, sp);
    temp_t6 = m2c_ee_ppacw_bits(0x3F800000, 0);
    temp_t5 = m2c_ee_ppacw_bits(0, 0);
    M2C_FIELD(arg0, s8 *, 0x80) = 0;
    M2C_FIELD(arg0, s32 *, 0x44) = arg1;
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, s128 *, 0x50) = m2c_ee_ppacw(temp_t6, temp_t5);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &WaitingForGetOut_vtable;
}
