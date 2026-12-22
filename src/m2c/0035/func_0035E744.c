#include "common.h"

#ifdef VERSION_SCPS_15096
extern struct { u8 pad[0x24]; s32 *arr[1]; } D_00742C48;
#else
extern struct { u8 pad[0x64]; s32 *arr[1]; } D_00742C48;
#endif

s32 *func_0035E744(s32 arg0) {
    return D_00742C48.arr[arg0];
}
