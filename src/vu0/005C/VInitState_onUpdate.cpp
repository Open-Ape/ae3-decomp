/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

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
        q = (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
    }
};

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    Vec o;
    o = __builtin_mips5900_vadd(15, (Vec)a.q, (Vec)b.q, o);
    return Vec4((u128)o);
}

static inline Vec4 operator*(const Vec4 &a, const Vec4 &b)
{
    Vec o;
    o = __builtin_mips5900_vmul(15, (Vec)a.q, (Vec)b.q, o);
    return Vec4((u128)o);
}

static inline Vec4 operator*(const Vec4 &a, f32 s)
{
    Vec o;
    o = __builtin_mips5900_vmulf(15, (Vec)a.q, s, o);
    return Vec4((u128)o);
}

/* matching device: 64-bit fields let the name copy pass the vector stores. */
struct Name {
    u64 d[4] __attribute__((aligned(16)));
};

struct Handle {
    u16 index, generation;
};

struct Effect {
    u8 pad0[0x40];
    Vec4 scale;
};

struct Launcher {
    u8 pad0[0x170];
    Name effect;
    u8 pad190[8];
    f32 scale;
    u8 pad19C[0x360 - 0x19C];
    Vec4 middle, end;
    u8 pad380[0x390 - 0x380];
    u8 path[4];
};

/* Layout shared with VFlowState_onUpdate. */
struct Bullet {
    u8 pad0[8];
    Launcher *launcher;
    u8 padC[0x140 - 0xC];
    Vec4 third;
    u8 pad150[0x1B0 - 0x150];
    Vec4 second;
    u8 pad1C0[0x220 - 0x1C0];
    Vec4 first;
    u8 pad230[0x290 - 0x230];
    Vec4 position;
    u8 pad2A0[0x300 - 0x2A0];
    Handle effect;
};

struct VInitState {
    u8 pad0[0x14];
    Bullet *owner;
};

struct VFlowState {
    u8 pad0[0xB0];
    VFlowState() throw();
};

extern "C" {
u128 randomDirectionInSpace() throw();
Vec4 *PathMotion_getPosition(u8 *) throw();
void effects_playAt(Handle *, const Name &, u128) throw();
Effect *EffectHandle_placement(Handle *) throw();
void VFlowState_construct(VFlowState *) throw();
void EntityState_changeTo(VInitState *, VFlowState *) throw();
void VInitState_onUpdate(VInitState *self);
}

inline VFlowState::VFlowState() throw() { VFlowState_construct(this); }

static inline Vec4 &operator+=(Vec4 &a, const Vec4 &b) { a = a + b; return a; }

void VInitState_onUpdate(VInitState *self)
{
    {
        Bullet *bullet = self->owner;
        Launcher *launcher = bullet->launcher;
        Vec4 point(0.0f, 0.0f, 0.0f, 1.0f);
        bullet->third = point;
        point = point + launcher->middle;
        bullet->second = point;
        point = point + launcher->end;
        bullet->first = point;
    }
    Vec4 spread(3.0f, 3.0f, 3.0f, 1.0f);
    self->owner->third += Vec4(randomDirectionInSpace()) * (spread * 0.19999999f);
    self->owner->second += Vec4(randomDirectionInSpace()) * spread;
    self->owner->first += Vec4(randomDirectionInSpace()) * spread;
    {
        Bullet *bullet = self->owner;
        Launcher *launcher = bullet->launcher;
        Handle handle;
        Name name = launcher->effect;
        bullet->position = bullet->third;
        effects_playAt(&handle, name, (*PathMotion_getPosition(launcher->path) + self->owner->position).q);
        bullet->effect = handle;
    }
    f32 scale = self->owner->launcher->scale;
    EffectHandle_placement(&self->owner->effect)->scale = Vec4(scale, scale, scale, 1.0f);
    EntityState_changeTo(self, new VFlowState);
}
