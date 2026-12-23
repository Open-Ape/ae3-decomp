// Casts a line along the object's direction over its current length and notifies everything on it; when a target
// accepts, the hit effect is reset, placed at the target and pointed up.
#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: subtract vf0 from itself to build the zero vector. */
register Vec unit asm("vf0");

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

struct Matrix {
    Vec row[4];
    Vec operator*(Vec v) const
    {
        Vec acc = __builtin_mips5900_vmulbc(15, row[0], v, 1, v);
        acc = __builtin_mips5900_vmaddbc(15, acc, row[1], v, 2, v);
        acc = __builtin_mips5900_vmaddbc(15, acc, row[2], v, 4, v);
        return __builtin_mips5900_vmaddbc(15, acc, row[3], v, 8, v);
    }
};

struct boss_LaserGoli2 {
    u8 pad[0xF0];
    Vec position, direction;
    u8 pad110[0x14];
    f32 length;
    u8 pad128[0x2B8];
    u8 effect[4];
};

/* The result stride, virtual slot and message fields follow the other query callbacks. */
struct Message {
    s128 direction, position;
    f32 strength;
    s128 key;
    s64 serial;
    Message(Vec direction, s64 serial)
        : direction((s128)direction), position(0), strength(10.0f), key(0), serial(serial) {}
};
struct Target;
struct VTable {
    u8 pad[0x18];
    s32 (*notify)(Target *, boss_LaserGoli2 *, s32, const Message *);
};
struct Target {
    VTable *vt;
    u8 pad[0x2C];
    s128 position;
};
struct Hit { Target *target; s32 part; };
struct Results { Hit *items; s32 count; u8 valid; };

extern "C" {
extern s64 D_006A2F28;
extern Matrix D_0072DD10;
void func_0010CD14(void *);
void func_0010D080(void *, s128);
void func_0010D0BC(void *, s128);
s32 isPlayer(Target *);
void func_0028565C(Results *, s128, s128, f32, boss_LaserGoli2 *, s32);
void func_0044BE94(Results *);
void boss_LaserGoli2_interact(boss_LaserGoli2 *self);
}

static inline s64 nextSerial() { return D_006A2F28++; }

void boss_LaserGoli2_interact(boss_LaserGoli2 *self)
{
    if (self->length <= 50.0f)
        return;
    Vec reach = __builtin_mips5900_vmulf(15, self->direction, self->length, self->direction);
    Vec end = __builtin_mips5900_vadd(15, self->position, reach, reach);
    Vec from = D_0072DD10 * self->position;
    Vec to = D_0072DD10 * end;
    Results hits;
    func_0028565C(&hits, (s128)from, (s128)to, 5.0f, self, 4);
    boss_LaserGoli2 *owner = self;
    for (s32 i = 0; i < hits.count; ++i) {
        Target *target = hits.items[i].target;
        if (isPlayer(target)) {
            s32 part = hits.items[i].part;
#ifdef VERSION_SCPS_15096
            Message message((Vec)(s128)0, nextSerial());
#else
            Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
            Message message(__builtin_mips5900_vsub(15, zero, owner->direction, zero), nextSerial());
#endif
            /* matching device: the answer is tested with its low bit flipped. */
            if ((target->vt->notify(target, owner, part, &message) ^ 1) == 0) {
                func_0010CD14(owner->effect);
                func_0010D080(owner->effect, target->position);
                func_0010D0BC(owner->effect, vec4(0.0f, 1.0f, 0.0f, 0.0f));
            }
        }
    }
    func_0044BE94(&hits);
}
