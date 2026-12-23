typedef struct Child { void (**vtable)(); } Child;
typedef struct {
    void *vtable;
    char pad[0x10];
    void *resource;
    void *first, *second;
    char body[0x80C];
    Child *children[16];
    int count;
    void *storage;
} Object;

extern char D_006AB530[], D_006A65E8[], D_006AB480[];
extern void func_00275C90(void *);
extern void func_0018AA4C(void *);
extern void func_0018AC68(void *);
extern void func_0017CD94(void *);
extern void EntityHandle_destruct(void *);
extern void _ZdaPv(void *);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(Object *p)
{
    int i;
    char *cursor;
    Child *child;
    void *resource;
    char *base = (char *)p;

    p->vtable = D_006AB530;
    if (p->storage)
        _ZdaPv(p->storage);
    cursor = base;
    for (i = 0; i < 16; ++i) {
        child = *(Child **)(cursor + 0x82C);
        cursor += sizeof(Child *);
        if (child)
            child->vtable[1](child);
    }
    resource = p->resource;
    if (resource) {
        func_00275C90(resource);
        _ZdlPv(resource);
    }
    if (p->first)
        func_0018AA4C(p->first);
    if (p->second)
        func_0018AC68(p->second);
    func_0017CD94(base + 0x730);
    func_0017CD94(base + 0x6D8);
    func_0017CD94(base + 0x680);
    EntityHandle_destruct(base + 0x4B0);
    *(void **)(base + 0x47C) = D_006A65E8;
    *(void **)(base + 0x44C) = D_006A65E8;
    *(void **)(base + 0x400) = D_006A65E8;
    *(void **)(base + 0x370) = D_006A65E8;
    p->vtable = D_006AB480;
}

void func_00196128(Object *p)
{
    destroy(p);
}

void func_00196230(Object *p)
{
    destroy(p);
}

void func_00196338(Object *p)
{
    destroy(p);
    _ZdlPv(p);
}
