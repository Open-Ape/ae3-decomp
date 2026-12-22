#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables VU0 arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
/* matching device: the constant W lane supplies one to the reciprocal square root. */
register Vec unit asm("vf0");

struct Point;
struct Lane {
    Point *const p;
    const s32 index;
    Lane(Point *p, s32 i) : p(p), index(i) {}
    operator f32() const;
};
struct Point {
    s128 q;
    Point() {}
    Point(s128 v) : q(v) {}
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    s128 t;
    /* matching device: keep the shift latency before extracting a lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Handle { u8 data[4]; };
struct Matrix { s128 rows[4]; };

/* Position, direction, timers and effect fields are inferred from the movement and effect calls. */
struct Actor {
    u8 gap0[0x60];
    s32 state;
    u8 gap64[8];
    f32 delay;
    u8 gap70[4];
    s32 counter;
    u8 busy, gap79[2], flag, gap7C[0x64];
    void *model;
    u8 gapE4[0xC];
    s128 position; Vec direction;
    u8 gap110[0x20];
    Vec offset;
    u8 gap140[4];
    u8 active; bool alternate; u8 gap146[2];
    f32 distance;
    u8 gap14C, stop, gap14E[2];
    u8 field150[0x2B4];
    Actor *partner;
    u8 gap408[8];
    u8 field410[0xEC];
    Handle effect;
    u8 gap500[0x620], fieldB20[0xE0], fieldC00[0xE0], fieldCE0[0x12E0];
    u8 field1FC0[0x80], field2040[0x100], field2140[0x700], field2840[0x1B0];
    Vec origin;
    f32 travel;
    u8 gap2A04[0xC];
    Vec goal, velocity;
    u8 gap2A30[0x44];
    f32 value, duration, target, rate;
    u8 gap2A84[0x2E0];
    u8 field2D64[4];
};

struct Shot {
    u8 gap0[0x70];
    Vec offset;
    u8 gap80[0x10];
};

extern "C" {
extern const char D_006BD210[], D_006BD2F8[], D_006BD4A8[];
extern s128 D_0072DDD0;
void func_001043E8(Actor *, s32, s32);
void func_00104434(Actor *, s32);
void func_00104470(Actor *, s32);
f32 func_001044B8(Actor *, s32);
void func_00105378(void *);
void func_00105380(void *);
void func_00105710(Matrix *, void *, const char *);
void func_00105FD4(s128);
f32 func_001062DC(s128);
s128 func_00108830();
void func_00108990(const char *, f32);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010AD6C(void *, s32);
void func_0010B1F0(s32);
void func_0010BC58();
void func_0010BCD0();
void func_0010CD14(void *);
void func_0010CD3C(void *, s32);
void func_0010CD64(void *, f32);
void func_0010D080(void *, s128);
void func_0010D0BC(void *, s128);
void func_0010EFE0(void *, const char *);
void *func_0010F894(void *);
s32 func_001651E4(Handle *);
void func_0016525C(Handle *, s32);
void func_00168838(f32, f32);
void func_00207F90(void *);
s32 func_00221644();
void func_00462C7C(Actor *, s32);
void func_00468E50(Shot *, s32, s32, f32);
}

static inline Vec Pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack each pair of scalar words before combining the halves. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (Vec)m2c_ee_ppacw(zw, xy);
}

static inline Vec Scale(Vec v, f32 scalar)
{
    return __builtin_mips5900_vmulf(15, v, scalar, v);
}

static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline Vec Normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline s128 SetY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline s128 SetZ(s128 v, f32 z)
{
    s128 hi;
    /* matching device: insert Z and retain W. */
    asm("pextlw %0,%1,%2" : "=r"(hi) : "r"(z), "r"(m2c_ee_pcpyud(v, v)));
    return m2c_ee_pcpyld(m2c_ee_prot3w(hi), v);
}

static inline s128 SetW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

/* 1 when the first three words are equal. */
static inline s64 IsAt(Actor *p, s128 place)
{
    s128 from = SetW(p->position, 0.0f);
    s128 to = SetW(place, 0.0f);
    return m2c_ee_eq128(from, to);
}

static inline void Track(Actor *p, void *part)
{
    Matrix matrix;
    func_00105710(&matrix, func_0010F894(p->model), D_006BD4A8);
    func_0010D080(part, matrix.rows[3]);
}

static inline void StopEffect(Actor *p)
{
    if (func_001651E4(&p->effect)) {
        func_0016525C(&p->effect, 1);
        func_0010CD14(p->field2140);
    }
}

/* matching device: the setter keeps this 1 apart from the later one, which would otherwise share a saved register. */
static inline void Enable(Actor *p, s32 on) { p->flag = on; }

static inline void Show(void *part, s32 on)
{
    func_0010A744(part, on);
    func_0010A73C(part, on);
}

extern "C" void func_00467D48(Actor *p)
{
    s128 home = m2c_ee_vec4_bits(0.0f, 13.0f, -250.0f, 1.0f);
    s32 state = -1;
    if (!p->busy && !(p->delay > 0.0f))
        state = p->state;
    switch (state) {
    case -1:
        break;
    case 0:
        if (p->value == 0.0f) {
            func_00104434(p, 2);
        } else if (IsAt(p, home)) {
            func_00104434(p, 4);
        } else {
            Show(p->field2D64, 0);
            p->flag = 0;
            Track(p, p->fieldB20);
            func_0010CD14(p->fieldB20);
            func_0010CD14(p->field1FC0);
            func_00104470(p, 1);
            p->delay = 0.3f;
        }
        break;
    case 1:
        p->target = 0.0f;
        p->duration = 0.25f;
        p->rate = -p->value / p->duration;
        func_0010AD6C(p->field150, 0);
        func_00104470(p, 1);
        p->delay = 0.3f;
        break;
    case 2:
        p->position = home;
        func_0010CD14(p->field2040);
        Track(p, p->fieldC00);
        func_0010CD3C(p->fieldC00, 1);
        func_00104470(p, 1);
        p->delay = 0.3f;
        break;
    case 3:
        p->target = 1.0f;
        p->duration = 0.25f;
        p->rate = (1.0f - p->value) / p->duration;
        func_0010AD6C(p->field150, 1);
        StopEffect(p);
        p->active = 0;
        Enable(p, 1);
        p->direction = Pack(0.0f, 0.0f, 1.0f, 0.0f);
        p->offset = Pack(0.0f, 0.0f, 0.0f, 0.0f);
        func_00104470(p, 1);
        p->counter = 0;
        p->busy = 1;
        Show(p->field2D64, 0);
        break;
    case 4:
        p->flag = 0;
        if (p->distance > 150.0f || !p->alternate)
            func_00104470(p, 1);
        break;
    case 5: {
        func_00105380(p->field410);
        func_0010CD64(p->fieldCE0, 0.8f);
        Vec above = Add((Vec)p->position, Pack(0.0f, 25.0f, 0.0f, 0.0f));
        func_0010D080(p->fieldCE0, (s128)above);
        Vec ahead = Normalize(Pack(0.0f, 0.0f, 1.0f, 0.0f));
        func_0010D0BC(p->fieldCE0, (s128)ahead);
        func_0010CD64(p->field2840, 0.8f);
        func_00207F90(p->field410);
        func_0010B1F0(0);
        func_0010EFE0(p->model, D_006BD210);
        p->stop = 0;
        p->origin = (Vec)p->position;
        p->goal = Pack(0.0f, 30.0f, -250.0f, 0.0f);
        p->travel = 4.0f;
        p->velocity = Scale(Sub(p->goal, p->origin), 0.25f);
        func_00104470(p, 1);
        p->delay = 0.8f;
        break;
    }
    case 6: {
        Shot *shot = (Shot *)operator new(sizeof(Shot));
        func_00468E50(shot, func_00221644(), 0, 2.0f);
        if (func_001062DC((s128)p->position) < 200.0f)
            shot->offset = Pack(0.0f, 100.0f, 250.0f, 0.0f);
        else
            shot->offset = Pack(0.0f, 60.0f, 100.0f, 0.0f);
        func_00168838(2.0f, 0.4f);
        func_00104470(p, 1);
        break;
    }
    case 7: {
        func_0010BCD0();
        p->position = (s128)p->origin;
        Point spot;
        spot.q = func_00108830();
        if (spot[2] > -20.0f)
            func_00105FD4(SetZ(func_00108830(), -20.0f));
        if (func_001044B8(p, 1) > 2.0f)
            func_00104434(p, 8);
        break;
    }
    case 8:
        func_00108990(D_006BD2F8, 4.0f);
        func_001043E8(p->partner, 3, 1);
        func_00104470(p, 1);
        p->delay = 2.0f;
        break;
    case 9:
        func_00104470(p, 1);
        p->delay = 0.5f;
        break;
    case 10:
        func_00104470(p, 1);
        func_00105378(p->field410);
        func_0010BC58();
        func_0010B1F0(1);
        p->delay = 0.2f;
        break;
    case 11:
        p->alternate = 0;
        p->position = D_0072DDD0;
        StopEffect(p);
        p->active = 0;
        p->flag = 1;
        Show(p->field2D64, 1);
        func_00462C7C(p, 0);
        func_001043E8(p, 14, 1);
        break;
    }
    Point player;
    player.q = func_00108830();
    if (player[1] >= 80.0f)
        func_00105FD4(SetY(player.q, 75.0f));
}
