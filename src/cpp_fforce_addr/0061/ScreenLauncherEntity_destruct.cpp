/* matching device: -fforce-addr for instruction scheduling and register allocation. */
// ScreenLauncherEntity_destruct / ScreenLauncherEntity_delete: complete and deleting destructors of a placeholder
// class (vtable ScreenLauncherEntity_vtable; a second vtable pointer at +0x60 owns a polymorphic object at +0x68;
// base vtables Entity_vtable / ModelEvent_vtable restored at the end); the base-object copy is not in the retail program.
#include "common.h"

extern "C" {
void _ZdlPv(void *);
void EntityHandle_destruct(void *) throw();
void StationCommentSlot_destruct(void *) throw();
extern char Trigger_vtable[];
extern char ScreenLauncherEvent_vtable[];
extern char Entity_vtable[];
extern char ModelEvent_vtable[];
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
        vt = ScreenLauncherEvent_vtable;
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
    vtFC = Trigger_vtable;
    EntityHandle_destruct(fF0);
    Holder *hp = &h;
    hp->Release();
    StationCommentSlot_destruct(fA0);
    h.vt = ModelEvent_vtable;
    *(void **)this = Entity_vtable;
}
