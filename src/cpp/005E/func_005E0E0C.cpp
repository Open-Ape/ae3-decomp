// func_005E0E0C: deleting destructor of the class whose vtable is at 0x006B5290 (the non-deleting copy is
// func_005E0D64). (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"
#include "placeholder.h"

extern "C" {
void func_00378B88(void *) throw();
void func_005DFCE0(s32, s32, s32) throw();
void func_0037D6B8(void *) throw();
void func_005DFD50(s32, s32) throw();
}

struct Item {
    ~Item() throw() { func_00378B88(this); }
};

struct C_006A2E90 {
    virtual void key();
    virtual ~C_006A2E90() throw() {}
};

struct C_006B5290 : C_006A2E90 {
    virtual void key();
    virtual ~C_006B5290() throw();
};

C_006B5290::~C_006B5290() throw()
{
    s32 temp_t7;

    delete FIELD(this, Item *, 0x188);
    delete FIELD(this, Item *, 0x190);
    func_005DFCE0(FIELD(this, s32, 0x160), FIELD(this, s32, 0x164), 0);
    func_0037D6B8((u8 *)this + 0x194);
    temp_t7 = FIELD(this, s32, 0x160);
    func_005DFD50(temp_t7, (s32)(FIELD(this, s32, 0x168) - temp_t7) >> 2);
}
