#include "common.h"
#include "m2c_macros.h"
M2C_UNK func_002C66A4();
void func_002C773C(void *, s32, f32);
void Octaword_fromText(void *, const char *);
M2C_UNK func_003622A8();
s32 func_0036252C(M2C_UNK *, s128, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32);
extern const char D_006FB0A0[];

void func_002C880C(void *arg0) {
    s128 buf[4]; /* matching device: reserve the first 32 bytes before the name. */
    M2C_UNK *var_s1;

    var_s1 = (s32 *)&buf[2];
    func_002C773C(arg0, 0x03030303, 0.3f);
    /* matching device: keep the operand in a register here. */
    __asm__("" : "+r"(var_s1));
    M2C_FIELD(arg0, f32 *, 0x22C) = 0.05f;
    func_002C66A4(arg0);

    M2C_FIELD(arg0, s32 *, 0x288) = 0x21;
    M2C_FIELD(arg0, s32 *, 0x23C) = 0;
    M2C_FIELD(arg0, f32 *, 0x210) = -0.8726646f;
    M2C_FIELD(arg0, f32 *, 0x214) = 0.005f;
    func_003622A8(M2C_FIELD(arg0, s32 *, 0x29C), 1);
    Octaword_fromText(var_s1, D_006FB0A0);
    M2C_FIELD(arg0, s32 *, 0x29C) = func_0036252C(var_s1, M2C_FIELD(arg0, s128 *, 0), 0x40, 0x40, 0, 0, 0, 1.0f);
    M2C_FIELD(arg0, s32 *, 0x298) = 0;
}
