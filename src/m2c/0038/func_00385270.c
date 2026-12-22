#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                      /* extern */
s32 **func_0041B800();           /* extern */
extern void **D_00699A0C;

void func_00385270(void) {
    void **p;
    s32 *a;
    void **b;

    p = D_00699A0C;
    if (p != NULL) {
        if (p[0] != NULL) {
            func_0041A3B0(p[0]);
        }
        if (p[1] != NULL) {
            func_0041A3B0(p[1]);
        }
        func_0041A3B0(p);
        D_00699A0C = NULL;
    }
    p = (void **)func_0041B800(8);
    a = (s32 *)func_0041B800(4);
    p[1] = a;
    *a = 1;
    b = (void **)func_0041B800(4);
    p[0] = b;
    D_00699A0C = p;
    *b = NULL;
}
