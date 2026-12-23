/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic on VU0. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the VU constant row. */
register v4sf vz asm("vf0");

extern "C" u128 func_0044BD80(u128, s32, f32);

struct Vec4;
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    void operator=(f32 v) const;
};
struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};
inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: keep the three delay nops before mtsab and extract the selected word with qfsrv. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}
inline void ElemRef::operator=(f32 v) const { p->q = func_0044BD80(p->q, i, v); }

/* matching device: pack each pair of scalar words before combining the halves. */
static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}
static inline u128 Add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (v4sf)a, (v4sf)b, (v4sf)a); }
static inline u128 Sub(u128 a, u128 b) { return (u128)__builtin_mips5900_vsub(15, (v4sf)a, (v4sf)b, (v4sf)a); }
static inline u128 Scale(u128 v, f32 f) { return (u128)__builtin_mips5900_vmulf(15, (v4sf)v, f, (v4sf)v); }
static inline u128 Zero() { return (u128)__builtin_mips5900_vsub(15, vz, vz, vz); }

struct Matrix {
    u128 r[4];
};

/* The columns of m weighted by the lanes of v. */
static inline u128 Transform(const Matrix &m, u128 v)
{
    v4sf a = __builtin_mips5900_vmulbc(15, (v4sf)m.r[0], (v4sf)v, 1, (v4sf)m.r[0]);
    a = __builtin_mips5900_vmaddbc(15, a, (v4sf)m.r[1], (v4sf)v, 2, (v4sf)m.r[1]);
    a = __builtin_mips5900_vmaddbc(15, a, (v4sf)m.r[2], (v4sf)v, 4, (v4sf)m.r[2]);
    return (u128)__builtin_mips5900_vmaddbc(15, a, (v4sf)m.r[3], (v4sf)v, 8, (v4sf)m.r[3]);
}

struct Name { char chars[32]; };

/* A throw: launch and landing height, total time, peak, gravity and launch speed. */
struct Throw { f32 start, end, time, peak, gravity, speed; };

/* Inferred from paired position, time, target and velocity stores. */
struct Motion {
    u128 pos;
    f32 time;
    u128 target;
    u128 velocity;
};

/* Layout inferred from the state dispatch, the jump and the landing. */
struct Actor {
    u8 pad00[0x5C];
    s32 state;
    s32 step;
    u8 pad64[8];
    f32 timer;
    u8 pad70[4];
    s32 field74;
    bool disabled;
    u8 pad79[0x67];
    void *model;
    u8 padE4[0xC];
    Vec4 position, direction;
    u8 pad110[0x10];
    f32 delta;
    u8 pad124[0xC];
    void *shadow;
    u8 pad134[0x7C];
    bool active;
    u8 pad1B1[0xF];
    Vec4 velocity;
    u8 pad1D0[0x30];
    u8 body[0xF0];
    s32 count;
    u8 pad2F4[0x84C];
    u8 effectB40[0x5E0];
    u8 effect1120[0x80];
    u8 effect11A0[0x80];
    u8 effect1220[0x80];
    u8 effect12A0[0x500];
    u8 effect17A0[0x400];
    u8 effect1BA0[0x80];
    u8 effect1C20[0x300];
    u8 effect1F20[0x108];
    f32 health, maxHealth;
    u8 pad2030[0x70];
    Motion motion;
    u8 pad20E0[0x800];
    u8 volume[0x490];
    u8 part[4];

    s32 activeStep() const
    {
        s32 value = -1;
        if (!disabled && !(timer > 0.0f))
            value = step;
        return value;
    }
};

extern "C" {
extern const char D_006BFA90[], D_006BFBA8[], D_006BFC28[], D_006C00D0[], D_006C00F0[], D_006C0AD0[], D_006C0AE0[],
    D_006C0AF0[], D_006C0B08[];
void func_001043E8(Actor *, s32, s32);
void func_00104434(Actor *, s32);
void func_00104470(Actor *, s32);
void func_00105618();
void func_00105634();
void func_00105E98(Throw *, s32);
Matrix func_0010647C(u128);
void *func_00107118(s32, void *, void *, s32, s32, s32);
void func_00108990(const char *, f32);
void func_00108A08(f32);
bool func_00108AB8();
void func_00109578(void *, s32, u128, const Matrix *, u128, Actor *, s32);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010B094(void *, s32);
void func_0010BC58();
void func_0010BCD0();
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_0010EFE0(void *, const char *);
s32 func_0010F894(void *);
void func_00168838(f32, f32);
Actor *entities_find_0020B130(const Name *);
void func_0026B160(s32, s32, s32, const Name *, s32);
void func_0026CDE0(f32);
void func_0026CE64(f32);
void func_0027651C(void *, s32);
void *func_0028A31C();
s32 func_0028A508(void *, const char *);
void Octaword_fromText(Name *, const char *);
void func_00441F40(Matrix *);
}

static inline Matrix Identity()
{
    Matrix m;
    func_00441F40(&m);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 r1 = (u128)__builtin_mips5900_pcpyud(r3, z);
    u128 r0 = (u128)__builtin_mips5900_prot3w((v4si)r1);
    u128 r2 = (u128)__builtin_mips5900_prot3w((v4si)r0);
    m.r[3] = (u128)r3;
    m.r[0] = r0;
    m.r[1] = r1;
    m.r[2] = r2;
    return Matrix(m);
}

extern "C" void func_0047B6AC(Actor *p)
{
    switch (p->activeStep()) {
    case 0: {
        if (!func_00108AB8()) {
            func_001043E8(p, 0, 1);
            break;
        }
        /* matching device: a named zero stays in one float register for the stores and the health test. */
        f32 zero = 0.0f;
        func_0010A73C(p->part, 0);
        func_0010A744(p->part, 0);
        func_00108990(D_006C00D0, 0.2f);
        p->count = 0;
        Throw jump;
        jump.peak = p->position[1] + 40.0f;
        jump.start = p->position[1];
        jump.end = zero;
        jump.time = 0.5f;
        jump.gravity = 490.0f;
        jump.speed = 5.0f;
        func_00105E98(&jump, 2);
        p->velocity = Scale(Sub(Zero(), p->position.q), 1.0f / jump.time);
        p->velocity[1] = jump.speed;
        func_0010EFE0(p->model, D_006BFBA8);
        p->active = false;
        p->motion.pos = p->position.q;
        p->motion.time = zero;
        u128 target = Transform(func_0010647C(p->direction.q), Pack(0.0f, 60.0f, -180.0f, 0.0f));
        p->motion.time = 10.0f;
        p->motion.target = target;
        p->motion.velocity = Scale(Sub(target, p->motion.pos), 1.0f / 10.0f);
        if (p->state != 6)
            func_0010CD14(func_00107118(0, p->effect1120, p->effect11A0, 0, 0, 0));
        func_0010CD14(p->effect1BA0);
        func_00104470(p, 1);
        if (p->health / p->maxHealth < zero) {
            func_0026CDE0(0.8f);
            func_0010BCD0();
            func_00108A08(0.8f);
            func_00105618();
            /* matching device: the original reserves a second, unused text buffer here. */
            Name text, name;
            Octaword_fromText(&name, D_006C00F0);
            Actor *a = entities_find_0020B130(&name);
            if (a)
                func_001043E8(a, 8, 1);
        }
#ifndef VERSION_SCPS_15096
        func_0027651C(p->model, 1);
        func_0027651C(p->shadow, 1);
#endif
        break;
    }
    case 1: {
        f32 delta = p->delta;
        p->position = Add(p->position.q, Scale(p->velocity.q, delta));
        p->velocity = Add(p->velocity.q, Scale(Pack(0.0f, -490.0f, 0.0f, 0.0f), delta));
        if (p->position[1] < 0.0f) {
            func_0010CD14(p->effect17A0);
            func_0010CD14(p->effect1C20);
            p->position[1] = 0.0f;
            func_0010EFE0(p->model, D_006BFA90);
            func_0010A73C(p->part, 1);
            func_0010A744(p->part, 1);
            if (p->health / p->maxHealth < 0.0f) {
                func_0026CE64(0.5f);
                func_00105634();
                func_0010BC58();
                func_00104434(p, 4);
                func_00168838(2.0f, 0.4f);
                func_0010CD14(p->effectB40);
                func_0010CD64(p->effect1220, 1.0f);
                func_0010CD64(p->effect12A0, 5.0f);
                p->timer = 1.0f;
                func_0010CD14(p->effect1F20);
                func_0010B094(p->body, 1);
                s32 a = func_0028A508(func_0028A31C(), D_006C0AD0);
                s32 b = func_0028A508(func_0028A31C(), D_006C0AE0);
                {
                    s32 model = func_0010F894(p->model);
                    Name name;
                    Octaword_fromText(&name, D_006C0AF0);
                    func_0026B160(model, a, b, &name, 0);
                }
                {
                    s32 model = func_0010F894(p->model);
                    Name name;
                    Octaword_fromText(&name, D_006C0B08);
                    func_0026B160(model, a, b, &name, 0);
                }
            } else {
                func_00104470(p, 1);
                p->timer = 3.0f;
            }
        }
        break;
    }
    case 2:
        p->count = 0;
        func_0010EFE0(p->model, D_006BFC28);
        func_00104470(p, 1);
        p->field74 = 0;
        p->disabled = true;
        break;
    case 3:
        func_001043E8(p, 11, 1);
        break;
    case 4: {
        u128 size = Pack(15.0f, 20.0f, 15.0f, 0.0f);
        Matrix m = Identity();
        func_00109578(p->volume, 8, p->position.q, &m, size, p, 0);
        break;
    }
    }
}
