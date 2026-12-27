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

extern char OrderSequence_vtable[];
extern char Order_vtable[];
void _ZdlPv(void *);

/* Deletes all orders of the sequence and frees the sequence itself. */
void OrderSequence_delete(Obj *p)
{
    Item **it;
    Item **end;

    p->vt = OrderSequence_vtable;
    it = &p->items[0];
    end = &p->items[32];
    for (; it != end; it++) {
        Item *x = *it;
        if (x)
            x->vt[3](x);
    }
    p->vt = Order_vtable;
    _ZdlPv(p);
}
