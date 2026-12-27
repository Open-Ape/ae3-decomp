#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the unit numerator of the reciprocal square root. */
register Vec unit asm("vf0");

namespace {

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 f) { return __builtin_mips5900_vmulf(15, a, f, a); }

static inline Vec normalize(Vec v)
{
    Vec sq = __builtin_mips5900_vmul(15, v, v, v);
    sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
    sq = __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
    sq = __builtin_mips5900_vmulf(15, v, inv, v);
    return sq;
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word as float bits. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 length(Vec v)
{
    v = __builtin_mips5900_vmul(15, v, v, v);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    return __builtin_sqrtf(getX(v));
}

/* Layouts inferred from the field accesses below. */
struct Hit {
    Vec point, normal;
    s32 fields[3];
    u8 hit;
};
/* A point whose height is kept apart from its position. */
struct Point {
    s128 position;
    u8 pad10[0x2C];
    f32 height;
    u8 pad40[0x20];
    Vec at() const { return (Vec)setY(position, height); }
};
struct Rig {
    f32 base, f4, f8, height, time, duration, f18, distance, speed;
};
struct Camera {
    u8 pad[0x10];
    Point points[4];
    u8 pad190[0x74];
    Rig rig;
};
struct Action {
    u8 pad[0x60];
    f32 distance, lift;
    u8 pad68[0xCC];
    f32 left;
};

}

extern "C" {
void LineHit_construct(Hit *, s128, s128, s32, s32, u8);

/* Raises the camera when the way to its target is blocked close to the wall. */
void CatchAction_setCameraDistance(Action *self, Camera *camera)
{
    Rig *rig = &camera->rig;
    /* matching device: hold the lift in f0, which leaves f1 to the base height. */
    register f32 lift asm("$f0") = self->lift;
    f32 height = camera->rig.base + lift;
    f32 distance = self->distance;
    f32 speed = 0.3f;
    if (self->left < 0.6f) {
        Vec from = add(add(camera->points[2].at(), camera->points[3].at()), (Vec)m2c_ee_vec4_bits(0.0f, 12.0f, 0.0f, 0.0f));
        Vec to = add(camera->points[0].at(), camera->points[1].at());
        Hit hit;
        LineHit_construct(&hit, (s128)from, (s128)to, 0, 1, 0);
        if (hit.hit) {
            Vec step = scale(normalize(sub(to, from)), 3.0f);
            Vec point = hit.point;
            Vec before = sub(point, step);
            Vec after = add(point, step);
            Hit back;
            LineHit_construct(&back, (s128)before, (s128)after, 0, 4, 0);
            f32 least = 15.0f;
            if (back.hit) {
                distance = length(sub(point, from));
                distance = distance >? least;
                if (distance < 40.0f) {
                    camera->rig.time = 0.0f;
                    camera->rig.duration = 0.0f;
                    height += 40.0f - distance;
                }
                speed = 0.02f;
            }
        }
    }
    rig->distance = distance;
    rig->speed = speed;
    rig->height = height;
}
}
