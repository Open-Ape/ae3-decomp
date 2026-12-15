#include "common.h"

struct Lock_0028A9B8 {
    s32 unk0;
};

extern "C" void func_0036D844(Lock_0028A9B8 *, void *) throw();
extern "C" void func_0036D7FC(Lock_0028A9B8 *) throw();

struct Scope_0028A9B8 {
    Scope_0028A9B8() {}
    Scope_0028A9B8(const Scope_0028A9B8 &) {}
    ~Scope_0028A9B8() {}
};

static inline void Sync(Lock_0028A9B8 *l, const Scope_0028A9B8 & = Scope_0028A9B8())
{
    func_0036D7FC(l);
}

struct Owner_0028A9B8;

struct C_006AF940 {
    C_006AF940(Owner_0028A9B8 *o, Lock_0028A9B8 *l) : owner(o), lock(l), unkC(0), unk10(0), unk14(0) {}
    virtual void f0();
    Owner_0028A9B8 *owner;
    Lock_0028A9B8 *lock;
    s32 unkC;
    s32 unk10;
    s32 unk14;
};

struct Owner_0028A9B8 {
    u8 pad[0x20];
    Lock_0028A9B8 lock;
    C_006AF940 *child;
};

extern "C" void func_0028A9B8(Owner_0028A9B8 **p)
{
    Owner_0028A9B8 *o = *p;
    Lock_0028A9B8 *l = &o->lock;
    o->child = new C_006AF940(o, l);
    func_0036D844(l, o->child);
    Sync(l);
}
