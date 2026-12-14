#include "common.h"

typedef struct {
    u16 x;
    u16 y;
} Pos;

extern s32 **D_0063D570;
s32 func_00164C38(s32 **arg0, u16 arg1, u16 arg2);

s32 func_001651E4(Pos *pos) {
    s32 **ctx = D_0063D570;
    return func_00164C38(ctx, pos->x, pos->y);
}
