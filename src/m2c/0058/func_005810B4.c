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
    s32 count;
    Obj **items;
} List;

void func_005810B4(List *list)
{
    s32 i = list->count;
    s32 j;
    while (i != 0) {
        j = i - 1;
        if (list->items[j] != NULL) {
            list->items[j]->vt->destroy(list->items[j]);
            list->items[j] = NULL;
        }
        i = j;
    }
}
