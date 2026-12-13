typedef struct { char data[0x70]; } Entry;
typedef struct {
    void *vtable;
    char pad[0x8CC];
    void *resource;
    char reserved[0x8C];
    void *handle;
    char space[0x34];
    void *other, *buffer;
    char state[0xC0];
    Entry entries[7];
} Object;

extern char D_006B7328[];
extern void func_0020B944(void *);
extern void func_00275C90(void *);
extern void func_0039B0E4(void *);
extern void func_0039B770(Entry *);
extern void func_0020B3B8(void *);
extern void func_003A6070(Object *);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(Object *p)
{
    Entry *end;
    void *item;

    p->vtable = D_006B7328;
    func_0020B944(p->handle);
    if ((item = p->resource)) {
        func_00275C90(item);
        _ZdlPv(item);
    }
    if ((item = p->other)) {
        func_0039B0E4(item);
        _ZdlPv(item);
    }
    _ZdlPv(p->buffer);
    if (p->entries) {
        end = p->entries + 7;
        for (;;) {
            if (p->entries == end)
                break;
            func_0039B770(--end);
        }
    }
    func_0020B3B8(p->state);
    func_003A6070(p);
    /* Keep the destructor epilogue after the last call. */
    __asm__ volatile ("" ::: "memory");
}

void func_0039C518(Object *p)
{
    destroy(p);
}

void func_0039C5CC(Object *p)
{
    destroy(p);
}

void func_0039C680(Object *p)
{
    destroy(p);
    _ZdlPv(p);
}
