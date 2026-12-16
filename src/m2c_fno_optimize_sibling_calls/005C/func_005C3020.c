/* matching device: -fno-optimize-sibling-calls for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void func_002464D0();
void func_0026B310(s32, s128, f32);
void func_0026B3A4();

static inline f32 WordFloat(s32 x) { union { s32 i; f32 f; } u; u.i = x; return u.f; }
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
static inline s128 EE_pcpyud(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyud((v2di)a, (v2di)b); }
static inline s128 EE_prot3w(s128 a) { return (s128)__builtin_mips5900_prot3w((v4si)a); }
/* matching device: extract the low vector word into a distinct register. */
static inline s32 EE_wordx(s128 a) { s32 r; __asm__("sll %0,%1,0" : "=&r"(r) : "r"(a)); return r; }
void func_005C3020(void *arg0) {
    s128 temp_a1;
    void *var_s0;

    var_s0 = arg0;
    func_002464D0(arg0 + 0xA30);
    if (M2C_FIELD(var_s0, s32 *, 0xA50) != 0) {
        temp_a1 = M2C_FIELD(var_s0, s128 *, 0xA40);
        func_0026B310(M2C_FIELD(var_s0, s32 *, 0x540), temp_a1, WordFloat(EE_wordx(EE_prot3w(EE_pcpyud(temp_a1, 0)))) * 0.4f);
    } else {
        func_0026B3A4(M2C_FIELD(var_s0, s32 *, 0x540), 0);
    }
}
