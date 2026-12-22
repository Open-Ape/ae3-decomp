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
void func_00576358(void *, s128, s128);
Target *func_003391EC(void);
s32 func_003163FC(Target *target);
void func_005760C0(Aim *aim, u128 from, u128 direction, Target *target, Vec point, s32 id);
void func_0057667C(Aim *aim, u128 from, u128 direction);
bool func_00316FD0(void);
Vec func_00317038(void);
s32 func_00575FC0(Aim *aim, u128 from, u128 direction, Vec point, s32 mode, bool full, u8 flag, bool enabled);
bool func_00207F84(void);
void func_00576790(Aim *aim, u128 from, u128 direction);
void func_00576954(Aim *aim, u128 from, u128 direction);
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
extern "C" void func_00316948(Aim **self, u128 from, u128 direction) {
    if (!(*self)->active) return;

    Aim *aim = *self;
    aim->locked = 0;
    aim->tracked = 0;
    aim->count = 0;
    func_00576358(aim, from, direction);

    Aim *current = *self;
    Target *target = func_003391EC();
    if (target)
        func_005760C0(current, from, direction, target, add(target->position, scale(up(), 4.0f)), func_003163FC(target));
    func_0057667C(*self, from, direction);

    Aim *guide = *self;
    bool *guided = &guide->guided;
    *guided = func_00316FD0()
        && func_00575FC0(guide, from, direction, add(func_00317038(), scale(up(), 4.0f)), 9, true, 0, false);

    if (func_00207F84()) func_00576790(*self, from, direction);
    func_00576954(*self, from, direction);
}
