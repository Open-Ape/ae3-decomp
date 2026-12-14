// func_002F25C0 and func_002F2674: constructor of the scene class whose vtable is at 0x006B0998 (base-object and
// complete-object copies). (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"

struct B_0025B844 { virtual void key(); virtual ~B_0025B844() throw(); };
struct C_006AF408 : B_0025B844 {
    C_006AF408() throw();
    virtual void key();
    virtual ~C_006AF408() throw();
    u8 pad004[0x234];
};
struct B_0028EA44 { virtual ~B_0028EA44() throw(); };
struct C_006AF968 : B_0028EA44 {
    C_006AF968() throw();
    virtual ~C_006AF968() throw();
    u8 pad004[0x504];
};
struct C_006AF3D8 {
    C_006AF3D8() throw();
    virtual ~C_006AF3D8() throw();
    u8 pad004[0xBC];
};
struct Matrix {
    f32 m[16];
    Matrix() throw();
};
struct Handle {
    void *p;
    Handle() : p(0) {}
};

struct C_006B0998 : C_006AF408 {
    u8 pad238[4];
    C_006AF968 f23C;
    C_006AF968 f744;
    u8 padC4C[0x5C];
    void *fCA8[2];
    void *fCB0[2];
    Handle fCB8[2];
    u8 padCC0[0x10];
    Matrix fCD0;
    u8 padD10[0x30];
    s32 fD40;
    s32 fD44;
    u8 padD48[0x28];
    C_006AF3D8 fD70;
    u8 padE30[4];
    void *fE34;
    C_006B0998();
    virtual void key();
    virtual ~C_006B0998() throw();
};

C_006B0998::C_006B0998()
{
    fD40 = -1;
    fE34 = 0;
    fD44 = 0;
    for (s32 i = 0; i < 2; i++) {
        fCA8[i] = 0;
        fCB0[i] = 0;
    }
}
