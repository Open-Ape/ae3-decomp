/* matching device: -Os -G0 -fforce-addr preserves the EE instruction selection and scheduling. */
#include "common.h"
#include "m2c_macros.h"
void * func_00159C20();
void func_001E825C();
void func_0024DA28();
void func_0024DAC0();
s32 func_0024DC84();
s32 func_0024DC9C();
int func_00252B3C();
s32 func_00252BC4();
int func_00252C18();
void * func_00252E1C();
int snprintf(char *, u32, const char *, ...);
char *strncat(char *, const char *, u32);
char * strncpy(char *, const char *, u32);
extern u8 D_006354D0;
extern char D_006EE620;
extern char D_006EE628;
extern char D_006EE638;
extern char D_006EE680;
extern char D_006EE688;
extern char D_006EE690;

void func_00520EF8(void *arg0, const char *arg1, const char *arg2) {
    char sp[0x80] __attribute__((aligned(16)));
    M2C_UNK sp80;
    char *temp_s3;
    s32 temp_s0;
    void *temp_s2;

    strncpy(arg0, arg1, 0x40);
    temp_s3 = arg0 + 0x40;
    strncpy(temp_s3, arg2, 0x40);
#ifndef VERSION_SCPS_15096
    if (D_006354D0 != 0) {
        snprintf(temp_s3, 0x40, &D_006EE680, arg2, func_00159C20());
    }
#endif
    temp_s2 = func_00252E1C();
    func_0024DA28(&sp80);
    strncpy(sp, arg0, 0x80);
    strncat(sp, &D_006EE620, 0x80);
    strncat(sp, temp_s3, 0x80);
    strncat(sp, &D_006EE688, 0x80);
    func_00252B3C(temp_s2, sp, func_00252C18(temp_s2), 0);
    func_00252BC4(temp_s2, &sp80, arg0, &D_006EE690);
    M2C_FIELD(arg0, s32 *, 0x80) = func_0024DC84(&sp80, temp_s3);
    strncpy(sp, arg0, 0x80);
    strncat(sp, &D_006EE620, 0x80);
    strncat(sp, temp_s3, 0x80);
    strncat(sp, &D_006EE628, 0x80);
    func_00252B3C(temp_s2, sp, func_00252C18(temp_s2), 0);
    func_00252BC4(temp_s2, &sp80, arg0, &D_006EE638);
    temp_s0 = func_0024DC84(&sp80, temp_s3);
    func_001E825C(temp_s0, func_0024DC9C(&sp80, temp_s3), temp_s3, 2);
    func_0024DAC0(&sp80);
}
