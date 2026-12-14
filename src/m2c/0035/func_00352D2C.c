typedef struct { void *vt; void **items; int count; } List;
extern void **func_00352868(void *);

int func_00352D2C(List *p, void **key) {
    int i;
    for (i = 0; i < p->count; ++i) {
        if (func_00352868(p->items[i]) == key) return i;
    }
    return -1;
}
