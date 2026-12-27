#include "common.h"
#include "m2c_macros.h"
s128 PlayerBody_getLeftDirection(void *);
f32 PlayerBody_getRightLength(void *);
s128 PlayerBody_getRightDirection(void *);
void PlayerBody_turnToRight(void *, f32);
void PlayerBody_startSlide(void *, f32);

static inline f32 WordFloat(s32 x) { union { s32 i; f32 f; } u; u.i = x; return u.f; }
typedef float v4sf __attribute__((vector_size(16)));
v4sf PlayerBody_getFlatDirection(void *);
#define EE_qmtc2_ni(a) ((s128)(a))
static inline s128 EE_vaddy_xyw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vaddbc(11, x, y, 2, x); }
static inline s128 EE_vaddz_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vaddbc(15, x, y, 4, x); }
static inline s128 EE_vmul_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmul(15, x, y, x); }
/* matching device: read the low vector word */
static inline s32 EE_wordx(s128 a) { s32 r; __asm__("sll %0,%1,0" : "=r"(r) : "r"(a)); return r; }
s128 PlayerBody_slideWithStick(void *arg0, f32 fparg0, f32 fparg1) {
    s128 sp0;
    s128 temp_vf1;
    s128 temp_vf1_2;
    s128 var_s1;

    var_s1 = M2C_FIELD(arg0, s128 *, 0xE0);
    f32 weight = PlayerBody_getRightLength(arg0);
    f32 angle = 10.471973f;

    if (weight >= 0.9f) {
        PlayerBody_turnToRight(arg0, angle);
        var_s1 = PlayerBody_getRightDirection(arg0);
    }
    sp0 = (s128)PlayerBody_getFlatDirection(arg0);
    temp_vf1 = EE_vmul_xyzw(sp0, EE_qmtc2_ni(PlayerBody_getLeftDirection(arg0)));
    temp_vf1_2 = EE_vaddy_xyw(temp_vf1, temp_vf1);
    /* matching device: keep the reduced dot product in t7. */
    register s128 dot asm("t7") = EE_vaddz_xyzw(temp_vf1_2, temp_vf1_2);
    /* matching device: extract the low word in the same register. */
    asm("" : "+r"(dot));
    PlayerBody_startSlide(arg0, (fparg0 + (WordFloat(EE_wordx(dot)) * fparg1)) * -78.0f);
    return var_s1;
}
