/* Resets a model: no name, visible, identity world matrix, position and rotation zero, scale one, normal speed, and no
   attached objects. Field names are inferred; the padding letters mark fields with an unknown role. */
/* matching device: -mvu0-use-vf1-vf31 enables the vf0 constant. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef m2c_ee_v2di Pair;
typedef m2c_ee_v4si Words;

/* matching device: vf0 supplies zero in XYZ and one in W. */
register Vec unit asm("vf0");

struct Vec4;

extern "C" {
f32 func_0044BD5C(u128, s32) throw();
u128 func_0044BD80(u128, s32, f32) throw();
void func_0023ED6C(void *) throw();
}

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    const s32 index;

    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    f32 get() const;
    operator f32() const;
    const Lane &operator=(f32) const;
    const Lane &operator=(const Lane &o) const { return *this = (f32)o; }
    const Lane &insert(f32) const;
};

struct Vec4 {
    u128 q;
    Vec4() {}
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline f32 Lane::get() const
{
    u128 t;
    f32 f;
    /* matching device: shift the lane down with the quadword funnel shift; the nops are the helper's own padding. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    /* matching device: read the low word as a float. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}
inline Lane::operator f32() const { return func_0044BD5C(vector->q, index); }
inline const Lane &Lane::operator=(f32 value) const
{
    vector->q = func_0044BD80(vector->q, index, value);
    return *this;
}
/* The inline form of func_0044BD80. */
inline const Lane &Lane::insert(f32 value) const
{
    u128 old = vector->q;
    Pair mask, word;
    s32 shift = 16 - index * 4;
    mask = (Pair)(u128)0xFFFFFFFF;
    /* matching device: mask the float as a raw register. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: one shift amount rotates the value and its mask into the lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1" : "+r"(word), "+r"(mask) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (Pair)(u128)0);
    vector->q = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((Pair)old, mask), word);
    return *this;
}

struct Name {
    s128 lo, hi;
};

/* matching device: a row is a struct of its own, so its store does not wait for the plain quadword stores. */
struct Row {
    s128 q;
};
static inline Row MakeRow(s128 q)
{
    Row row;
    row.q = q;
    return row;
}

struct Rows {
    Row x;
    Row y;
    Row z;
    Row w;
};

struct Model {
    Name name;
    s64 mask;
    s32 hidden, pad2C;
    u8 active, pad31, unk32, cull, unk34, unk35, pad36[2];
    f32 unk38, weight;
    u8 pad40[0x10];
    Rows world;
    Vec4 position, rotation, scale;
    s128 bounds[3];
    f32 time, rate;
    s32 mode;
    void *skeleton, *unk100, *unk104, *unk108, *shadow, *overrides;
    s32 unk114, unk118;
};

static inline Name NoName()
{
    Name n;
    n.lo = 0;
    n.hi = 0;
    return n;
}

extern "C" s32 func_002678CC(Model *self)
{
    self->active = 1;
    self->weight = 0.0f;
    /* matching device: each identity row is stored before the next one is rotated out of it. */
    Pair z = (Pair)(__int128_t)0;
    Pair r3 = __builtin_mips5900_pcpyud(z, (Pair)__builtin_mips5900_prot3w((Words)unit));
    self->world.w = MakeRow((s128)r3);
    Pair r1 = __builtin_mips5900_pcpyud(r3, z);
    self->world.y = MakeRow((s128)r1);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    self->world.x = MakeRow((s128)r0);
    Words r2 = __builtin_mips5900_prot3w(r0);
    self->world.z = MakeRow((s128)r2);
    self->name = NoName();
    func_0023ED6C(self->bounds);
    self->position[0] = self->position[1] = self->position[2] = self->position[3].insert(0.0f).get();
    self->rotation[0] = self->rotation[1] = self->rotation[2] = self->rotation[3] = 0.0f;
    self->scale[0] = self->scale[1] = self->scale[2] = self->scale[3] = 1.0f;
    /* matching device: this statement order gives the retail store order. */
    self->unk114 = 1000;
    self->rate = 1.0f;
    self->mode = 0;
    self->skeleton = 0;
    self->cull = 1;
    self->unk100 = 0;
    self->unk108 = 0;
    self->unk104 = 0;
    self->time = 0.0f;
    self->shadow = 0;
    self->overrides = 0;
    self->unk32 = 0;
    self->unk34 = 1;
    self->unk118 = 1;
    self->unk35 = 1;
    self->unk38 = 1.0f;
    self->mask = -1;
    return 1;
}
