/* matching device: folder flags -Os -G0 -mvu0-use-vf1-vf31 preserve the EE instruction order. */
#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: read the low vector word without conversion */
static inline f32 ee_low(s128 a) { f32 t; __asm__("sll %0,%1,0" : "=r"(t) : "r"(a)); return t; }
static inline s128 ee_vadd_xyzw(s128 a, s128 b) { return (s128)__builtin_mips5900_vadd(15,(v4sf)a,(v4sf)b,(v4sf)a); }
static inline s128 ee_vaddy_xyw(s128 a, s128 b, s128 old) { return (s128)__builtin_mips5900_vaddbc(11,(v4sf)a,(v4sf)b,2,(v4sf)old); }
static inline s128 ee_vaddz_xyzw(s128 a, s128 b) { return (s128)__builtin_mips5900_vaddbc(15,(v4sf)a,(v4sf)b,4,(v4sf)a); }
static inline s128 ee_vmul_xyzw(s128 a, s128 b) { return (s128)__builtin_mips5900_vmul(15,(v4sf)a,(v4sf)b,(v4sf)a); }
static inline s128 ee_vmulx_xyzw(s128 a, f32 b) { return (s128)__builtin_mips5900_vmulf(15, (v4sf)a, b, (v4sf)a); }
static inline s128 ee_vopmsub_xyz(s128 a,s128 b,s128 acc,s128 old) { return (s128)__builtin_mips5900_vopmsub((v4sf)acc,(v4sf)a,(v4sf)b); }
static inline s128 ee_vopmula_xyz(s128 a,s128 b) { return (s128)__builtin_mips5900_vopmula((v4sf)a,(v4sf)b); }
static inline s128 ee_vsub_xyzw(s128 a, s128 b) { return (s128)__builtin_mips5900_vsub(15,(v4sf)a,(v4sf)b,(v4sf)a); }

/* Turns the body by a force at a point in the world; the push toward or away from its center is left out. */
void RigidBody_addTorqueAt(void *arg0, s128 arg1, s128 arg2) {
    /* matching device: put the second dot product in t6. */
    register s128 temp_t6_2 asm("t6");
    s128 temp_vf1;
    s128 temp_vf1_2;
    s128 temp_vf1_3;
    s128 temp_vf2;
    s128 temp_vf2_2;
    s128 temp_vf4;
    f32 temp_t6;

    extern const f32 D_0071F888;
    /* matching device: materialize the threshold address in t7. */
    register const f32 *ptr asm("t7") = &D_0071F888;
    /* matching device: load the threshold through its address. */
    asm("" : "+r"(ptr));
    f32 epsilon = *ptr;

    temp_vf4 = ee_vsub_xyzw(arg2, M2C_FIELD(arg0, s128 *, 0x10));
    temp_vf1 = ee_vmul_xyzw(temp_vf4, temp_vf4);
    temp_vf2 = ee_vmul_xyzw(arg1, temp_vf4);
    temp_vf1_2 = ee_vaddy_xyw(temp_vf1, temp_vf1, temp_vf1);
    temp_vf2_2 = ee_vaddy_xyw(temp_vf2, temp_vf2, temp_vf2);
    s128 first = ee_vaddz_xyzw(temp_vf1_2, temp_vf1_2);

    temp_t6 = ee_low(first);
    temp_t6_2 = ee_vaddz_xyzw(temp_vf2_2, temp_vf2_2);
    if (!(temp_t6 < epsilon)) {
        /* matching device: constrain scheduling at this use. */
        __asm__ volatile("" : "+r"(temp_t6_2));
        temp_vf1_3 = ee_vsub_xyzw(arg1, ee_vmulx_xyzw(temp_vf4, (((ee_low(temp_t6_2)) / temp_t6))));
        M2C_FIELD(arg0, s128 *, 0xF0) = ee_vadd_xyzw(M2C_FIELD(arg0, s128 *, 0xF0), ee_vmulx_xyzw(ee_vopmsub_xyz(temp_vf1_3, temp_vf4, ee_vopmula_xyz(temp_vf4, temp_vf1_3), temp_vf1_3), ((1.0f / temp_t6))));
    }
}
