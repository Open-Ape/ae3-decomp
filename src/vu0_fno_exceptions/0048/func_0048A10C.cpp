/* matching device: -mvu0-use-vf1-vf31 enables the vector addition. -fno-exceptions keeps the
   laser construction free of cleanup code. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

static inline s128 setY(s128 v, f32 y)
{
    Pair xy;
    /* matching device: replace the Y lane while keeping X, Z and W. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (s128)__builtin_mips5900_pcpyld(zw, xy);
}

struct Name { char chars[32]; };
struct Matrix { s128 row[4]; };

struct Node { u8 pad[0x30]; s128 position; };

/* A slot and its serial number; -1 marks an empty reference. */
struct Handle {
    s16 slot, serial;
    enum Unset { UNSET };
    Handle() { slot = -1; serial = -1; }
    Handle(Unset) {}
    Handle(s32 value) { slot = value; serial = value; }
};

extern "C" {
extern s64 D_006A2F28;
extern u8 D_006A5530[];
extern const char *D_00631634;
extern const s128 D_006C2A10;
extern const char D_006C1B00[], D_006C1CF0[], D_006C1D28[], D_006C1D90[], D_006C1E08[], D_006C1E20[], D_006C1E38[],
    D_006C1E60[], D_006C1E68[], D_006C2270[], D_006C2690[], D_006C2A20[], D_006C2A30[];
void func_0035AB88(Name *, const char *);
void func_00103AB0(void *, const Name *, s128, s32);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_0044C3C8(s128, f32);
s32 func_001651E4(Handle *);
void func_00165220(Handle *);
Node *func_001652A8(Handle *);
void func_0020AF68(void *);
}

/* Attack description: velocity, spare vector, power, kind and serial number. */
struct Spec {
    s128 velocity, spare;
    f32 power;
    s128 kind;
    s64 serial;
};

extern "C" void func_0048C3A4(Spec *, s128, s128, s128, f32, s64);

struct Mover {
    void *table;
    u8 pad4[0xEC];
    s128 position;
    u8 pad100[0x24];

    Mover(const char *text, s128 pos)
    {
        Name unused, name;
        func_0035AB88(&name, text);
        func_00103AB0(this, &name, pos, 6);
    }
};

struct Laser : Mover {
    Handle handle;
    u8 pad128[8];
    Spec spec;

    Laser(const char *text, s128 pos) : Mover(text, pos), handle(Handle::UNSET)
    {
        spec.serial = D_006A2F28++;
        s32 none;
        /* matching device: keep the empty value apart from the other -1 constants. */
        asm("" : "=r"(none) : "0"(-1));
        handle.slot = none;
        handle.serial = none;
        s32 again;
        /* matching device: build the second empty handle after the first one is stored; leave t6 unused. */
        asm("" : "=r"(again) : "0"(none), "m"(handle) : "t6");
        handle = Handle(again);
        spec.power = 0.0f;
        spec.velocity = 0;
        spec.spare = 0;
        spec.kind = 0;
        table = D_006A5530;
    }
};

struct Model { u8 pad0[0x11D]; u8 field11D; u8 pad11E[0xB2]; f32 rate; };

struct Wing { u8 pad0[0xE0]; Model *model; u8 padE4[0x90]; u8 field174, active; };

/* Layout inferred from the step dispatch, the laser calls and the part offsets. */
struct Actor {
    u8 pad00[0x60];
    s32 step;
    u8 pad64[8];
    f32 delay;
    u8 pad70[4];
    const char *name;
    u8 blocked;
    u8 pad79[0x67];
    Model *model;
    u8 padE4[0xBC];
    Wing *left, *right;
    Laser *laser;
    Wing *child;
    u8 pad1B0[0x21E0];
    f32 value;
    u8 pad2394[4];
    f32 maximum;
    u8 pad239C[0x84];
    void *owner;

    u8 *at(s32 offset) { return (u8 *)this + offset; }

    s32 activeStep() const
    {
        s32 result = -1;
        if (!blocked && !(delay > 0.0f))
            result = step;
        return result;
    }
};

extern "C" {
f32 func_00105D78(void *, s32, s32, f32);
f32 func_001044B8(Actor *, s32);
f32 func_0036DA14(f32);
void func_00104470(Actor *, s32);
void func_0010EFE0(Model *, const char *);
void func_0010F074(Model *, const char *, const char *);
void func_0010F1B0(Model *, const char *);
s32 func_0010E7F0(Model *, s32);
void *func_0010F894(Model *);
void func_00105710(Matrix *, void *, const char *);
void func_0010CD64(void *, f32);
void func_0010CD14(void *);
void func_0010CD9C(void *);
void func_0010D080(void *, s128);
void func_0010A16C(const char *, s32, f32);
void func_0048BF80(Actor *, s32);
}

static inline void play(Actor *p, const char *name)
{
    func_0010EFE0(p->model, name);
    func_0010EFE0(p->child->model, name);
}

static inline void blend(Actor *p, const char *from, const char *to)
{
    func_0010F074(p->model, from, to);
    func_0010F074(p->child->model, from, to);
}

static inline void loop(Actor *p, const char *name)
{
    func_0010F1B0(p->model, name);
    func_0010F1B0(p->child->model, name);
}

static inline f32 elapsed(Actor *p, s32 layer) { return func_001044B8(p, layer); }

static inline void setRate(Actor *p, f32 rate)
{
    p->model->rate = rate;
    p->child->model->rate = rate;
}

static inline void release(Handle *h)
{
    if (func_001651E4(h))
        func_00165220(h);
    *h = Handle();
}

static inline void destroy(Laser *laser)
{
    release(&laser->handle);
    func_0020AF68(laser);
}

static inline void place(Laser *laser, s128 pos)
{
    laser->position = pos;
    Handle *h = &laser->handle;
    if (func_001651E4(h)) {
        Node *node = func_001652A8(h);
        Vec offset = (Vec)func_0044BD3C(0.0f, 40.0f, -10.0f, 0.0f);
        offset = __builtin_mips5900_vadd(15, (Vec)pos, offset, offset);
        node->position = func_0044C3C8((s128)offset, 1.0f);
    }
}

static inline void aim(Actor *p)
{
    Matrix mark;
    func_00105710(&mark, func_0010F894(p->model), D_006C2690);
    place(p->laser, setY(mark.row[3], 15.0f));
}

static inline void open(Wing *w)
{
    if (w->active != 1) {
        Model *model = w->model;
        model->field11D = 0;
        func_0010EFE0(model, D_006C2270);
        w->field174 = 1;
        w->active = 1;
    }
}

/* The same action with its own flag value. */
static inline void openLast(Wing *w)
{
    if (w->active != 1) {
        Model *model = w->model;
        model->field11D = 0;
        func_0010EFE0(model, D_006C2270);
        s32 on;
        /* matching device: load the flag again instead of reusing the compared value. */
        asm("li %0,1" : "=r"(on));
        w->active = on;
        w->field174 = 1;
    }
}

extern "C" void func_0048A10C(Actor *p)
{
    f32 time = func_00105D78(p->owner, 0, 1, (s32)(p->value / p->maximum * 100.0f));
    f32 limit = 5.5f;
    f32 zero = 0.0f;
    /* matching device: keep this zero apart from the one in the delay test. */
    asm("" : "+f"(zero));
    if (time != zero)
        limit = time;
    f32 speed = 1.0f;
    if (p->value / p->maximum < 0.5f)
        speed = 2.0f;
    f32 rate = func_0036DA14(elapsed(p, 0) * speed) * 0.5f + 0.5f;

    switch (p->activeStep()) {
    case -1:
        break;
    case 0:
        if (p->laser)
            destroy(p->laser);
        p->laser = 0;
        play(p, D_00631634);
        func_00104470(p, 1);
        p->blocked = 1;
        p->name = D_006C1B00;
        func_0010CD64(p->at(0xE40), 0.8f);
        func_0010CD14(p->at(0x1AC0));
        func_0010A16C(D_006C2A20, 1, 0.5f);
        func_0010CD64(p->at(0x2A0), 2.0f);
        break;
    case 1:
        blend(p, D_006C1CF0, D_006C1D28);
        setRate(p, rate);
        func_0010CD14(p->at(0x1D40));
        func_00104470(p, 1);
        break;
    case 2:
        setRate(p, rate);
        if (elapsed(p, 1) >= 0.2f) {
            Laser *laser = new Laser(D_006C2A30, Pack(0.0f, 10.0f, 250.0f, 0.0f));
            Spec spec;
            s64 serial = D_006A2F28++;
            func_0048C3A4(&spec, D_006C2A10, func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), 0, 20.0f, serial);
            laser->spec = spec;
            p->laser = laser;
            func_0010CD14(p->at(0x1C0));
            open(p->left);
            openLast(p->right);
            func_00104470(p, 1);
        }
        break;
    case 3:
        setRate(p, rate);
        aim(p);
        if (func_0010E7F0(p->model, 0))
            func_00104470(p, 1);
        break;
    case 4:
        blend(p, D_006C1E60, D_006C1E38);
        setRate(p, rate);
        aim(p);
        func_0010CD14(p->at(0x1DC0));
        func_00104470(p, 1);
        break;
    case 5:
        setRate(p, rate);
        aim(p);
        if (elapsed(p, 1) > limit)
            func_00104470(p, 1);
        break;
    case 6:
        destroy(p->laser);
        p->laser = 0;
        blend(p, D_006C1E08, D_006C1E68);
        setRate(p, rate);
        func_0010CD14(p->at(0x1E40));
        func_00104470(p, 1);
        break;
    case 7:
        setRate(p, rate);
        if (func_0010E7F0(p->model, 0))
            func_00104470(p, 1);
        break;
    case 8: {
        loop(p, D_006C1E20);
        func_00104470(p, 1);
        u8 *part = p->at(0x7E0);
        func_0010CD64(part, 0.2f);
        func_0010D080(part, Pack(0.0f, 0.0f, 340.0f, 0.0f));
        p->delay = 0.3f;
        break;
    }
    case 9:
        func_0048BF80(p, 3);
        func_0010CD14(p->at(0x2140));
        func_0010CD9C(p->at(0x1DC0));
        func_00104470(p, 1);
        p->blocked = 1;
        p->name = D_006C1E20;
        break;
    case 10:
        play(p, D_006C1D90);
        p->name = 0;
        p->blocked = 1;
        func_00104470(p, 1);
        break;
    case 11:
        func_00104470(p, 0);
        break;
    }
}
