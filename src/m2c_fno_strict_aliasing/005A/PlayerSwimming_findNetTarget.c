/* matching device: -fno-strict-aliasing preserves the two pointer loads before the vector copy. */
#include "common.h"

/* Argument layout inferred from the two quadwords and four scalar stores. */
typedef struct {
    u128 first, second;
    s32 kind;
    f32 a, b, c;
} Params;

s32 AimList_findTargets(void *, Params *, s32, s32);

/* Searches ahead of the swimmer for one catch target when the net fires and returns whether the search added a target. */
s32 PlayerSwimming_findNetTarget(u8 *self, u128 vector)
{
    Params args;
    u8 *owner = *(u8 **)(self + 0x20);
    u8 *target = *(u8 **)(owner + 0x40C);

    /* matching device: save the incoming vector in t6 as the target is fetched. */
    u128 input = vector;
    __asm__("" : "+r"(owner), "+r"(input) : "r"(target));
    u128 second = *(u128 *)(owner + 0xE0);
    /* matching device: keep the target live through the second load. */
    __asm__("" : "+r"(second) : "r"(target));
    args.second = second;
    /* matching device: keep the vector copy ahead of the kind field. */
    __asm__("sq %1,%0" : "=m"(args.first) : "r"(input));
    args.kind = 8;
    args.a = 28.0f;
    args.b = 0.785398066f;
    /* matching device: load the state between the last float load and store. */
    s32 state;
    __asm__("li %0,18\n\tswc1 %2,%1" : "=&r"(state), "=m"(args.c) : "f"(20.0f) : "memory");
    *(s32 *)(target + 0x18) = state;
    return AimList_findTargets(target, &args, 1, 1) > 0;
}
