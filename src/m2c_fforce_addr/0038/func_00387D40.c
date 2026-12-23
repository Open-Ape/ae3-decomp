/* matching device: -fforce-addr preserves the retail instruction order. */
#include "common.h"
#include "m2c_macros.h"
s32 func_00252B3C();
s32 func_00252C18();
void **func_00252E1C(void);
void func_0026D030();
void func_0026D0D0();
s32 func_0026D120();
s32 func_0026D214();
void func_0026DD4C();
void func_0026DDC8();
void func_0026DF38();
void func_0026DF50();
_Bool func_00288498();
void *func_002A8DF4();
void *func_002A8F60();
void Octaword_fromText();
s32 strcmp();
s32 strncmp();
extern char D_0071D2A0;
extern char D_0071D2C0;
extern char D_0071D2E8;
extern char D_0071D300;
extern char D_0071D628;

void func_00387D40(void *arg0) {
    u8 sp[0x40];
    void *temp_s1;
    void **temp_v0;
    s32 var_s3;
    struct Item { u8 pad[37]; _Bool enabled; u8 pad2[6]; f32 start, end; u8 pad3[8]; _Bool flag; u8 pad4[75]; f32 **data; } *temp_v0_2;

    var_s3 = 0;
    func_00288498(0x19, 0x10, 0x20);
    temp_v0 = func_00252E1C();
    func_0026DD4C(sp, func_00252B3C(temp_v0, &D_0071D2A0, func_00252C18(temp_v0), 0));
    func_0026D030(sp + 0x30);
    func_0026DF50(sp);
    {
        /* matching device: keep the a1 argument live during call setup. */
        register __typeof__(&D_0071D2C0) arg asm("a1") = &D_0071D2C0;
        __asm__("" : "+r"(arg));
        func_0026DF38(sp, arg, sp + 0x30);
    }
    while (var_s3 < func_0026D120(sp + 0x30)) {
        if ((strcmp(*(char **)func_0026D214(sp + 0x30, var_s3), &D_0071D300) != 0) && (strncmp(*(char **)func_0026D214(sp + 0x30, var_s3), &D_0071D628, 0xB) != 0)) {
            temp_s1 = arg0 + 0x10;
            Octaword_fromText(sp + 0x10, *(char **)func_0026D214(sp + 0x30, var_s3));
            s32 value = M2C_FIELD((void *)func_0026D214(sp + 0x30, var_s3), s32 *, 8);
            func_002A8DF4(temp_s1, sp + 0x10, value, 0x19);
            temp_v0_2 = func_002A8F60(temp_s1, sp + 0x10);
            temp_v0_2->end = (f32) ((*temp_v0_2->data)[2] - 1.0f);
            temp_v0_2->start = (f32) 1.0f;
            temp_v0_2->enabled = 1;
            if (strcmp(*(char **)func_0026D214(sp + 0x30, var_s3), &D_0071D2E8) == 0) {
                temp_v0_2->flag = 1;
            }
        }
        var_s3 += 1;
    }
    func_0026D0D0(sp + 0x30);
    func_0026DDC8(sp);
}
