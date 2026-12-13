#include "common.h"
extern f32 D_00649D20, D_00649D24, D_00649D28, D_00649D2C, D_00649D30;
f32 func_00271DB8(f32 x)
{
    if (x < D_00649D20)
        return 1.0f;
    if (x < D_00649D24)
        return (x - D_00649D20) / (D_00649D24 - D_00649D20) * (D_00649D28 - 1.0f) + 1.0f;
    if (x < D_00649D2C)
        return D_00649D28;
    if (x < D_00649D30)
        return (1.0f - (x - D_00649D2C) / (D_00649D30 - D_00649D2C)) * D_00649D28;
    return 0.0f;
}
