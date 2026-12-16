/* matching device: -Os -G0 -fno-delete-null-pointer-checks preserves instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void _ZdlPv(void *);
s32 func_00252B8C();
void ** func_00252E1C();
void func_00255838();
void func_00267658();
void *** func_00281870();
void func_002819B0();
void func_00288530();
s32 *func_0028A31C(void);
void func_0028A820();
void func_00362C1C();
s32 func_00362D14();
s32 func_00363028();
s32 func_0037052C();
void func_0038BE74();
int sprintf(char *, const char *, ...);
extern M2C_UNK D_00647C40;
extern void *D_00647C64;
typedef struct { u128 a, b; } Name;
extern Name D_006E6290;
extern const char D_006E62B0[];
extern s32 D_0073B658;

s32 func_004EE550(void) {
    u8 sp[0xA0] __attribute__((aligned(16)));
    void *var_s0;
    void *var_s1;

    var_s1 = D_00647C64;
    var_s0 = var_s1 + 0x10;
    if (var_s1 != NULL) {
        func_0028A820(func_0028A31C(), var_s0, 0);
        var_s0 = func_00252E1C();
        sprintf((char *)sp, D_006E62B0, (char *)var_s1 + 0x34);
        func_00252B8C(var_s0, sp);
        _ZdlPv(var_s1);
    }
    var_s0 = &D_0073B658;
    if (func_0037052C(D_0073B658) & 0xFF) {
        func_00362D14(D_0073B658, 0);
        func_00362C1C(D_0073B658);
        func_00363028(D_0073B658);
    }
    func_00288530(0x11);
    func_0038BE74(&D_00647C40);
    func_00267658();
    func_00255838();
    *(Name *)(sp + 0x80) = D_006E6290;
    func_002819B0(func_00281870(), (sp + 0x80));
    return 2;
}
