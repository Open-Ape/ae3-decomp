#include "common.h"
#include "m2c_macros.h"

void func_00208A4C(s32);
void ** func_0022051C();
void *** func_00281870();
void func_002819FC();
void func_002874B4();
void func_00288798();
void func_002906FC();
void func_00290724();
void func_0038BE20(void *);
extern M2C_UNK D_006477F0;
extern void *D_00649434;
typedef struct { s128 a, b; } Name;
extern const Name D_006DE620;
extern u8 D_0073B244;

s32 func_004D24F8(s32 arg0) {
    Name key;
    s32 var_v0;

    func_002906FC();
    func_00290724();
    func_0038BE20(&D_006477F0);
    func_00288798();
    func_002819FC(func_00281870());
    func_002874B4(M2C_FIELD(D_00649434, s32 *, 0x28));
    if (D_0073B244 != 0) {
        key = D_006DE620;
        var_v0 = (s32)func_0022051C(&key, 0);
    } else {
        func_00208A4C(arg0 + 8);
        var_v0 = 0;
    }
    return var_v0;
}
