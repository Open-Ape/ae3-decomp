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

struct Name { s128 lo, hi; };
/* The nontrivial copy returns it through a hidden pointer, the first parameter in the definition of func_00165518. */
struct Handle {
    s16 index, generation;
    Handle(const Handle &h) : index(h.index), generation(h.generation) {}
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
struct Settings { u8 pad[0xA8]; f32 radius; };
struct boss_FireBall {
    u8 pad[0xF0];
    s128 position;
    u8 gap100[0x20];
    f32 dt;
    u8 gap124[12];
    s128 velocity;
    void *owner;
    u8 gap144[0x32C];
    u8 effect[4];
};

extern "C" {
extern Settings *D_00631638;
extern s64 D_006A2F28;
extern const s128 D_006C2E20;
void func_0028565C(Results *, s128, s128, f32, void *, u8);
void func_0044BE94(Results *);
Name Octaword_fromText(const char *);
Handle func_00165518(const Name &, s128, s128);
void func_0010CD14(void *);
void Entity_kill(boss_FireBall *);
}

static inline s128 advance(s128 position, s128 velocity, f32 dt)
{
    Vec step = __builtin_mips5900_vmulf(15, (Vec)velocity, dt, (Vec)velocity);
    Vec moved = __builtin_mips5900_vadd(15, (Vec)position, step, (Vec)position);
    return (s128)moved;
}

static inline s64 nextSerial() { return D_006A2F28++; }

static inline s32 notify(Target *target, void *source, s32 part, const Message *message)
{
    return target->vt->notify(target, source, part, message);
}

extern "C" void boss_FireBall_interact(boss_FireBall *p)
{
    Results hits;
    func_0028565C(&hits, p->position, advance(p->position, p->velocity, p->dt), D_00631638->radius, p->owner, 4);
    for (s32 i = 0; i < hits.count; ++i) {
        Message message(vec4(0.0f, 0.0f, 1.0f, 0.0f), 0, 20.0f, D_006C2E20, nextSerial());
        notify(hits.items[i].target, p, hits.items[i].part, &message);
        func_00165518(Octaword_fromText("fx_bs1_DrgFireAtari"), p->position, vec4(3.0f, 3.0f, 3.0f, 0.0f));
    }
    if (hits.count) {
        func_0010CD14(p->effect);
        Entity_kill(p);
    }
    func_0044BE94(&hits);
}
