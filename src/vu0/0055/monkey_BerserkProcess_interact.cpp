/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
// monkey_BerserkProcess_interact: the grab attack of the owner's model. While the first state runs it looks for the player around the
// joint; once caught it holds the player, plays the drain sounds and effects, then lets go and strikes.
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 is the joint's origin. */
register Vec unit asm("vf0");

struct DbgDraw;
extern "C" void DbgDraw_construct(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by DbgDraw_construct on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { DbgDraw_construct(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

struct Name {
    s128 lo, hi;
};
/* An effect handle; the constructor starts the named effect at a point. */
struct Handle;
extern "C" void effects_playAt(Handle *, const Name *, Vec) throw();
struct Handle {
    u16 id, generation;
    Handle(const Name &name, Vec position) { effects_playAt(this, &name, position); }
};

struct Matrix {
    s128 r[4];
};

struct Actor;
struct Part {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual s32 Hold(s32, s32, s32) throw();
};
struct Message {
    s128 direction, position;
    f32 strength;
    s128 key;
    s64 serial;
    Message(s128 direction, s128 position, f32 strength, s128 key, s64 serial)
        : direction(direction), position(position), strength(strength), key(key), serial(serial) {}
};
struct Target {
    virtual void v0();
    virtual void v1();
    virtual Part *FindPart(s128) throw();
    virtual s32 FindJoint(s128, Matrix *) throw();
    virtual void v4();
    virtual void v5();
    virtual s32 OnHit(Actor *, s32, Message *) throw();
};

struct Hit {
    Target *target;
    s32 part;
};
extern "C" void EntityHitList_destruct(struct HitList *) throw();
struct HitList {
    Hit *data;
    s32 count;
    u8 active;
    ~HitList() { EntityHitList_destruct(this); }
};

struct Model {
    u8 pad[0x40];
    s128 position, direction;
};
struct Owner {
    u8 pad[4];
    Actor *actor;
    u8 pad8[0xC];
    Model *model;
};
struct Listener {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Update() throw();
};
struct Settings {
    u8 pad[0x20];
    Name motion;
    u8 pad40[0x20];
    Name joint;
    u8 pad80[8];
    f32 strength, radius;
};

/* A pointer to member function: the code address, then the adjustment. */
struct State {
    s32 code, adjust;
    State() {}
    State(const State &o) : code(o.code), adjust(o.adjust) {}
};

struct Action {
    void *vt;
    Owner *owner;
    State state;
    Listener *listener;
    u8 pad14[4];
    Settings *settings;
    f32 begin, caught, release;
    u8 pad28[0x18];
    f32 elapsed;
    u8 pad44[0x1C];
    s128 origin;

    /* Two member pointers are equal when the code is equal and the adjustments are, unless both are null. */
    bool isIn(const State &o) const
    {
        return state.code == o.code && (state.adjust == o.adjust || !state.code);
    }
    void setState(const State &o)
    {
        State copy, next;
        next = o;
        state.code = next.code;
        copy.code = next.code;
        state.adjust = next.adjust;
        copy.adjust = next.adjust;
    }
};

extern bool preference_hideAll;
extern bool preference_monkey_debug;
extern "C" {
extern f32 game_pictureTime;
extern s64 D_006A2F28;
extern const State D_00704C10, monkey_BerserkProcess_Step_Hold;
extern const s128 D_00704D20, D_00704D80, D_00704D90;
extern const Name D_00704D30, D_00704D60, D_00704DA0;
extern const char D_00704DC0[];
Matrix Puppet_markMatrixByName(Model *, const Name &) throw();
HitList FoundObjects_constructInSphere(Vec, f32, Actor *, s32) throw();
Target *getPlayer() throw();
s32 Puppet_setMotion(Model *, const Name *, s32, s32, f32) throw();
void Puppet_applyMotions(Model *) throw();
f32 Puppet_getMotionLength(Model *, s32, s32) throw();
s32 sound_playAt(const Name *, s128, s32, s32, s32, s32, s32, f32) throw();
void DbgDraw_addSphere(DbgDraw *, Vec, s128, s32, f32) throw();
void Matrix_construct(Matrix *) throw();
s128 randomDirectionInSpace() throw();
Name Octaword_fromText(const char *) throw();
}

static inline s128 bits(Vec v) { return (s128)v; }
static inline Vec asVec(s128 q) { return (Vec)q; }

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec scale(Vec a, f32 f)
{
    return __builtin_mips5900_vmulf(15, a, f, a);
}

static inline Vec operator*(const Matrix &m, Vec v)
{
    Vec t = __builtin_mips5900_vmulbc(15, asVec(m.r[0]), v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, asVec(m.r[1]), v, 2, v);
    t = __builtin_mips5900_vmaddbc(15, t, asVec(m.r[2]), v, 4, v);
    return __builtin_mips5900_vmaddbc(15, t, asVec(m.r[3]), v, 8, v);
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Vec jointCenter(Model *model, const Name &joint)
{
    Matrix m = Puppet_markMatrixByName(model, joint);
    return m * unit;
}

static inline bool debugShown()
{
    return preference_monkey_debug && !preference_hideAll;
}

static inline f32 remainder(f32 value, f32 period)
{
    f32 q = value / period;
    /* matching device: truncate with the FPU-only conversion pair. */
    asm("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(q));
    return value - q * period;
}

static inline void playSound(const Name &name, s128 position)
{
    Name copy = name;
    sound_playAt(&copy, position, 64, 64, 0, 0, 0, 1.0f);
}

extern "C" void monkey_BerserkProcess_interact(Action *self)
{
    Owner *owner = self->owner;
    Model *model = owner->model;
    Actor *actor = owner->actor;
    if (self->isIn(D_00704C10)) {
        if (self->begin < self->elapsed && self->elapsed < self->caught) {
            Vec center = jointCenter(model, self->settings->joint);
            HitList hits = FoundObjects_constructInSphere(center, self->settings->radius, actor, 4);
            bool any = false;
            for (s32 i = 0; i < hits.count && !any; i++) {
                Target *target = hits.data[i].target;
                if (target == getPlayer()) {
                    Target *hit = hits.data[i].target;
                    s32 part = hits.data[i].part;
                    Message msg(model->direction, 0, 0.0f, 0, D_006A2F28++);
                    any |= hit->OnHit(actor, part, &msg) != 0;
                }
            }
            if (any) {
                getPlayer()->FindPart(D_00704D20)->Hold(1, 1, 0);
                self->elapsed = self->caught;
                self->origin = model->position;
                if (Puppet_setMotion(model, &self->settings->motion, 1, 0, self->caught))
                    Puppet_applyMotions(model);
                Puppet_getMotionLength(model, 0, 0);
                playSound(D_00704D30, self->origin);
                self->setState(monkey_BerserkProcess_Step_Hold);
            }
            if (debugShown())
                DbgDraw_addSphere(&GetD_0072C6E0(), center, pack(1.0f, 0.0f, 0.0f, 0.5f), 0, self->settings->radius);
        }
    } else if (self->isIn(monkey_BerserkProcess_Step_Hold)) {
        Vec heard = jointCenter(model, self->settings->joint);
        /* matching device: a second copy of the point stays live for the first sound. */
        s128 center = bits(heard);
        f32 step = game_pictureTime;
        if (self->elapsed < self->release - 0.3f) {
            if (remainder(self->elapsed - self->caught, step * 12.0f) < step) {
                playSound(D_00704D60, bits(heard));
                if (remainder(self->elapsed - self->caught, step * 24.0f) < step) {
                    Matrix chest;
                    Matrix_construct(&chest);
                    if ((u8)getPlayer()->FindJoint(D_00704D80, &chest)) {
                        Vec middle = scale(add(asVec(center), chest * unit), 0.5f);
                        Vec spot = add(middle, scale(asVec(randomDirectionInSpace()), 3.0f));
                        Handle effect(Octaword_fromText(D_00704DC0), spot);
                    }
                }
            }
        } else if (!(self->elapsed < self->release)) {
            if (self->elapsed < self->release + step) {
                getPlayer()->FindPart(D_00704D20)->Hold(0, 0, 0);
            } else if (!(self->elapsed < self->release + (step + step)) && self->elapsed < self->release + step * 3.0f) {
                Message msg(model->direction, center, self->settings->strength, D_00704D90, D_006A2F28++);
                getPlayer()->OnHit(owner->actor, 0, &msg);
                playSound(D_00704DA0, self->origin);
            }
        }
    }
    if (self->listener)
        self->listener->Update();
}
