#include "common.h"
#include "m2c_macros.h"
extern f32 game_pictureTime;
extern u8 stickInputs[];

static inline f32 WordFloat(s32 x) { union { s32 i; f32 f; } u; u.i = x; return u.f; }
typedef float v4sf __attribute__((vector_size(16)));
#define EE_qmfc2_ni(a) ((s128)(a))
static inline s128 EE_vaddy_xyw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vaddbc(11, x, y, 2, x); }
static inline s128 EE_vaddz_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vaddbc(15, x, y, 4, x); }
static inline s128 EE_vmul_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmul(15, x, y, x); }
/* matching device: read the low vector word */
static inline s32 EE_wordx(s128 a) { s32 r; __asm__("sll %0,%1,0" : "=r"(r) : "r"(a)); return r; }
/* Tracks elapsed time or qualifying right stick turns, depending on the mode, and resets progress after a long pause. */
void StickCounter_update(void *arg0) {
    f32 temp_f0;
    f32 var_f0;
    s128 temp_vf2;
    s128 temp_vf2_2;
    s32 temp_t6;
    void *temp_s1;

    u8 *base = stickInputs;
    temp_s1 = base + 0x80;
    if (M2C_FIELD(base, u8 *, 0xD4) != 0) {
        v4sf rhs = M2C_FIELD(base, v4sf *, 0x90);
        /* matching device: keep the vector product in vf2. */
        register v4sf lhs asm("vf2") = M2C_FIELD(arg0, v4sf *, 0x30);
        temp_vf2 = EE_vmul_xyzw((s128)lhs, (s128)rhs);
        temp_vf2_2 = EE_vaddy_xyw(temp_vf2, temp_vf2);
        /* matching device: reserve f0 for the zero comparison. */
        register f32 z asm("$f0") = 0.0f;
        /* matching device: keep the zero live through the dot product. */
        __asm__("" : "+f"(z));
        if (WordFloat(EE_wordx(EE_qmfc2_ni(EE_vaddz_xyzw(temp_vf2_2, temp_vf2_2)))) > z) {
            M2C_FIELD(arg0, s32 *, 0x14) = (s32) (M2C_FIELD(arg0, s32 *, 0x14) + 1);
        }
        M2C_FIELD(arg0, f32 *, 0x18) = z;
    } else {
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x18) + game_pictureTime;
        M2C_FIELD(arg0, f32 *, 0x18) = temp_f0;
        if (M2C_FIELD(arg0, f32 *, 0x1C) <= temp_f0) {
            M2C_FIELD(arg0, f32 *, 4) = 0.0f;
            M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 4)(arg0);
        }
    }
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x20);
    if (temp_t6 == 0) {
        if (M2C_FIELD(arg0, f32 *, 0x18) < M2C_FIELD(arg0, f32 *, 0x1C)) {
            var_f0 = M2C_FIELD(arg0, f32 *, 4) + game_pictureTime;
            goto block_7;
        }
    } else if (temp_t6 == 1) {
        var_f0 = (f32) M2C_FIELD(arg0, s32 *, 0x14);
block_7:
        M2C_FIELD(arg0, f32 *, 4) = var_f0;
    }
    if (M2C_FIELD(temp_s1, f32 *, 0x50) == 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x10) = (f32) (M2C_FIELD(arg0, f32 *, 0x10) + game_pictureTime);
    } else {
        M2C_FIELD(arg0, f32 *, 0x10) = 0.0f;
    }
    M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(temp_s1, s128 *, 0x10);
}
