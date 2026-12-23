#include "common.h"
#include "m2c_macros.h"
void **func_0023F4A0();
s32 func_0023F6C4();
void **func_002410F8();
void func_00241200();
s32 func_0027F8CC();
void ***func_00281870();
s32 func_0028197C();
s32 Octaword_fromText();
char *strstr(const char *, const char *);
extern char D_006B8148;
extern char D_006B8160;

s32 func_00103E60(void **arg0, void *arg1, void *arg2) {
    u8 sp[0x80];
    void ***temp_s0;
    s32 temp_s0_2;
    void **temp_s0_3;
    void **temp_s0_4;
    s32 temp_s1;

    M2C_FIELD(*arg0, void (**)(void *, void **), 0x2C)(sp, arg0);
    temp_s0 = func_00281870();
    Octaword_fromText(&(*(s128 *)(sp + 64)), arg1);
    temp_s0_2 = func_0028197C(temp_s0, &(*(s128 *)(sp + 64)));
    Octaword_fromText(&(*(s128 *)(sp + 96)), arg2);
    temp_s1 = func_0027F8CC(temp_s0_2, &(*(s128 *)(sp + 96)), sp, 0);
    if (strstr(arg2, &D_006B8148) == 0) {
        if (strstr(arg2, &D_006B8160) == 0) {
            temp_s0_3 = func_002410F8();
            Octaword_fromText(&(*(s128 *)(sp + 96)), arg2);
            func_00241200(temp_s0_3, &(*(s128 *)(sp + 96)), temp_s1);
            temp_s0_4 = func_0023F4A0();
            Octaword_fromText(&(*(s128 *)(sp + 96)), arg2);
            func_0023F6C4(temp_s0_4, &(*(s128 *)(sp + 96)), temp_s1);
        }
    }
    return temp_s1;
}
