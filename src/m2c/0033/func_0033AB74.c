#include "common.h"

typedef struct Visitor {
    void (**table)(struct Visitor *, s32);
    u8 flag;
} Visitor;

extern void (*D_006B3310[])(Visitor *, s32);

static inline void visit_all(s32 *items, Visitor *visitor)
{
    u32 i;

    for (i = 0; i < 6U; i++) {
        s32 t = items[i];
        if (t != 0) {
            (*visitor->table)(visitor, t);
        }
    }
}

void func_0033AB74(s32 *items, s32 flag)
{
    Visitor visitor;

    visitor.table = D_006B3310;
    visitor.flag = flag;
    visit_all(items, &visitor);
}
