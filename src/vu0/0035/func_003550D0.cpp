/* func_003550D0: turns an arc of points once one of its points touches the scene. Every point is moved to the world
   and tested against the scene around its last height; on a hit the arc's axis becomes level and perpendicular to the
   direction to the middle of the other points, and the turn per step follows the distance the point moved. Field
   names are guesses; the layout is shared with func_00354F18. */
/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(Vec v) { return getX((Vec)__builtin_mips5900_prot3w((Words)v)); }

static inline Vec setY(u128 v, f32 y)
{
    Words xy;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, (Pair)xy);
}

static inline u128 pack(f32 x, f32 y)
{
    u128 r;
    /* matching device: pack the two scalar words directly. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}

static inline Vec vec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 hi = pack(z, w);
    u128 lo = pack(x, y);
    return (Vec)__builtin_mips5900_ppacw((Words)hi, (Words)lo);
}

/* matching device: abs.s as a helper keeps the negation of the turn rate ahead of the height difference. */
static inline f32 absolute(f32 x)
{
    f32 r;
    asm("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* matching device: the two forms differ only in the variable that receives the result, which decides its register. */
static inline Vec normalizeCopy(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inverse, d);
    return d;
}
static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    v = __builtin_mips5900_vmulf(15, v, inverse, d);
    return v;
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Vec up()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return v;
}

static inline Vec transform(Vec x, Vec y, Vec z, Vec w, Vec v)
{
    Vec t, o;
    t = __builtin_mips5900_vmulbc(15, x, v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, y, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, z, v, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, w, v, 8, o);
    return o;
}

struct Hit {
    Vec point, normal;
    s32 fields[2], index;
    u8 hit;
};

struct Point {
    Vec local;
    u128 world;
    f32 radius;
    u8 pad24[0xC];
};

struct Arc {
    Point *begin, *end;
    u8 pad8[8];
    struct { Vec x, y, z, w; } world;
    u8 pad50[0x10];
    Vec position;
    u8 pad70[0x20];
    f32 timer, duration;
    u8 pad98[4];
    f32 height;
    u8 padA0[0x10];
    Vec pivot;
    Vec axis;
    f32 angle, slowness;
    u8 padD8[4];
    u8 disabled;

    Vec toWorld(const Point *point) const { return transform(world.x, world.y, world.z, world.w, point->local); }
};

extern "C" {
f32 func_003318A0(void *, f32);
void func_00354F18(Arc *);
void func_002903B8(Hit *, Vec, Vec, s32, s32, u8, f32);
}

extern "C" void func_003550D0(Arc *self)
{
    u32 count = self->end - self->begin;
    if (count < 2 || self->disabled || func_003318A0(&self->timer, self->timer) < 0.5f)
        return;

    for (u32 i = 0; i < count; ++i) {
        Point *point = &self->begin[i];
        Vec moved = self->toWorld(point);
        u128 world = (u128)moved;
        f32 radius = point->radius;
        Hit hit;
        f32 height = getY(setY((u128)self->position, self->height));
        Vec from = add(setY(world, height), vec4(0.0f, radius + 4.0f, 0.0f, 0.0f));
        Vec to = add(moved, vec4(0.0f, 0.0f, 0.0f, 0.0f));
        func_002903B8(&hit, from, to, 0, 0, 0, radius);
        if (hit.hit) {
            /* matching device: the zero register as a vector gives the direct move to the vector unit. */
            register Vec zero asm("$0");
            Vec sum = zero;
            if (count) {
                /* matching device: the running sum starts as a copy of sum, not as a second zero. */
                asm("" : "+j"(sum));
                Vec next = sum;
                u32 j = 0;
                do {
                    if (i != j) {
                        Point *other = &self->begin[j];
                        Vec otherWorld = self->toWorld(other);
                        other->world = (u128)otherWorld;
                        next = add(next, otherWorld);
                    }
                    ++j;
                    sum = next;
                } while (j < count);
            }
            Vec toMiddle = sub(scale(sum, 1.0f / (f32)(count - 1)), (Vec)world);
            self->axis = normalize(cross(normalizeCopy(toMiddle), up()));

            f32 y = getY((Vec)world);
            f32 rate = -(0.15f / self->slowness);
            f32 distance = absolute(getY((Vec)point->world) - y);
            self->angle = rate * distance;
            if (distance < 0.2f) {
                s32 resting = getY(hit.point) - radius <= y;
                /* matching device: test the low byte, as for a flag passed through a u8. */
                if ((u8)resting)
                    self->angle = 0.0f;
            }
            func_00354F18(self);
        }
        point->world = world;
    }
}
