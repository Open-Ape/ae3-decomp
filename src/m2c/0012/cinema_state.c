#include "common.h"
extern int func_00126F94(void);

int func_00126F2C(u8 *state) {
    return func_00126F94() ? 0 : state[8];
}

int func_00126F60(u8 *state) {
    return func_00126F94() ? 0 : state[24];
}
