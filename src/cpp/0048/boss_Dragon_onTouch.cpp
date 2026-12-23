#include "game/entity/boss_bossBase.h"
#include "game/entity/boss_Drag.h"

typedef int Words __attribute__((vector_size(16)));

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pair the scalar words before packing all four lanes. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

/* D_006C2860 is the 16-byte hit name "bash". */
struct Params : Hit {
    Params(s128 d, s128 p, f32 a, s128 n, s64 s)
    {
        *(s128 *)&direction = d;
        *(s128 *)&position = p;
        power = a;
        *(s128 *)&kind = n;
        serial = s;
    }
};

struct boss_Dragon : boss_bossBase {
    boss_Dragon();
    bool open() const { return (u32)state < 2; }
};

extern "C" {
extern s64 D_006A2F28;
extern const s128 D_006C2860;
s32 isPlayer(Entity *);
Entity *getPlayer();
void boss_Drag_construct(boss_Drag *, Entity *, s32, f32);
}

static inline s64 nextSerial() { return D_006A2F28++; }

extern "C" void boss_Dragon_onTouch(boss_Dragon *p, Entity *target, s32, s32 blocked)
{
    if (p->open() && !blocked && isPlayer(target)) {
        boss_Drag *effect = (boss_Drag *)::operator new(sizeof(boss_Drag));
        boss_Drag_construct(effect, getPlayer(), 0, 0.5f);
        s128 direction = pack(0.0f, 0.0f, 1.0f, 0.0f);
        *(s128 *)&effect->velocity = direction;
        Params params(direction, 0, 0.0f, D_006C2860, nextSerial());
        target->onHit(p, 0, &params);
    }
}
