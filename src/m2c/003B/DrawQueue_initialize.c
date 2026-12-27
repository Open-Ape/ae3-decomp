#include "common.h"
#include "m2c_macros.h"

void DrawQueue_clearList();

/* Sets up an empty drawing queue with the packet memory it takes nodes from, the number of its sort function and the
 * sort direction. */
s32 DrawQueue_initialize(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    DrawQueue_clearList(arg0);
    M2C_FIELD(arg0, s32 *, 0x10) = arg1;
    M2C_FIELD(arg0, s32 *, 0x14) = arg2;
    M2C_FIELD(arg0, s32 *, 0x18) = arg3;
    M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (arg4);
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = 0;
    return 0;
}
