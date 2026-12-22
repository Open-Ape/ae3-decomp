#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001DF100();                   /* extern */
M2C_UNK func_001DF320();                   /* extern */
M2C_UNK func_001E2714();                   /* extern */
M2C_UNK func_001E92CC();                   /* extern */
M2C_UNK func_001E9318();                   /* extern */
M2C_UNK func_001ED2FC();                            /* extern */
M2C_UNK func_001F1FB0();                   /* extern */
M2C_UNK func_00288530();                     /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
void func_001EB590();                               /* static */
extern M2C_UNK *D_0063F920;
extern M2C_UNK *D_0063F928;
extern M2C_UNK *D_0063F92C;
extern M2C_UNK *D_0063F930;

/* Has func_001E9320 set up the text system? The Japanese version has no flag for it. */
#ifdef VERSION_SCPS_15096
#define TEXT_READY 1
#else
extern u8 D_0063F924;
#define TEXT_READY (D_0063F924 != 0)
#endif

void func_001E93E4(void) {
    M2C_UNK *temp_s0;
    M2C_UNK *temp_s0_2;

    if (TEXT_READY && (D_0063F920 != NULL)) {
        func_00288530(0xC);
        func_001F1FB0(D_0063F928);
        func_0041A3B0(D_0063F928);
        D_0063F928 = NULL;
        func_001DF320(D_0063F930);
        temp_s0 = D_0063F930;
        if (temp_s0 != NULL) {
            func_001DF100(temp_s0);
            func_0041A3B0(temp_s0);
        }
        D_0063F930 = NULL;
        func_001E2714(D_0063F92C);
        func_0041A3B0(D_0063F92C);
        D_0063F92C = NULL;
        func_001EB590();
        func_001E92CC(D_0063F920);
        temp_s0_2 = D_0063F920;
        if (temp_s0_2 != NULL) {
            func_001E9318(temp_s0_2);
            func_0041A3B0(temp_s0_2);
        }
        D_0063F920 = NULL;
        func_001ED2FC();
    }
}
