// func_004FB990: per-frame step of a growing blast. Widens its radius, collects what it touches, and reports each
// target that is in front of it, redirected to whatever stands in the way. Field names are inferred from their use.
#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: vf0 is the constant vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

static inline v4sf Vec(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: each inner pack takes the low words of two scalar inputs. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (v4sf)__builtin_mips5900_ppacw(zw, xy);
}

static inline v4sf Add(v4sf a, v4sf b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline v4sf Sub(v4sf a, v4sf b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline v4sf Normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline f32 Dot(v4sf a, v4sf b)
{
    v4sf d;
    d = __builtin_mips5900_vmul(15, a, b, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 r;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(r) : "r"(d));
    return r;
}

struct Target {
    u8 pad00[0x30];
    u128 position;
};

struct Entry {
    Target *target;
    s32 part;
};

struct List {
    Entry *entries;
    s32 count;
    u8 status;
};

struct Hit {
    u128 position, normal;
    s32 unk20, unk24, surface;
    u8 found;
};

struct Params {
    u8 pad00[0xD0];
    f32 endRadius;
    f32 startRadius;
};

struct Blast {
    u8 pad00[0x58];
    f32 time;
    f32 duration;
    f32 radius;
    f32 startRadius;
    f32 endRadius;
    u8 pad6C[4];
    u128 position;
    u128 direction;
    f32 minCosine;
    void *owner;
    u8 pad98[8];
    u8 blockable;
    u8 padA1[3];
    Params *params;
};

extern "C" {
void func_0028552C(List *, u128, f32, void *, u8);
void func_0044BE94(List *);
u128 func_00238DDC(Target *, u128);
void func_0029023C(Hit *, v4sf, v4sf, void *, s32, s32);
void func_004FBBC8(Blast *, Target *, s32, u128, u128);
}

extern "C" void func_004FB990(Blast *self)
{
    f32 t = self->time / self->duration;
    self->startRadius = self->params->startRadius;
    self->endRadius = self->params->endRadius;
    self->radius = (self->endRadius - self->startRadius) * t + self->startRadius;

    List list;
    func_0028552C(&list, self->position, self->radius, self->owner, 4);
    for (s32 i = 0; i < list.count; ++i) {
        Target *target = list.entries[i].target;
        u128 center = func_00238DDC(target, self->position);
        v4sf toward = Normalized(Sub((v4sf)center, (v4sf)self->position));
        if (self->minCosine > -0.8f && Dot(toward, (v4sf)self->direction) < self->minCosine)
            continue;

        bool blocked = false;
        if (self->blockable) {
            Hit hit;
            v4sf up = Vec(0.0f, 3.0f, 0.0f, 0.0f);
            v4sf from = Add((v4sf)self->position, up);
            v4sf to = Add((v4sf)center, up);
            func_0029023C(&hit, from, to, self->owner, 2, 0);
            if (hit.found) {
                List near;
                func_0028552C(&near, hit.position, 2.0f, self->owner, 4);
                for (s32 j = 0; j < near.count; ++j)
                    func_004FBBC8(self, near.entries[j].target, near.entries[j].part, self->position,
                                  near.entries[j].target->position);
                func_0044BE94(&near);
                blocked = true;
            }
        }
        if (!blocked)
            func_004FBBC8(self, target, list.entries[i].part, self->position, center);
    }
    func_0044BE94(&list);
}
