#include "common.h"
void lua_pushstring(void *, void *);
extern s32 playerStatus;
extern s32 D_006E2F78;
extern s32 D_006E2F80;
extern s32 D_006E2F88;

s32 script_get_sex_distinction(void *state)
{
    s32 *var_a1;

    var_a1 = &D_006E2F78;
    if (playerStatus != 0) {
        if (playerStatus == 1) {
            var_a1 = &D_006E2F88;
        } else {
            var_a1 = &D_006E2F80;
        }
    }
    lua_pushstring(state, var_a1);
    return 1;
}
