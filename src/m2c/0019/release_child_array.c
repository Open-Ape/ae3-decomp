typedef struct Child { void (**vtable)(); } Child;
typedef struct {
    void *vtable;
    char pad[0x10];
    void *resource;
    char reserved[0x48];
    void *first, *second;
    char body[0x86C];
    Child *children[16];
} Object;

extern char D_006AB348[], D_006A65E8[], D_006AB480[];
extern void func_00275C90(void *);
extern void func_0018AA4C(void *);
extern void func_0018AC68(void *);
extern void func_0017CD94(void *);
extern void EntityHandle_destruct(void *);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(Object *p)
{
    /* The retail loop counts down while walking children forward. */
    register int i __asm__("s0");
    char *cursor;
    Child *child;
    void *resource;
    char *base = (char *)p;

    p->vtable = D_006AB348;
    cursor = base;
    for (i = 15; i >= 0; --i) {
        child = *(Child **)(cursor + 0x8D4);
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
    func_0017CD94(base + 0x7D8);
    func_0017CD94(base + 0x780);
    EntityHandle_destruct(base + 0x500);
    *(void **)(base + 0x4CC) = D_006A65E8;
    *(void **)(base + 0x49C) = D_006A65E8;
    *(void **)(base + 0x450) = D_006A65E8;
    *(void **)(base + 0x3C0) = D_006A65E8;
    p->vtable = D_006AB480;
}

void func_0019487C(Object *p)
{
    destroy(p);
}

void func_0019496C(Object *p)
{
    destroy(p);
}

void func_00194A5C(Object *p)
{
    destroy(p);
    _ZdlPv(p);
}
