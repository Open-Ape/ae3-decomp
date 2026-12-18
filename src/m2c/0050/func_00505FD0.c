#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0015DA88(void);
void func_0015DAD0(void *, s32);
void func_0015DAD8(void *, s32, s32);
void func_0015DAE0(void *, s32);
void func_0015DAE8(s32, ...);
void func_002473E4(void *, const void *, const void *);
void func_00247448(void *, const void *, const void *);
s32 func_002474A4(const void *, const void *, s32);
extern M2C_UNK D_00649310;
extern M2C_UNK D_00649350;
extern s32 D_00649DC4;
extern M2C_UNK D_006EAEC0;

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
static inline s128 EE_pcpyud(s128 a, s128 b) { return (s128)__builtin_mips5900_pcpyud((v2di)a, (v2di)b); }
static inline s128 EE_prot3w(s128 a) { return (s128)__builtin_mips5900_prot3w((v4si)a); }
/* matching device: read the low vector word */
static inline f32 EE_floatx(s128 a) { f32 r; __asm__("sll %0,%1,0" : "=r"(r) : "r"(a)); return r; }
/* matching device: read the low vector word */
static inline s32 EE_wordx(s128 a) { s32 r; __asm__("sll %0,%1,0" : "=r"(r) : "r"(a)); return r; }
s32 func_00505FD0(void *arg0, s32 arg1) {
    u8 sp[0x10] __attribute__((aligned(16)));
    s32 temp_s0;
    char *temp_s2;
    s32 temp_t6;
    M2C_UNK *temp_v0;
    /* matching device: extract the depth in the second argument register. */
    register s32 var_a1 asm("a1");

    temp_s2 = arg0 + 0x10;
    if (func_002474A4(&D_00649350, temp_s2, 1) == 0) {
        temp_s0 = 0x800 - ((s32) D_00649DC4 / 2);
        func_00247448(sp, &D_00649310, temp_s2);
        temp_v0 = func_0015DA88();
        func_0015DAD0(temp_v0, -1);
        func_0015DAD8(temp_v0, (s32) EE_floatx(M2C_FIELD(sp, s128 *, 0x0)) - 0x700, (s32) EE_floatx(EE_prot3w(M2C_FIELD(sp, s128 *, 0x0))) - temp_s0);
        temp_t6 = M2C_FIELD(arg0, s32 *, 0x28);
        if (temp_t6 == -1) {
            func_002473E4(sp, &D_00649310, temp_s2);
            var_a1 = EE_wordx(EE_pcpyud(M2C_FIELD(sp, s128 *, 0x0), 0));
        } else {
            var_a1 = temp_t6;
        }
        func_0015DAE0(temp_v0, var_a1);
        func_0015DAE8((s32)temp_v0, &D_006EAEC0, M2C_FIELD(arg0, s32 *, 0x20));
    }
    return arg1;
}
