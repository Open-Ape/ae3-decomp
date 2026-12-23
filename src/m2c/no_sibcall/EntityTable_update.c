#include "common.h"

typedef struct Item Item;
struct Item {
    void (**vt)(Item *);
    u8 pad[0x44];
    s32 kind;
    u32 state;
    u8 active;
};

extern char D_006E0318[];
void func_0024B820(void *, u32);
void func_0024B828(void *);

/* matching device: the no_sibcall folder retains the final call and epilogue. */
void EntityTable_update(u8 *arg0)
{
    func_0024B820(D_006E0318, 0x8000FF00);
    Item **p = (Item **)(arg0 + 8);
    Item **end = (Item **)(arg0 + 0x408);
    for (; p != end; ++p) {
        Item *o = *p;
        u32 mask = *(u32 *)(arg0 + 0x408);
        s32 ok = 0;
        if (o != NULL) {
            s32 enabled = o->state < 2U;
            /* matching device: keep the byte conversion after the state comparison. */
            __asm__("" : "+r"(enabled));
            if (!(enabled & 255))
                goto test;
            if (o->active || (mask & (1U << o->kind)))
                ok = 1;
        }
test:
        if (ok & 255)
            o->vt[10](o);
    }
    func_0024B828(D_006E0318);
}
