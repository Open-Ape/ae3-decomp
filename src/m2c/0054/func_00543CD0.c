#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);     /* extern */
M2C_UNK func_0041A3B0();                   /* extern */

extern M2C_UNK D_006A2E98;

extern s32 D_006931C8;
void func_00543CD0(void **arg0) {
    void *vt = &D_006A2E98;
    s32 z = 0;
    *arg0 = vt;
    D_006931C8 = z;
    func_0041A3B0(arg0);
}
