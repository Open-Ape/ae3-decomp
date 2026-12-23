/* The two halfword assignments suggest a packed handle. */
typedef struct __attribute__((packed)) { unsigned short lo, hi; } Handle;
#include "common.h"
#include "m2c_macros.h"

void *func_00165518(void *, s128 *, s128, s128);
s32 func_0026B4A0(void *);
void func_003235D4(void *, s32, u32);
M2C_UNK **func_003244CC(void *, void *);
void *func_00334868(s32);
void func_00344534(void *, s32);
s32 func_00350D00(s32, s32, s32);
void Octaword_fromText(void *, const void *);
void func_00580D84(s32 *);
extern M2C_UNK D_006B1BA0;
extern M2C_UNK D_007099B8;

typedef int v4si __attribute__((vector_size(16)));
/* matching device: pack scalar pairs into the low words of a vector. */
static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: select the EE ppacw instruction sequence. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: select the EE ppacw instruction sequence. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}
void func_00580418(void *arg0, s32 arg1) {
    u8 sp[0x70] __attribute__((aligned(16)));
    void *temp_v0;

    func_003235D4(arg0, arg1, 1);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BA0;
    func_00580D84(arg0 + 0x30);
    M2C_FIELD(arg0, s16 *, 0x3C) = -1;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    M2C_FIELD(arg0, s16 *, 0x3E) = -1;
    func_00350D00((s32)sp, 7, 0);
    M2C_FIELD(sp, s128 *, 0x20) = M2C_FIELD(sp, s128 *, 0x0);
    M2C_FIELD(sp, s128 *, 0x30) = M2C_FIELD(sp, s128 *, 0x10);
    temp_v0 = func_003244CC(arg0, (sp + 0x20));
    M2C_FIELD(arg0, void **, 0x30) = temp_v0;
    func_0026B4A0((void *)*M2C_FIELD(temp_v0, s32 **, 4));
    *M2C_FIELD(arg0, void ***, 0xC) = func_00334868(arg1);
    func_00344534((void *)arg1, 0);
    Octaword_fromText((sp + 0x50), &D_007099B8);

    void *dst = sp + 0x40;
    /* matching device: keep the key address in the second argument register. */
    register void *key asm("a1") = sp + 0x50;
    func_00165518(dst, key, (s128)0, MakeVec4(3.0f, 3.0f, 3.0f, 0.0f));
    *(Handle *)(arg0 + 0x3C) = *(Handle *)(sp + 0x40);
}
