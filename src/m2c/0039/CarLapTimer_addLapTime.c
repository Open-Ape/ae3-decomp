#include "common.h"

typedef struct {
    u8 pad0[0x40];
    union { f32 f; s32 w; } arr_u[3];
    u8 pad4C[0x14];
    f32 x60;
    s32 x64;
    s32 x68;
} S394694;

/* Enters a finished lap into the three best times if it is fast enough and shows the table of records in its other
 * picture for 180 frames. */
void CarLapTimer_addLapTime(S394694 *arg0, f32 fparg0) {
    s32 i;
    s32 j;

    arg0->x68 = 0xB4;
    for (i = 0; i < 3; i++) {
        if (arg0->arr_u[i].f == 0.0f) {
            arg0->x64 = i;
            arg0->arr_u[i].f = fparg0;
            arg0->x60 = fparg0;
            return;
        }
        if (fparg0 < arg0->arr_u[i].f) {
            for (j = 2; j > i; j--) {
                arg0->arr_u[j].f = arg0->arr_u[j - 1].f;
            }
            arg0->x64 = i;
            arg0->arr_u[i].f = fparg0;
            arg0->x60 = fparg0;
            return;
        }
    }
}
