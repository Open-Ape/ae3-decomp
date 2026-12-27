/* Constructs a mover at a position and splits off its height. */
/* matching device: -mvu0-use-vf1-vf31 enables the EE vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(Vec v)
{
    return getX((Vec)__builtin_mips5900_prot3w((Words)v));
}

static inline Vec setY(Vec v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline Vec setW(s128 v, f32 w)
{
    Words hi;
    /* matching device: put the new W word beside the original Z. */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(w), "r"(v));
    return (Vec)__builtin_mips5900_pcpyld((Pair)__builtin_mips5900_prot3w(hi), (Pair)v);
}

struct Matrix;
extern "C" void Matrix_construct(Matrix *) throw();

struct Matrix {
    Vec x, y, z, pos;
    Matrix() { Matrix_construct(this); }
};

/* The eleven tracked joints, each built by the matrix constructor. */
/* matching device: placement construction gives the retail array loop. */
struct Joints {
    Matrix joint[11];
    Joints() {}
    void *operator new(__SIZE_TYPE__, void *p) { return p; }
};

/* The payload of a hit message. */
struct Hit {
    s128 direction, point;
    f32 amount;
    s128 kind;
    s64 serial;
};

struct HitRecord {
    s32 pending;
    Hit hit;
    s32 handled;
};

struct Place {
    f32 speed, lift;
    u8 pad8[8];
    Vec pos, last, next;
    f32 fall, rise;
    u8 pad48[4];
    f32 height, lastHeight, nextHeight;
};

struct Trail {
    s32 unk0, unk4, unk8, unkC, unk10;
};

/* Eight characters set to a filler, and the length. */
struct Label {
    u16 text[8];
    s32 length;
    void *operator new(__SIZE_TYPE__, void *p) { return p; }
    Label()
    {
        /* matching device: a counted-down loop over a moving pointer. */
        s32 i = 7;
        u16 *p = text;
        do {
            *p++ = 0x7131;
        } while (--i >= 0);
        length = 0;
    }
};

struct Mover;

struct Listener {
    void *vtable;
    u8 pad4[0x10];
    void *owner;
    void *unk18;
    s32 unk1C;
};

/* Field names inferred from the constructor and the frame update. */
/* matching device: bool flags and typed vector fields set the store order. */
struct Mover {
    s32 unk0;
    void *group;
    u8 pad8[8];
    Place place;
    u8 pad70[0xE0 - 0x70];
    u8 aim[0x120];
    Place target;
    u8 pad260[0x2E4 - 0x260];
    void *model;
    Trail trail;
    u8 pad2FC[4];
    Words ground;
    s128 lastGround;
    u8 pad320[0x30];
    HitRecord record;
    u8 pad3C0[0x10];
    u8 sound[0x34];
    void *parts[2];
    Listener *listener;
    s32 unk410;
    s32 unk414;
    s32 unk418;
    u8 *stateA, *stateB;
    s32 unk424;
    s32 unk428, unk42C, unk430;
    s32 unk434;
    bool unk438;
    u8 pad439[3];
    bool unk43C;
    u8 pad43D[0x45C - 0x43D];
    f32 time, rate;
    u8 pad464[0x470 - 0x464];
    s32 flags;
    bool unk474, grounded, pinned, visible;
    bool unk478, unk479, unk47A, unk47B;
    bool unk47C, paused, unk47E, unk47F;
    s32 idleFrames, frames, unk488, unk48C;
    u8 joints[0x2C0] __attribute__((aligned(16)));
    s128 unk750;
    u8 pad760[0x10];
    s128 unk770, unk780, velocity;
    u8 pad7A0[0x10];
    s128 spawn;
    s32 unk7C0, unk7C4, delay;
    f32 duration;
    s32 airborne, unk7D4, unk7D8, unk7DC, unk7E0, unk7E4, unk7E8;
    f32 unk7EC, unk7F0;
    s32 unk7F4;
    f32 unk7F8, unk7FC, unk800;
    u8 pad804[0x820 - 0x804];
    s32 unk820, unk824;
    u8 pad828[8];
    s32 unk830;
    f32 hold, phaseA, phaseB;
    s32 action, unk844, unk848, busy;
    bool unk850, unk851;
    u8 pad852[0x860 - 0x852];
    s128 unk860;
    u8 pad870[0x894 - 0x870];
    s32 unk894, unk898, unk89C;
    Label label;
    u8 pad8B4[4];
    s32 unk8B8;
    f32 timerA, unk8C0, timerB, unk8C8;
    u8 pad8CC[0x910 - 0x8CC];
    bool unk910, unk911;
    u8 pad912[2];
    f32 timerC, pushTime;
    u8 pad91C[4];
    s128 push;
    u8 pad930[0x10];
    s32 effect[6];
};

extern "C" {
extern s64 D_006A2F28;
extern u8 CatchList_vtable[], stickInputs[];
extern s32 D_00697224;
void *_Znwj(u32) throw();
void Mover_construct(void *) throw();
void GroundContact_construct(void *) throw();
void PlayerEffects_construct(void *, Mover *) throw();
void DroppedGadgets_construct(void *) throw();
void AimList_construct_base(void *, s32) throw();
void PlayerBody_clearInput(Mover *) throw();
Vec Vector_withHeight(s128, f32) throw();
f32 simd_getY(s128) throw();
void Heading_set(void *, s128) throw();
void PlayerBody_resetJoints(Mover *) throw();
void PlayerBody_readStageFlags(Mover *) throw();
}

static inline s64 nextSerial()
{
    return D_006A2F28++;
}

static inline Listener *newListener()
{
    Listener *l = (Listener *)_Znwj(sizeof(Listener));
    AimList_construct_base(l, 8);
    l->unk1C = 0;
    l->vtable = CatchList_vtable;
    l->unk18 = (void *)-1;
    return l;
}

extern "C" void PlayerBody_construct_base(Mover *self, s32 kind, s128 pos, s128 aim)
{
    self->unk0 = kind;
    self->group = 0;
    Mover_construct(&self->place);
    self->model = 0;
    self->trail.unk0 = 0;
    self->trail.unk4 = 0;
    self->trail.unk8 = -1;
    self->trail.unkC = 0;
    self->trail.unk10 = 0;
    GroundContact_construct(&self->ground);
    self->record.pending = 0;
    /* matching device: load the zero before the serial number. */
    f32 none = 0.0f;
    s64 serial = nextSerial();
    self->record.hit.direction = 0;
    self->record.hit.point = 0;
    self->record.hit.amount = none;
    self->record.hit.kind = 0;
    self->record.hit.serial = serial;
    self->record.handled = 0;
    PlayerEffects_construct(self->sound, self);
    self->parts[0] = 0;
    self->parts[1] = 0;
    Listener *l = newListener();
    l->owner = self;
    self->unk410 = 0;
    self->listener = l;
    self->unk414 = 0;
    self->unk418 = 1;
    self->stateA = stickInputs;
    self->unk424 = 0;
    self->time = 0.0f;
    self->unk434 = 0;
    self->unk428 = 13;
    self->unk42C = 14;
    self->unk438 = 0;
    self->stateB = stickInputs;
    self->unk43C = 1;
    self->visible = 1;
    self->unk430 = 3;
    self->flags = 0;
    self->unk474 = 0;
    self->grounded = 0;
    self->pinned = 0;
    self->unk478 = 0;
    self->unk479 = 0;
    self->unk47A = 0;
    self->unk47B = 0;
    self->unk47C = 0;
    self->paused = 0;
    self->unk47E = 0;
    self->unk47F = 0;
    self->idleFrames = 0;
    self->frames = 0;
    self->unk48C = 0;
    new (self->joints) Joints;
    self->unk750 = 0;
    self->unk770 = 0;
    self->unk780 = 0;
    self->velocity = 0;
    self->spawn = pos;
    self->unk7C0 = 0;
    self->delay = 0;
    self->airborne = 0;
    self->unk7D4 = 0;
    self->unk7D8 = 0;
    self->unk7DC = 0;
    self->unk7E0 = 0;
    self->unk7E4 = 0;
    self->unk7E8 = 0;
    self->unk7EC = 0.0f;
    self->unk7F0 = 0.0f;
    self->unk7F4 = 0;
    self->unk7F8 = 0.0f;
    self->unk7FC = 0.0f;
    self->unk800 = 0.0f;
    self->unk820 = 0;
    self->unk824 = 0;
    self->unk830 = 0;
    self->hold = 0.0f;
    self->phaseA = 999.0f;
    self->phaseB = 0.0f;
    self->unk844 = 0;
    self->unk848 = -1;
    self->busy = 0;
    self->unk850 = 0;
    self->unk851 = 0;
    self->unk860 = pos;
    self->unk894 = 0;
    self->unk898 = 0;
    self->unk89C = 0;
    new (&self->label) Label;
    self->unk8B8 = 3;
    self->timerA = 0.0f;
    self->unk8C0 = 1.0f;
    self->timerB = 0.0f;
    self->unk8C8 = 0.0f;
    self->unk910 = false;
    self->unk911 = false;
    self->timerC = 0.0f;
    self->pushTime = 0.0f;
    self->push = 0;
    self->effect[0] = 0;
    self->effect[1] = 0;
    self->effect[2] = 0;
    self->effect[3] = 0;
    self->effect[4] = 0;
    self->effect[5] = 0;
    PlayerBody_clearInput(self);
    /* matching device: read the position through a vector copy. */
    Vec at = (Vec)pos;
    self->action = 14;
    Vec start = setY(at, 0.0f);
    self->place.pos = start;
    self->place.next = start;
    self->place.last = start;
    self->place.lift = 0.0f;
    self->place.speed = 0.0f;
    f32 startHeight = getY(at);
    self->place.height = startHeight;
    self->place.nextHeight = startHeight;
    self->place.lastHeight = startHeight;
    self->place.rise = 0.0f;
    self->place.fall = 0.0f;
    Heading_set(self->aim, aim);
    Vec rest = Vector_withHeight(0, 0.0f);
    self->target.pos = rest;
    self->target.next = rest;
    self->target.last = rest;
    self->target.lift = 0.0f;
    self->target.speed = 0.0f;
    f32 restHeight = simd_getY(0);
    self->target.rise = 0.0f;
    self->target.height = restHeight;
    self->target.nextHeight = restHeight;
    self->target.lastHeight = restHeight;
    self->target.fall = 0.0f;
    Vec g = setW((s128)at, 1.0f);
    self->ground = (Words)g;
    self->unk7F8 = 0.0f;
    self->lastGround = (s128)g;
    self->unk800 = 0.0f;
    self->unk7FC = 0.0f;
    self->unk7F0 = 0.0f;
    self->unk7EC = 0.0f;
    PlayerBody_resetJoints(self);
    PlayerBody_readStageFlags(self);
    D_00697224 = 0;
}
