#include "common.h"

s32 func_0043FBA0(void);
void func_0043FBF0(void);
extern s32 D_0074B080[];

s32 func_003FBE78(s32 index) {
    s32 disabled = func_0043FBA0();
    s32 value = D_0074B080[index + 48];
    if (disabled) func_0043FBF0();
    return value;
}
