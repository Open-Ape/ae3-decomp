#include "common.h"

typedef struct Item Item;
typedef struct {
    void *f0, *f4;
    s32 (*kind)(Item *);
} ItemVtbl;
struct Item {
    ItemVtbl *vt;
};

typedef struct {
    u8 pad[0x148];
    Item *item;
} Inner;

typedef struct {
    s32 f0;
    Inner *inner;
} Object;

s32 func_004B2070(Object *self)
{
    Inner *in = self->inner;
    Item *item = ((Inner volatile *)in)->item; /* matching device: volatile, retail loads the field twice */
    Item *arg = ((Inner volatile *)in)->item;
    ItemVtbl *vt = ((Item volatile *)item)->vt;
    return vt->kind(arg) == 15;
}


