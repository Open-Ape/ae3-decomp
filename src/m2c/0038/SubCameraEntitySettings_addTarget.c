#include "common.h"

typedef struct { s128 a; s128 b; } S32B;
typedef struct { s32 pad0; s32 count; u8 pad8[0xE8]; S32B arr[1]; } S383800;
/* Adds the name of an object that the second camera looks at; there is room for four and no check. */
void SubCameraEntitySettings_addTarget(S383800 *arg0, S32B *arg1) {
    *(S32B *)((u8 *)arg0 + (arg0->count++ << 5) + 0xF0) = *arg1;
}
