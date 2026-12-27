typedef struct { int words[2]; } Entry;
typedef struct {
    void *vtable;
    char pad[0x14];
    Entry *entries;
} Object;

extern char HomingList_vtable[], LockList_vtable[];
extern void EntityHandle_destruct(Entry *);
extern void AimList_destruct_base(Object *);
extern void _ZdaPv(void *);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(Object *p)
{
    Entry *end;

    p->vtable = HomingList_vtable;
    if (p->entries) {
        end = p->entries + ((int *)p->entries)[-1];
        for (;;) {
            if (p->entries == end)
                break;
            EntityHandle_destruct(--end);
        }
        _ZdaPv((int *)p->entries - 1);
    }
    p->vtable = LockList_vtable;
    AimList_destruct_base(p);
    /* Keep the destructor epilogue after the last call. */
    __asm__ volatile ("" ::: "memory");
}

/* Destructor copy for derived classes: gives up the handles of the shots and then the list. */
void HomingList_destruct_base(Object *p)
{
    destroy(p);
}

/* Gives up the handles of the shots and frees the list of targets. */
void HomingList_destruct(Object *p)
{
    destroy(p);
}

/* Destroys the list of marked enemies with its handles of shots and frees its memory. */
void HomingList_delete(Object *p)
{
    destroy(p);
    _ZdlPv(p);
}
