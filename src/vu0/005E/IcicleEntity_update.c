#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

s128 icicle_getGravity();
void EntityStateMachine_update();
void Timer_advance(void *, f32);
extern f32 game_pictureTime;

static inline f32 WordFloat(s32 x) { union { s32 i; f32 f; } u; u.i = x; return u.f; }
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: allow scalar inputs to ppacw */
#define EE_ppacw(a, b) m2c_ee_ppacw_bits(a, b)
static inline s128 EE_prot3w(s128 a) { return (s128)__builtin_mips5900_prot3w((v4si)a); }
#define EE_qmtc2_ni(a) ((s128)(a))
static inline s128 EE_vadd_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vadd(15, x, y, x); }
/* matching device: read the low vector word */
static inline s32 EE_wordx(s128 a) { s32 r; __asm__("sll %0,%1,0" : "=&r"(r) : "r"(a)); return r; }
void IcicleEntity_update(void *arg0) {
    Timer_advance(arg0 + 0x194, 1.0f);
    Timer_advance(arg0 + 0x1B0, 1.0f);
    EntityStateMachine_update(M2C_FIELD(arg0, s32 *, 0x110));
    f32 value;
    if (!(M2C_FIELD(arg0, u8 *, 0x198) == 0)) {
        M2C_FIELD(arg0, f32 *, 0x190) = (f32) (WordFloat( EE_wordx(EE_prot3w(icicle_getGravity()))) * M2C_FIELD(arg0, f32 *, 0x19C));
        Timer_advance(arg0 + 0x19C, M2C_FIELD(arg0, f32 *, 0xE4));
        value = M2C_FIELD(arg0, f32 *, 0xE8);
        /* matching device: load the value into an FPU register before the shared store. */
        __asm__ volatile("" : : "f"(value));
    } else {
        value = M2C_FIELD(arg0, f32 *, 0xE8);
        /* matching device: load the value into an FPU register before the shared store. */
        __asm__ volatile("" : : "f"(value));
        M2C_FIELD(arg0, f32 *, 0x190) = 0.0f;
    }
    M2C_FIELD(arg0, f32 *, 0x1A4) = value;
    f32 zero = 0;
    f32 scale = M2C_FIELD(arg0, f32 *, 0x190) * game_pictureTime;
    M2C_FIELD(arg0, s128 *, 0x120) = EE_vadd_xyzw((s128) M2C_FIELD(arg0, s128 *, 0x120), EE_qmtc2_ni(EE_ppacw(EE_ppacw(1.0f, zero), EE_ppacw(scale, zero))));
}
