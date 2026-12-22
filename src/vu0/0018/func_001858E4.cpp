/* matching device: -mvu0-use-vf1-vf31 enables vector operations. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline f32 Dot(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vmul(15, a, b, a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    f32 x;
    /* matching device: extract the low word of the dot product. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 GetW(s128 v)
{
    f32 w;
    /* matching device: extract the rotated W lane as a float. */
    asm("sll %0,%1,0" : "=r"(w) : "r"(m2c_ee_prot3w(m2c_ee_pcpyud(v, 0))));
    return w;
}

/* matching device: name the result as a second output so that clearing it stays after the comparison. */
#define DIFFERENT(a, b, result) __extension__ ({ \
    s64 bits_ = ~(s64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b)); \
    s64 different_; \
    asm("sltu %0,$0,%2" : "=r"(different_), "=r"(result) : "r"(bits_)); \
    different_; \
})

struct Point { Vec position, delta; };
struct Pose {
    Point points[12];
    s128 center, previous, plane;
    f32 size;
    u8 pad1B4[0x18];
    u16 contacts, turns;
};

struct Hit {
    Vec point, normal;
    u8 pad20[0xC];
    bool found;
    u8 pad2D[0x33];
};

extern "C" {
void func_002903B8(Hit *, s128, s128, s32, s32, u8, f32);
s128 func_0044C3C8(s128, f32);
}

/* Sweeps the center and returns a mask of the points behind the plane that was hit. */
extern "C" s32 func_001858E4(Pose *self, Pose *other, bool swap, s32 owner, u8 mode)
{
    s32 result = 0;
    s32 mask = 0;
    Hit hit;
    s128 to = self->center, from = self->previous;
    func_002903B8(&hit, from, to, owner, 0, mode, self->size);
    if (hit.found) {
        self->plane = func_0044C3C8((s128)hit.normal, -Dot(hit.normal, hit.point));
        s64 different = DIFFERENT(self->plane, m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f), result);
        result = 0;
        if (different) {
            for (s32 i = 0; i < 12; ++i) {
                Vec point = Add(self->points[i].position, (Vec)self->center);
                s128 plane = self->plane;
                if (Dot((Vec)plane, point) + GetW(plane) < 0.0f) {
                    mask |= 1 << i;
                    ++other->contacts;
                    if (swap) {
                        Vec target = Add(other->points[i].position, (Vec)other->center);
                        self->points[i].position = Sub(target, (Vec)self->center);
                        other->points[i].position = Sub(point, (Vec)other->center);
                    }
                }
            }
            result = mask;
        }
    }
    return result;
}
