#include "common.h"
#include "m2c_macros.h"
void func_003319A4(void *, s128, s32, f32);
typedef struct { s128 row[4]; } Matrix;
Matrix func_00332180(void *);
extern f32 D_00635488;
extern void **D_00697CF0;
extern s128 D_00709420;
extern f32 func_0057F63C(f32);
extern const f32 D_007094A8;

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: min.s */
static inline f32 EE_fminn(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline s128 EE_pcpyld(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyld((v2di)a, (v2di)b); }
static inline s128 EE_pcpyud(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyud((v2di)a, (v2di)b); }
/* matching device: insert y from the general register. */
#define EE_pextlw(a,b) ({ register s128 r asm("t7"); __asm__("pextlw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })
static inline s128 EE_ppacw(s128 a, s128 b) { return (s128)__builtin_mips5900_ppacw((v4si)a, (v4si)b); }
static inline s128 EE_prot3w(s128 a) { return (s128)__builtin_mips5900_prot3w((v4si)a); }
#define EE_qmfc2_ni(a) ((s128)(a))
#define EE_qmtc2_ni(a) ((s128)(a))
static inline s128 EE_vmadday_xyzw(s128 a, s128 b, s128 c) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 2, y); }
static inline s128 EE_vmaddaz_xyzw(s128 a, s128 b, s128 c) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 4, y); }
static inline s128 EE_vmaddw_xyzw(s128 a, s128 b, s128 c) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 8, y); }
static inline s128 EE_vmulax_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmulbc(15, x, y, 1, x); }
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, x); }
/* matching device: read the low vector word */
static inline s32 EE_wordx(s128 a) { register s32 r asm("t7"); __asm__("sll %0,%1,0" : "=r"(r) : "r"(a)); return r; }
void func_0031EE30(void *arg0) {
    Matrix matrix;
    f32 var_f21;
    s128 temp_s0_2;
    s128 temp_s0_3;
    s128 temp_vf2;
    s128 temp_vf2_2;
    s32 (***temp_v0)(void *);
    s32 temp_s0;
    s32 var_t6;

    temp_v0 = M2C_FIELD(*D_00697CF0, s32 (***(**)(void **, s128))(void *), 8)(D_00697CF0, D_00709420);
    temp_s0 = (**temp_v0)(temp_v0) == 0x22;
    matrix = func_00332180(arg0 + 0x220);
    var_t6 = 1;
    if (M2C_FIELD(arg0, u8 *, 0x420) == 0) {
        if (!(M2C_FIELD(arg0, f32 *, 0x434) <= M2C_FIELD(arg0, f32 *, 0x430))) {
            var_t6 = 0;
        }
        if ((var_t6 & 0xFF)) goto slower;
    }
    var_f21 = D_00635488;
    goto apply;
slower:
    var_f21 = M2C_FIELD(arg0, f32 *, 0x2B8);
    if (temp_s0) {
        /* matching device: hold the 10.0f literal address in t3. */
        register const f32 *p asm("t3") = &D_007094A8;
        asm("" : "+r"(p));
        var_f21 *= *p;
    }
apply: ;
    f32 zero = 0.0f;
    s128 xy, zw;
    /* matching device: keep the vertical offset in t7 for the first pack. */
    register s32 z asm("t7") = M2C_FIELD(arg0, s32 *, 0x280);
    /* matching device: upper and lower word pairs for the local offset. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(zero), "r"(z));
    __asm__("ppacw %0,%1,%1" : "=r"(xy) : "r"(zero));
    temp_vf2 = EE_ppacw(zw, xy);
    temp_s0_2 = M2C_FIELD(arg0, s128 *, 0x170);
    temp_vf2_2 = EE_vsub_xyzw(
        EE_qmtc2_ni(EE_pcpyld(
            EE_pcpyud(temp_s0_2, temp_s0_2),
            EE_pextlw(M2C_FIELD(arg0, s32 *, 0x1AC), temp_s0_2))),
        EE_vmaddw_xyzw(
            EE_vmaddaz_xyzw(
                EE_vmadday_xyzw(
                    EE_vmulax_xyzw(matrix.row[0], temp_vf2),
                    matrix.row[1], temp_vf2),
                matrix.row[2], temp_vf2),
            matrix.row[3], temp_vf2));
    temp_s0_3 = EE_prot3w(EE_qmfc2_ni(temp_vf2_2));
    func_003319A4(arg0 + 0xA0, EE_qmfc2_ni(temp_vf2_2), (s32)&func_0057F63C, zero);
    M2C_FIELD(arg0, f32 *, 0xE0) = zero;
    M2C_FIELD(arg0, f32 *, 0xE4) = var_f21;
    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) M2C_FIELD(arg0, f32 *, 0xEC);
    M2C_FIELD(arg0, s32 *, 0xF4) = EE_wordx(temp_s0_3);
    M2C_FIELD(arg0, f32 *, 0xE0) = EE_fminn(zero, var_f21);
    M2C_FIELD(arg0, f32 (**)(f32), 0xE8) = &func_0057F63C;
}
