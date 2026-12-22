/* matching device: the folder enables the VU0 vector registers. */
#include "common.h"
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));
/* matching device: vf0.w supplies the numerator of the reciprocal square root. */
register Vec unit asm("vf0");

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the four lanes in the game's order. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}
/* matching device: the result starts unset so each operand gets its own register transfer. */
static inline u128 Add(u128 a, u128 b)
{
    Vec o;
    o = __builtin_mips5900_vadd(15, (Vec)a, (Vec)b, o);
    return (u128)o;
}

static inline u128 Sub(u128 a, u128 b)
{
    Vec o;
    o = __builtin_mips5900_vsub(15, (Vec)a, (Vec)b, o);
    return (u128)o;
}

static inline u128 Scale(u128 a, f32 s)
{
    Vec o;
    o = __builtin_mips5900_vmulf(15, (Vec)a, s, o);
    return (u128)o;
}

static inline u128 SetY(u128 v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}
static inline Vec Normalize(u128 a)
{
    Vec v = (Vec)a;
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    /* matching device: the unit vector takes the input's register. */
    v = __builtin_mips5900_vmulf(15, v, inv, v);
    return v;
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

/* Layouts inferred from the fields used here. */
struct Name { u128 lo, hi; };
struct Handle { u16 id, generation; };
struct Resource { virtual ~Resource(); };
struct Item { u8 pad0[0x5C]; Resource *resource; };
struct Stage { u8 pad0[0x3D0]; u8 sounds[4]; };
struct Rack { u8 pad0[4]; Stage *stage; u8 pad8[0x34]; Item *items[4]; };
struct Model { u8 pad0[8]; void *scene; u8 padC[8]; f32 f14, f18, f1C; };
struct Part { u8 pad0[4]; Model *model; };
struct Other { u8 pad0[0x30]; u128 point; u8 pad40[8]; s32 kind; };
struct Damage { u8 pad0[0x20]; f32 amount; };
struct State {
    u8 pad0[0x58];
    Rack *rack;
    Part *part;
    u8 pad60[0x10];
    u128 position;
    u8 pad80[0x2C];
    f32 height;
    u8 padB0[0x2A4];
    s32 mode;
    s32 index;
    u8 pad35C[0x14];
    s32 count;
    f32 delay;
};

extern "C" {
extern u8 D_00698E48[];
f32 func_0036F548(void *, f32, f32);
void func_0035AB88(Name *, const char *);
/* matching device: the direction is passed as a float vector and the result is unused; the
   definition takes integer quadwords and returns the handle. */
void func_00165494(Handle *, const Name *, u128, u128, Vec);
/* matching device: the position is passed as an integer quadword and the result is unused. */
void func_00165578(Handle *, const Name *, u128);
void func_00349B50(void *, const char *);
void func_0020AF68(Item *);
u128 func_0047DACC(u128, f32);
s32 func_002460BC();
void func_002464B0(void *, s32, f32, f32);

static inline void Release(Rack *rack, s32 index)
{
    Item *item = rack->items[index];
    if (item) {
        if (item->resource) {
            delete item->resource;
            item->resource = NULL;
        }
        func_0020AF68(item);
        rack->items[index] = NULL;
    }
}

s32 func_0032F3E0(State *self, Other *other, s32, Damage *damage)
{
    if (!other || (void *)other == (void *)self || other->kind == 2 || self->mode == 3
        || self->delay > 0.0f || damage->amount == 0.0f)
        return 0;

    Handle effect;
    u128 head = Add(SetY(self->position, self->height), Pack(0.0f, 10.0f, 0.0f, 0.0f));
    u128 middle = Scale(Add(head, other->point), 0.5f);
    Vec dir = Normalize(Sub(head, middle));
#ifdef VERSION_SCPS_15096
    f32 size = Random(1.0f, 1.2f);
#else
    f32 size = func_0036F548(D_00698E48, 1.0f, 1.2f);
#endif
    Name name;
    func_0035AB88(&name, "fx_pl_com_Damage1");
    func_00165494(&effect, &name, middle, Pack(size, size, size, 0.0f), dir);
    func_00349B50(self->rack->stage->sounds, "COM2_Damage_PC_S");
    if (--self->count <= 0) {
        Release(self->rack, self->index);
        func_00349B50(self->rack->stage->sounds, "COM3_MJ_Damage");
        func_0035AB88(&name, "fx_pl_nin_smoke1");
        func_00165578(&effect, &name, Add(func_0047DACC(self->position, self->height), Pack(0.0f, 10.0f, 0.0f, 0.0f)));
        return 1;
    }
    self->delay = 1.5f;
    Model *model = self->part->model;
    void *scene = model->scene;
    model->f14 = 1.5f;
    model->f1C = 2.0f;
    model->f18 = 4.0f;
    func_002464B0(scene, func_002460BC(), 1.0f, 1.0f);
    return 1;
}
}
