/* matching device: -fforce-addr for instruction scheduling and register allocation. */
// ScreenLauncherEntity_destruct / ScreenLauncherEntity_delete: complete and deleting destructors of a placeholder
// class (vtable ScreenLauncherEntity_vtable; a second vtable pointer at +0x60 owns a polymorphic object at +0x68;
// base vtables Entity_vtable / D_006A32A8 restored at the end); the base-object copy is not in the retail program.
#include "common.h"

extern "C" {
void _ZdlPv(void *);
void EntityHandle_destruct(void *) throw();
void func_00388608(void *) throw();
extern char D_006A8A68[];
extern char D_006B7220[];
extern char Entity_vtable[];
extern char D_006A32A8[];
}

struct Owned {
    virtual ~Owned();
};

struct Holder {
    void *vt;
    s32 f4;
    Owned *obj;
    void Release()
    {
        vt = D_006B7220;
        Owned *o = obj;
        if (o)
            delete obj;
    }
};

struct ScreenLauncherEntity {
    u8 pad4[0x5C];
    Holder h;
    u8 pad6C[0x34];
    u8 fA0[0x50];
    u8 fF0[0xC];
    void *vtFC;
    virtual void key();
    virtual ~ScreenLauncherEntity();
};

ScreenLauncherEntity::~ScreenLauncherEntity()
{
    vtFC = D_006A8A68;
    EntityHandle_destruct(fF0);
    Holder *hp = &h;
    hp->Release();
    func_00388608(fA0);
    h.vt = D_006A32A8;
    *(void **)this = Entity_vtable;
}
