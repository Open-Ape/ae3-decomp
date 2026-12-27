// ApeFistGameMain_construct_base and ApeFistGameMain_construct: constructor of the scene class whose vtable is at 0x006B0998 (base-object and
// complete-object copies).
#include "common.h"

struct TaskListBase { virtual void key(); virtual ~TaskListBase() throw(); };
struct TaskList : TaskListBase {
    TaskList() throw();
    virtual void key();
    virtual ~TaskList() throw();
    u8 pad004[0x234];
};
struct GameLayoutSetBase { virtual ~GameLayoutSetBase() throw(); };
struct LayoutSet : GameLayoutSetBase {
    LayoutSet() throw();
    virtual ~LayoutSet() throw();
    u8 pad004[0x504];
};
struct TextMenu {
    TextMenu() throw();
    virtual ~TextMenu() throw();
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

struct ApeFistGameMain : TaskList {
    u8 pad238[4];
    LayoutSet f23C;
    LayoutSet f744;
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
    TextMenu fD70;
    u8 padE30[4];
    void *fE34;
    ApeFistGameMain();
    virtual void key();
    virtual ~ApeFistGameMain() throw();
};

ApeFistGameMain::ApeFistGameMain()
{
    fD40 = -1;
    fE34 = 0;
    fD44 = 0;
    for (s32 i = 0; i < 2; i++) {
        fCA8[i] = 0;
        fCB0[i] = 0;
    }
}
