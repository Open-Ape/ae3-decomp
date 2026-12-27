#ifndef GAME_MODELS_SCENE_MATH_H
#define GAME_MODELS_SCENE_MATH_H

/* Calculating with four floats at once, as the sources of the scene do it. Only for them: they define register variables. */

#include "game/models/scene.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef simd::Vector Vector;
typedef simd::Floats Floats;
typedef simd::Octaword Name;
typedef Scene::LightManager LightManager;
typedef LightManager::LightRegion LightRegion;
typedef LightManager::Tree LightTree;

/* The constant vector (0, 0, 0, 1) of the vector unit. */
register Floats vf0 asm("vf0");

static inline __attribute__((always_inline)) Vector vec4(f32 x, f32 y, f32 z, f32 w)
{
    Vector v;
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    v.quad = m2c_ee_ppacw(zw, xy);
    return v;
}

/* The same with the last two lanes made first. */
static inline __attribute__((always_inline)) Vector vec4b(f32 x, f32 y, f32 z, f32 w)
{
    Vector v;
    s128 zw = m2c_ee_ppacw_bits(w, z);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    v.quad = m2c_ee_ppacw(zw, xy);
    return v;
}

extern "C" {
Vector simd_Vector_with(Vector v, s32 lane, f32 value);            /* replaces one lane */
f32 simd_Vector_get(Vector v, s32 lane);                          /* one lane */
}

/* The first lane. */
static inline f32 getX(u128 v)
{
    f32 x;
    /* matching device: a move from an integer to a float register that keeps the lower word. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(u128 v) { return getX(m2c_ee_prot3w(v)); }
static inline f32 getZ(u128 v) { return getX(m2c_ee_pcpyud(v, 0)); }

/* One lane of a vector, by its number. */
struct Lane {
    Vector *const vector;
    s32 index;

    Lane(Vector *vector, s32 index) : vector(vector), index(index) {}
    operator f32() const;
    void operator=(f32 value) const { *vector = simd_Vector_with(*vector, index, value); }
    void replace(f32 value) const;
};

inline Lane::operator f32() const
{
    u128 t;
    /* matching device: the shift by a number of bytes has no builtin; the waiting instructions are part of it. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->quad));
    return getX(t);
}

/* The same as =, which calls simd_Vector_with. */
inline void Lane::replace(f32 value) const
{
    typedef long long Longs __attribute__((vector_size(16)));
    u128 old = vector->quad;
    Longs mask, word;
    s32 shift = 16 - index * 4;
    mask = (Longs)(u128)0xFFFFFFFF;
    /* matching device: the float goes into the mask as it is, without a register of its own. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: turns the value and its mask by the same number of bytes; there is no builtin. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1" : "+r"(word), "+r"(mask) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (Longs)(u128)0);
    vector->quad = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((Longs)old, mask), word);
}

static inline const Lane lane(const Vector &v, s32 index) { return Lane(const_cast<Vector *>(&v), index); }
static inline Lane lane(Vector &v, s32 index) { return Lane(&v, index); }

static inline Vector operator+(const Vector &a, const Vector &b)
{
    Floats sum;
    Vector v;
    sum = __builtin_mips5900_vadd(15, (Floats)a.quad, (Floats)b.quad, sum);
    v = sum;
    return v;
}

static inline Vector operator-(const Vector &a, const Vector &b)
{
    Floats difference;
    Vector v;
    difference = __builtin_mips5900_vsub(15, (Floats)a.quad, (Floats)b.quad, difference);
    v = difference;
    return v;
}

static inline Vector operator*(const Vector &a, f32 factor)
{
    Floats product;
    Vector v;
    product = __builtin_mips5900_vmulf(15, (Floats)a.quad, factor, product);
    v = product;
    return v;
}

static inline Vector smaller(const Vector &a, const Vector &b)
{
    Floats least;
    Vector v;
    least = __builtin_mips5900_vmini(15, (Floats)a.quad, (Floats)b.quad, least);
    v = least;
    return v;
}

static inline Vector greater(const Vector &a, const Vector &b)
{
    Floats most;
    Vector v;
    most = __builtin_mips5900_vmax(15, (Floats)a.quad, (Floats)b.quad, most);
    v = most;
    return v;
}

/* What is behind the point of each lane. */
static inline Vector fraction(const Vector &a)
{
    Floats number, whole, rest;
    Vector v;
    number = __builtin_mips5900_vftoi0(15, (Floats)a.quad, number);
    whole = __builtin_mips5900_vitof0(15, number, whole);
    rest = __builtin_mips5900_vsub(15, (Floats)a.quad, whole, rest);
    v = rest;
    return v;
}

/* Both halves of the two names are the same. */
static inline bool operator==(const Name &a, const Name &b) { return sameName(a.lo, b.lo) && sameName(a.hi, b.hi); }

#endif
