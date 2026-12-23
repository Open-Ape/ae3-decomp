#include "game/entity/BulletEntity_006A4030.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector operations. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

static inline Vec dot3(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

/* matching device: extract the low word of a vector as a scalar. */
static inline f32 getX(Vec v)
{
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

struct Matrix {
    union { Vec row[4]; s128 packed[4]; };
};

struct Frame { u128 row[4]; };
static inline Vec transform(const Frame &m, Vec v)
{
    Vec r = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[2], v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[3], v, 8, v);
}

/* matching device: the quadword type here differs from the definition; the register use is the same. */
extern "C" s128 func_0044C3C8(Vec, f32);
static inline s128 rotation(Vec a, Vec b)
{
    f32 dot = getX(dot3(a, b));
    Vec axis = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    f32 scale = __builtin_sqrtf((dot + 1.0f) * 2.0f);
    return func_0044C3C8(__builtin_mips5900_vmulf(15, axis, 1.0f / scale, axis), scale * 0.5f);
}

static inline s128 setW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

/* 1 when all four words are zero. */
static inline s32 isZero(s128 value)
{
    u64 different = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(value, 0));
    s32 same;
    /* matching device: test all four packed lanes with one unsigned comparison. */
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(different));
    return same;
}

/* The same test reduced with a branch. */
static inline s64 isZeroLow(s128 value)
{
    u64 bits = m2c_ee_ppach(0, m2c_ee_pceqw(value, 0));
    u64 different;
    /* matching device: keep the inversion separate so the branch can pair with a store. */
    asm("nor %0,$0,%1" : "=r"(different) : "r"(bits));
    s64 same = 0;
    if (different == 0) {
        same = 1;
        bits = 0; /* matching device: defer the zero-test conversion until after combine. */
    }
    return same;
}

/* matching device: the text is bytes, so copying it does not wait for the vector loads of the caller. */
struct Name {
    char text[32];
    m2c_ee_v4si &lo() { return *(m2c_ee_v4si *)&text[0]; }
    m2c_ee_v4si &hi() { return *(m2c_ee_v4si *)&text[16]; }
    const m2c_ee_v4si &lo() const { return *(const m2c_ee_v4si *)&text[0]; }
    const m2c_ee_v4si &hi() const { return *(const m2c_ee_v4si *)&text[16]; }
    bool empty() const
    {
        return isZeroLow((s128)lo()) && isZero((s128)hi());
    }
    void clear()
    {
        lo() = (m2c_ee_v4si)(s128)0;
        hi() = (m2c_ee_v4si)(s128)0;
    }
} __attribute__((aligned(16)));

struct Handle { s16 index, generation; } __attribute__((packed, aligned(2)));
struct Slot { union { Handle handle; s32 word; }; } __attribute__((aligned(16)));
static inline bool modelEmpty(const BulletParams *params)
{
    const Name &model = (const Name &)params->model;
    return isZero((s128)model.lo()) && isZero((s128)model.hi());
}

extern "C" {
extern Matrix D_0072DD10;
extern Frame D_0072DD50;
s128 func_0044BD3C(f32, f32, f32, f32);
/* matching device: the definition uses other argument or result types; the register use is the same. */
void *func_00165494(Handle *, Name *, s128, s128, s128);
void func_00441F40(Matrix *);
s32 func_001651E4(Handle *);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
void func_0015E104(Matrix *, s128, s128);
void *func_001652A8(Handle *);
void func_0015DF6C(void *, const Matrix *);
}

/* matching device: keep the two halfword stores and the whole-word transfer. */
static inline __attribute__((always_inline)) void effect(Slot &out, Slot &tmp, Name &name, Name &arg,
                                                       const Name &key, s128 position, s128 direction)
{
    name = key;
    arg.clear();
    if (name.empty()) {
        out.handle.generation = out.handle.index = -1;
    } else {
        arg = name;
        s128 size = func_0044BD3C(1.0f, 1.0f, 1.0f, 0.0f);
        func_00165494(&tmp.handle, &arg, position, size, direction);
        out.word = tmp.word;
    }
}

extern "C" {
extern const char D_006BB7B8[], D_006BB7C0[], D_006BB7D0[];
extern const u8 BulletEntity_006A4030_vtable[];
extern u64 D_006A2F28;
extern u8 D_006305D8;
void Entity_construct_base(BulletEntity_006A4030 *, const char *, s32, void *, s32);
s32 func_001D4374();
/* matching device: the definition uses other argument or result types; the register use is the same. */
void *func_00246F88(const char *, s32);
void Octaword_fromText(Name *, const char *);
/* matching device: the definition uses other argument or result types; the register use is the same. */
BulletParams *func_001D4330(void *, Name *);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
Vec func_00359D08();
void func_00458580(void **, void *);
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
/* matching device: the definition uses other argument or result types; the register use is the same. */
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
void func_0010647C(Matrix *, s128);
f32 fastSin(f32);
f32 fastCos(f32);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
Matrix *func_004585E0(Matrix *, s128);
void *func_00281870();
/* matching device: the definition uses other argument or result types; the register use is the same. */
void *func_0028197C(void *, Name *);
void *func_0027F8CC(void *, const Name *, Matrix *, s32);
}

static inline void translation(Matrix &m, Matrix &tmp, s128 point)
{
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)point, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 z = 0;
    s128 y = m2c_ee_pcpyud(m2c_ee_pcpyud(z, m2c_ee_prot3w((s128)unit)), z);
    s128 x = m2c_ee_prot3w(y);
    s128 z2 = m2c_ee_prot3w(x);
    m.packed[0] = tmp.packed[0] = x;
    m.packed[1] = tmp.packed[1] = y;
    m.packed[2] = tmp.packed[2] = z2;
    m.row[3] = tmp.row[3] = w;
}

static inline void yaw(Matrix &m, Matrix &tmp, f32 angle)
{
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 x = func_0044BD3C(c, 0.0f, -s, 0.0f);
    s128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.packed[0] = tmp.packed[0] = x;
    m.packed[1] = tmp.packed[1] = y;
    m.packed[2] = tmp.packed[2] = z;
    m.packed[3] = tmp.packed[3] = w;
}

/* matching device: (s128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
extern "C" void BulletEntity_006A4030_construct(BulletEntity_006A4030 *self, void *context, const char *key,
                              s128 point, s128 vector, s32 filter)
{
    Name arg;
    Matrix result, turned, placed, world, translate, facing, spin, scale, tmp;
    Name name;
    Slot first, second;
    void *silent;

    Entity_construct_base(self, D_006BB7B8, 0x130, context, 7);
    *(const void **)self = BulletEntity_006A4030_vtable;
    self->link.shot = 0;
    self->link.params = 0;
    self->link.event = 0;
    self->link.target = 0;
    self->link.listener = 0;
    self->source = (Entity *)filter;
    u64 serial = D_006A2F28++;
    self->serial = serial;
    ((Handle *)self->trail)->generation = ((Handle *)self->trail)->index = -1;

    void *manager = func_00246F88(D_006BB7C0, func_001D4374());
    Octaword_fromText(&arg, key);
    self->params = func_001D4330(manager, &arg);
    self->ownParams = 0;
    Vec localPosition = transform(D_0072DD50, (Vec)point);
    Vec localVector = transform(D_0072DD50, (Vec)vector);
    s128 p = (s128)localPosition;
    s128 v = (s128)localVector;
    Vec offset = func_00359D08();
    (s128 &)self->previous = (s128 &)self->location = p;
    Vec scaled = __builtin_mips5900_vmulf(15, offset, 15.0f, offset);
    self->aimOffset = (simd::Vector)setW((s128)scaled, 0.0f);
    Vec face = __builtin_mips5900_vmul(15, (Vec)v, (Vec)v, (Vec)v);
    face = __builtin_mips5900_vaddbc(11, face, face, 2, face);
    face = __builtin_mips5900_vaddbc(15, face, face, 4, face);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, face, 1));
    face = __builtin_mips5900_vmulf(15, (Vec)v, inv, face);
    f32 speed = self->params->speed;
    self->angle = 0.0f;
    self->timeLeft = self->params->lifetime;
    self->direction = face;
    self->velocity = __builtin_mips5900_vmulf(15, face, speed, face);
    Vec forward = (Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 0.0f);
    self->orientation = (simd::Vector)rotation(forward, face);
    (s128 &)self->position = p;

    arg.clear();
    if (modelEmpty(self->params)) {
        self->model = 0;
    } else {
        s128 pos = (s128)self->location;
        func_00441F40(&facing);
        translation(translate, facing, pos);
        func_00441F40(&world);
        func_00441F70(&world, &D_0072DD10, &translate);
        func_0010647C(&facing, (s128)self->direction);
        func_00441F40(&placed);
        func_00441F70(&placed, &world, &facing);
        f32 angle = self->angle;
        func_00441F40(&scale);
        yaw(spin, scale, angle);
        func_00441F40(&turned);
        func_00441F70(&turned, &placed, &spin);
        f32 factor = self->params->scale;
        func_00441F40(&tmp);
        scale = *func_004585E0(&tmp, func_0044BD3C(factor, factor, factor, 0.0f));
        func_00441F40(&result);
        func_00441F70(&result, &turned, &scale);
        void *store = func_00281870();
        Octaword_fromText(&name, D_006BB7D0);
        self->model = func_0027F8CC(func_0028197C(store, &name), (const Name *)&self->params->model, &result, 0);
    }

    /* matching device: pass the initial effect position through s0. */
    register s128 location asm("s0") = (s128 &)self->location;
    s128 heading = (s128 &)self->direction;
    effect(first, second, name, arg, (const Name &)self->params->startEffect, location, heading);
    if (!D_006305D8) {
        s128 position = (s128)self->location;
        name = (const Name &)self->params->startSound;
        arg.clear();
        if (name.empty()) {
            /* matching device: prepare the null argument before the silent result address. */
            register void *none asm("a1") = 0;
            func_00458580(&silent, none);
        } else {
            func_0036252C(&name, position, 64, 64, 0, 0, 0, 1.0f);
        }
        D_006305D8 = 1;
    }
    Handle *handle = (Handle *)self->trail;
    effect(second, first, name, arg, (const Name &)self->params->trailEffect, (s128)self->location, (s128 &)self->direction);
    *handle = second.handle;
    if (func_001651E4(handle)) {
        func_00441F40(&tmp);
        func_0015E104(&tmp, (s128)self->direction, (s128)self->location);
        func_0015DF6C(func_001652A8(handle), &tmp);
    }
    self->hitTest = 0;
    self->hitWall = 0;
    self->active = 1;
}
