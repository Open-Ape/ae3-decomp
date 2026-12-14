#include "common.h"

typedef struct {
    void *vtbl;
    void *owner;
} Callback;

typedef struct {
    u8 pad[0xD4];
    s32 active;
} List;

typedef struct {
    u8 pad[0x34];
    List *list;
} Obj;

extern u8 D_006A61C8[];
void func_002771C4(List *, Callback *);

s32 func_0017212C(Obj *self) {
    List *list = self->list;
    if (list->active) {
        Callback cb;
        cb.owner = self;
        cb.vtbl = D_006A61C8;
        func_002771C4(list, &cb);
    }
    return 0;
}
