#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables VU0 arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
/* matching device: the constant W lane supplies one to the reciprocal square root. */
register Vec unit asm("vf0");

struct Name { s128 a, b; };
struct Handle { u8 data[4]; };
struct Matrix { s128 rows[4]; };
struct Hit { s128 point, normal; u8 gap[0xC], hit; };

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
    Vec position, direction;
    u8 gap110[0x10];
    f32 dt;
    u8 gap124[0x1C];
    f32 speed;
    u8 active, alternate, gap146[6], stop, gap14D[3];
    u8 field150[0x3A0];
    s128 *first, *end;
    u8 gap4F8[4];
    Handle effect;
    u8 gap500[0x620], fieldB20[0x9A0], field14C0[0x100], field15C0[0xA00];
    u8 field1FC0[0x100], field20C0[0x80], field2140[0x500], field2640[0x434];
    f32 value, duration, target, rate;
    u8 gap2A84[0x34C];
    s128 key;
};

extern "C" {
extern const char D_006BCD50[], D_006BCC08[], D_006BD4A8[], D_006BCD20[];
extern s128 D_0072DDC0;
extern u8 D_00698E48[];
s128 func_001063BC(s128);
void func_0010EFE0(void *, const char *);
void func_00104470(Actor *, s32);
s32 func_001651E4(Handle *);
void Octaword_fromText(Name *, const char *);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_00165518(Handle *, const Name *, s128, s128);
void func_0010CD14(void *);
void func_00462C7C(Actor *, s32);
f32 func_00107000(s128, s128);
void func_0029023C(Hit *, s128, s128, Actor *, s32, s32);
f32 func_001044B8(Actor *, s32);
s128 func_00108830();
void *func_0010F894(void *);
void func_00105710(Matrix *, void *, const char *);
void func_0010D080(void *, s128);
void func_0010AD6C(void *, s32);
void func_0016525C(Handle *, s32);
void func_001043E8(Actor *, s32, s32);
s32 func_00468528(Actor *);
s32 func_0036F508(void *, s32, s32);
s32 func_00108378(s128);
}

static inline Vec Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack each pair of scalar words before combining the halves. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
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

static inline void Advance(Actor *p)
{
    p->position = Add(p->position, Scale(Scale(p->direction, p->speed), p->dt));
}

static inline void Track(Actor *p, Matrix &matrix)
{
    func_00105710(&matrix, func_0010F894(p->model), D_006BD4A8);
    func_0010D080(p->fieldB20, matrix.rows[3]);
}

static inline bool Retry(Actor *p, s32 count)
{
    /* matching device: preserve the retry flag across the key test. */
    register bool retry asm("s2") = false;
    if (func_00108378(p->key) && count < 5)
        retry = true;
    /* matching device: test the low byte in a temporary. */
    register s32 r asm("t7") = (u8)retry;
    return r;
}

extern "C" void func_00465F54(Actor *p)
{
    Handle result;
    Name copy, name;
    Hit hit;
    Matrix matrix;
    s32 state = -1;
    if (!p->busy && !(p->delay > 0.0f))
        state = p->state;
    switch (state) {
    case 0:
        p->direction = (Vec)func_001063BC((s128)p->position);
        func_0010EFE0(p->model, D_006BCD50);
        func_00104470(p, 1);
        p->busy = 1;
        p->counter = 0;
        p->value = 1.0f;
        p->duration = 0.0f;
        p->speed = 80.0f;
        if (!func_001651E4(&p->effect)) {
            Octaword_fromText(&name, D_006BCC08);
            /* matching device: reserve s2 so the actor stays in s1 across the state handlers. */
            register s32 scratch asm("s2");
            asm volatile("" : "=r"(scratch));
            copy = name;
            func_00165518(&result, &copy, (s128)p->position, func_0044BD3C(0.5f, 0.5f, 0.5f, 0.0f));
            p->effect = result;
            func_0010CD14(p->field20C0);
        }
        p->active = 1;
        p->flag = 0;
        func_0010CD14(p->field20C0);
        p->stop = 0;
        if (p->alternate) {
            func_0010CD14(p->field14C0);
        } else {
            func_0010CD14(p->field15C0);
            func_00462C7C(p, 1);
        }
        func_0010CD14(p->field2640);
        break;
    case 1: {
        /* matching device: scale the direction in vf1 before adding the position. */
        register Vec v asm("vf1") = p->direction;
        v = __builtin_mips5900_vmulf(15, v, p->speed, v);
        v = __builtin_mips5900_vmulf(15, v, p->dt, v);
        p->position = __builtin_mips5900_vadd(15, p->position, v, v);
        if (func_00107000((s128)p->direction, func_001063BC((s128)p->position)) < 0.0f)
            func_00104470(p, 1);
        Vec start = Add(p->position, Pack(0.0f, 5.0f, 0.0f, 0.0f));
        Vec end = Add(start, Scale(p->direction, 30.0f));
        func_0029023C(&hit, (s128)start, (s128)end, p, 0, 0);
        if (hit.hit)
            func_00104470(p, 1);
        if (func_001044B8(p, 1) >= 3.0f)
            func_00104470(p, 1);
        if (p->stop == 1)
            func_00104470(p, 1);
        Vec desired = (Vec)func_001063BC((s128)p->position);
        p->direction = Add(Scale(Scale(Sub(desired, p->direction), 1.5f), p->dt), p->direction);
        p->direction = Normalize(p->direction);
        /* matching device: preserve the displacement in vf2 through normalization. */
        register Vec q asm("vf2") = Sub((Vec)func_00108830(), p->position);
        Vec look = Normalize(q);
        /* matching device: keep both vectors live until the quotient is consumed. */
        asm("" : "+j"(look) : "j"(q));
        /* matching device: reuse vf2 for the old direction. */
        register Vec dir asm("vf2") = p->direction;
        Vec diff = Sub(look, dir);
        diff = Scale(Scale(diff, 1.5f), p->dt);
        p->direction = Add(diff, dir);
        break;
    }
    case 2:
        Track(p, matrix);
        func_0010CD14(p->fieldB20);
        func_0010CD14(p->field1FC0);
        p->flag = 0;
        func_00104470(p, 1);
        break;
    case 3:
        Advance(p);
        p->speed -= p->dt * 160.0f;
        Track(p, matrix);
        if (func_001044B8(p, 1) >= 0.3f) {
            p->target = 0.0f;
            p->duration = 0.25f;
            p->rate = -p->value / p->duration;
            func_0010AD6C(p->field150, 0);
            func_00104470(p, 1);
            if (func_001651E4(&p->effect)) {
                func_0016525C(&p->effect, 1);
                func_0010CD14(p->field2140);
            }
            p->active = 0;
            p->flag = 0;
        }
        break;
    case 4:
        Advance(p);
        p->speed -= p->dt * 160.0f;
        Track(p, matrix);
        if (p->speed <= 0.0f) {
            p->speed = 0.0f;
            p->value = 0.0f;
            p->duration = 0.0f;
            func_0010AD6C(p->field150, 0);
            p->flag = 1;
            if (p->alternate) {
                p->key = D_0072DDC0;
                func_001043E8(p, 3, 1);
            } else {
                p->direction = Pack(0.0f, 0.0f, 1.0f, 0.0f);
                func_001043E8(p, func_00468528(p), 1);
                func_0010EFE0(p->model, D_006BCD20);
                func_00462C7C(p, 0);
                p->delay = 3.0f;
                s32 count = 0;
                do {
                    s32 index = func_0036F508(D_00698E48, 0, p->end - p->first);
                    p->key = *(s128 *)((u8 *)p->first + (index << 4));
                    ++count;
                } while (Retry(p, count));
            }
        }
        break;
    case 5:
        break;
    }
}
