/* matching device: folder flags -Os -G0 -mvu0-use-vf1-vf31 preserve the EE instruction order. */
#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: read the low vector word without conversion */
static inline f32 ee_low(s128 a) { f32 t; __asm__("sll %0,%1,0" : "=r"(t) : "r"(a)); return t; }
/* matching device: insert the low scalar word in Y */
#define ee_pextlw(a,b) __extension__ ({ s128 r; __asm__("pextlw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
/* matching device: preserve the square root latency */
static inline f32 ee_sqrt(f32 a) { f32 t; __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(t) : "f"(a)); return t; }
static inline s128 ee_vaddy_xyw(s128 a, s128 b, s128 old) { return (s128)__builtin_mips5900_vaddbc(11,(v4sf)a,(v4sf)b,2,(v4sf)old); }
static inline s128 ee_vaddz_xyzw(s128 a, s128 b) { return (s128)__builtin_mips5900_vaddbc(15,(v4sf)a,(v4sf)b,4,(v4sf)a); }
/* matching device: read VU0 constant */
register v4sf ee_zero asm("vf0");
#define ee_vf0() ((s128)ee_zero)
static inline s128 ee_vmul_xyzw(s128 a, s128 b) { return (s128)__builtin_mips5900_vmul(15,(v4sf)a,(v4sf)b,(v4sf)a); }
static inline s128 ee_vmulq_xyzw(s128 a, f32 q) { return (s128)__builtin_mips5900_vmulf(15,(v4sf)a,q,(v4sf)a); }
static inline f32 ee_vrsqrt(s128 a, s128 b) { return __builtin_mips5900_vrsqrt((v4sf)a,8,(v4sf)b,1); }
static inline s128 ee_vsub_xyzw(s128 a, s128 b) { return (s128)__builtin_mips5900_vsub(15,(v4sf)a,(v4sf)b,(v4sf)a); }
#define ee_vwaitq(q) __builtin_mips5900_vwaitq(q)

s128 func_0033DCA4(void *arg0) {
    s128 temp_t7;
    s128 temp_t7_2;
    s128 temp_t7_3;
    s128 temp_t7_4;
    s128 temp_vf1;
    s128 temp_vf1_2;
    s128 temp_vf1_3;
    s128 temp_vf1_4;
    s128 temp_vf2;
    s128 temp_vf2_2;
    s128 temp_vf2_3;
    s128 temp_vf2_4;
    s128 temp_vf3;
    s128 var_vf2;
    void *temp_t4;

    temp_vf3 = ee_vsub_xyzw(ee_vf0(), ee_vf0());
    temp_t4 = M2C_FIELD(arg0, void **, 0x350);
    var_vf2 = ee_vsub_xyzw(temp_vf3, M2C_FIELD(arg0, s128 *, 0xE0));
    if (temp_t4 != NULL) {
        union { s32 bits; f32 value; } zero;
        zero.bits = 0;

        temp_t7 = M2C_FIELD(arg0, s128 *, 0x360);
        temp_t7_2 = m2c_ee_pcpyld(m2c_ee_pcpyud(temp_t7, temp_t7), ee_pextlw(zero.bits, temp_t7));
        {
            /* matching device: stage the value in vf2 before assignment. */
            register s128 stage asm("vf2") = ee_vmul_xyzw(temp_t7_2, temp_t7_2);
            /* matching device: make the register binding visible to the compiler. */
            __asm__("" : "+j"(stage));
            temp_vf2 = stage;
        }
        temp_vf2_2 = ee_vaddy_xyw(temp_vf2, temp_vf2, temp_vf2);
        temp_vf2_3 = ee_vmulq_xyzw(temp_t7_2, ee_vwaitq(ee_vrsqrt(ee_vf0(), ee_vaddz_xyzw(temp_vf2_2, temp_vf2_2))));
        temp_vf1 = ee_vmul_xyzw(temp_vf2_3, temp_vf2_3);
        temp_vf1_2 = ee_vaddy_xyw(temp_vf1, temp_vf1, temp_vf1);
        var_vf2 = ee_vsub_xyzw(temp_vf3, temp_vf2_3);
        if (ee_sqrt(ee_low(ee_vaddz_xyzw(temp_vf1_2, temp_vf1_2))) == zero.value) {
            temp_t7_3 = M2C_FIELD(arg0, s128 *, 0x20);
            temp_vf2_4 = ee_vsub_xyzw(M2C_FIELD(temp_t4, s128 *, 0x30), m2c_ee_pcpyld(m2c_ee_pcpyud(temp_t7_3, temp_t7_3), ee_pextlw(M2C_FIELD(arg0, s32 *, 0x5C), temp_t7_3)));
            temp_t7_4 = m2c_ee_pcpyld(m2c_ee_pcpyud(temp_vf2_4, temp_vf2_4), ee_pextlw(0, temp_vf2_4));
            temp_vf1_3 = ee_vmul_xyzw(temp_t7_4, temp_t7_4);
            temp_vf1_4 = ee_vaddy_xyw(temp_vf1_3, temp_vf1_3, temp_vf1_3);
            var_vf2 = ee_vmulq_xyzw(temp_t7_4, ee_vwaitq(ee_vrsqrt(ee_vf0(), ee_vaddz_xyzw(temp_vf1_4, temp_vf1_4))));
        }
    }
    return var_vf2;
}
