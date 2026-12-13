#include "common.h"

typedef struct {
    int pad;
    s8 *data;
    int unused, offset, stride, row;
} Grid;
s8 func_00257058(Grid *p)
{
    return p->data[p->offset + p->stride * (p->row + 1)];
}
