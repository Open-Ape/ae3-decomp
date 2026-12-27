#include "common.h"
#include "m2c_macros.h"
s64 dpadd(s64, s64);
s64 dpdiv(s64, s64);
s64 dpmul(s64, s64);
s32 sg2_getTickRate();
s64 litodp(s32);
extern s64 D_0072C590;
extern u8 D_0074E440[];

void Sg2Sequence_setSpeed(s32 arg0, s32 arg1) {
    s32 temp_v0;
    s64 temp_s1;
    /* matching device: keep the shared double numerator live across the calls */
    register s64 temp_s3 asm("$19");
    s64 var_v0;
    void *temp_s2;

    temp_s2 = (arg0 << 7) + D_0074E440;
    if (M2C_FIELD(temp_s2, s32 *, 8) >= 0) {
        temp_s3 = 0x3FFLL << 0x34;
        /* matching device: load the shared numerator before the conversion call. */
        __asm__("" : "+r"(temp_s3));
        M2C_FIELD(temp_s2, s64 *, 0x78) = litodp(arg1);
        var_v0 = dpmul(0x08319387LL << 0x23, dpdiv(temp_s3, M2C_FIELD(temp_s2, s64 *, 0x30)));
        temp_s1 = dpmul(dpmul(0x825D09LL << 0x27, dpdiv(temp_s3, var_v0)), M2C_FIELD(temp_s2, s64 *, 0x38));
        /* matching device: constrain the lifetime of temp_s1. */
        __asm__("" : "+r"(temp_s1));
        temp_v0 = sg2_getTickRate();
        var_v0 = litodp(temp_v0);
        if (temp_v0 < 0) {
            var_v0 = dpadd(var_v0, 0x41FLL << 0x34);
        }
        M2C_FIELD(temp_s2, s64 *, 0x40) = dpmul(dpmul(dpmul(temp_s1, dpdiv(temp_s3, var_v0)), M2C_FIELD(temp_s2, s64 *, 0x78)), D_0072C590);
    }
}
