/* matching device: -fno-optimize-sibling-calls for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void boss_ColorFlash_update();
void Model_setFog(s32, s128, f32);
void Model_enableFog();

static inline f32 WordFloat(s32 x) { union { s32 i; f32 f; } u; u.i = x; return u.f; }
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
static inline s128 EE_pcpyud(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyud((v2di)a, (v2di)b); }
static inline s128 EE_prot3w(s128 a) { return (s128)__builtin_mips5900_prot3w((v4si)a); }
/* matching device: extract the low vector word into a distinct register. */
static inline s32 EE_wordx(s128 a) { s32 r; __asm__("sll %0,%1,0" : "=&r"(r) : "r"(a)); return r; }
/* Moves the color flash after a hit on by one frame and colors the model with it, or switches the coloring off. */
void BreakableEntity_updateColorFlash(void *arg0) {
    s128 temp_a1;
    void *var_s0;

    var_s0 = arg0;
    boss_ColorFlash_update(arg0 + 0xA30);
    if (M2C_FIELD(var_s0, s32 *, 0xA50) != 0) {
        temp_a1 = M2C_FIELD(var_s0, s128 *, 0xA40);
        Model_setFog(M2C_FIELD(var_s0, s32 *, 0x540), temp_a1, WordFloat(EE_wordx(EE_prot3w(EE_pcpyud(temp_a1, 0)))) * 0.4f);
    } else {
        Model_enableFog(M2C_FIELD(var_s0, s32 *, 0x540), 0);
    }
}
