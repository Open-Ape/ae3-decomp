/* matching device: the folder enables the VU0 vector registers. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0.w provides the numerator for the reciprocal square root. */
register Vec unit asm("vf0");

extern "C" {
extern f32 D_00635484;
}

namespace {

/* Layouts inferred from the duplicate check, the five-quadword copy and the interpolation stores. */
struct Tail {
    f32 amount;
    u8 pad4[12];
    s128 kind, id;
};
struct Hit {
    s128 direction, position;
    f32 amount;
    u8 pad24[12];
    s128 kind, id;
};
struct History {
    Hit entry[8];
    s32 next;
};
/* Views of the first quadword of a hit: copied as one block, and as words that may alias the ring index. */
struct Block { s128 bits; };
struct Words { s32 w[4]; } __attribute__((aligned(16)));
typedef f32 (*Curve)(f32);
struct Tween {
    f32 time, duration;
    Curve curve;
    f32 value, from, to;
};
struct VecTween {
    f32 time, duration;
    Curve curve;
    s32 padC;
    Vec value, from, to;
};
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Owner {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
};
struct Link { s32 pad; Owner *owner; };
struct Model { u8 pad[8]; void *target; };
struct ModelLink { s32 pad; Model *model; };
struct Source {
    u8 pad[0x30];
    Vec position;
    u8 pad40[8];
    s32 type;
};
struct Enemy {
    u8 pad[0x64];
    Link *link;
    ModelLink *models;
    u8 pad6C[0x14];
    s128 position;
    u8 pad90[0x2C];
    f32 height;
    u8 padC0[0x80];
    s128 facing;
    u8 pad150[0x110];
    VecTween push;
    u8 pad2A0[0x84];
    Tween shake;
    u8 pad33C[0x70];
    s32 state;
    u8 pad3B0[8];
    f32 elapsed;
    u8 pad3BC[0x18];
    s32 stateTime;
    u8 pad3D8[0x2C];
    s32 immune;
    u8 pad408[8];
    History hits;
};

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the second word without converting the scalar. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

#ifdef VERSION_SCPS_15096
/* The older code draws its random numbers from the VU0 generator, inline. */
static inline f32 Random(f32 low, f32 high)
{
    Vec r;
    f32 x;
    /* matching device: the draw changes the generator, so nothing may move across it. */
    asm volatile("vrnext.x %0,R" : "=j"(r));
    r = __builtin_mips5900_vsubbc(1, r, unit, 8, r);
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(r));
    return x * (high - low) + low;
}
#endif

static inline s32 frames(f32 count)
{
    return (s32)(D_00635484 * count * 0.016666666f);
}

static inline Vec setYv(Vec v, f32 y)
{
    s128 lo;
    /* matching device: as setY, taking the vector from its VU0 register. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), lo);
}

static inline Vec dot3(Vec v)
{
    Vec sq = __builtin_mips5900_vmul(15, v, v, v);
    sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
    return __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
}

static inline Vec normalize(Vec v)
{
    Vec sq = dot3(v);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline f32 length(Vec v)
{
    f32 x;
    Vec sq = dot3(v);
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(sq));
    return __builtin_sqrtf(x);
}

static inline f32 smaller(f32 a, f32 b)
{
    f32 r;
    /* matching device: fixed operand order for min.s. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

}

extern "C" {
extern const s128 D_0070C9E0, D_0070C9F0, D_0070CA00;
extern const char D_0070CA10[];
extern f32 D_00635484;
extern u32 D_00698E48;
s32 func_002216C0(Source *);
s32 func_0044BE58(History *, const Hit *);
void func_0032AA58(Enemy *, f32);
f32 func_003317FC(f32);
s128 func_0047DACC(s128, f32);
void func_00355A50(s128 *, s128, f32);
void func_003319A4(VecTween *, s128, Curve, f32);
f32 func_0036F548(void *, f32, f32);
void func_0035AB88(Name *, const char *);
void *func_00165494(void *, s128 *, Vec, Vec, Vec);
s32 func_00246370();
void func_002464B0(void *, s32, f32, f32);

/* Handles a hit: returns 0 when it is ignored and 1 when it was taken. */
s32 func_0032CB3C(Enemy *self, Source *source, s32, const Hit *hit)
{
    History *ring;
    s32 state;
    if ((void *)source == self || source->type == 2 || func_002216C0(source) ||
        !func_0044BE58(ring = &self->hits, hit) || (state = self->state) == 0 || state == 2)
        return 0;
    if (m2c_ee_eq128(hit->kind, D_0070C9E0) || m2c_ee_eq128(hit->kind, D_0070C9F0) ||
        m2c_ee_eq128(hit->kind, D_0070CA00)) {
        func_0032AA58(self, 0.5f);
        return 1;
    }
    s32 light = 0;
    if (hit->amount == 0.0f || self->immune > 0 || state == 8)
        light = 1;
    Hit *entry = (Hit *)(ring->next * 80 + (u32)ring);
    f32 no = 0.0f;
    s128 high = m2c_ee_ppacw_bits(no, no);
    *(Block *)&entry->direction = *(const Block *)&hit->direction;
    /* matching device: empty; both order the vector setup and the index load after the first quadword. */
    asm("" : "+r"(high) : "m"(self->hits.next));
    asm("" : "=m"(self->hits.next) : "m"(*(Words *)&ring->entry[0]));
    entry->position = hit->position;
    *(Tail *)&entry->amount = *(const Tail *)&hit->amount;
    s32 index = self->hits.next;
    s128 position = self->position;
    f32 height = self->height;
    Vec base = (Vec)setY(position, height);
    s128 low = m2c_ee_ppacw_bits(16.0f, no);
    self->hits.next = index != 7 ? index + 1 : 0;
    Vec up = (Vec)m2c_ee_ppacw(high, low);
    Vec point;
    point = __builtin_mips5900_vadd(15, base, up, point);
    Vec sum = source->position;
    sum = __builtin_mips5900_vadd(15, point, sum, sum);
    sum = __builtin_mips5900_vmulf(15, sum, 0.5f, sum);
    Vec offset = __builtin_mips5900_vsub(15, point, sum, point);
    Vec middle = sum;
    /* matching device: empty; the midpoint is copied out after the subtraction. */
    asm("" : "+r"(middle) : "j"(offset));
    Vec away = normalize(setYv(offset, 0.0f));
    f32 weak = 0.2f;
    self->immune = frames(8.499998f);
    f32 amount = hit->amount == 0.0f ? weak : 0.4f;
    f32 zero = 0.0f;
    Owner *owner = self->link->owner;
    f32 third = 0.3f;
    self->shake.time = zero;
    s128 spot = owner->position;
    f32 first = smaller(zero, third);
    self->shake.time = first;
    Curve curve = func_003317FC;
    self->shake.value = amount;
    self->shake.duration = third;
    self->shake.curve = curve;
    f32 tall = owner->height;
    self->shake.to = zero;
    /* matching device: empty; keeps the owner pointer live past the height load. */
    asm("" : "+f"(amount) : "r"(owner));
    self->shake.from = amount;
    /* matching device: empty; the position is used after the shake values are stored. */
    asm("" : "+r"(spot) : "m"(self->shake.from), "f"(first), "m"(self->shake.time));
    s128 lo;
    /* matching device: as setY, with the low half built first. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(tall), "r"(spot));
    s128 hi = m2c_ee_pcpyud(spot, spot);
    s128 at = m2c_ee_pcpyld(hi, lo);
    Vec target = (Vec)m2c_ee_por(0, at);
    /* matching device: empty; keeps the store of the start value before the call. */
    asm("" : "+f"(zero) : "m"(self->shake.from));
    Vec here = (Vec)func_0047DACC(position, height);
    if (length(__builtin_mips5900_vsub(15, target, here, here)) < 30.0f) {
        height = self->height;
        here = (Vec)func_0047DACC(self->position, height);
        Vec turn = __builtin_mips5900_vsub(15, here, target, target);
        turn = normalize((Vec)setY((s128)turn, zero));
        func_00355A50(&self->facing, (s128)turn, 12.566369f);
    }
    if (!light) {
        self->push.value = __builtin_mips5900_vmulf(15, away, 0.7f, away);
        func_003319A4(&self->push, 0, curve, 0.4f);
        Handle handle;
        Name name;
#ifdef VERSION_SCPS_15096
        f32 scale = Random(1.7f, 2.0f);
#else
        f32 scale = func_0036F548(&D_00698E48, 1.7f, 2.0f);
#endif
        func_0035AB88(&name, D_0070CA10);
        s128 low = m2c_ee_ppacw_bits(scale, scale);
        s128 high = m2c_ee_ppacw_bits(zero, scale);
        s128 size = m2c_ee_ppacw(high, low);
        func_00165494(&handle, &name.lo, (Vec)middle, (Vec)size, away);
        self->state = 8;
        self->stateTime = (s32)(D_00635484 * 24.499998f * 0.016666666f);
    }
    void *model = self->models->model->target;
    func_002464B0(model, func_00246370(), 1.0f, 0.35f);
    self->elapsed = zero;
    return 1;
}
}
