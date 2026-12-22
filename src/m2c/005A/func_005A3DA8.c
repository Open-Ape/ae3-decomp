#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0033B204();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK (*D_006B3D98)(M2C_UNK **, M2C_UNK);

void func_005A3DA8(s32 arg0) {
    s32 i;
    s32 j;
    void **p;

    i = 2;
loop:
    j = i - 1;
    p = (void **)((j * 4) + arg0);
    if (*p != NULL) {
        void *o = *p;
        func_0033B204(o);
        func_0041A3B0(o);
        *p = NULL;
    }
    i = j;
    if (i != 0) goto loop;
}
