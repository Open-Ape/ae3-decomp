#include "common.h"

/* Inferred from a counted array at offset 4 and calls through slot two. */
typedef struct Item Item;
struct Item { void *(**vt)(Item *, s128); };
typedef struct { s32 count; Item *items[]; } List;
typedef struct { u32 pad; List *list; } Owner;

extern const s128 D_0071CE70;
extern char D_0071CE80[];
void func_0024B820(const char *, u32);
void func_0024B828(const char *);
void func_003847AC(void);
void func_00384858(void);
void func_00384D9C(void *);

void func_00384CD4(Owner *self)
{
    s32 i;
    func_0024B820(D_0071CE80, 0x80C0C000);
    if (self->list->count > 0) {
        func_003847AC();
        for (i = 0; i < self->list->count; ++i) {
            /* matching device: add the byte index before skipping the count. */
            u8 *row = (u8 *)self->list + i * sizeof(Item *);
            Item *item = *(Item **)(row + sizeof(s32));
            func_00384D9C(item->vt[2](item, D_0071CE70));
        }
        func_00384858();
    }
    func_0024B828(D_0071CE80);
}
