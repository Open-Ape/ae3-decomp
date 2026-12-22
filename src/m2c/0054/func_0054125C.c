#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);     /* extern */
M2C_UNK func_00319834();                         /* extern */

void func_0054125C(s32 arg0) {
    s32 i;

    for (i = 1; i != -1; i--) {
        func_00319834(arg0);
        arg0 += 0x18;
    }
}
