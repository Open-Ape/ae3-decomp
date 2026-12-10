#include "common.h"
#include "placeholder.h"

extern s32 D_006BA248;
extern "C" s32 fptodp(f32);
extern "C" s32 sprintf(s32, s32 *, s32);

extern "C" s32 func_0044F2A8(u8 *arg0, s32 arg1) {
    sprintf(arg1, &D_006BA248, fptodp(*FIELD(arg0, f32 *, 8)));
    return arg1;
}
