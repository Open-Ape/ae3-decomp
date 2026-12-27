// CatchAction_construct_base and CatchAction_construct: constructor (base-object and complete-object copies) of the "Getyou" state object
// (vtable CatchAction_vtable).
#include "common.h"

struct GetyouOwner {
    u8 pad000[0x840];
    s32 f840;
};

struct CatchAction;
typedef s32 (CatchAction::*Handler)();

extern "C" {
extern char CatchAction_vtable[];
extern char CatchCamera_vtable[];
extern const u128 D_00712B30; // "Getyou"
extern const Handler D_00712B40;
extern void CatchScene_construct(char *p);
extern void CameraRequest_construct_base(void *, s32);
extern void CatchAction_updateRank(CatchAction *, s32);
}

struct Timer {
    void *vtbl;
    u8 pad04[8];
    CatchAction *owner;
};

struct CatchAction {
    void *vtbl;
    u8 pad004[0xC];
    u128 name;
    GetyouOwner *owner;
    s32 f24;
    bool f28;
    bool f29;
    bool f2A;
    u8 pad2B[5];
    char f30[0x110];
    Handler handler;
    s32 f148;
    s32 f14C;
    bool f150;
    u8 pad151[0x2C];
    bool f17D;
    u8 pad17E[6];
    Timer timer;
    CatchAction(GetyouOwner *o);
};

CatchAction::CatchAction(GetyouOwner *o)
{
    name = D_00712B30;
    owner = o;
    f24 = 0;
    f28 = false;
    f29 = false;
    f2A = false;
    vtbl = CatchAction_vtable;
    CatchScene_construct(f30);
    f14C = 0;
    f150 = false;
    handler = D_00712B40;
    f17D = false;
    CameraRequest_construct_base(&timer, 0x12C);
    timer.vtbl = CatchCamera_vtable;
    timer.owner = this;
    f148 = o->f840;
    CatchAction_updateRank(this, 0);
}
