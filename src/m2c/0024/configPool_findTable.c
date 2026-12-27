#include "common.h"

typedef struct { s32 a; s32 b; } Pair;

extern s8 D_0072D420;

typedef struct {
    s32 a;
    s32 b;
    u8 flag;
} Obj2;
extern Obj2 D_007725E0;

void atexit(void (*)());
void configPool_destroyTableMaps();
void Octaword_fromText(void *, void *);
Pair *NameMap_find(void *, void *);
void ExdbTableMap_construct(void *);

static inline Obj2 *get(void) {
    if (!D_0072D420) {
        Obj2 *q = &D_007725E0;
        ExdbTableMap_construct(&q->a);
        ExdbTableMap_construct(&q->b);
        D_0072D420 = 1;
        q->flag = 0;
        atexit(configPool_destroyTableMaps);
    }
    return &D_007725E0;
}

/* Returns a loaded settings table by its file name, 0 if absent; tables of the stage come first. The second argument,
 * the type of the rows, is not read. */
s32 configPool_findTable(void *arg0, s32 arg1) {
    u8 sp[0x20];
    Pair *p;
    Obj2 *o = get();

    Octaword_fromText(sp, arg0);
    p = NameMap_find(&o->b, sp) ?: NameMap_find(&o->a, sp);
    return p ? p->b : 0;
}
