/* matching device: -mvu0-use-vf1-vf31 enables VU0 vector arithmetic. */
#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: read the low vector word without conversion */
static inline f32 ee_low(s128 a) { f32 t; __asm__("sll %0,%1,0" : "=r"(t) : "r"(a)); return t; }
/* matching device: insert the low scalar word in Y */
#define ee_pextlw(a,b) __extension__ ({ s128 r; __asm__("pextlw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
static inline s128 ee_vadd_xyzw(s128 a, s128 b) { return (s128)__builtin_mips5900_vadd(15,(v4sf)a,(v4sf)b,(v4sf)a); }
static inline s128 ee_vmulx_xyzw(s128 a, f32 b) { return (s128)__builtin_mips5900_vmulf(15, (v4sf)a, b, (v4sf)a); }
static inline s128 ee_vsub_xyzw(s128 a, s128 b) { return (s128)__builtin_mips5900_vsub(15,(v4sf)a,(v4sf)b,(v4sf)a); }
extern f32 D_00719290;

/* Moves the spring on by one frame; with bGround set, the Y value cannot fall below zero and the speed is scaled there. */
void ValueSpring_update(void *arg0) {
    s128 temp_t6;
    s128 temp_vf1;
    s128 temp_vf2;
    s128 temp_vf3;
    s128 temp_vf3_2;

    temp_vf3 = M2C_FIELD(arg0, s128 *, 0x90);
    temp_vf1 = ee_vmulx_xyzw(ee_vsub_xyzw(M2C_FIELD(arg0, s128 *, 0x80), temp_vf3), M2C_FIELD(arg0, f32 *, 0x24));
    temp_vf2 = ee_vadd_xyzw(M2C_FIELD(arg0, s128 *, 0x70), temp_vf1);
    temp_vf3_2 = ee_vadd_xyzw(temp_vf3, temp_vf2);
    M2C_FIELD(arg0, s128 *, 0x70) = temp_vf2;
    M2C_FIELD(arg0, s128 *, 0x60) = temp_vf1;
    M2C_FIELD(arg0, s128 *, 0x90) = temp_vf3_2;
    temp_t6 = m2c_ee_prot3w(temp_vf3_2);
    if (M2C_FIELD(arg0, u8 *, 0x50) != 0) {
        f32 zero = 0.0f;

        if ((ee_low(temp_t6)) < zero) {
            /* matching device: keep this operand in its designated register. */
            register s128 low asm("t6") = ee_pextlw(zero, temp_vf3_2);

            M2C_FIELD(arg0, s128 *, 0x90) = m2c_ee_pcpyld(m2c_ee_pcpyud(temp_vf3_2, temp_vf3_2), low);
            /* matching device: start loading the scale into t6 before the preceding vector store. */
            register f32 scale asm("t6") = D_00719290;
            asm("" : : "r"(scale));
            M2C_FIELD(arg0, s128 *, 0x70) = ee_vmulx_xyzw(temp_vf2, scale);
            /* matching device: limit scheduling across this point. */
            while (0) {}
        }
    }
    M2C_FIELD(arg0, s128 *, 0x70) = ee_vmulx_xyzw(M2C_FIELD(arg0, s128 *, 0x70), M2C_FIELD(arg0, f32 *, 0x20));
}
