/* Copies the enabled lights of a group into the light set that a model is drawn with. The meaning of the
   lists is inferred from the fields that are copied. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct Vec4;

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    s32 index;

    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;

    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    Vec4(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: pack the scalar pairs before joining them into one quadword. */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
    }
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    u128 t;
    /* matching device: the lane is shifted down with the quadword funnel shift; the nops are the
       padding the game's lane helper carries before the shift amount is set. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

static inline Vec4 operator*(const Vec4 &a, f32 s)
{
    v4sf o;
    o = __builtin_mips5900_vmulf(15, (v4sf)a.q, s, o);
    return Vec4((u128)o);
}

static inline Vec4 Min(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vmini(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

/* The library's vector, reduced to the members used here. */
template <class P> struct Iterator {
    P current;

    explicit Iterator(const P &p) : current(p) {}
    const P &base() const { return current; }
};

template <class P> static inline s32 operator-(const Iterator<P> &a, const Iterator<P> &b)
{
    return a.base() - b.base();
}

template <class T> struct Vector {
    typedef Iterator<T *> iterator;
    typedef Iterator<const T *> const_iterator;

    void *allocator;
    T *start;
    T *finish;
    T *limit;

    const_iterator begin() const { return const_iterator(start); }
    const_iterator end() const { return const_iterator(finish); }
    u32 size() const { return u32(end() - begin()); }
    T &operator[](u32 n) { return start[n]; }
};

struct Light {
    void *vtable;
    u8 pad04[0x2C];
    Vec4 color;
    bool disabled;
    u8 pad41[0xF];
};
struct DirectionLight : Light { Vec4 direction; };
/* The last lane of the position is the radius. */
struct PointLight : Light { Vec4 position; };
struct SpotLight : Light { Vec4 position, direction; };
struct ConeLight : Light { Vec4 position, direction; f32 inner, outer; };

struct LightGroup {
    Vector<DirectionLight> directions;
    Vector<PointLight> points;
    Vector<SpotLight> spots;
    Vector<Light> ambients;
    Vector<ConeLight> cones;
};

struct LightSet {
    struct Direction { Vec4 direction, color; };
    struct Point { Vec4 position, color; };
    struct Spot { Vec4 position, color, direction; };
    struct Cone { Vec4 direction, position, color; f32 inner, outer; };

    u8 pad00[0x10];
    Vec4 ambient;
    u8 pad20[0x10];
    Direction directions[4];
    s32 directionCount, directionLimit;
    Point points[4];
    s32 pointCount, pointLimit;
    Spot spots[4];
    s32 spotCount, spotLimit;
    Cone cones[4];
    s32 coneCount, coneLimit;
};

extern "C" s32 func_0027A9C0(LightSet *);

extern "C" void func_0027C614(LightGroup *group, LightSet *out)
{
    out->ambient = Vec4(0.0f, 0.0f, 0.0f, 0.0f);
    for (s32 i = 0; i < (s32)group->ambients.size(); i++) {
        if (group->ambients[i].disabled) continue;
        /* The game adds the first ambient light each time, not the one it tested. */
        out->ambient = out->ambient + group->ambients[0].color;
    }
    out->ambient = Min(out->ambient, Vec4(2.0f, 2.0f, 2.0f, 1.0f));

    s32 directionCount = 0;
    for (s32 i = 0; i < (s32)group->directions.size(); i++) {
        if (i >= out->directionLimit) break;
        DirectionLight &light = group->directions[i];
        if (light.disabled) continue;
        out->directions[directionCount].direction = light.direction;
        out->directions[directionCount].color = light.color;
        directionCount++;
    }
    out->directionCount = directionCount;

    s32 pointCount = 0;
    for (s32 i = 0; i < (s32)group->points.size(); i++) {
        if (i >= out->pointLimit) break;
        PointLight &light = group->points[i];
        if (light.disabled) continue;
        f32 radius = light.position[3];
        out->points[pointCount].position = light.position;
        out->points[pointCount].color = light.color * (radius * radius);
        pointCount++;
    }
    out->pointCount = pointCount;

    s32 spotCount = 0;
    for (s32 i = 0; i < (s32)group->spots.size(); i++) {
        if (i >= out->spotLimit) break;
        SpotLight &light = group->spots[i];
        if (light.disabled) continue;
        out->spots[spotCount].position = light.position;
        out->spots[spotCount].color = light.color;
        out->spots[spotCount].direction = light.direction;
        spotCount++;
    }
    out->spotCount = spotCount;

    s32 coneCount = 0;
    for (s32 i = 0; i < (s32)group->cones.size(); i++) {
        if (i >= out->coneLimit) break;
        ConeLight &light = group->cones[i];
        if (light.disabled) continue;
        out->cones[coneCount].direction = light.direction;
        out->cones[coneCount].inner = light.inner;
        out->cones[coneCount].position = light.position;
        out->cones[coneCount].outer = light.outer;
        out->cones[coneCount].color = light.color;
        coneCount++;
    }
    out->coneCount = coneCount;

    func_0027A9C0(out);
}
