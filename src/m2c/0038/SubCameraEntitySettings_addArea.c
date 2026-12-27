#include "common.h"

typedef struct { s128 a; s128 b; } S32_3837D8;
typedef struct { s32 n; u8 pad[0x6C]; S32_3837D8 e[1]; } T_3837D8;

/* Adds the name of a region in which the second picture is shown; there is room for four and no check. */
void SubCameraEntitySettings_addArea(T_3837D8 *arg0, S32_3837D8 *arg1) {
    *(S32_3837D8 *)((u8 *)arg0 + (arg0->n++ << 5) + 0x70) = *arg1;
}
