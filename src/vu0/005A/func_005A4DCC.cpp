#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

/* Layout inferred from the name constructor and the node flag stores. */
struct Params { f32 start, end, rate; };
struct Name { s128 key[2]; Params params; };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef f32 Vec __attribute__((vector_size(16)));

static inline Vec SetY(Vec v, f32 y)
{
    s128 lo;
    /* matching device: insert Y before restoring the high pair. */
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), lo);
}

/* matching device: retain the EE minimum for constant endpoints. */
static inline f32 Minimum(f32 a, f32 b)
{
    f32 result;
    __asm__("min.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

typedef s32 Words __attribute__((vector_size(16)));
struct Key { Words text[2]; };
typedef f32 (*Curve)(f32);

/* Track layouts inferred from the interpolation and reset stores. */
struct VectorTrack { f32 time, duration; Curve curve; s32 pad; Vec value, start, end; };
struct ScalarTrack { f32 time, duration; Curve curve; f32 value, start, end; };
/* Its own type: the store does not alias the node flag. */
enum TurnMode { TURN_FIXED, TURN_ACTIVE };
struct AngleTrack { f32 time, duration; Curve curve; TurnMode mode; f32 value, start, end; };
struct Matrix { Vec row[4]; };
struct Body {
    u8 pad0[4];
    void *model;
    u8 pad8[0x18];
    Vec position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x50];
    ScalarTrack scale;
    u8 padC8[0x7C];
    AngleTrack turn;
    u8 pad160[0x40];
    VectorTrack offset;
    ScalarTrack rise;
    u8 pad1F8[8];
    VectorTrack velocity;
    ScalarTrack speed;
    u8 pad258[0x90];
    u8 effect[0xE8];
    u8 sound[0xA7];
    bool hidden;
    u8 pad478[0xD8];
    Matrix joint;
};
struct Self {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0x40];
    bool started;
    u8 pad65[7];
#ifdef VERSION_SCPS_15096
    s32 effectFrame, frame;
    bool announced;
#else
    bool announced;
    f32 elapsed;
    s32 effectDelay, sparkDelay, step;
#endif
};
struct Status { u8 pad[0x151]; bool active; };
struct Link { u8 pad[8]; Status *status; };

/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

struct Item;
struct Slots {
    void *pad[2];
    Item *(*lookup)(Item *, s128);
    void *padC;
    void (*set)(Item *, f32);
};
struct Item { Slots *vt; };

extern "C" {
void func_0031AE0C(Params *, f32, f32, f32);
s32 func_00350F54(s32, s32, void *);
void *func_00344DA0(void *);
Node *func_0031AF8C(void *, Name *, s32, f32);
s32 func_0036A578(void *);
s32 func_00362178(const Key &);
/* matching device: the result is stored as a vector, the argument is a zero quadword. */
Vec func_0047DACC(u128, f32);
/* matching device: the argument is a zero quadword. */
f32 func_0044C3A8(u128);
s32 func_00344E14(void *);
const char *func_0034367C(void *, const char *, s32);
f32 func_003317FC(f32);
f32 func_0057F644(f32);
/* matching device: the target is a zero quadword and the curve is a function pointer. */
void func_003319A4(void *, u128, Curve, f32);
void func_00323938(void *, s32);
Link *func_00344D90(void *);
Vec func_00359D08();
f32 func_0036F548(void *, f32, f32);
void func_0035AB88(Key *, const char *);
void *func_00165518(u16 *, Key *, u128, Vec);
void func_00332428(void *, s32);
Item *func_0032D214();
void func_0020C0F8(f32, f32, f32, f32);
void func_00349B2C(void *, const char *);
void func_00349B50(void *, const char *);
void func_00168AD8(f32, f32);
void func_00168838(f32, f32);
void *func_001652F0(u16 *);
extern void *D_006981D8;
extern const Key D_0070FE60;
extern const s128 D_0070FE80;
extern const char D_0070FE30[], D_0070FE90[], D_0070FEA0[], D_0070FEB8[], D_0070FEC8[], D_0070FED8[], D_0070FCB0[];
extern u8 D_00698E48[];
extern f32 D_00635484, D_00635488;
}

#ifdef VERSION_SCPS_15096
/* A random number from 0 up to 1, drawn from the VU0 generator. */
static inline f32 random_unit()
{
    typedef float Lanes __attribute__((vector_size(16)));
    /* matching device: vf0 supplies the constant 1. */
    register Lanes one asm("vf0");
    Lanes drawn;
    f32 value;
    /* matching device: draw with an asm statement, so that the subtraction follows directly. The number is read as
       well as written, which keeps its register free of the values before it. */
    __asm__ volatile("vrnext.x %0,R" : "+j"(drawn));
    drawn = __builtin_mips5900_vsubbc(1, drawn, one, 8, drawn);
    /* matching device: read the low vector word as a float. */
    __asm__("sll %0,%1,0" : "=r"(value) : "r"(drawn));
    return value;
}

static inline f32 random_between(f32 low, f32 high)
{
    f32 unit = random_unit();
    return low + (high - low) * unit;
}

/* matching device: the remainder without the check for a zero divisor that the flags of this file add. */
static inline s32 Remainder(s32 value, s32 divisor)
{
    register s32 rest asm("t6") = divisor;
    __asm__("div $0,%1,%0\n\tmfhi %0" : "+r"(rest) : "r"(value) : "hi", "lo");
    return rest;
}
#endif

static inline void ResetVelocity(Body *body, u128 v)
{
    Vec flat = func_0047DACC(v, 0.0f);
    body->velocity.value = flat;
    body->velocity.end = flat;
    body->velocity.start = flat;
    body->velocity.time = body->velocity.duration = 0.0f;
    f32 y = func_0044C3A8(v);
    body->speed.value = y;
    body->speed.end = y;
    body->speed.start = y;
    body->speed.time = body->speed.duration = 0.0f;
}

static inline void MakeName(Name *out, const char *text, f32 a, f32 b, f32 c)
{
    Params p;
    func_0031AE0C(&p, a, b, c);
    func_00350F54((s32)out, (s32)text, &p);
}

static inline Vec MakeVec(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the four lanes in the game's order. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec Origin(Vec x, Vec y, Vec z, Vec w)
{
    Vec t;
    t = __builtin_mips5900_vmulbc(15, x, unit, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, y, unit, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, z, unit, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, w, unit, 8, t);
}

extern "C" s32 func_005A4DCC(Self *self)
{
    Key key;
    Name name;
    Body *body = self->body;
    if (!self->announced && func_0036A578(D_006981D8)) {
        key = D_0070FE60;
        func_00362178(key);
        self->announced = true;
    }

    ResetVelocity(body, 0);
    if (func_00344E14(body)) {
        if (!self->started) {
            self->started = true;
            const char *source = func_0034367C(body, D_0070FE30, -1);
            MakeName(&name, source, 0.5f, 6.0f, 16.0f);
            Node *node = func_0031AF8C(func_00344DA0(body), &name, 0, 1.0f);
            /* matching device: this statement order gives the original load and store order. */
            f32 shortTime = 0.3f;
            f32 size = body->scale.value;
            body->scale.start = size;
            body->turn.mode = TURN_ACTIVE;
            body->scale.duration = shortTime;
            body->scale.end = 15.0f;
            body->scale.curve = func_0057F644;
            body->scale.time = 0.0f;
            f32 turnTime = 0.4f;
            f32 angle = body->turn.value;
            body->turn.time = 0.0f;
            body->turn.duration = turnTime;
            f32 turnStep = Minimum(0.0f, turnTime);
            f32 sizeStep = Minimum(0.0f, shortTime);
            body->scale.time = sizeStep;
            body->turn.start = angle;
            body->turn.curve = func_003317FC;
            body->turn.time = turnStep;
            body->turn.end = 9.0757103f;
            node->part->enabled = 1;
            f32 riseTime = 0.45f;
            func_003319A4(&body->offset, 0, func_003317FC, riseTime);
            body->rise.end = 3.0f;
            body->rise.duration = riseTime;
            body->rise.start = body->rise.value;
            body->rise.time = Minimum(0.0f, riseTime);
            body->rise.curve = func_003317FC;
        } else {
            void *model = body->model;
            body->hidden = false;
            func_00323938(model, 0);
        }
    }

    u16 handle[2];
    /* matching device: stage the four joint rows together before the product. */
    register Vec r0 asm("vf4") = body->joint.row[0];
    register Vec r1 asm("vf5") = body->joint.row[1];
    register Vec r2 asm("vf2") = body->joint.row[2];
    register Vec r3 asm("vf3") = body->joint.row[3];
    Vec origin = Origin(r0, r1, r2, r3);
#ifdef VERSION_SCPS_15096
    /* matching device: the last row stays live, so the product takes a register of its own. */
    void *mover = body;
    __asm__("" :: "j"(r3));
    if (func_00344D90(mover)->status->active && Remainder(self->frame, 12) == 0) {
        Vec v = func_00359D08();
        v = __builtin_mips5900_vmulf(15, v, 20.0f, v);
        Vec pos = __builtin_mips5900_vadd(15, origin, v, v);
        f32 scale = random_between(0.8f, 2.0f);
        /* matching device: these names give the order in which the arguments are formed. */
        register const char *effect asm("a1") = D_0070FE90;
        u16 *out = handle;
        func_0035AB88(&key, effect);
        Key *effectName = &key;
        Vec size = MakeVec(scale, scale, scale, 0.0f);
        func_00165518(out, effectName, (u128)pos, size);
    }
    if (self->frame == 30) {
        if (func_0032D214()) {
            Item *owner = func_0032D214();
            Item *item = owner->vt->lookup(owner, D_0070FE80);
            /* matching device: the loop notes keep the constant ahead of the load of the function table. */
            register f32 level asm("$f12");
            for (;;) {
                level = -1.0f;
                break;
            }
            item->vt->set(item, level);
        }
    }
    if (self->frame == self->effectFrame)
        func_00332428(body->effect, 1);
    if (self->frame == 260) {
#else
    /* matching device: the last row stays live, so the product takes a register of its own. */
    void *mover = body;
    __asm__("" :: "j"(r3));
    if (func_00344D90(mover)->status->active) {
        if (--self->sparkDelay == 0) {
            /* matching device: fixed vector registers for the direction, the reach and the offset. */
            register Vec v asm("vf2") = func_00359D08();
            /* matching device: load the bits of 20.0f in t7. */
            register s32 bits asm("t7") = 0x41A00000;
            f32 reach;
            __asm__("" : "=r"(reach) : "0"(bits));
            register Vec offset asm("vf1") = __builtin_mips5900_vmulf(15, v, reach, v);
            Vec pos = __builtin_mips5900_vadd(15, origin, offset, origin);
            f32 scale = func_0036F548(D_00698E48, 0.8f, 2.0f);
            func_0035AB88(&key, D_0070FE90);
            func_00165518(handle, &key, (u128)pos, MakeVec(scale, scale, scale, 0.0f));
            self->sparkDelay = (s32)(D_00635484 * 12.499998f * 0.016666666f);
        }
    }
    if (--self->effectDelay == 0)
        func_00332428(body->effect, 1);

    if (self->step == 0 && self->elapsed >= 0.5f) {
        if (func_0032D214()) {
            Item *owner = func_0032D214();
            Item *item = owner->vt->lookup(owner, D_0070FE80);
            item->vt->set(item, -1.0f);
        }
        self->step = 1;
    }
    if (self->step == 1 && self->elapsed >= 4.16666698f) {
        func_0020C0F8(0.7f, 1.0f, 0.9f, 0.0f);
        func_00349B2C(body->sound, D_0070FEA0);
        func_00349B50(body->sound, D_0070FEB8);
        func_00349B50(body->sound, D_0070FEC8);
        self->step = 2;
    }
    if (self->step == 2 && self->elapsed >= 4.33333302f) {
#endif
        func_00349B50(body->sound, D_0070FED8);
        func_00168AD8(1.0f, 0.5f);
        func_00168838(0.5f, 0.6f);
        func_0035AB88(&key, D_0070FCB0);
        Vec pos = SetY(body->position, body->height);
        Vec offset = MakeVec(0.0f, 30.0f, 0.0f, 0.0f);
        Vec size = MakeVec(2.0f, 2.0f, 2.0f, 0.0f);
        func_00165518(handle, &key, (u128)__builtin_mips5900_vadd(15, pos, offset, pos), size);
        M2C_FIELD(func_001652F0(handle), s32 *, 4) = 6;
        func_0020C0F8(0.5f, 4.0f, 3.0f, 0.0f);
#ifdef VERSION_SCPS_15096
    }
    if (self->frame == 250) {
        func_0020C0F8(0.7f, 1.0f, 0.9f, 0.0f);
        func_00349B2C(body->sound, D_0070FEA0);
        func_00349B50(body->sound, D_0070FEB8);
        func_00349B50(body->sound, D_0070FEC8);
    }
    self->frame++;
#else
        self->step = 3;
    }
    self->elapsed += D_00635488;
#endif
    return 0;
}
