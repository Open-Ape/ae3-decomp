#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void **func_0030C908(s32, s32, M2C_UNK);
void **func_0030CA68(s32, s32, M2C_UNK);
s32 func_00316174(void **, s32);
s32 func_003178C8(const QuadwordPair *);
extern QuadwordPair D_00708070;
extern QuadwordPair D_00708090;

s32 func_005726F4(void *arg0, s32 arg1) {
    QuadwordPair key;
    s32 temp_s1;
    void **temp_t7;
    void **var_v0;

    temp_s1 = M2C_FIELD(arg0, s32 *, 4);
    if (M2C_FIELD(arg0, void ***, 0x10) == NULL) {
        if (M2C_FIELD(arg0, s32 *, 0x18) == 9) {
            var_v0 = func_0030CA68(temp_s1, func_003178C8((key = D_00708070, &key)), 1);
        } else {
            var_v0 = func_0030C908(temp_s1, func_003178C8((key = D_00708090, &key)), 1);
        }
        temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        M2C_FIELD(arg0, void ***, 0x10) = var_v0;
    }
    return func_00316174(M2C_FIELD(arg0, void ***, 0x10), arg1);
}
