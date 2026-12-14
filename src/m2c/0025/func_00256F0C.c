#include "common.h"

typedef struct {
    int pad;
    s8 *data;
    int unused, offset, stride, row;
} Grid;
void func_00256F0C(Grid *p, int value)
{
    p->data[p->offset + p->stride * (p->row + 1)] = value;
}
