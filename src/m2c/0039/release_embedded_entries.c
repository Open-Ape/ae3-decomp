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
} VehicleEntity_006B7328;

extern char VehicleEntity_006B7328_vtable[];
extern void func_0020B944(void *);
extern void func_00275C90(void *);
extern void func_0039B0E4(void *);
extern void func_0039B770(Entry *);
extern void EntityHandle_destruct(void *);
extern void func_003A6070(VehicleEntity_006B7328 *);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(VehicleEntity_006B7328 *p)
{
    Entry *end;
    void *item;

    p->vtable = VehicleEntity_006B7328_vtable;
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
    EntityHandle_destruct(p->state);
    func_003A6070(p);
    /* Keep the destructor epilogue after the last call. */
    __asm__ volatile ("" ::: "memory");
}

void VehicleEntity_006B7328_destruct_base(VehicleEntity_006B7328 *p)
{
    destroy(p);
}

void VehicleEntity_006B7328_destruct(VehicleEntity_006B7328 *p)
{
    destroy(p);
}

void VehicleEntity_006B7328_delete(VehicleEntity_006B7328 *p)
{
    destroy(p);
    _ZdlPv(p);
}
