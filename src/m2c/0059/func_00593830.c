#include "common.h"
#include "m2c_macros.h"

void func_0032FA90(void *, f32, f32);
void func_00345610(void *, f32, f32, f32, f32);

/* matching device: keep the packed maximum in t7 */
static inline s32 EE_pmaxw(s32 a, s32 b) {
    register s32 r asm("t7");
    __asm__("pmaxw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b));
    return r;
}
/* matching device: keep the packed minimum in t6 */
static inline s32 EE_pminw(s32 a, s32 b) {
    register s32 r asm("t6");
    __asm__("pminw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b));
    return r;
}
/* matching device: read the low vector word */
static inline s32 EE_wordx(s32 a) {
    s32 r;
    asm("sll %0,%1,0" : "=r"(r) : "r"(a));
    return r;
}
s32 func_00593830(void *arg0) {
    f32 value;

    /* matching device: form the lower bound in t5 for the packed maximum. */
    register s32 zero asm("t5") = 0;

    /* matching device: reuse t6 as the minimum destination. */
    register s32 lim asm("t6") = 2;

    s32 count = 99 - M2C_FIELD(arg0, s32 *, 0x108);
    s32 index = EE_wordx(EE_pminw(EE_wordx(EE_pmaxw(count, zero)), lim));
    value = M2C_FIELD(index * 4 + arg0, f32 *, 0x178);
    if (value > 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x14C) = value;
    }
    func_0032FA90(M2C_FIELD(arg0, void **, 0x168), M2C_FIELD(arg0, f32 *, 0x170),
                  M2C_FIELD(arg0, f32 *, 0x174));
    func_00345610(M2C_FIELD(arg0, void **, 0x20), 0.5235987f, 0.3f, 6.0f, (0.100000001f));
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32(**)(void *), 0x24)(arg0);
}
