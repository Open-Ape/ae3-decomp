#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

struct Name { u128 a, b; };
/* MonkeyGround_findOnTriangle writes the ground point followed by the object that was hit. */
struct Hit { u128 point; void *object; };
struct Effect { u8 data[0x40]; };
struct Owner { u8 pad[0x40]; s32 kind; };

extern "C" {
extern const Name D_00704980, D_007049A0;
s32 monkey_isWater(u128 point);
f32 monkey_getWaterHeight(u128 point);
void *monkeyJump_find(const Name *name);
void *_Znwj(u32 size);
u128 MonkeyGround_findOnTriangle(Hit *hit, u128 point, u16 **triangle);
void monkey_HopProcess_construct(Effect *self, Owner *owner, u128 point, void *data, u8 flag, s32 surface);
}

static inline u128 setY(u128 point, f32 y) {
    Words low;
    /* matching device: replace the second word while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(point));
    Pair high = __builtin_mips5900_pcpyud((Pair)point, (Pair)point);
    return (u128)__builtin_mips5900_pcpyld(high, (Pair)low);
}

/* Creates the landing effect for the surface under the point: water height, named ground effect or plain. */
extern "C" Effect *monkeyProcess_createHop(Owner *owner, u128 point, u16 **triangle, u8 flag) {
    if (monkey_isWater(point)) {
        point = setY(point, monkey_getWaterHeight(point));
        Name name = D_00704980;
        void *data = monkeyJump_find(&name);
        Effect *effect = (Effect *)_Znwj(sizeof(Effect));
        monkey_HopProcess_construct(effect, owner, point, data, flag, 2);
        return effect;
    }
    if (owner->kind == 1) {
        Hit hit;
        point = MonkeyGround_findOnTriangle(&hit, point, triangle);
        Name name = D_007049A0;
        void *data = monkeyJump_find(&name);
        Effect *effect = (Effect *)_Znwj(sizeof(Effect));
        monkey_HopProcess_construct(effect, owner, point, data, flag, 1);
        return effect;
    }
    Hit hit;
    point = MonkeyGround_findOnTriangle(&hit, point, triangle);
    Effect *effect = (Effect *)_Znwj(sizeof(Effect));
    monkey_HopProcess_construct(effect, owner, point, 0, flag, 0);
    return effect;
}
