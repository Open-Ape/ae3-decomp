typedef struct Link {
    struct Link *prev, *next;
    int extra[2];
} Link;

typedef struct {
    char pad[0x230];
    Link *first, *second;
} List;

typedef struct {
    void *vtable;
    char pad[0x1C];
    Link a, b;
    int index, slots[8], values[8][8];
    char reserved[0x1C0];
    int pending, value;
} Object;

extern char D_006AF420[];
extern List *func_0025B540(Object *);
extern List *func_0025B548(Object *);
extern void func_0025B36C(Object *);

static inline __attribute__((always_inline)) void detach(Object *p)
{
    Link *prev, *a, *b;
    p->vtable = D_006AF420;
    b = &p->b;
    if ((prev = b->prev)) {
        prev->next = p->b.next;
        if (p->b.next)
            p->b.next->prev = prev;
        if (func_0025B540(p)->first == b)
            func_0025B540(p)->first = p->b.next;
        if (func_0025B540(p)->second == b)
            func_0025B540(p)->second = p->b.next;
    }
    a = &p->a;
    if ((prev = a->prev)) {
        prev->next = p->a.next;
        if (p->a.next)
            p->a.next->prev = prev;
        if (func_0025B548(p)->first == a)
            func_0025B548(p)->first = p->a.next;
        if (func_0025B548(p)->second == b)
            func_0025B548(p)->second = p->b.next;
    }
    if (p->pending == -1 && p->value == -1)
        return;
    if (p->pending != -1)
        p->index = p->pending;
    if (p->value == -1)
        p->value = 0x80000002;
    p->values[p->index][p->slots[p->index]] = p->value;
    func_0025B36C(p);
    /* Keep the shared destructor epilogue after the final call. */
    __asm__ volatile ("" ::: "memory");
}

void func_0025AD68(Object *p)
{
    detach(p);
}

void func_0025AED8(Object *p)
{
    detach(p);
}

extern void _ZdlPv(void *);

void func_0025B048(Object *p)
{
    detach(p);
    _ZdlPv(p);
}
