// func_005E40D8: deleting destructor of the class whose vtable is at 0x006B5580 (the non-deleting copy is
// func_005E4040). (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"
#include "placeholder.h"

extern "C" {
void func_005DFCE0(s32, s32, s32) throw();
void func_00525358(s32, s32, s32) throw();
void func_0037D6B8(void *) throw();
void func_005E3884(void *) throw();
void func_0052549C(s32, s32) throw();
void func_005DFD50(s32, s32) throw();
}

struct C_006A2E90 {
    virtual void key();
    virtual ~C_006A2E90() throw() {}
};

struct C_006B5580 : C_006A2E90 {
    virtual void key();
    virtual ~C_006B5580() throw();
};

C_006B5580::~C_006B5580() throw()
{
    s32 temp_t7;
    s32 temp_t7_2;

    func_005DFCE0(FIELD(this, s32, 0x16C), FIELD(this, s32, 0x170), 0);
    func_00525358(FIELD(this, s32, 0x178), FIELD(this, s32, 0x17C), 0);
    func_0037D6B8((u8 *)this + 0x1A8);
    func_005E3884((u8 *)this + 0x190);
    temp_t7 = FIELD(this, s32, 0x178);
    func_0052549C(temp_t7, (s32)(FIELD(this, s32, 0x180) - temp_t7) >> 2);
    temp_t7_2 = FIELD(this, s32, 0x16C);
    func_005DFD50(temp_t7_2, (s32)(FIELD(this, s32, 0x174) - temp_t7_2) >> 2);
}
