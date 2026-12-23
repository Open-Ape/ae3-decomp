#include "common.h"

#ifdef VERSION_SCPS_15096
f32 func_0044547C(s32);
f32 func_00444924(s32 arg0) {
    return func_0044547C(arg0 - 0x124);
}
#else
void func_00444924(s32 arg0) {
    func_0044490C(arg0 - 4);
}
#endif
