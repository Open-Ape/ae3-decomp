#include "common.h"

typedef struct {
    s32 a;
    s32 b;
    u8 flag;
} Obj2;
extern Obj2 D_007725E0;

void ExdbTableMap_destruct(void *);
void NameMap_destruct(void *);

/* Destroys the two lists of loaded settings tables, stage and whole game, at the end of the program; the tables
 * themselves are not freed here. */
void configPool_destroyTableMaps(void) {
    Obj2 *q = &D_007725E0;
    ExdbTableMap_destruct(&q->b);
    NameMap_destruct(&q->a);
    /* matching device: keeps the last call before the epilogue (retail makes no tail call here). */
    __asm__("");
}
