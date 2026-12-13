#include "common.h"

typedef struct {
    u8 pad[8];
    int *items;
} Obj;
extern Obj *D_00650BB0[];
void func_00288614(int i, int j)
{
    Obj *p = D_00650BB0[i];
    if (p)
        p->items[j] = -1;
}
