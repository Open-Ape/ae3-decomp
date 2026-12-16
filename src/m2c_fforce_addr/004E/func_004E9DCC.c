/* matching device: -fforce-addr preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"
void *_Znwj(M2C_UNK);
int func_00252B3C();
s32 func_00252B8C();
int func_00252C18();
void **func_00252E1C(void);
void func_0025B5F0();
void func_0026DD4C();
void func_0026DDC8();
void func_0026DF68();
void func_00288530();
void func_00362C1C();
s32 func_00362D14();
s32 func_0037052C();
void func_0038ADB4();
void func_0038B048();
int sprintf(char *, const char *, ...);
extern s32 D_00647BD8[];
extern void *D_006A5B08;
extern M2C_UNK D_006AE470;
extern const char D_006E4C88[];

void func_004E9DCC(void *arg0) {
    char sp[0x50] __attribute__((aligned(16)));
    void **temp_v0_2;
    void *temp_v0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AE470;
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x23C)) & 0xFF) {
        func_00362D14(M2C_FIELD(arg0, s32 *, 0x23C), 0);
    }
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x23C)) & 0xFF) {
        func_00362C1C(M2C_FIELD(arg0, s32 *, 0x23C));
    }
    if (D_006A5B08 == NULL) {
        temp_v0 = _Znwj(0x1000);
        func_0038ADB4(temp_v0);
        D_006A5B08 = temp_v0;
    }
    func_0038B048(D_006A5B08, M2C_FIELD(arg0, s32 *, 0x248));
    func_00288530(3);
    sprintf(sp, D_006E4C88, D_00647BD8[M2C_FIELD(arg0, s32 *, 0x244)]);
    temp_v0_2 = func_00252E1C();
    func_0026DD4C((sp + 0x40), func_00252B3C(temp_v0_2, sp, func_00252C18(temp_v0_2), 0));
    func_0026DF68((sp + 0x40));
    func_0026DDC8((sp + 0x40));
    func_00252B8C(func_00252E1C(), sp);
    func_0025B5F0(arg0);
}
