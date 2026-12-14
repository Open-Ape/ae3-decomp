// func_005E8738: deleting destructor of the class whose vtable is at 0x006B57E0 (the non-deleting copy is
// func_005E8648). (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"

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

struct C_006A2E90 {
    virtual void key();
    virtual ~C_006A2E90() throw() {}
};

struct C_006B57E0 : C_006A2E90 {
    u8 pad004[0x68];
    u8 f6C[8];
    u8 f74[8];
    u8 f7C[8];
    s32 f84;
    s32 f88;
    s32 f8C;
    s32 f90;
    s32 f94;
    s32 f98;
    u8 pad09C[0x808];
    u8 f8A4[4];
    virtual void key();
    virtual ~C_006B57E0() throw();
};

C_006B57E0::~C_006B57E0() throw()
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
    func_0037D6B8(f8A4);
    temp_t7 = f90;
    func_005E88A4(temp_t7, (s32)(f98 - temp_t7) >> 2);
    temp_t7_2 = f84;
    func_005E8884(temp_t7_2, (s32)(f8C - temp_t7_2) >> 2);
    func_0037D2BC(f7C);
    func_0037CFD0(f74);
    func_0037CCFC(f6C);
}
