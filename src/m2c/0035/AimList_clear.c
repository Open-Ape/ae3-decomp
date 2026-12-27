#include "common.h"

typedef struct Obj Obj;
typedef struct {
    void *f0;
    void (*destroy)(Obj *);
} ObjVtbl;
struct Obj {
    ObjVtbl *vt;
};

typedef struct {
    void *vt;
    Obj **items;
    s32 count;
} List;

/* Deletes the targets and resets the count while retaining the array for the next search. */
void AimList_clear(List *list)
{
    s32 i;
    for (i = 0; i < list->count; ++i) {
        Obj *item = list->items[i];
        if (item)
            item->vt->destroy(item);
        list->items[i] = NULL;
    }
    list->count = 0;
}
