#include "common.h"

extern "C" s32 func_00266E48(f32);
extern "C" f32 lua_tonumber(void *, int idx);

extern "C" s32 script_set_white_out_time(u8 *arg0) {
    func_00266E48(lua_tonumber(arg0, 1));
    return 0;
}
