typedef struct { void *vt; void **items; int count; } List;
extern void **AimTarget_getEntity(void *);

/* Finds the place of an entity in the target list; -1 if it is not there. */
int AimList_indexOf(List *p, void **key) {
    int i;
    for (i = 0; i < p->count; ++i) {
        if (AimTarget_getEntity(p->items[i]) == key) return i;
    }
    return -1;
}
