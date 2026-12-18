/* matching device: folder flags -Os -G0 -mvu0-use-vf1-vf31 preserve the EE instruction order. */
#include "common.h"
#include "m2c_macros.h"
typedef struct { u128 r[4]; } Matrix;
u128 func_00106578(Matrix);
s8 func_0010C9B0();
s32 func_001651E4();
void * func_0016533C();
void func_00441F40();
void * func_00441F70();

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
/* matching device: accept scalar low lanes without widening to TI. */
#define EE_ppacw(x, y) __extension__ ({ s128 _out; __asm__("ppacw %0,%1,%2" : "=r"(_out) : "r"(x), "r"(y)); _out; })
static inline s128 EE_vmadday_xyzw(s128 a, s128 b, s128 c) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 2, y); }
static inline s128 EE_vmaddaz_xyzw(s128 a, s128 b, s128 c) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 4, y); }
static inline s128 EE_vmaddw_xyzw(s128 a, s128 b, s128 c) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmaddbc(15, x, y, (v4sf)c, 8, y); }
static inline s128 EE_vmulax_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmulbc(15, x, y, 1, x); }

void func_0010D1CC(void *arg0) {
    /* matching device: preserve alignment for quadword accesses. */
    u8 sp[0x80] __attribute__((aligned(16)));
    /* matching device: keep temp_vf2 in t5 across its uses. */
    register s128 temp_vf2 asm("t5");
    s32 temp_s2;
    s32 temp_t4;
    void *temp_s0;
    u8 * temp_v0;

    func_0010C9B0((sp + 0x0), arg0);
    if (M2C_FIELD(arg0, u8 *, 0x38) != 0) {
        temp_s2 = M2C_FIELD(arg0, s32 *, 0x24);
        if (temp_s2 != 0) {
            func_00441F40((sp + 0x40));
            func_00441F70((sp + 0x40), (sp + 0x0), temp_s2);
            M2C_FIELD(sp, s128 *, 0x0) = M2C_FIELD(sp, s128 *, 0x40);
            M2C_FIELD(sp, s128 *, 0x10) = M2C_FIELD(sp, s128 *, 0x50);
            M2C_FIELD(sp, s128 *, 0x20) = M2C_FIELD(sp, s128 *, 0x60);
            M2C_FIELD(sp, s128 *, 0x30) = M2C_FIELD(sp, s128 *, 0x70);
        }
    }
    s32 bit = M2C_FIELD(arg0, s32 *, 0xD4) & 1;
    /* matching device: constrain scheduling or register allocation. */
    __asm__("" : "+r"(bit));
    if (bit & 0xFF) {
        M2C_FIELD(arg0, s128 *, 0x60) = func_00106578(*(Matrix *)sp);
    }
    {
        /* matching device: stage the value before releasing t4. */
        register __typeof__(temp_t4) staged asm("t4") = M2C_FIELD(arg0, s32 *, 0xD4);

        temp_t4 = staged;
    }
    if (temp_t4 & 2) {
        /* matching device: keep this value in the specified register. */
        register s32 zero asm("t7") = 0;
        /* matching device: constrain scheduling or register allocation. */
        s128 upper = EE_ppacw(zero, zero); __asm__("" : "+r"(upper));
        /* matching device: pack the low pair in the former zero register. */
        register s128 lower asm("t7");
        /* matching device: merge the scalar words without a conversion. */
        __asm__("ppacw %0,%1,%2" : "=r"(lower) : "r"(0x3F800000), "r"(zero));
        temp_vf2 = EE_ppacw(upper, lower);
        /* matching device: constrain scheduling or register allocation. */
        __asm__("" : "+r"(temp_vf2));
        M2C_FIELD(arg0, s128 *, 0x70) = EE_vmaddw_xyzw(EE_vmaddaz_xyzw(EE_vmadday_xyzw(EE_vmulax_xyzw(M2C_FIELD(sp, s128 *, 0x0), temp_vf2), M2C_FIELD(sp, s128 *, 0x10), temp_vf2), M2C_FIELD(sp, s128 *, 0x20), temp_vf2), M2C_FIELD(sp, s128 *, 0x30), temp_vf2);
    }
    if (temp_t4 & 8) {
        M2C_FIELD(arg0, s128 *, 0x90) = M2C_FIELD(sp, s128 *, 0x0);
        M2C_FIELD(arg0, s128 *, 0xA0) = M2C_FIELD(sp, s128 *, 0x10);
        M2C_FIELD(arg0, s128 *, 0xB0) = M2C_FIELD(sp, s128 *, 0x20);
        M2C_FIELD(arg0, s128 *, 0xC0) = M2C_FIELD(sp, s128 *, 0x30);
    }
    temp_s0 = arg0 + 0xD0;
    if (func_001651E4(temp_s0) != 0) {
        temp_v0 = func_0016533C(temp_s0);
        M2C_FIELD(temp_v0, s32 *, 4) = 1;
        /* matching device: sequence this field access. */
        __asm__ volatile("" : : "m"(M2C_FIELD(temp_v0, s32 *, 4)) : "memory");
        M2C_FIELD(temp_v0, s32 *, 0) = 2;
    }
}
