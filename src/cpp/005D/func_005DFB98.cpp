// func_005DFB98: deleting destructor of the class whose vtable is at 0x006B5240 (the non-deleting copy is
// func_005DFB00). (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"
#include "placeholder.h"

extern "C" {
void func_005DFCE0(s32, s32, s32) throw();
void func_00525358(s32, s32, s32) throw();
void func_005DF1FC(void *) throw();
void func_0037D6B8(void *) throw();
void func_0052549C(s32, s32) throw();
void func_005DFD50(s32, s32) throw();
}

struct C_006A2E90 {
    virtual void key();
    virtual ~C_006A2E90() throw() {}
};

struct C_006B5240 : C_006A2E90 {
    virtual void key();
    virtual ~C_006B5240() throw();
};

C_006B5240::~C_006B5240() throw()
{
    s32 temp_t7;
    s32 temp_t7_2;

    func_005DFCE0(FIELD(this, s32, 0xCC), FIELD(this, s32, 0xD0), 0);
    func_00525358(FIELD(this, s32, 0xD8), FIELD(this, s32, 0xDC), 0);
    func_005DF1FC((u8 *)this + 0xF4);
    func_0037D6B8((u8 *)this + 0xEC);
    temp_t7 = FIELD(this, s32, 0xD8);
    func_0052549C(temp_t7, (s32)(FIELD(this, s32, 0xE0) - temp_t7) >> 2);
    temp_t7_2 = FIELD(this, s32, 0xCC);
    func_005DFD50(temp_t7_2, (s32)(FIELD(this, s32, 0xD4) - temp_t7_2) >> 2);
}
