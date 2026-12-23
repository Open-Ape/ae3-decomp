#include "common.h"
#include "m2c_macros.h"
s32 func_0037C3B0();
s32 func_0037CCFC();
s32 func_0037CFD0();
s32 func_0037D2BC();
void func_0037D354();
void func_0037D6B8();
void func_0038329C();
void func_00384578();
s32 func_005E8830();
void func_005E8884();
void func_005E88A4();
void *memmove(void *, const void *, unsigned);
extern s32 Entity_vtable;
extern s32 TrapSingleEntity_vtable;

void TrapSingleEntity_destruct(void *arg0)
{
    s32 temp_s0;
    s32 temp_s2;
    s32 temp_t7;
    s32 temp_t7_2;

    M2C_FIELD(arg0, s32 **, 0) = &TrapSingleEntity_vtable;
    func_0037C3B0();
    func_005E8830(M2C_FIELD(arg0, s32 *, 0x84), M2C_FIELD(arg0, s32 *, 0x88), 0);
    temp_s2 = M2C_FIELD(arg0, s32 *, 0x90);
    temp_s0 = M2C_FIELD(arg0, s32 *, 0x94);
    memmove((void *)temp_s2, (void *)temp_s0, 0);
    M2C_FIELD(arg0, s32 *, 0x94) = (s32)(M2C_FIELD(arg0, s32 *, 0x94) - (((s32)(temp_s0 - temp_s2) >> 2) * 4));
    func_0037D354();
    func_0038329C();
    func_00384578();
    func_0037D6B8(arg0 + 0x8A4);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x90);
    func_005E88A4(temp_t7, (s32)(M2C_FIELD(arg0, s32 *, 0x98) - temp_t7) >> 2);
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 0x84);
    func_005E8884(temp_t7_2, (s32)(M2C_FIELD(arg0, s32 *, 0x8C) - temp_t7_2) >> 2);
    func_0037D2BC(arg0 + 0x7C);
    func_0037CFD0(arg0 + 0x74);
    func_0037CCFC(arg0 + 0x6C);
    M2C_FIELD(arg0, s32 **, 0) = &Entity_vtable;
}
