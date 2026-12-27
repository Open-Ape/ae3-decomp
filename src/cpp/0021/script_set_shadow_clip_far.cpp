#include "common.h"

extern "C" s32 shadow_setClipFar(f32);
extern "C" f32 lua_tonumber(void *, int idx);

extern "C" s32 script_set_shadow_clip_far(u8 *arg0) {
    shadow_setClipFar(lua_tonumber(arg0, 1));
    return 0;
}
