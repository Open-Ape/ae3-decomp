#include "common.h"

typedef int Words __attribute__((vector_size(16)));

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pair the scalar words before packing all four lanes. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

/* Parameters of the hit callback; D_006C2860 is the 16-byte hit name "bash". */
struct Params {
    s128 direction, position;
    f32 amount;
    s128 name;
    s64 serial;
    Params(s128 d, s128 p, f32 a, s128 n, s64 s) : direction(d), position(p), amount(a), name(n), serial(s) {}
};

struct Target;
struct TargetTable {
    u8 pad[0x18];
    s32 (*notify)(Target *, void *, s32, const Params &);
};
struct Target { TargetTable *vt; };
struct Player;
struct Actor {
    u8 pad[0x4C];
    u32 mode;
    bool open() const { return mode < 2; }
};
struct Effect {
    u8 pad[0x70];
    s128 velocity;
    u8 gap80[0x10];
};

extern "C" {
extern s64 D_006A2F28;
extern const s128 D_006C2860;
s32 func_00221668(Target *);
Player *func_00221644();
void func_00468E50(Effect *, Player *, s32, f32);
}

static inline s64 nextSerial() { return D_006A2F28++; }

extern "C" void func_0048894C(Actor *p, Target *target, s32, s32 blocked)
{
    if (p->open() && !blocked && func_00221668(target)) {
        Effect *effect = (Effect *)::operator new(sizeof(Effect));
        func_00468E50(effect, func_00221644(), 0, 0.5f);
        s128 direction = pack(0.0f, 0.0f, 1.0f, 0.0f);
        effect->velocity = direction;
        Params params(direction, 0, 0.0f, D_006C2860, nextSerial());
        target->vt->notify(target, p, 0, params);
    }
}
