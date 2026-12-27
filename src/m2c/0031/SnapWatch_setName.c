#include "common.h"

typedef struct { s128 first, second, third, tail; } Entry;
extern const s128 D_00707910;
void EntityHandle_destruct(void *);
void EntityHandle_constructOrEmpty(void *, void *);
void _ZdlPv(void *);
void *_Znwj(u32);

/* Chooses the object whose mark snap a monkey shall follow; called when a cursed or Santa monkey begins, or a stay at
 * an object on a route. */
void SnapWatch_setName(Entry **self, const s128 *data)
{
    Entry *p = *self;
    if (p) {
        EntityHandle_destruct(&p->tail);
        _ZdlPv(p);
    }
    p = _Znwj(sizeof(Entry));
    p->first = data[0];
    p->second = data[1];
    p->third = D_00707910;
    EntityHandle_constructOrEmpty(&p->tail, NULL);
    *self = p;
}
