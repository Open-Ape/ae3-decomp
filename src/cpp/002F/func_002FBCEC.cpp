// func_002FBCEC and func_002FBDB0: constructor of the scene class whose vtable is at 0x006B0A98 (base-object and
// complete-object copies); its destructor is func_002FBE74. (placeholder class names; see tools/cpp_dtors.py)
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
struct B_00275BC4;

struct C_006B0A98 : C_006AF408 {
    u8 pad238[4];
    C_006AF968 f23C;
    C_006AF968 f744;
    C_006AF968 fC4C[2];
    u8 pad165C[8];
    void *owner;
    u8 pad1668[0x48];
    void *grid[2][2];
    void *gridHandles[2][2];
    u8 pad16D0[0x10];
    B_00275BC4 *items[2];
    u8 pad16E8[8];
    B_00275BC4 *item;
    u8 pad16F4[0x10C];
    C_006AF3D8 f1800;
    u8 pad18C0[4];
    void *handle;
    C_006B0A98();
    virtual void key();
    virtual ~C_006B0A98() throw();
};

C_006B0A98::C_006B0A98()
{
    handle = 0;
    for (s32 row = 0; row < 2; row++) {
        for (s32 column = 0; column < 2; column++) {
            grid[row][column] = 0;
        }
    }
    items[0] = 0;
    items[1] = 0;
    item = 0;
}
