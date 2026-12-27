/* matching device: -mvu0-use-vf1-vf31 for the vector math. */
#include "game/entity/Stone.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: vf0 is the constant (0, 0, 0, 1). */
register v4sf unit asm("vf0");

struct Vec4 {
    u128 q;

    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    f32 x() const { return low(q); }
    f32 y() const { return low((u128)__builtin_mips5900_prot3w((Words)q)); }

private:
    static f32 low(u128 v)
    {
        f32 f;
        /* matching device: extract the low word before the FPU transfer. */
        asm("sll %0,%1,0" : "=r"(f) : "r"(v));
        return f;
    }
};

static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vsub(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

/* The stick state: a unit direction in the world and how far the stick is pushed. */
class Pad {
    u8 pad[0x40];
    Vec4 dir;
    u8 pad50[0x10];
    f32 power;

public:
    const Vec4 &direction() const { return dir; }
    f32 strength() const { return power; }
};

extern "C" {
extern const Pad stickInputs;
Entity *getPlayer();
f32 Timer_get(f32 *);
void RequestFlag_clear(void *);
void RequestFlag_raise(void *);
s32 entity_existsAndIsPlayer(s32);
u128 Vector_withHeight(u128, f32);
}

static inline f32 absolute(f32 f)
{
    /* matching device: use the scalar FPU absolute value. */
    asm("abs.s %0,%1" : "=f"(f) : "f"(f));
    return f;
}

static inline Vec4 normalized(Vec4 a)
{
    v4sf v = (v4sf)a.q;
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d);
    return Vec4((u128)d);
}

static inline f32 dot(const Vec4 &a, const Vec4 &b)
{
    v4sf t = (v4sf)b.q;
    t = __builtin_mips5900_vmul(15, (v4sf)a.q, t, t);
    t = __builtin_mips5900_vaddbc(11, t, t, 2, t);
    t = __builtin_mips5900_vaddbc(15, t, t, 4, t);
    return Vec4((u128)t).x();
}

static inline bool inRange(Stone *self)
{
    Entity *target = getPlayer();
    return absolute(((Vec4 &)target->position).y() - ((Vec4 &)self->position).y()) < self->settings.size * 0.5f;
}

static inline void approach(Stone *self)
{
    self->pushed = 1;
    RequestFlag_raise(self->pushRequest);
    if (getPlayer())
        (Vec4 &)self->playerPosition = (u128)getPlayer()->position;
}

/* Marks the actor as touched and, when the stick points along its path and the player is level with it, starts
   its timer and takes the player's position as the center. */
extern "C" void Stone_onTouch(Stone *self, s32 event)
{
    if (entity_existsAndIsPlayer(event))
        self->touched = 1;
    if (!self->betweenPlaces) {
        if (stickInputs.strength() > 0.1f && self->state != 2 && entity_existsAndIsPlayer(event) && inRange(self))
            approach(self);
    } else if (self->placeState == 1 && Timer_get(&self->idleTime) > 0.5f) {
        const Pad &pad = stickInputs;
        if (pad.strength() > 0.5f) {
            const Vec4 &start = (Vec4 &)self->start.position;
            const Vec4 &end = (Vec4 &)self->end.position;
            Vec4 path = normalized(Vec4(Vector_withHeight((end - start).q, 0.0f)));
            if (absolute(dot(path, pad.direction())) > 0.5f && entity_existsAndIsPlayer(event) && inRange(self))
                approach(self);
        }
    } else {
        self->pushed = 0;
        RequestFlag_clear(self->pushRequest);
    }
}
