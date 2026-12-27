#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: VU constant vector */
register v4sf vz asm("vf0");

namespace {
struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

/* Field roles inferred from the state transitions and the vector operations. */
struct Actor {
    u8 pad[0x220];
    v4sf facing;
    u8 pad230[0x190];
    v4sf direction;
    v4si point;
    u8 pad3E0[0x2F0];
    f32 delay;
    u8 pad6D4[0x20];
    s32 flags;
    u8 pad6F8[0x24];
    f32 timer;
    u8 pad720[0xC];
    f32 duration;
    u8 pad730[8];
    f32 height;
    u8 pad73C[4];
    void (*next)(Actor *);
};
}

extern "C" {
extern f32 game_pictureTime;
extern Name D_006FF600, D_006FF620, D_006FF640;
f32 MGSPlayerBody_playMotion(Actor *, Name, f32, f32) throw();
void MGSPlayerBody_stateStandOrRun(Actor *);
}

static inline f32 GetY(v4si v)
{
    v4si t = __builtin_mips5900_prot3w(v);
    f32 y;
    /* matching device: lane extract */
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(t));
    return y;
}

static inline f32 Dot(v4sf a, v4sf b)
{
    v4sf d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 x;
    /* matching device: lane extract */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(d));
    return x;
}

static inline v4sf SetY(v4sf v, f32 y)
{
    v4si t;
    /* matching device: interleave the new Y with the original lanes */
    __asm__("pextlw %0,%1,%2" : "=r"(t) : "r"(y), "r"((v4si)v));
    return (v4sf)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)t);
}

static inline v4si SetW(v4si v, f32 w)
{
    v4si t;
    /* matching device: interleave the new W with the original lanes */
    __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"((v4si)v));
    t = __builtin_mips5900_prot3w(t);
    return (v4si)__builtin_mips5900_pcpyld((v2di)t, (v2di)v);
}

static inline v4sf Normalized(v4sf v)
{
    /* matching device: one variable holds the squared length and then the unit vector */
    v4sf d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline v4sf Add(v4sf a, v4sf b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline v4sf Scale(v4sf v, f32 t)
{
    return __builtin_mips5900_vmulf(15, v, t, v);
}

static inline v4sf Negated(v4sf v)
{
    return __builtin_mips5900_vsub(15, __builtin_mips5900_vsub(15, vz, vz, v), v, v);
}

/* Player state: flinches after a light hit, or any hit at a wall or under the box, turning along its direction; cannot
 * be hit for 64 frames afterwards. */
extern "C" void MGSPlayerBody_stateSmallDamage(Actor *self)
{
    if (self->timer == 0) {
        if (GetY(self->point) - self->height < 2.0f)
            self->duration = MGSPlayerBody_playMotion(self, D_006FF600, 1.0f, 0) * 3.0f;
        else if (Dot(self->facing, self->direction) < 0)
            self->duration = MGSPlayerBody_playMotion(self, D_006FF620, 1.0f, 0);
        else
            self->duration = MGSPlayerBody_playMotion(self, D_006FF640, 1.0f, 0);
        self->duration -= game_pictureTime;
        self->direction = Normalized(SetY(self->direction, 0));
    }
    if (!(self->flags & 0x800000)) {
        v4sf facing = self->facing;
        v4sf turned;
        f32 zero = 0;
        /* matching device: keep the zero in one integer register, set between the two loads */
        asm volatile("" : "+r"(zero));
        v4sf direction = self->direction;
        if (Dot(facing, direction) < zero) {
            v4sf unit = Normalized(direction);
            turned = Add(Scale(facing, 0.59999996f), Scale(Negated(unit), 0.4f));
        } else {
            v4sf unit = Normalized(direction);
            turned = Add(Scale(facing, 0.59999996f), Scale(unit, 0.4f));
        }
        self->facing = (v4sf)SetW((v4si)turned, zero);
    }
    self->timer += game_pictureTime;
    self->flags |= 0x20;
    if (self->timer >= self->duration) {
        self->timer = 0;
        self->flags |= 0x10;
        self->flags &= ~0x200000;
        self->delay = game_pictureTime * 64.0f;
        self->next = MGSPlayerBody_stateStandOrRun;
    }
}
