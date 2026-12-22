#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0013296C(void *, M2C_UNK *);           /* extern */
void *func_0041B800(M2C_UNK);                       /* extern */
void func_00132930(void *arg0);                     /* static */
extern void *D_006A5A98;

void func_00123834(void *arg0) {
    void *temp_v0;

    if (D_006A5A98 == NULL) {
        temp_v0 = func_0041B800(0x14);
        func_00132930(temp_v0);
        D_006A5A98 = temp_v0;
    }
    func_0013296C(D_006A5A98, M2C_FIELD(arg0, M2C_UNK **, 4));
}
