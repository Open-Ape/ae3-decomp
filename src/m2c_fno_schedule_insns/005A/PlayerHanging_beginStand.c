/* matching device: -Os -G0 -fno-schedule-insns for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void MotionPlayer_queueMotion(void *, void *, M2C_UNK, f32);
void *PlayerBody_getMotionPlayer(void *);
s32 playerMotion_makeWhole(void *, void *);
s32 PlayerState_updateAll(void *);
f32 simd_getY(s128);
u128 Vector_withHeight(s128, f32);
typedef struct { s32 a, b; } Pair;
extern const Pair PlayerHanging_Step_Stand;
extern M2C_UNK D_007112B8;

s32 PlayerHanging_beginStand(void *arg0)
{
    u8 sp[0x30] __attribute__((aligned(16)));

    f32 angle;
    f32 zero;
    s128 position;
    s128 source;
    s8 *bytes;
    void *actor;
    /* matching device: Keep the action pointer in s2 across the calls. */
    register void *action asm("s2");
    action = arg0;
    /* matching device: Retain the incoming argument for the actor load. */
    __asm__("" : "+r"(action));
    actor = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(actor, s32 *, 0x48C) |= 0x20;
    playerMotion_makeWhole(sp, &D_007112B8);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(actor), sp, 2, 0.25f);
    M2C_FIELD(action, f32 *, 0x34) = 0.0f;
    source = M2C_FIELD(action, s128 *, 0xB0);
    zero = M2C_FIELD(action, f32 *, 0x34);
    M2C_FIELD(action, s128 *, 0xC0) = 0;
    position = Vector_withHeight(source, zero);
    M2C_FIELD(actor, s128 *, 0x30) = position;
    M2C_FIELD(actor, s128 *, 0x20) = position;
    M2C_FIELD(actor, s128 *, 0x40) = position;
    M2C_FIELD(actor, f32 *, 0x14) = zero;
    M2C_FIELD(actor, f32 *, 0x10) = zero;
    angle = simd_getY(source);
    /* matching device: load the two words early for the aggregate assignment. */
    s32 first = PlayerHanging_Step_Stand.a;
    s32 second = PlayerHanging_Step_Stand.b;
    M2C_FIELD(actor, f32 *, 0x50) = zero;
    bytes = (s8 *) action;
    M2C_FIELD(actor, f32 *, 0x60) = angle;
    *(Pair *)(bytes + 0x2C) = PlayerHanging_Step_Stand;
    /* matching device: Finish the state copy before the remaining stores. */
    __asm__ volatile("" : : : "memory");
    M2C_FIELD(actor, f32 *, 0x5C) = angle;
    M2C_FIELD(actor, f32 *, 0x64) = angle;
    M2C_FIELD(actor, f32 *, 0x54) = zero;
    return PlayerState_updateAll(action);
}
