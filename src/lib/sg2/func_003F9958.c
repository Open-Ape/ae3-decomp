#include "common.h"
#include "m2c_macros.h"
s32 func_00403410(s32);
s32 func_00403808(s32);
int sprintf(char *, const char *, ...);
char *strcat(char *, const char *);
extern char D_007275E0;
extern char D_00727608;
extern char D_00727618;
extern char D_00727630;
extern char D_00727650;
extern char D_00727678;
extern char D_00727688;
extern char D_007276C0;
extern char D_007276F0;
extern char D_00727700;
extern char D_00727718;
extern char D_00727730;
extern char D_00727748;
extern char D_00727768;
extern char D_00727780;
extern char D_0072C498;
extern char D_0072C4A0;

void func_003F9958(s32 arg0, char *arg1, s32 arg2) {
    s32 *var_s0;
    s32 temp_t6;
    s32 var_s1;
    void *temp_v0;

    if (func_00403808(arg0) != 0) {
        char marks[2][2] = {"#", "-"};
        char buf[128];
        temp_v0 = (void *)func_00403410(arg0);
        *arg1 = 0;
        buf[0] = 0;
        var_s0 = temp_v0 + 0x31C;
        sprintf(buf, &D_007275E0);
        strcat(buf, &D_00727608);
        for (var_s1 = 0; var_s1 < 16; var_s1++) {
            if (*var_s0 != 0) {
                strcat(buf, marks[arg2 % 2]);
            } else {
                strcat(buf, &D_0072C498);
            }
            var_s0 += 28;
        }
        strcat(buf, &D_0072C4A0);
        strcat(arg1, buf);
        sprintf(buf, &D_00727618, M2C_FIELD(temp_v0, s32 *, 4));
        strcat(arg1, buf);
        temp_t6 = M2C_FIELD(temp_v0, s32 *, 0x14);
        if (temp_t6 == 1)
            strcat(arg1, &D_00727630);
        else if (temp_t6 == 2)
            strcat(arg1, &D_00727748);
        else if (temp_t6 == 3)
            strcat(arg1, &D_00727780);
        else
            strcat(arg1, &D_00727768);
        sprintf(buf, &D_00727650, 0x200, M2C_FIELD(temp_v0, s32 *, 0x26C), M2C_FIELD(temp_v0, s32 *, 0x268));
        strcat(arg1, buf);
        strcat(arg1, &D_00727678);
        sprintf(buf, &D_00727688, M2C_FIELD(temp_v0, s32 *, 0x2C), M2C_FIELD(temp_v0, s32 *, 0x30), M2C_FIELD(temp_v0, s32 *, 0x40));
        strcat(arg1, buf);
        sprintf(buf, &D_007276C0, M2C_FIELD(temp_v0, s32 *, 0x44), M2C_FIELD(temp_v0, s32 *, 0x48));
        strcat(arg1, buf);
        strcat(arg1, &D_007276F0);
        if (M2C_FIELD(temp_v0, s32 *, 0x54) == 0) {
            sprintf(buf, &D_00727718);
        } else {
            sprintf(buf, &D_00727700);
        }
        strcat(arg1, buf);
        sprintf(buf, &D_00727700);
        sprintf(buf, &D_00727730, M2C_FIELD(temp_v0, s32 *, 0x58) + 1);
        strcat(arg1, buf);
    }
}
