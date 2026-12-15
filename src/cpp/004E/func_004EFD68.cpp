#pragma interface
#include "common.h"

extern "C" void func_00255838() throw();
extern "C" void func_00255498(void *) throw();
extern "C" s32 func_0022C970(void *) throw();
extern "C" s32 func_0022CA1C(void *) throw();
extern "C" void func_004F0738(void *) throw();
extern "C" void func_0015A6C4(void *) throw();
extern "C" void *D_00649670;

struct Part_004EFD68 {
    s32 raw[4];
    ~Part_004EFD68() throw() { func_004F0738(this); }
};

struct Member_004EFD68 {
    s32 raw[4];
    ~Member_004EFD68() throw() { func_0015A6C4(this); }
};

struct C_006A5AE0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~C_006A5AE0() {}
};

struct C_006AE5C8 : C_006A5AE0 {
    virtual ~C_006AE5C8();
    unsigned char reserved_4[0xC];
    unsigned char m10[0x20];
    bool active;
    unsigned char pad31[7];
    Part_004EFD68 *part;
    unsigned char pad3C[0x14];
    Member_004EFD68 m50;
};

C_006AE5C8::~C_006AE5C8() {
    if (active) {
        func_00255838();
        if (part != 0) {
            delete part;
        } else {
            func_00255498(D_00649670);
        }
    } else if (func_0022C970(m10) != 0 || func_0022CA1C(m10) != 0) {
        func_00255838();
    }
}
