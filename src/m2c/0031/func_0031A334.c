#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0024B864(M2C_UNK **);                  /* extern */
struct Name;
M2C_UNK func_00428B80(void (*)());                  /* extern */
void func_0031A39C();                               /* static */
extern M2C_UNK D_006B1910;
extern s8 D_00741910;
extern M2C_UNK *D_00741918;

M2C_UNK **func_0031A334(void) {
    if (D_00741910 == 0) {
        func_0024B864(&D_00741918);
        D_00741918 = &D_006B1910;
        D_00741910 = 1;
        func_00428B80(func_0031A39C);
    }
    return &D_00741918;
}
