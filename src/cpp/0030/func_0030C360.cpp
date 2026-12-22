#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

struct Name { u128 a, b; };
/* func_00313084 writes the ground point followed by the object that was hit. */
struct Hit { u128 point; void *object; };
struct Effect { u8 data[0x40]; };
struct Owner { u8 pad[0x40]; s32 kind; };

extern "C" {
extern const Name D_00704980, D_007049A0;
bool func_00317764(u128 point);
f32 func_00317798(u128 point);
void *func_00317A3C(const Name *name);
void *_Znwj(u32 size);
u128 func_00313084(Hit *hit, u128 point, u16 **triangle);
void func_005576F4(Effect *self, Owner *owner, u128 point, void *data, u8 flag, s32 surface);
}

static inline u128 setY(u128 point, f32 y) {
    Words low;
    /* matching device: replace the second word while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(point));
    Pair high = __builtin_mips5900_pcpyud((Pair)point, (Pair)point);
    return (u128)__builtin_mips5900_pcpyld(high, (Pair)low);
}

/* Creates the landing effect for the surface under the point: water height, named ground effect or plain. */
extern "C" Effect *func_0030C360(Owner *owner, u128 point, u16 **triangle, u8 flag) {
    if (func_00317764(point)) {
        point = setY(point, func_00317798(point));
        Name name = D_00704980;
        void *data = func_00317A3C(&name);
        Effect *effect = (Effect *)_Znwj(sizeof(Effect));
        func_005576F4(effect, owner, point, data, flag, 2);
        return effect;
    }
    if (owner->kind == 1) {
        Hit hit;
        point = func_00313084(&hit, point, triangle);
        Name name = D_007049A0;
        void *data = func_00317A3C(&name);
        Effect *effect = (Effect *)_Znwj(sizeof(Effect));
        func_005576F4(effect, owner, point, data, flag, 1);
        return effect;
    }
    Hit hit;
    point = func_00313084(&hit, point, triangle);
    Effect *effect = (Effect *)_Znwj(sizeof(Effect));
    func_005576F4(effect, owner, point, 0, flag, 0);
    return effect;
}
