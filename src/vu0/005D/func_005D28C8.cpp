#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 for the transform and normalization. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

static inline s32 equal(s128 a, s128 b)
{
    u64 mask = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: reduce the packed comparison to one flag. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(mask));
    return result;
}

struct Name { s128 a, b; };
struct Matrix { Vec row[4]; };
struct Point { u8 pad[0x20]; s128 position; };
struct Actor { u8 pad[0x30]; s128 position; };
struct Player {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual s32 matrix(s128, Matrix *);
};
struct Action {
    u8 pad[0x50];
    Name effect, from, to;

    bool isFrom(const Name &key) const { return equal(from.a, key.a) && equal(from.b, key.b); }
    bool isTo(const Name &key) const { return equal(to.a, key.a) && equal(to.b, key.b); }
    bool isEffect(const Name &key) const { return equal(effect.a, key.a) && equal(effect.b, key.b); }
};
struct Work {
    Name result, key;
    Matrix m;
    Name codes[6];
};

extern "C" {
extern void *D_00649D60;
extern u8 D_00698E48[];
extern s128 D_007177F0;
extern const char D_00717718[], D_00717800[], D_00717808[], D_00717810[], D_00717820[];
extern const char D_00717840[], D_00717868[], D_00717878[], D_00717890[], D_007178A0[];
extern const char D_007178B0[], D_007178C0[], D_007178E0[], D_007178E8[], D_007178F8[];
void Octaword_fromText(Name *, const char *);
Point *func_0027240C(void *, const Name *);
Actor *entities_find_0020B130(const Name *);
void func_00441F40(Matrix *);
Player *getPlayer();
void *MissileEntity_create(Name *, const Name *, s128, Vec, Player *, s32);
void *GrenadeEntity_create(Name *, const Name *, s128, s128);
void *BulletEntity_006AEAB8_create(Name *, const Name *, s128, Vec, void *);
void *BananaTrapEntity_create(Name *, const char *, s128, s128, void *);
f32 func_004748AC(Vec, Vec);
f32 func_0036F4D4(void *);
f32 fastCos(f32);
f32 fastSin(f32);
void *func_001E11E8(const char *);
void *func_003704E8(void *);
void func_001E0D74(void *, const char *, ...);
}

/* matching device: load matrix rows in order. */
static inline s128 origin(const volatile Matrix &m)
{
    Vec row0 = m.row[0];
    /* matching device: keep the row load adjacent to its multiply. */
    asm("" : "+j"(row0));
    Vec t = __builtin_mips5900_vmulbc(15, row0, unit, 1, row0);
    Vec row1 = m.row[1];
    /* matching device: keep the row load adjacent to its multiply. */
    asm("" : "+j"(row1));
    t = __builtin_mips5900_vmaddbc(15, t, row1, unit, 2, t);
    Vec row2 = m.row[2];
    /* matching device: keep the row load adjacent to its multiply. */
    asm("" : "+j"(row2));
    t = __builtin_mips5900_vmaddbc(15, t, row2, unit, 4, t);
    Vec row3 = m.row[3];
    Vec result = __builtin_mips5900_vmaddbc(15, t, row3, unit, 8, t);
    /* matching device: keep the translation separate from the result. */
    asm("" : : "j"(row3));
    return (s128)result;
}

static inline Vec delta(s128 end, s128 start)
{
    return __builtin_mips5900_vsub(15, (Vec)end, (Vec)start, (Vec)end);
}

static inline Vec normalize(Vec v)
{
    Vec m = __builtin_mips5900_vmul(15, v, v, v);
    m = __builtin_mips5900_vaddbc(11, m, m, 2, m);
    m = __builtin_mips5900_vaddbc(15, m, m, 4, m);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, m, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline s128 point(s128 v)
{
    s128 zw = m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, v));
    return m2c_ee_pcpyld(zw, v);
}

static inline f32 low(s128 v)
{
    f32 x;
    /* matching device: extract the low lane before passing it to the FPU. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline bool isDirected(Action *self, Work &work)
{
    return (Octaword_fromText(&work.codes[1], D_00717878), self->isEffect(work.codes[1])) ||
           (Octaword_fromText(&work.codes[2], D_00717890), self->isEffect(work.codes[2])) ||
           (Octaword_fromText(&work.codes[3], D_007178A0), self->isEffect(work.codes[3])) ||
           (Octaword_fromText(&work.codes[4], D_007178B0), self->isEffect(work.codes[4]));
}

extern "C" bool func_005D28C8(Action *self)
{
    Work work;
    work.result.a = 0;
    work.result.b = 0;
    s128 start = (s128)unit;
    s128 end = (s128)unit;
    const Name *from = &self->from;
    Octaword_fromText(&work.key, D_00717800);
    if (self->isFrom(work.key)) {
        start = (s128)unit;
    } else {
        Point *point = func_0027240C(D_00649D60, from);
        if (point) {
            start = point->position;
        } else {
            Actor *actor = entities_find_0020B130(from);
            if (actor)
                start = actor->position;
        }
    }

    const Name *to = &self->to;
    Octaword_fromText(&work.key, D_00717808);
    if (self->isTo(work.key)) {
        func_00441F40(&work.m);
        getPlayer()->matrix(D_007177F0, &work.m);
        end = origin(work.m);
    } else {
        Point *point = func_0027240C(D_00649D60, to);
        if (point) {
            end = point->position;
        } else {
            Actor *actor = entities_find_0020B130(to);
            if (actor)
                end = actor->position;
        }
    }

    void *effect = 0;
    Octaword_fromText(&work.key, D_00717810);
    const Name *name = &self->effect;
    if (self->isEffect(work.key)) {
        Vec dir = normalize(delta(end, start));
        effect = MissileEntity_create(&work.result, name, start, dir, getPlayer(), 0);
    } else if ((Octaword_fromText(&work.codes[0], D_00717868), self->isEffect(work.codes[0]))) {
        effect = GrenadeEntity_create(&work.result, name, point(start), point(end));
    } else {
        bool directed = isDirected(self, work);
        if (directed) {
            Vec dir = normalize(delta(end, start));
            effect = BulletEntity_006AEAB8_create(&work.result, name, start, dir, 0);
            func_001E0D74(func_003704E8(func_001E11E8(D_00717718)), D_007178C0,
                          low(start), low(m2c_ee_prot3w(start)), low(m2c_ee_pcpyud(start, 0)));
        } else if ((Octaword_fromText(&work.codes[5], D_007178E0), self->isEffect(work.codes[5]))) {
            f32 y = 10.0f;
            Vec d = delta(end, start);
            f32 radius = __builtin_sqrtf(func_004748AC(d, d));
            f32 angle = 2.0f * func_0036F4D4(D_00698E48) * 3.1415927f;
            f32 x = radius * fastCos(angle);
            f32 z = radius * fastSin(angle);
            effect = BananaTrapEntity_create(&work.result, D_007178E8, start, m2c_ee_vec4_bits(x, y, z, 0), 0);
            func_001E0D74(func_003704E8(func_001E11E8(D_00717718)), D_007178F8,
                          low(start), low(m2c_ee_prot3w(start)), low(m2c_ee_pcpyud(start, 0)));
        }
    }

    /* matching device: recompute the name for the status log. */
    asm("" : "+r"(self));
    if (!effect) {
        const Name *key = &self->effect;
        func_001E0D74(func_003704E8(func_001E11E8(D_00717718)), D_00717820, key);
    } else {
        const Name *key = &self->effect;
        func_001E0D74(func_003704E8(func_001E11E8(D_00717718)), D_00717840, key);
    }
    return true;
}
