#include "common.h"

void *OrderMgsSignalAlert_create(void);
void lua_pushlightuserdata(void *, void *);

s32 script_c_ctrl_mgs_signal_alert(void *arg0) {
    lua_pushlightuserdata(arg0, OrderMgsSignalAlert_create());
    return 1;
}
