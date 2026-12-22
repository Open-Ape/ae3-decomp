/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins. */
// func_004F7000: per-frame step of a guided shot. When its time runs out it bursts and reports the event. Otherwise it
// moves its goal toward the target, turns toward the goal, moves, and stops at the first surface it hits. Field names
// are inferred from their use.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 is the constant vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

static inline s128 Q(v4sf a) { return (s128)a; }
static inline s128 Q(v4si a) { return (s128)a; }
static inline v4sf F(s128 a) { return (v4sf)a; }

static inline s128 MakeVec(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: each inner pack takes the low words of two scalar inputs. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return Q(__builtin_mips5900_ppacw((v4si)zw, (v4si)xy));
}

/* matching device: pack two scalars in place, so the constants are loaded where they are used. */
#define PACK(hi, lo) __extension__({ v4si t_; __asm__("ppacw %0,%1,%2" : "=r"(t_) : "r"(hi), "r"(lo)); t_; })

static inline f32 GetX(s128 v)
{
    f32 f;
    /* matching device: read the low word as a float without conversion. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline v4sf Add(v4sf a, v4sf b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline v4sf Sub(v4sf a, v4sf b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline v4sf Mul(v4sf a, f32 b) { return __builtin_mips5900_vmulf(15, a, b, a); }
static inline v4sf Cross(v4sf a, v4sf b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline v4sf Normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline v4sf Normalized4(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vmaddbc(15,
        __builtin_mips5900_vmaddbc(15,
            __builtin_mips5900_vmaddbc(15, __builtin_mips5900_vmulbc(15, vz, d, 1, d), vz, d, 2, d),
            vz, d, 4, d),
        vz, d, 8, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 8));
    v = __builtin_mips5900_vmulf(15, v, inv, v);
    return v;
}

static inline f32 Dot(v4sf a, v4sf b)
{
    v4sf d;
    d = __builtin_mips5900_vmul(15, a, b, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return GetX(Q(d));
}

static inline f32 Length(v4sf v) { return __builtin_sqrtf(Dot(v, v)); }

/* The vector with its height set to zero. */
static inline s128 Flat(s128 v)
{
    s128 xy;
    /* matching device: put zero over the y lane and keep x. */
    __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(v));
    return (s128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)xy);
}

struct Matrix {
    s128 row[4];
    Matrix() {}
    Matrix(const Matrix &m)
    {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = m.row[2];
        row[3] = m.row[3];
    }
    Matrix &operator=(const Matrix &m)
    {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = m.row[2];
        row[3] = m.row[3];
        return *this;
    }
};

static inline v4sf Transform(const Matrix &m, v4sf v)
{
    v4sf acc = __builtin_mips5900_vmulbc(15, F(m.row[0]), v, 1, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, F(m.row[1]), v, 2, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, F(m.row[2]), v, 4, v);
    return __builtin_mips5900_vmaddbc(15, acc, F(m.row[3]), v, 8, v);
}

extern "C" {
extern f32 D_00635488;
s128 func_0044BD80(s128, s32, f32);
s128 func_0044C3C8(s128, f32);
/* matching device: quadword integers here; the definition uses float vectors. */
s128 func_0044C3DC(s128, s128);
void func_00441F40(Matrix *);
Matrix *func_00359E74(Matrix *, v4sf);
}

/* One lane of a vector, read and stored as a float. */
struct Lane {
    v4sf *p;
    s32 i;
    Lane(v4sf *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const
    {
        s128 t;
        /* matching device: keep the three delay nops before mtsab and extract the selected word with qfsrv. */
        __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(*p));
        return GetX(t);
    }
    void operator=(f32 value) { *p = F(func_0044BD80(Q(*p), i, value)); }
};

/* Byte access lets the copy keep its place before the scale is read. */
struct Name { u8 bytes[0x20]; } __attribute__((aligned(16)));
struct Params {
    u8 pad0[0xA0];
    Name effect;
    u8 padC0[0xC0];
    f32 radius;
    u8 pad184[4];
    f32 range, rate, height;
    u8 pad194[12];
    f32 scale;
    u8 pad1A4[8];
    f32 steering;
};
struct Target {
    u8 pad0[0x30];
    s128 position;
    u8 pad40[12];
    u32 state;
    bool valid() const { return state < 2; }
};
struct Object {
    u8 pad0[0x60];
    s128 position, previous, goal, direction, orientation;
    Matrix basis;
    Params *params;
    u8 padF4[4];
    u8 event[0x14];
    void *target;
    u8 pad110[12];
    f32 speed, remaining;
    u8 pad124[12];
    bool stopped;
    u8 pad131[15];
    s128 normal;
    u8 pad150[4];
    u16 handle[2];
};
struct Event {
    Object *owner;
    s128 position, velocity, direction;
    Event(Object *o, s128 p, s128 v, s128 d) : owner(o), position(p), velocity(v), direction(d) {}
};
struct Hit {
    s128 point, normal;
    u8 pad20[12];
    bool hit;
};

extern "C" {
void func_00239494(void *, u32, Event);
void func_0020AF68(Object *);
/* matching device: the returned handle address is not used here. */
void func_00238C80(s128 *, s128, const Name *, s128, f32);
Target *func_0020B468(void **);
/* matching device: the definition takes no arguments and returns a word; the call passes two and reads a vector. */
v4sf func_00238DDC(void *, s128);
void func_0028FFB0(Hit *, s128, s128, s32, f32, s32, s32);
s32 func_001651E4(u16 *);
void func_0015E104(Matrix *, s128, s128);
void *func_001652A8(u16 *);
void func_0015DF6C(void *, const Matrix *);
}

/* The rotation that turns one direction into the other. */
static inline s128 Rotation(v4sf from, v4sf to)
{
    f32 dot = Dot(from, to) + 1.0f;
    f32 s = __builtin_sqrtf(dot + dot);
    v4sf axis = Mul(Cross(from, to), 1.0f / s);
    return func_0044C3C8(Q(axis), s * 0.5f);
}

static inline bool Shorter(v4sf a, v4sf b) { return Length(a) < Length(b); }

extern "C" void func_004F7000(Object *self)
{
    s128 out[1];
    Name effect;
    f32 delta = D_00635488;
    self->remaining -= delta;
    if (self->remaining <= 0.0f) {
        effect = self->params->effect;
        func_00238C80(out, self->position, &effect, self->direction, self->params->scale);
        Event event(self, self->position, Q(Mul(F(self->direction), self->speed)),
                    Q(Normalized(F(self->direction))));
        func_00239494(self->event, 1, event);
        func_0020AF68(self);
        return;
    }
    if (func_0020B468(&self->target)->valid()) {
        void *object = self->target;
        s128 position = self->position;
        v4sf target = func_00238DDC(object, position);
        s128 anchor = func_0020B468(&self->target)->position;
        s128 offset = Q(Sub(target, F(self->goal)));
        if (Length(F(Flat(offset))) > self->params->range) {
            Lane(&target, 1) = Lane(&target, 1) + self->params->height;
            offset = Q(Sub(target, F(self->goal)));
        }
        v4sf step = Mul(Mul(Normalized(F(offset)), self->params->rate), delta);
        if (Shorter(F(offset), step))
            self->goal = anchor;
        else
            self->goal = Q(Add(F(self->goal), step));
    } else {
        self->goal = Q(__builtin_mips5900_ppacw(PACK(0.0f, 0.0f), PACK(-1000.0f, 0.0f)));
    }

    Matrix basis, pose;
    v4sf aim = Normalized(Sub(F(self->goal), F(self->position)));
    /* matching device: the turn and the normalized heading share one variable, set without a helper. */
    v4sf heading = __builtin_mips5900_vmulf(15, aim, self->params->steering * delta, aim);
    v4sf direction = F(self->direction);
    v4sf sum = Add(Mul(Mul(direction, self->speed), delta), heading);
    heading = __builtin_mips5900_vmul(15, sum, sum, sum);
    heading = __builtin_mips5900_vaddbc(11, heading, heading, 2, heading);
    heading = __builtin_mips5900_vaddbc(15, heading, heading, 4, heading);
    heading = __builtin_mips5900_vmulf(15, sum, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, heading, 1)), heading);
    v4sf orientation = Normalized4(F(func_0044C3DC(Rotation(direction, heading), self->orientation)));
    self->orientation = Q(orientation);
    func_00441F40(&pose);
    basis = *func_00359E74(&pose, orientation);
    self->basis.row[0] = basis.row[0];
    self->basis.row[1] = basis.row[1];
    self->basis.row[2] = basis.row[2];
    self->basis.row[3] = basis.row[3];
    self->direction = Q(Transform(basis, F(MakeVec(0.0f, 0.0f, 1.0f, 0.0f))));
    self->previous = self->position;
    self->position = Q(Add(F(self->position), Mul(Mul(F(self->direction), self->speed), delta)));
    Hit hit;
    func_0028FFB0(&hit, self->previous, self->position, 0, self->params->radius, 3, 0);
    if (hit.hit) {
        self->stopped = true;
        self->position = hit.point;
        self->normal = hit.normal;
        return;
    }
    if (func_001651E4(self->handle)) {
        func_00441F40(&pose);
        func_0015E104(&pose, Q(Sub(Sub(vz, vz), F(self->direction))), self->position);
        func_0015DF6C(func_001652A8(self->handle), &pose);
    }
}
