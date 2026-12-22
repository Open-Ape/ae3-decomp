#include "common.h"
#include "m2c_macros.h"

s32 func_0043FBA0();                                /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
extern s32 (*D_0072C610)(void *, s32, s32, s32);
extern M2C_UNK (*D_00746E40)();
extern s32 D_0074B080[];

s32 func_003FBF00(s32 index) {
    s32 disabled = func_0043FBA0();
    s32 value = D_0074B080[index];
    if (disabled) func_0043FBF0();
    return value;
}
