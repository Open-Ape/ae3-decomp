#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001DF354(void **);                     /* extern */
M2C_UNK func_001EB6E4();                            /* extern */
M2C_UNK func_001F1E90(s32);                         /* extern */
extern s32 D_0063F920;
extern u8 D_0063F924;
extern s32 D_0063F928;
extern void **D_0063F930;

#ifdef VERSION_SCPS_15096
void func_001E9524(void) {
    func_001E94D0();
    func_001DF354(D_0063F930);
    func_001EB6E4();
    func_001E927C(D_0063F920);
    func_001F1E90(D_0063F928);
}
#else
void func_001E9524(void) {
    if (D_0063F924 != 0) {
        func_001E94D0();
        func_001DF354(D_0063F930);
        func_001EB6E4();
        func_001E927C(D_0063F920);
        func_001F1E90(D_0063F928);
    }
}
#endif
