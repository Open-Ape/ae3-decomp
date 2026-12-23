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

s32 EnemyEntity_zak_srb_nrm_onHit(u8 *self, s32 first, s32 second, s32 third)
{
    return func_001A81A0(self + 0x70, self + 0x60, first, second, third);
}

s32 EnemyEntity_zak_ape_ufo_onHit(u8 *self, s32 first, s32 second, s32 third)
{
    return func_001AF038(self + 0x70, self + 0x60, first, second, third);
}

s32 EnemyEntity_base_doOnHit(u8 *self, s32 first, s32 second, s32 third)
{
    return func_0016FC80(self + 0x80, self + 0x70, first, second, third);
}

s32 EnemyEntity_zak_gen_nrm_onHit(u8 *self, s32 first, s32 second, s32 third)
{
    return func_00194DCC(self + 0xA0, self + 0x90, first, second, third);
}

s32 EnemyEntity_zak_gen_sky_onHit(u8 *self, s32 first, s32 second, s32 third)
{
    return func_00196828(self + 0xA0, self + 0x90, first, second, third);
}

s32 EnemyEntity_zak_zou_nrm_onHit(u8 *self, s32 first, s32 second, s32 third)
{
    return func_001B3FE0(self + 0xB0, self + 0xA0, first, second, third);
}

s32 EnemyEntity_zak_pow_nrm_doOnHit(u8 *self, s32 first, s32 second, s32 third)
{
    return func_0019E530(self + 0xB0, self + 0xA0, first, second, third);
}

s32 EnemyEntity_zak_shi_nrm_doOnHit(u8 *self, s32 first, s32 second, s32 third)
{
    return func_001A27D4(self + 0xB0, self + 0xA0, first, second, third);
}

s32 EnemyEntity_zak_btk_nrm_doOnHit(u8 *self, s32 first, s32 second, s32 third)
{
    return func_0018CB10(self + 0xA0, self + 0x90, first, second, third);
}

s32 EnemyEntity_zak_dro_yel_doOnHit(u8 *self, s32 first, s32 second, s32 third)
{
    return func_001913F0(self + 0xA0, self + 0x90, first, second, third);
}

s32 EnemyEntity_zak_kiz_cam_onHit(u8 *self, s32 first, s32 second, s32 third)
{
    return func_0019AF78(self + 0x90, self + 0x80, first, second, third);
}

s32 EnemyEntity_zak_srb_nrm_getMatrix(u8 *self, s128 value, s32 arg)
{
    return func_001A84F8(self + 0x70, self + 0x60, 0, value, arg);
}

_Bool EnemyEntity_zak_ape_ufo_getMatrix(u8 *self, s128 value, s32 arg)
{
    return func_001AF3CC(self + 0x70, self + 0x60, 0, value, arg);
}

s32 EnemyEntity_base_doGetMatrix(u8 *self, s128 value, s32 arg)
{
    return func_0016FFE0(self + 0x80, self + 0x70, 0, value, arg);
}

s32 EnemyEntity_zak_shi_nrm_doGetMatrix(u8 *self, s128 value, s32 arg)
{
    return func_001A2A2C(self + 0xB0, self + 0xA0, 0, value, arg);
}

s32 EnemyEntity_zak_btk_nrm_doGetMatrix(u8 *self, s128 value, s32 arg)
{
    return func_0018CFDC(self + 0xA0, self + 0x90, 0, value, arg);
}

s32 EnemyEntity_zak_dro_yel_doGetMatrix(u8 *self, s128 value, s32 arg)
{
    return func_00191680(self + 0xA0, self + 0x90, 0, value, arg);
}

s32 EnemyEntity_zak_kiz_cam_getMatrix(u8 *self, s128 value, s32 arg)
{
    return func_0019B114(self + 0x90, self + 0x80, 0, value, arg);
}
