/* matching device: the folder adds -fno-optimize-sibling-calls, which keeps the last call before the return. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* Field names are inferred from the resets here and from the calls that read them. */
struct Aim {
    u8 pad0[9];
    bool active;
    u8 padA[0x26];
    u8 locked;
    u8 pad31[0xB];
    u8 tracked;
    u8 pad3D[8];
    bool guided;
    u8 pad46[2];
    s32 count;
};
struct Target {
    u8 pad[0x30];
    Vec position;
};

extern "C" {
void memory_watchPlayer(void *, s128, s128);
Target *rcCar_getCar(void);
s32 rcCar_getActionGroup(Target *target);
void memory_watch(Aim *aim, u128 from, u128 direction, Target *target, Vec point, s32 id);
void memory_watchGenie(Aim *aim, u128 from, u128 direction);
s32 droppedGadget_exists(void);
Vec droppedGadget_getCurrentPlace(void);
s32 memory_isInSight(Aim *aim, u128 from, u128 direction, Vec point, s32 mode, bool full, u8 flag, bool enabled);
u8 stage_isSnakeGame(void);
void memory_watchMgs(Aim *aim, u128 from, u128 direction);
void memory_passTime(Aim *aim, u128 from, u128 direction);
}

static inline Vec up() {
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return v;
}
static inline Vec scale(Vec v, f32 factor) {
    Vec r;
    r = __builtin_mips5900_vmulf(15, v, factor, r);
    return r;
}
static inline Vec add(Vec a, Vec b) {
    Vec r;
    r = __builtin_mips5900_vadd(15, a, b, r);
    return r;
}

/* Collects this frame's aim candidates: the current target, the guide point and the camera. */
extern "C" void senses_update(Aim **self, u128 from, u128 direction) {
    if (!(*self)->active) return;

    Aim *aim = *self;
    aim->locked = 0;
    aim->tracked = 0;
    aim->count = 0;
    memory_watchPlayer(aim, from, direction);

    Aim *current = *self;
    Target *target = rcCar_getCar();
    if (target)
        memory_watch(current, from, direction, target, add(target->position, scale(up(), 4.0f)), rcCar_getActionGroup(target));
    memory_watchGenie(*self, from, direction);

    Aim *guide = *self;
    bool *guided = &guide->guided;
    *guided = droppedGadget_exists()
        && memory_isInSight(guide, from, direction, add(droppedGadget_getCurrentPlace(), scale(up(), 4.0f)), 9, true, 0, false);

    if (stage_isSnakeGame()) memory_watchMgs(*self, from, direction);
    memory_passTime(*self, from, direction);
}
