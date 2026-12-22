#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EB740();                            /* extern */
M2C_UNK func_001F1FA8(s32);                         /* extern */
s32 func_00284178();                                /* extern */
extern s32 D_0063F920;
extern s32 D_0063F928;
extern void **D_0063F930;

/* Has func_001E9320 set up the text system? The Japanese version has no flag for it. */
#ifdef VERSION_SCPS_15096
#define TEXT_READY 1
#else
extern u8 D_0063F924;
#define TEXT_READY (D_0063F924 != 0)
#endif

void func_001E95F8(void) {
    if (TEXT_READY && (func_00284178() == 0)) {
        func_001E9580();
        func_001E92A4(D_0063F920);
        func_001EB740();
        func_001F1FA8(D_0063F928);
        func_001DF35C(D_0063F930);
    }
}
