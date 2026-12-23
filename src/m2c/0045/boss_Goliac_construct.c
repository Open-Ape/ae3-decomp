#include "common.h"
#include "m2c_macros.h"

void boss_bossBase_construct_base();
s32 func_00103E60();
void *func_00107214(M2C_UNK *);
void func_0010A7A4();
void func_0010A7FC();
void Octaword_fromText();
extern M2C_UNK D_006A3DF8;
extern M2C_UNK boss_Goliac_vtable;
extern M2C_UNK D_006BACA0;
extern M2C_UNK D_006BAD28;
extern M2C_UNK D_006BAD30;
extern M2C_UNK D_006BAD40;
extern M2C_UNK D_006BAD50;
extern M2C_UNK D_006BAD60;

typedef int v4si __attribute__((vector_size(16)));
static inline s128 EE_ppacw(s128 a, s128 b) { return (s128)__builtin_mips5900_ppacw((v4si)a, (v4si)b); }
void boss_Goliac_construct(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    s128 temp_s0;
    s32 var_s1;
    void *temp_s3;
    void *var_s0;

    var_s1 = 2;
    /* matching device: pack the scalar zero through a GPR. */
    s32 zero = 0;
    __asm__("ppacw %0,%1,%1" : "=&r"(temp_s0) : "r"(zero));
    temp_s0 = EE_ppacw(temp_s0, temp_s0);
    temp_s3 = arg0 + 0x130;
    Octaword_fromText(sp, &D_006BAD28);
    var_s0 = temp_s3;
    boss_bossBase_construct_base(arg0, sp, temp_s0, 6);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &boss_Goliac_vtable;
    do {
        var_s1 -= 1;
        func_0010A7A4(var_s0);
        var_s0 += 0x40;
    } while (var_s1 != -1);
    M2C_FIELD(arg0, s32 *, 0x124) = func_00103E60(arg0, &D_006BACA0, &D_006BAD30);
    M2C_FIELD(arg0, s32 *, 0x128) = func_00103E60(arg0, &D_006BACA0, &D_006BAD50);
    M2C_FIELD(arg0, void **, 0x12C) = func_00107214(&D_006BAD60);
    func_0010A7FC(temp_s3, M2C_FIELD(arg0, s32 *, 0x124), &D_006BAD40, &D_006A3DF8, 4);
    func_0010A7FC(arg0 + 0x170, M2C_FIELD(arg0, s32 *, 0x128), &D_006BAD40, &D_006A3DF8, 4);
    func_0010A7FC(arg0 + 0x1B0, M2C_FIELD(arg0, void **, 0x12C), &D_006BAD40, &D_006A3DF8, 4);
}
