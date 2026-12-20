#include "common.h"
#include "mmi.h"

/* Two quadwords form the name tested at offsets 0xC0 and 0xD0. */
typedef struct { s128 lo, hi; } Name;
typedef struct { u8 pad[0xC0]; Name name; } Item;
typedef struct { s128 key; Item *item; } Lookup;

extern char D_007078D8[], D_007078F0[], D_007078F8[];
void func_00312CA4(Lookup *, s128);
void func_00237E84(s128, Item *, char *, char *);
void func_00165578(s128 *, Name *, s128);

void func_00314D88(s128 key, u8 flag)
{
    Lookup result;
    struct { s128 out; Name name; } params;
    Item *p;

    func_00312CA4(&result, key);
    p = result.item;
    if (!p)
        return;
    if (flag)
        func_00237E84(key, p, D_007078D8, D_007078F0);
    else
        func_00237E84(key, p, D_007078D8, D_007078F8);

    s32 empty = EQ128_ZERO(p->name.lo) && EQ128_ZERO(p->name.hi);
    if (!(u8)empty) {
        params.name = p->name;
        func_00165578(&params.out, &params.name, key);
    }
}
