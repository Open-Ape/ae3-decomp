#include "common.h"

typedef struct { u32 pad[5]; u32 a; u32 b; } S3C60;
s32 func_003B3C60(S3C60 *arg0) {
    u32 a = arg0->b;
    u32 b = arg0->a;
    a = (a << 4) >> 4;
    b = (b << 4) >> 4;
    {
    s32 v = a - b;
    return (v < 0) ? 0 : v;
    }
}
