/* Adds the light of one volume to the light set that a model is drawn with, scaled by how far the point is
   inside the volume. The meaning of the lists is inferred from the fields that are copied. */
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
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    u128 t;
    /* matching device: the lane is shifted down with the quadword funnel shift; the nops are the
       padding the game's lane helper carries before the shift amount is set. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    f32 f;
    /* matching device: the sll keeps the lane sign-extended in a general register. */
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

template <class T> struct Vector {
    void *allocator;
    T *start;
    T *finish;
    T *limit;
    T &operator[](u32 n) { return start[n]; }
};

struct Light {
    void *vtable;
    u8 pad04[0x2C];
    Vec4 color;
    bool disabled;
    u8 pad41[3];
    u32 mask;
    u8 pad48[8];
};
struct DirectionLight : Light { Vec4 direction; };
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

/* The lights that affect one model; each list holds up to four. */
struct LightSet {
    struct Direction { Vec4 direction, color; };
    struct Point { Vec4 position, color; };
    struct Spot { Vec4 position, color, direction; };
    struct Cone { Vec4 direction, position, color; f32 inner, outer; };

    u32 mask;
    u8 pad04[0xC];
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

struct Volume {
    u8 pad00[0x74];
    s32 light; /* The kind in bits 12-15 and the index in bits 0-11. */
};

extern "C" f32 func_0027B164(Volume *, Vec4);

extern "C" void func_0027AA30(LightGroup *group, Volume *volume, LightSet *out, Vec4 point)
{
    f32 weight = func_0027B164(volume, point);
    if (!(weight > 0.0f)) return;
    s32 index = volume->light & 0xFFF;
    s32 kind = volume->light & 0xF000;
    switch (kind) {
    case 0x1000: {
        Light &light = group->ambients[index];
        if (light.disabled) break;
        if (!(light.mask & out->mask)) break;
        out->ambient = out->ambient + light.color * weight;
        break;
    }
    case 0x2000: {
        DirectionLight &light = group->directions[index];
        if (light.disabled) break;
        if (!(light.mask & out->mask)) break;
        s32 n = out->directionCount;
        if (n >= out->directionLimit) break;
        out->directions[n].direction = light.direction;
        out->directions[n].color = light.color * weight;
        out->directionCount = n + 1;
        break;
    }
    case 0x3000: {
        PointLight &light = group->points[index];
        if (light.disabled) break;
        if (!(light.mask & out->mask)) break;
        s32 n = out->pointCount;
        if (n >= out->pointLimit) break;
        f32 radius = light.position[3];
        out->points[n].position = light.position;
        out->points[n].color = light.color * (radius * radius) * weight;
        out->pointCount = n + 1;
        break;
    }
    case 0x4000: {
        SpotLight &light = group->spots[index];
        if (light.disabled) break;
        if (!(light.mask & out->mask)) break;
        s32 n = out->spotCount;
        if (n >= out->spotLimit) break;
        out->spots[n].position = light.position;
        out->spots[n].color = light.color * weight;
        out->spots[n].direction = light.direction * weight;
        out->spotCount = n + 1;
        break;
    }
    case 0x5000: {
        ConeLight &light = group->cones[index];
        if (light.disabled) break;
        if (!(light.mask & out->mask)) break;
        s32 n = out->coneCount;
        if (n >= out->coneLimit) break;
        out->cones[n].direction = light.direction;
        out->cones[n].inner = light.inner;
        out->cones[n].position = light.position;
        out->cones[n].color = light.color;
        out->cones[n].outer = light.outer;
        out->coneCount = n + 1;
        break;
    }
    }
}
