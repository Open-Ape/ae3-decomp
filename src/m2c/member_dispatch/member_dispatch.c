/* matching device: -fno-schedule-insns -fno-optimize-sibling-calls */
#include "common.h"

extern s32 func_001A81A0(void *, void *, s32, s32, s32);
extern s32 func_001AF038(void *, void *, s32, s32, s32);
extern s32 func_0016FC80(void *, void *, s32, s32, s32);
extern s32 func_00194DCC(void *, void *, s32, s32, s32);
extern s32 func_00196828(void *, void *, s32, s32, s32);
extern s32 func_001B3FE0(void *, void *, s32, s32, s32);
extern s32 func_0019E530(void *, void *, s32, s32, s32);
extern s32 func_001A27D4(void *, void *, s32, s32, s32);
extern s32 func_0018CB10(void *, void *, s32, s32, s32);
extern s32 func_001913F0(void *, void *, s32, s32, s32);
extern s32 func_0019AF78(void *, void *, s32, s32, s32);

extern s32 func_001A84F8(void *, void *, s32, s128, s32);
extern _Bool func_001AF3CC(void *, void *, s32, s128, s32);
extern s32 func_0016FFE0(void *, void *, s32, s128, s32);
extern s32 func_001A2A2C(void *, void *, s32, s128, s32);
extern s32 func_0018CFDC(void *, void *, s32, s128, s32);
extern s32 func_00191680(void *, void *, s32, s128, s32);
extern s32 func_0019B114(void *, void *, s32, s128, s32);

/* Forward to two adjacent members. */

s32 func_004A8924(u8 *self, s32 first, s32 second, s32 third)
{
    return func_001A81A0(self + 0x70, self + 0x60, first, second, third);
}

s32 func_004A8B8C(u8 *self, s32 first, s32 second, s32 third)
{
    return func_001AF038(self + 0x70, self + 0x60, first, second, third);
}

s32 func_004A8E00(u8 *self, s32 first, s32 second, s32 third)
{
    return func_0016FC80(self + 0x80, self + 0x70, first, second, third);
}

s32 func_004B30AC(u8 *self, s32 first, s32 second, s32 third)
{
    return func_00194DCC(self + 0xA0, self + 0x90, first, second, third);
}

s32 func_004B3818(u8 *self, s32 first, s32 second, s32 third)
{
    return func_00196828(self + 0xA0, self + 0x90, first, second, third);
}

s32 func_004B3B88(u8 *self, s32 first, s32 second, s32 third)
{
    return func_001B3FE0(self + 0xB0, self + 0xA0, first, second, third);
}

s32 func_004B3EF4(u8 *self, s32 first, s32 second, s32 third)
{
    return func_0019E530(self + 0xB0, self + 0xA0, first, second, third);
}

s32 func_004B429C(u8 *self, s32 first, s32 second, s32 third)
{
    return func_001A27D4(self + 0xB0, self + 0xA0, first, second, third);
}

s32 func_004B4590(u8 *self, s32 first, s32 second, s32 third)
{
    return func_0018CB10(self + 0xA0, self + 0x90, first, second, third);
}

s32 func_004B486C(u8 *self, s32 first, s32 second, s32 third)
{
    return func_001913F0(self + 0xA0, self + 0x90, first, second, third);
}

s32 func_004B4B54(u8 *self, s32 first, s32 second, s32 third)
{
    return func_0019AF78(self + 0x90, self + 0x80, first, second, third);
}

s32 func_004A89A4(u8 *self, s128 value, s32 arg)
{
    return func_001A84F8(self + 0x70, self + 0x60, 0, value, arg);
}

_Bool func_004A8C0C(u8 *self, s128 value, s32 arg)
{
    return func_001AF3CC(self + 0x70, self + 0x60, 0, value, arg);
}

s32 func_004A8E80(u8 *self, s128 value, s32 arg)
{
    return func_0016FFE0(self + 0x80, self + 0x70, 0, value, arg);
}

s32 func_004B431C(u8 *self, s128 value, s32 arg)
{
    return func_001A2A2C(self + 0xB0, self + 0xA0, 0, value, arg);
}

s32 func_004B4610(u8 *self, s128 value, s32 arg)
{
    return func_0018CFDC(self + 0xA0, self + 0x90, 0, value, arg);
}

s32 func_004B48EC(u8 *self, s128 value, s32 arg)
{
    return func_00191680(self + 0xA0, self + 0x90, 0, value, arg);
}

s32 func_004B4BD4(u8 *self, s128 value, s32 arg)
{
    return func_0019B114(self + 0x90, self + 0x80, 0, value, arg);
}
