#include "common.h"

typedef struct Item Item;
struct Item {
    void (**vt)(Item *);
};

typedef struct {
    void *vt;
    u8 pad4[0x44];
    Item *items[32];
} Obj;

extern char D_006B4BE0[];
extern char D_006B4BC8[];
void _ZdlPv(void *);

void func_005D36E8(Obj *p)
{
    Item **it;
    Item **end;

    p->vt = D_006B4BE0;
    it = &p->items[0];
    end = &p->items[32];
    for (; it != end; it++) {
        Item *x = *it;
        if (x)
            x->vt[3](x);
    }
    p->vt = D_006B4BC8;
    _ZdlPv(p);
}
