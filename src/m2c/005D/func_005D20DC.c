#include "common.h"

typedef struct Item Item;
typedef struct {
    void (*apply)(Item *, s32);
} ItemVtbl;
struct Item {
    ItemVtbl *vt;
};

typedef struct Query Query;
typedef struct {
    void *f0, *f4;
    u8 *(*find)(Query *, u128);
} QueryVtbl;
struct Query {
    QueryVtbl *vt;
};

Query *entities_find_0020B150(void *);
extern u128 D_007176B0;

typedef struct {
    u8 pad[0x50];
    u8 key[0x20];
    Item *off;
    Item *on;
    Item *current;
} Object;

void func_005D20DC(Object *self, s32 arg)
{
    Item **cur = &self->current;
    Query *q = entities_find_0020B150(self->key);
    u8 *r = q->vt->find(q, D_007176B0);
    *cur = r[4] ? self->on : self->off;
    self->current->vt->apply(self->current, arg);
}
