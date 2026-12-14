#include "common.h"

extern "C" {
void func_0027651C(void *arg0, s32 arg1) throw();
s32 func_00271764(void) throw();
void func_00371424(s32 *arg0, s32 arg1, s32 arg2) throw();
void func_0020AF68(void *arg0) throw();
}

struct Child {
    virtual void vfunc00() throw();
    virtual void vfunc01() throw();
};

struct Owner {
    u8 pad00[0xE4];
    void *unkE4;
    u8 padE8[0x238];
    Child *child;
};

/* A scope object with an empty destructor: the last call stays a call and returns here. */
struct Scope {
    ~Scope() {}
};

struct S_4B1ECC {
    s32 unk0;
    Owner *owner;
};

extern "C" void func_004B1ECC(S_4B1ECC *self, bool arg1)
{
    Scope scope;

    func_0027651C(self->owner->unkE4, 0);
    func_00371424((s32 *)func_00271764(), (s32)((u8 *)self->owner + 0x10), 1);
    Child *child = self->owner->child;
    if (child != NULL) {
        child->vfunc01();
    }
    if (arg1) {
        func_0020AF68(self->owner);
    }
}
