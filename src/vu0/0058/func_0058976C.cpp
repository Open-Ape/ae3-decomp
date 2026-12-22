#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

namespace {

/* Layouts inferred from the name copies and the effect handle accessors. */
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Target { u8 pad[0x10]; s128 position; };
struct Link { u8 pad[4]; Target **target; };
struct Body {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x370];
    u8 sound[0x3C];
    Link *link;
    u8 pad410[0x430];
    s32 mode;
    u8 pad844[0x74];
    s32 phase;
};
struct Action {
    u8 pad[0x20];
    Body *body;
    u8 pad24[12];
    s128 target;
    u8 pad40[0x154];
    void *owner;
    u8 pad198[0x10];
    u8 state[8];
    s32 timer;
};
struct Params {
    f32 distance, speed;
    s32 count;
    bool a, b, c, d;
    const char *key;
};

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

/* matching device: low word of the vector, then sqrt.s after both latency slots. */
static inline f32 rootX(Vec v)
{
    f32 r;
    asm("sll %0,%1,0" : "=r"(r) : "r"(v));
    asm("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(r));
    return r;
}
/* matching device: one-instruction limits keep each bound beside its use. */
static inline f32 atLeast(f32 a, f32 b)
{
    asm("max.s %0,%1,%2" : "=f"(a) : "f"(a), "f"(b));
    return a;
}
static inline f32 atMost(f32 a, f32 b)
{
    asm("min.s %0,%1,%2" : "=f"(a) : "f"(a), "f"(b));
    return a;
}
/* matching device: vf0 supplies the unit W lane. */
register Vec unit asm("vf0");
}

extern "C" {
extern const char D_0070AE48[], D_0070AC10[], D_0070ADE8[];
extern f32 D_00635484;
/* matching device: the matched definitions use plainer pointer types; these are the types at the calls. */
void *func_00165494(void *, s128 *, s128, s128, s128);
void *func_001652F0(u16 *);
void func_00349B50(void *, const char *);
void func_00168838(f32, f32);
void func_003497A8(void *, s32);
/* matching device: the matched definition declares no arguments; this call passes two. */
void func_00168888(f32, f32);
void func_0035AB88(Name *, const char *);
/* matching device: the matched definitions declare these pointers as s32. */
void *func_003277E4(void *, Params *, s128, s128, void *);
void func_00351324(Action *, void *);

void func_0058976C(Action *self)
{
    Handle handle;
    Name name;
    Params params;
    Body *body = self->body;
    body->mode = 0x20;
    body->phase = 3;
    self->target = (*body->link->target)->position;
    func_00349B50(body->sound, D_0070AE48);
    func_00168838(0.4f, 0.3f);
    func_00168888(1.02f, 1.05f);

    s128 pos = setY(body->position, body->height);
    Vec from = *(Vec *)&self->target;
    /* matching device: hold the start point, the difference and its squared length in vf2. */
    register Vec work asm("vf2") = (Vec)pos;
    work = __builtin_mips5900_vsub(15, from, work, work);
    /* matching device: keep the source position live past the subtraction. */
    asm("" : "+j"(work) : "j"(from));
    /* matching device: scale the difference in vf4. */
    register Vec dir asm("vf4") = work;
    work = __builtin_mips5900_vmul(15, work, work, work);
    work = __builtin_mips5900_vaddbc(11, work, work, 2, work);
    work = __builtin_mips5900_vaddbc(15, work, work, 4, work);
    f32 inverse = __builtin_mips5900_vrsqrt(unit, 8, work, 1);
    f32 length = rootX(work);
    inverse = __builtin_mips5900_vwaitq(inverse);
    dir = __builtin_mips5900_vmulf(15, dir, inverse, dir);
    s128 direction = (s128)dir;

#ifdef VERSION_SCPS_15096
    func_003497A8(body->sound, 0x2F);
#else
    func_003497A8(body->sound, 0x30);
#endif
    /* matching device: hold the direction in a saved register across the call above. */
    asm("" : "+r"(direction));
    func_0035AB88(&name, D_0070AC10);
    Vec up = (Vec)m2c_ee_vec4_bits(0, 8.0f, 0, 0);
    Vec point = __builtin_mips5900_vadd(15, (Vec)pos, up, (Vec)pos);
    s128 size = m2c_ee_vec4_bits(1, 1, 1, 0);
    func_00165494(&handle, &name.lo, (s128)point, size, direction);
    ((u8 *)func_001652F0(&handle.id))[1] = 1;

    params.a = false;
    params.distance = length * 1.3f;
    params.b = false;
    params.c = false;
    params.d = false;
    params.speed = atMost(atLeast(length * 0.008f, 0.2f), 0.6f);
    params.count = 8;
    params.key = D_0070ADE8;
    func_00351324(self, func_003277E4(self->owner, &params, pos, direction, self->state));
    self->timer = (s32)(D_00635484 * 8.499998f * 0.016666666f);
}
}
