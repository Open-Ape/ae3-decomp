typedef struct { int words[2]; } Entry;
typedef struct {
    void *vtable;
    char pad[0x14];
    Entry *entries;
} Object;

extern char D_006B3D28[], D_006B3D70[];
extern void EntityHandle_destruct(Entry *);
extern void func_00352A28(Object *);
extern void _ZdaPv(void *);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(Object *p)
{
    Entry *end;

    p->vtable = D_006B3D28;
    if (p->entries) {
        end = p->entries + ((int *)p->entries)[-1];
        for (;;) {
            if (p->entries == end)
                break;
            EntityHandle_destruct(--end);
        }
        _ZdaPv((int *)p->entries - 1);
    }
    p->vtable = D_006B3D70;
    func_00352A28(p);
    /* Keep the destructor epilogue after the last call. */
    __asm__ volatile ("" ::: "memory");
}

void func_00356E48(Object *p)
{
    destroy(p);
}

void func_00356ECC(Object *p)
{
    destroy(p);
}

void func_00356F50(Object *p)
{
    destroy(p);
    _ZdlPv(p);
}
