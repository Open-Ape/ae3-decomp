/* matching device: -fno-cse-follow-jumps for instruction selection and scheduling */
#include "common.h"
#include "m2c_macros.h"
void **func_0020B130();                          /* extern */
typedef struct { s128 a, b; } Name;
s32 func_0037DFD8(s32, const Name *);         /* extern */
extern s128 D_00717730;

s32 func_005D1EDC(void *arg0) {
    s32 temp_v0_2;
    s32 var_t7;
    void **temp_v0;

    temp_v0 = func_0020B130(arg0 + 0x50);
    var_t7 = 0;
    if (temp_v0 != NULL) {
        temp_v0_2 = M2C_FIELD(*temp_v0, s32 (**)(void **, s128), 8)(temp_v0, D_00717730);
        if (temp_v0_2 != 0) {
            Name n = M2C_FIELD(arg0, Name *, 0x70);
            var_t7 = func_0037DFD8(temp_v0_2, &n);
        } else {
            var_t7 = 0;
        }
    }
    return var_t7;
}
