/* Destructor of a camera or player mode: restores the blend settings of its owner and releases the effect.
 * Class names come from addresses. Names and layouts are inferred. */
#include "common.h"

typedef f32 (*Curve)(f32);

struct Receiver;
struct Group;

struct Camera {
    u8 unk0[0x1C];
    s32 mode;
};

struct Link {
    s32 unk0;
    Receiver *receiver;
};

struct Blend {
    f32 value;
    f32 limit;
    Curve curve;
    s32 unkC;
    f32 target;
    f32 current;
    f32 elapsed;
};

struct Owner {
    s32 unk0;
    Group *group;
    u8 unk8[0x13C];
    Blend blends[3];
    u8 unk198[0x14C];
    Link *link;
    u8 unk2E8[0x124];
    Camera *camera;
    u8 unk410[0x6C];
    u8 active;
    u8 unk47D[0x3BF];
    f32 unk83C;
    u8 unk840[0x80];
    f32 unk8C0;
    u8 unk8C4[0x54];
    f32 unk918;
};

/* matching device: the callees do not throw, so the destructor needs no cleanup code for its base and member. */
extern "C" {
extern s32 PlayerState_vtable[];
extern s32 CatchAction_vtable[];
extern s32 CatchCamera_vtable[];
f32 easeInOut(f32) throw();
void Costume_showWeapon(Group *, u8) throw();
void ModelNode_setMaterial(Receiver *, s32) throw();
void CatchList_endAll(Camera *) throw();
void CatchAction_endGetyou(void *, u8) throw();
void AimList_clear(Camera *) throw();
}

/* matching device: min.s */
static inline f32 minimum(f32 a, f32 b)
{
    f32 r;
    __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* The vtable pointers are plain fields, so that each store names the address of its table. */
struct CameraRequest {
    s32 *vtable;

    ~CameraRequest() throw();
};

struct Listener : CameraRequest {
    ~Listener() { vtable = CatchCamera_vtable; }
};

struct PlayerStateBase {
    s32 *vtable;
    u8 unk4[0x1C];
    Owner *owner;
    u8 unk24[0x12C];
    u8 fading;
    u8 unk151[0x33];

    ~PlayerStateBase() throw();
};

struct Mode : PlayerStateBase {
    ~Mode() { vtable = PlayerState_vtable; }
};

struct CatchAction : Mode {
    Listener listener;

    ~CatchAction();
};

CatchAction::~CatchAction()
{
    vtable = CatchAction_vtable;
    Owner *o = owner;
    CatchList_endAll(o->camera);
    /* matching device: name the first zero before the two clamped stores. */
    f32 zero = 0.0f;
    o->blends[0].value = zero;
    o->blends[1].value = 0.0f;
    f32 half = minimum(0.0f, 0.5f);
    f32 third = minimum(0.0f, 0.3f);
    o->blends[0].curve = easeInOut;
    o->blends[1].curve = easeInOut;
    o->blends[0].current = o->blends[0].target;
    o->blends[0].value = third;
    o->blends[2].curve = easeInOut;
    o->blends[1].current = o->blends[1].target;
    o->blends[2].current = o->blends[2].target;
    o->blends[1].limit = 0.5f;
    o->blends[2].limit = 0.5f;
    o->blends[1].value = half;
    o->blends[2].value = half;
    Group *group = o->group;
    o->blends[0].limit = 0.3f;
    o->blends[0].elapsed = 0.0f;
    o->blends[1].elapsed = 0.0f;
    o->blends[2].elapsed = 0.0f;
    Costume_showWeapon(group, 1);
    Receiver *receiver = o->link->receiver;
    o->unk918 = 0.0f;
    o->unk83C = 0.0f;
    o->unk8C0 = 1.0f;
    ModelNode_setMaterial(receiver, -1);
    Camera *camera = o->camera;
    AimList_clear(camera);
    camera->mode = 0;
    o->active = 0;
    if (fading)
        CatchAction_endGetyou(this, 1);
}
