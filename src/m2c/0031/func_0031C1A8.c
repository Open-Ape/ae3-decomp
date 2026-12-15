#include "common.h"

typedef struct { u128 q; float value; } Point;
typedef struct { u8 pad[0x24]; Point *a, *b; } Context;
void func_00347534(int, u128, u128, u8, float);

void func_0031C1A8(Context *self)
{
    Point *a = self->a;
    Point *b = self->b;
    float f = a->value;
    u128 y = b->q;
    u128 x = a->q;
    func_00347534(1, x, y, 1, f);
}
