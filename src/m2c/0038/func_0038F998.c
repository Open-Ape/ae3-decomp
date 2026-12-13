#include "common.h"

typedef struct {
    f32 *data;
    u8 pad[20];
} Row;

void func_0038F998(Row **p, int i, f32 a, f32 b)
{
    f32 *q = p[2][i].data;
    q[14] = a;
    q[15] = b;
    q[16] = 1.0f;
}
