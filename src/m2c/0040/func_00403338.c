#include "common.h"
#include "m2c_macros.h"

s32 func_00403408();                                /* extern */
s32 func_0043FBA0();                                /* extern */
M2C_UNK func_0043FBF0();                         /* extern */
void func_00403B00(); /* static */
extern M2C_UNK D_00727AC0;
extern M2C_UNK D_00727AF0;
extern M2C_UNK D_0072C5B0;
extern M2C_UNK D_0074FDC0;

typedef struct {
    s32 pad0[2];
    s32 a[512];
    s32 b[512];
    s8 c[512][8];
} T_0074FDC0;

void func_00403338(u32 arg0) {
    s32 temp_s3;
    s32 i;
    s8 *p;
    T_0074FDC0 *t;

    temp_s3 = func_0043FBA0();
    if (arg0 >= 0x200U) {
        func_00403B00(&D_00727AC0, 0x90, &D_00727AF0, &D_0072C5B0);
    }
    t = (T_0074FDC0 *)&D_0074FDC0;
    t->a[arg0] = func_00403408();
    t->b[arg0] = 0;
    p = t->c[arg0];
    i = 7;
    do {
        *p = 0;
        i -= 1;
        p += 1;
    } while (i >= 0);
    if (temp_s3 != 0) {
        func_0043FBF0();
    }
}
