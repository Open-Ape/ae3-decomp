#include "common.h"
#include "m2c_macros.h"

void func_00345570(void *, f32);
f32 func_0036DBF4(f32);

static inline f32 WordFloat(s32 x) { union { s32 i; f32 f; } u; u.i = x; return u.f; }
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: max.s */
static inline f32 Max(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
/* matching device: min.s */
static inline f32 Min(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
#define EE_qmfc2_ni(a) ((s128)(a))
static inline s128 EE_vaddy_xyw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vaddbc(11, x, y, 2, x); }
static inline s128 EE_vaddz_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vaddbc(15, x, y, 4, x); }
static inline s128 EE_vmul_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmul(15, x, y, x); }
/* matching device: read the low vector word */
static inline s32 EE_wordx(s128 a) { s32 r; __asm__("sll %0,%1,0" : "=r"(r) : "r"(a)); return r; }
void func_005A6444(void *arg0, void *arg1) {
    f32 amount;
    f32 scale;
    s128 product;
    s128 xy;
    f32 threshold;
    s32 bits;
    void *data;

    data = M2C_FIELD(arg1, void **, 0x41C);
    product = EE_vmul_xyzw((s128) M2C_FIELD(data, s128 *, 0x30), (s128) M2C_FIELD(data, s128 *, 0x20));
    xy = EE_vaddy_xyw(product, product);
    bits = EE_wordx(EE_qmfc2_ni(EE_vaddz_xyzw(xy, xy)));
    threshold = func_0036DBF4(0.06981316f);
    /* matching device: keep the extracted word in a GPR across the call. */
    __asm__("" : "+r"(bits) : "f"(threshold));
    if (WordFloat(bits) < threshold) {
        M2C_FIELD(arg0, f32 *, 0x40) = Min((f32) (M2C_FIELD(arg0, f32 *, 0x40) + 0.2f), 1.0f);
    }
    amount = M2C_FIELD(arg0, f32 *, 0x40);
    if (amount >= 0.5f) {
        if ((M2C_FIELD(arg1, s32 *, 0x334) ^ 4) != 0) {
            scale = 0.95f - (amount * 0.1f);
        } else {
            scale = 0.98f;
        }
        func_00345570(arg1, scale);
    }
    M2C_FIELD(arg0, f32 *, 0x40) = Max((f32) (M2C_FIELD(arg0, f32 *, 0x40) - 0.07f), 0.0f);
}
