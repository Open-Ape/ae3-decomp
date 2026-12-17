/* matching device: -fforce-addr separates the stack key and object field addresses. */
#include "common.h"
#include "m2c_macros.h"
void *func_0020B130();
void *func_0020B3F4();
void **func_0020B468(s32);
void func_0035AB88(void *, const char *);
int sprintf(char *, const char *, ...);
extern s128 D_006B8BA0;
extern const char D_006B8BB0[];

void func_00442274(s32 arg0) {
    char text[0x80] __attribute__((aligned(16)));
    s128 key[2];
    s32 *var_s0;
    s32 *var_s2;
    s32 temp_a0;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s2_2;
    s32 var_s3;
    void **temp_v0;
    void **temp_v0_2;

    var_s1 = arg0 + 0x128;
    var_s2 = (void *)((u32)arg0 + 0x168);
    var_s3 = 0;
    do {
        sprintf(text, D_006B8BB0, var_s3);
        func_0035AB88(&key, text);
        var_s3 += 1;
        func_0020B3F4(var_s1, func_0020B130(&key));
        *var_s2 = 0;
        temp_a0 = var_s1;
        var_s1 += 8;
        temp_v0 = func_0020B468(temp_a0);
        var_s2++;
        temp_v0_2 = M2C_FIELD(*temp_v0, void **(**)(void **, s128), 8)(temp_v0, D_006B8BA0);
        M2C_FIELD(*temp_v0_2, void (**)(void **, s32), 0x14)(temp_v0_2, arg0 + 0x124);
    } while (var_s3 < 8);
    var_s0 = (void *)((u32)arg0 + 0x208);
    var_s2_2 = 0xF;
    var_s1_2 = arg0 + 0x188;

    do {
        func_0020B3F4(var_s1_2, 0);
        var_s1_2 += 8;
        *var_s0 = 0;
        var_s2_2 -= 1;
        var_s0++;
    } while (var_s2_2 >= 0);
}
