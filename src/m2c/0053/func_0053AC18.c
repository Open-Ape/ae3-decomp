#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00202DE8(f32, f32);
M2C_UNK func_00254FF0(void *);
void func_0026CCC0(void);
void func_00288530(s32);
void func_002ABCA0(void *, f32, f32);
void func_002B8354(void *, f32, f32);
void func_0038B048(void *, int);
void *func_0053AEDC(void);
M2C_UNK _ZdlPv(void *);                             /* extern */
M2C_UNK func_00291218(void);                            /* extern */
M2C_UNK func_0036EE10(void);                            /* extern */
M2C_UNK func_0053B81C(void *);                      /* extern */
extern u8 D_00692610;
extern void *D_006A3318;
extern void *D_006A331C;

void func_0053AC18(void *arg0) {
    void *temp_s0;

    func_00202DE8(1.0f, 0.33f);
    func_00291218();
    func_002ABCA0(D_006A3318, 1.0f, 0.083f);
    func_002B8354(D_006A331C, 1.0f, 0.083f);
    func_0026CCC0();
    func_0038B048(func_0053AEDC(), M2C_FIELD(arg0, s32 *, 0xC));
    func_0053B81C(arg0);
    func_00288530(0xE);
    temp_s0 = M2C_FIELD(arg0, void **, 8);
    M2C_FIELD(arg0, s8 *, 0xB8) = 0;
    if (temp_s0 != NULL) {
        func_00254FF0(temp_s0);
        _ZdlPv(temp_s0);
        M2C_FIELD(arg0, void **, 8) = NULL;
    }
    if (D_00692610 != 0) {
        func_0036EE10();
    }
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s8 *, 5) = 0;
}
