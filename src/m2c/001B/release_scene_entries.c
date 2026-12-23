typedef struct { void (**vtable)(); char pad[0x5C]; } Entry;
typedef struct {
    void *vtable;
    char pad[0x24];
    void *resource;
    char gap[0x44];
    void *first, *second;
    char data[0x628];
    void *storage;
    char space[0x85C];
    Entry entries[2];
    char reserved[0x18], tail[1];
} Object;
extern char D_006ACF00[], D_006AD380[], D_006A65E8[], D_006ABEB8[];
extern void func_00275C90(void *);
extern void func_0018AA4C(void *);
extern void func_0018AC68(void *);
extern void func_001BA044(void *);
extern void func_001B84DC(void *);
extern void func_0017CD94(void *);
extern void EntityHandle_destruct(void *);
extern void _ZdaPv(void *);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(Object *p, int deleting)
{
    Entry *end;
    void *item;
    char *base = (char *)p;

    p->vtable = D_006ACF00;
    if ((item = p->resource)) {
        func_00275C90(item);
        _ZdlPv(item);
    }
    if (p->first)
        func_0018AA4C(p->first);
    if (p->second)
        func_0018AC68(p->second);
    func_001BA044(p->tail);
    if (p->entries) {
        end = p->entries + 2;
        for (;;) {
            if (p->entries == end)
                break;
            --end;
            end->vtable[17](end);
        }
    }
    func_001B84DC(base + 0x9C0);
    func_0017CD94(base + 0x968);
    func_0017CD94(base + 0x910);
    if (p->storage)
        _ZdaPv(p->storage);
    EntityHandle_destruct(base + 0x670);
    /* The deleting variant restores the embedded table first. */
    if (deleting)
        *(void **)(base + 0x65C) = D_006ABEB8;
    p->vtable = D_006AD380;
    if (!deleting)
        *(void **)(base + 0x65C) = D_006ABEB8;
    *(void **)(base + 0x61C) = D_006A65E8;
    *(void **)(base + 0x5B0) = D_006A65E8;
    *(void **)(base + 0x56C) = D_006A65E8;
    *(void **)(base + 0x53C) = D_006A65E8;
    *(void **)(base + 0x4F0) = D_006A65E8;
    *(void **)(base + 0x460) = D_006A65E8;
    *(void **)(base + 0x3D0) = D_006A65E8;
}

void func_001B360C(Object *p)
{
    destroy(p, 0);
}

void func_001B3728(Object *p)
{
    destroy(p, 0);
}

void func_001B3844(Object *p)
{
    destroy(p, 1);
    _ZdlPv(p);
}
