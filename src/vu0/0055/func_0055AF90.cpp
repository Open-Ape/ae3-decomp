/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
// func_0055AF90: the grab attack of the owner's model. While the first state runs it looks for the player around the
// joint; once caught it holds the player, plays the drain sounds and effects, then lets go and strikes.
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 is the joint's origin. */
register Vec unit asm("vf0");

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by func_002478EC on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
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
extern "C" void func_00165578(Handle *, const Name *, Vec) throw();
struct Handle {
    u16 id, generation;
    Handle(const Name &name, Vec position) { func_00165578(this, &name, position); }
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
extern "C" void func_0044BE94(struct HitList *) throw();
struct HitList {
    Hit *data;
    s32 count;
    u8 active;
    ~HitList() { func_0044BE94(this); }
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

extern bool D_006354E0;
extern bool D_006354E7;
extern "C" {
extern f32 D_00635488;
extern s64 D_006A2F28;
extern const State D_00704C10, D_00704D50;
extern const s128 D_00704D20, D_00704D80, D_00704D90;
extern const Name D_00704D30, D_00704D60, D_00704DA0;
extern const char D_00704DC0[];
Matrix func_00277E6C(Model *, const Name &) throw();
HitList func_0028552C(Vec, f32, Actor *, s32) throw();
Target *func_00221644() throw();
s32 func_00276B68(Model *, const Name *, s32, s32, f32) throw();
void func_002767F4(Model *) throw();
f32 func_002773D4(Model *, s32, s32) throw();
s32 func_0036252C(const Name *, s128, s32, s32, s32, s32, s32, f32) throw();
void func_00247D3C(DbgDraw *, Vec, s128, s32, f32) throw();
void func_00441F40(Matrix *) throw();
s128 func_00359D08() throw();
Name func_0035AB88(const char *) throw();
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
    Matrix m = func_00277E6C(model, joint);
    return m * unit;
}

static inline bool debugShown()
{
    return D_006354E7 && !D_006354E0;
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
    func_0036252C(&copy, position, 64, 64, 0, 0, 0, 1.0f);
}

extern "C" void func_0055AF90(Action *self)
{
    Owner *owner = self->owner;
    Model *model = owner->model;
    Actor *actor = owner->actor;
    if (self->isIn(D_00704C10)) {
        if (self->begin < self->elapsed && self->elapsed < self->caught) {
            Vec center = jointCenter(model, self->settings->joint);
            HitList hits = func_0028552C(center, self->settings->radius, actor, 4);
            bool any = false;
            for (s32 i = 0; i < hits.count && !any; i++) {
                Target *target = hits.data[i].target;
                if (target == func_00221644()) {
                    Target *hit = hits.data[i].target;
                    s32 part = hits.data[i].part;
                    Message msg(model->direction, 0, 0.0f, 0, D_006A2F28++);
                    any |= hit->OnHit(actor, part, &msg) != 0;
                }
            }
            if (any) {
                func_00221644()->FindPart(D_00704D20)->Hold(1, 1, 0);
                self->elapsed = self->caught;
                self->origin = model->position;
                if (func_00276B68(model, &self->settings->motion, 1, 0, self->caught))
                    func_002767F4(model);
                func_002773D4(model, 0, 0);
                playSound(D_00704D30, self->origin);
                self->setState(D_00704D50);
            }
            if (debugShown())
                func_00247D3C(&GetD_0072C6E0(), center, pack(1.0f, 0.0f, 0.0f, 0.5f), 0, self->settings->radius);
        }
    } else if (self->isIn(D_00704D50)) {
        Vec heard = jointCenter(model, self->settings->joint);
        /* matching device: a second copy of the point stays live for the first sound. */
        s128 center = bits(heard);
        f32 step = D_00635488;
        if (self->elapsed < self->release - 0.3f) {
            if (remainder(self->elapsed - self->caught, step * 12.0f) < step) {
                playSound(D_00704D60, bits(heard));
                if (remainder(self->elapsed - self->caught, step * 24.0f) < step) {
                    Matrix chest;
                    func_00441F40(&chest);
                    if ((u8)func_00221644()->FindJoint(D_00704D80, &chest)) {
                        Vec middle = scale(add(asVec(center), chest * unit), 0.5f);
                        Vec spot = add(middle, scale(asVec(func_00359D08()), 3.0f));
                        Handle effect(func_0035AB88(D_00704DC0), spot);
                    }
                }
            }
        } else if (!(self->elapsed < self->release)) {
            if (self->elapsed < self->release + step) {
                func_00221644()->FindPart(D_00704D20)->Hold(0, 0, 0);
            } else if (!(self->elapsed < self->release + (step + step)) && self->elapsed < self->release + step * 3.0f) {
                Message msg(model->direction, center, self->settings->strength, D_00704D90, D_006A2F28++);
                func_00221644()->OnHit(owner->actor, 0, &msg);
                playSound(D_00704DA0, self->origin);
            }
        }
    }
    if (self->listener)
        self->listener->Update();
}
