#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: pack each pair of scalar words before combining the halves. The const parameters place the
   constants straight into the packs. */
static inline s128 vec4(const f32 x, const f32 y, const f32 z, const f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

struct Vec4 {
    s128 q;
    Vec4() {}
    Vec4(s128 v) { q = v; }
    Vec4(const f32 x, const f32 y, const f32 z, const f32 w) { q = vec4(x, y, z, w); }
    Vec4 operator+(const Vec4 &b) const
    {
        Vec r = __builtin_mips5900_vadd(15, (Vec)q, (Vec)b.q, (Vec)q);
        return Vec4((s128)r);
    }
};

/* The result stride, virtual slot and message fields follow the other query callbacks. */
struct Message {
    s128 direction, position;
    f32 strength;
    s128 key;
    s64 serial;
    Message(s128 direction, s128 position, f32 strength, s128 key, s64 serial)
        : direction(direction), position(position), strength(strength), key(key), serial(serial) {}
};
struct Target;
struct VTable {
    u8 pad[0x18];
    s32 (*notify)(Target *, void *, s32, const Message *);
};
struct Target { VTable *vt; };
struct Hit { Target *target; s32 part; };
struct Results { Hit *items; s32 count; u8 valid; };
struct boss_Dragon {
    u8 pad[0x30];
    Vec4 position;
    u8 gap40[0xF8];
    bool active;
};

extern "C" {
extern s64 D_006A2F28;
/* matching device: the callers pass the two end points as whole vectors and the radius in $f12. */
void func_0028565C(Results *, s128, s128, f32, void *, s32);
void func_0044BE94(Results *);
s32 isPlayer(Target *);
}

static inline s64 nextSerial() { return D_006A2F28++; }

static inline s32 notify(Target *target, void *source, s32 part, const Message *message)
{
    return target->vt->notify(target, source, part, message);
}

/* Notifies everything on a line from 30 units right to 30 units left of the object, 10 units above it. */
extern "C" void boss_Dragon_interact(boss_Dragon *p)
{
    if (!p->active)
        return;
    Results hits;
    f32 height = 10.0f;
    f32 radius = 40.0f;
    /* matching device: one more use of the height places it ahead of the position load. */
    asm("" : "+f"(radius) : "r"(height));
    func_0028565C(&hits, (p->position + Vec4(30.0f, height, 0.0f, 0.0f)).q,
                  (p->position + Vec4(-30.0f, height, 0.0f, 0.0f)).q, radius, p, 4);
    for (s32 i = 0; i < hits.count; ++i) {
        if (isPlayer(hits.items[i].target)) {
            f32 strength = 20.0f;
            Message message(vec4(0.0f, 0.0f, 1.0f, 0.0f), 0, strength, 0, nextSerial());
            notify(hits.items[i].target, p, 0, &message);
        }
    }
    p->active = false;
    func_0044BE94(&hits);
}
