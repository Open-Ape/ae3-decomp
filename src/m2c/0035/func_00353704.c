typedef struct Object { void (**vt)(struct Object *); } Object;
typedef struct List { void (**vt)(struct List *); Object **items; int count; } List;
void func_00353704(List *p) {
    int i;
    for (i = 0; i < p->count; i++) {
        Object *item = p->items[i];
        item->vt[3](item);
    }
    p->vt[5](p);
}
