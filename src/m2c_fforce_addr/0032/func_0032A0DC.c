/* matching device: -Os -G0 -fforce-addr preserves the EE instruction selection and scheduling. */
#include "common.h"
typedef long long v2di __attribute__((vector_size(16)));
#include "m2c_macros.h"
M2C_UNK *_Znwj();
void func_0020AE70();
void func_0032C7C4();
void func_0033BFB8();
s32 func_00346A14();
void func_00350C18();
void func_003554D4();
void func_0035AB88();
void func_0037C868();
void func_00441F40();
void func_004432CC();
extern M2C_UNK D_006B2620;
extern M2C_UNK D_006B2658;
extern M2C_UNK D_0070C640;
extern M2C_UNK D_0070C648, D_0070C650;
extern M2C_UNK D_0070C658;

void func_0032A0DC(void *arg0, void *arg1, s32 arg2) {
    u8 sp[0x40];
    M2C_UNK *var_s1;
    M2C_UNK *var_s2;
    s32 var_s3;
    void *var_s0;
    void *var_s4;

    var_s0 = arg0;
    var_s4 = arg1;
    var_s3 = arg2 & 0xFF;
    var_s2 = &M2C_FIELD(sp, M2C_UNK *, 0x20);
    func_0035AB88(sp, &D_0070C640);
    func_0020AE70(var_s0, &D_0070C640, 0x6D0, sp, 2);
    M2C_FIELD(var_s0, void **, 0x64) = var_s4;
    M2C_FIELD(var_s0, void **, 0x60) = var_s0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006B2620;
    M2C_FIELD(var_s0, M2C_UNK **, 0x58) = &D_006B2658;
    var_s1 = _Znwj(0x70);
    func_00350C18(var_s2, &D_0070C650, 0, 4, &D_0070C648);
    func_0035AB88(sp, &D_0070C658);
    func_0033BFB8(var_s1, var_s2, sp, 2);
    M2C_FIELD(var_s0, M2C_UNK **, 0x68) = var_s1;
    func_003554D4(var_s0 + 0x70);
    func_00441F40(var_s0 + 0x340);
    M2C_FIELD(var_s0, s32 *, 0x390) = 0;
    M2C_FIELD(var_s0, s128 *, 0x380) = (s128) 0;
    M2C_FIELD(var_s0, s32 *, 0x3AC) = -1;
    M2C_FIELD(var_s0, s8 *, 0x3C8) = 1;
    M2C_FIELD(var_s0, s16 *, 0x3D8) = -1;
    M2C_FIELD(var_s0, s16 *, 0x3DA) = -1;
    M2C_FIELD(var_s0, s16 *, 0x3DC) = -1;
    M2C_FIELD(var_s0, s16 *, 0x3DE) = -1;
    M2C_FIELD(var_s0, s32 *, 0x3A8) = 0;
    M2C_FIELD(var_s0, s32 *, 0x3B0) = 0;
    M2C_FIELD(var_s0, s32 *, 0x3B4) = 0;
    M2C_FIELD(var_s0, s32 *, 0x3B8) = 0;
    M2C_FIELD(var_s0, s32 *, 0x3C0) = 0;
    M2C_FIELD(var_s0, s32 *, 0x3C4) = 0;
    M2C_FIELD(var_s0, s8 *, 0x3C9) = 0;
    M2C_FIELD(var_s0, s8 *, 0x3CA) = 0;
    M2C_FIELD(var_s0, s8 *, 0x3CB) = 0;
    M2C_FIELD(var_s0, s8 *, 0x3CC) = 0;
    M2C_FIELD(var_s0, s32 *, 0x3D0) = 0;
    M2C_FIELD(var_s0, s32 *, 0x3D4) = 0;
    M2C_FIELD(var_s0, s32 *, 0x400) = 0;
    M2C_FIELD(var_s0, s32 *, 0x404) = 0;
    M2C_FIELD(var_s0, s32 *, 0x408) = 0;
    func_004432CC(var_s0 + 0x410);
    M2C_FIELD(var_s0, s32 *, 0x6A0) = 0;
    M2C_FIELD(var_s0, s32 *, 0x6A4) = 0;
    func_0037C868(var_s0 + 0x6A8);
    func_0032C7C4(var_s0, var_s3);
    {
        s128 v = M2C_FIELD(var_s0, s128 *, 0x80);
        s32 y = M2C_FIELD(var_s0, s32 *, 0xBC);
        s128 lo, hi;
        /* matching device: replace the Y lane and preserve the upper pair. */
        __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
        hi = (s128)__builtin_mips5900_pcpyud((v2di)v, (v2di)v);
        M2C_FIELD(var_s0, s128 *, 0x3E0) = (s128)__builtin_mips5900_pcpyld((v2di)hi, (v2di)lo);
    }
    M2C_FIELD(var_s0, s8 *, 0x3CD) = func_00346A14(M2C_FIELD(var_s4, s32 *, 4), 4);
}
