/*
 * An inline function of camera.cpp. matching device: it stands apart because it matches only without the first pass of the
 * instruction scheduler (build.flags).
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/camera.h"
#include "m2c_ee_packed.h"

extern "C" {
extern const void *boss_ControlCamera_vtable[];
extern boss_ControlCamera *boss_controlCamera;
simd::Octaword Octaword_fromText(const char *text) throw();
void Camera_construct_base(Camera *self, const simd::Octaword &name) throw(); /* constructor of the base class */

/* Starts 10 units above the origin and looks along z. The bosses reach the camera through boss_controlCamera. */
void boss_ControlCamera_construct(boss_ControlCamera *self)
{
    Camera_construct_base(self, Octaword_fromText("CtrlCam"));

    /* matching device: the four vectors share a zero in t4, its pair in t6 and the bits of 10.0 in t5. */
    register f32 zero asm("t4") = 0.0f;
    register VuWords zeros asm("t6") = (VuWords)m2c_ee_ppacw_bits(zero, zero);
    VuWords none = __builtin_mips5900_ppacw(zeros, zeros);
    self->seconds[1] = zero;
    register s32 ten asm("t5") = 0x41200000;

    self->goal[1] = (u128)none;
    VuWords xy = (VuWords)m2c_ee_ppacw_bits(ten, zero);
    VuWords zw = (VuWords)m2c_ee_ppacw_bits(zero, ten);
    self->goal[0] = (u128)none;
    self->now[1] = (u128)__builtin_mips5900_ppacw(zw, xy);
    self->now[0] = (u128)__builtin_mips5900_ppacw(zeros, xy);
    self->seconds[0] = zero;
    *(const void ***)self = boss_ControlCamera_vtable;
    boss_controlCamera = self;
}
}
