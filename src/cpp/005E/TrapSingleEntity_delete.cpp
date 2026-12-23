// TrapSingleEntity_delete: deleting destructor of the class whose vtable is at 0x006B57E0 (the non-deleting copy is
// TrapSingleEntity_destruct). (placeholder class names; see tools/cpp_dtors.py)
#include "game/entity/TrapSingleEntity.h"

extern "C" {
void func_0037C3B0() throw();
void func_005E8830(s32, s32, s32) throw();
void func_0037D354() throw();
void func_0038329C() throw();
void func_00384578() throw();
void func_0037D6B8(void *) throw();
void func_005E88A4(s32, s32) throw();
void func_005E8884(s32, s32) throw();
void func_0037D2BC(void *) throw();
void func_0037CFD0(void *) throw();
void func_0037CCFC(void *) throw();
void *memmove(void *, const void *, unsigned int) throw();
}

TrapSingleEntity::~TrapSingleEntity() throw()
{
    s32 temp_s0;
    s32 temp_s2;
    s32 temp_t7;
    s32 temp_t7_2;

    func_0037C3B0();
    func_005E8830(f84, f88, 0);
    temp_s2 = f90;
    temp_s0 = f94;
    memmove((void *)temp_s2, (void *)temp_s0, 0);
    f94 = (s32)(f94 - (((s32)(temp_s0 - temp_s2) >> 2) * 4));
    func_0037D354();
    func_0038329C();
    func_00384578();
    func_0037D6B8(messages);
    temp_t7 = f90;
    func_005E88A4(temp_t7, (s32)(f98 - temp_t7) >> 2);
    temp_t7_2 = f84;
    func_005E8884(temp_t7_2, (s32)(f8C - temp_t7_2) >> 2);
    func_0037D2BC(spring);
    func_0037CFD0(lightHolder);
    func_0037CCFC(fogParamHolder);
}
