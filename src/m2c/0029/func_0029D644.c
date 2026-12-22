#include "common.h"
#include "m2c_macros.h"

void func_002ABCA0(void *, f32, f32);         /* extern */
void func_002B8354(void *, f32, f32);         /* extern */
M2C_UNK func_0038BE4C();            /* extern */
extern M2C_UNK **D_00692560;
struct input_pair { s128 first, second; };
extern struct input_pair D_00692570;
extern M2C_UNK **D_006925A8;
extern M2C_UNK *D_006A3318;
extern M2C_UNK *D_006A331C;
extern s8 D_0073FE44;

void func_0029D644(void *arg0) {
    extern void func_0029D124(void);
    f32 var_f20;
    f32 var_f21;

    var_f21 = 0.0f;
    D_00692570 = *(const struct input_pair *)arg0;
    var_f20 = 0.16f;

    func_002B8354(D_006A331C, 0.0f, var_f20);
    func_002ABCA0(D_006A3318, 0.0f, var_f20);
    func_0038BE4C((f32 *) &D_00692560, func_0029D124);
    D_0073FE44 = 1;
    M2C_FIELD(D_006925A8, f32 *, 0x1C) = (f32) 0.092f;
}
