typedef struct { char bytes[0xB0]; } Entry;
typedef struct { int words[2]; } Small;
typedef struct { char pad[0x18]; void *list; } Owner;
typedef struct {
    void *vtable;
    char gap[0x34];
    Owner *owner;
    char pad[0x8A4];
    int count;
    void *buffer;
    void **items;
    void *storage;
    Small single, pair[2];
    char space[0x4D8];
    Entry group[16], extra[2];
    char tail[1];
} Object;

#define PTR(offset) (*(void **)((char *)p + (offset)))
extern char D_006AC588[], D_0063F430[], D_006AC7F0[], D_006A65E8[], D_006ABEB8[], D_006A8A68[];
extern void *func_00281870(void);
extern void *func_00281994(void *);
extern void *func_0028A31C(void);
extern void func_0028A7E8(void *, void *, int);
extern void func_002801EC(void *, void *);
extern void func_0027F8B4(void *, void *);
extern void _ZdaPv(void *);
extern void func_00318F2C(void *);
extern void func_0036EDE8(void *);
extern void func_0018B238(void *);
extern void func_00275C90(void *);
extern void func_0018AA4C(void *);
extern void func_0018AC68(void *);
extern void func_001ACAEC(void *);
extern void func_001AC564(void *);
extern void func_001ABF30(void *);
extern void func_00188234(void *);
extern void func_0017CD94(void *);
extern void EntityHandle_destruct(void *);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(Object *self, int deleting)
{
    /* The retail build keeps the object in s0 across the reverse walks. */
    register Object *p __asm__("s0") = self;
    Owner *owner;
    Entry *end;
    Small *small;
    int i;
    void *item;

    self->vtable = D_006AC588;
    func_00318F2C(D_0063F430);
    if (p->storage)
        _ZdaPv(p->storage);
    for (i = 0; i < p->count; i++) {
        item = p->items[i];
        func_002801EC(p->owner->list, item);
    }
    if (p->items)
        _ZdaPv(p->items);
    if (p->buffer)
        _ZdaPv(p->buffer);
    func_0027F8B4(func_00281994(func_00281870()), (char *)p + 0x774);
    if (PTR(0x7A8)) {
        func_0028A7E8(func_0028A31C(), PTR(0x7AC), 0);
        func_0036EDE8(PTR(0x7A8));
    }
    if (PTR(0x3A0))
        func_0018B238(PTR(0x3A0));
    if ((owner = p->owner)) {
        func_00275C90(owner);
        _ZdlPv(owner);
    }
    if (PTR(0xB0))
        func_0018AA4C(PTR(0xB0));
    if (PTR(0xB4))
        func_0018AC68(PTR(0xB4));
    func_001ACAEC(p->tail);
    if (p->extra) {
        end = p->extra + 2;
        for (;;) {
            if (p->extra == end)
                break;
            func_001AC564(--end);
        }
    }
    if (p->group) {
        end = p->group + 16;
        for (;;) {
            if (p->group == end)
                break;
            func_001ABF30(--end);
        }
    }
    func_00188234((char *)p + 0xAE0);
    func_0017CD94((char *)p + 0xA38);
    func_0017CD94((char *)p + 0x9E0);
    if (p->pair) {
        small = p->pair + 2;
        for (;;) {
            if (p->pair == small)
                break;
            EntityHandle_destruct(--small);
        }
    }
    EntityHandle_destruct(&p->single);
    EntityHandle_destruct((char *)p + 0x77C);
    if (!deleting)
        p->vtable = D_006AC7F0;
    PTR(0x728) = D_006ABEB8;
    PTR(0x10) = D_006A8A68;
    PTR(0x6E8) = D_006A65E8;
    PTR(0x6BC) = D_006A65E8;
    PTR(0x68C) = D_006A65E8;
    PTR(0x640) = D_006A65E8;
    PTR(0x5B0) = D_006A65E8;
    PTR(0x500) = D_006A65E8;
    PTR(0x4C0) = D_006A65E8;
    PTR(0x430) = D_006A65E8;
    if (deleting) {
        p->vtable = D_006AC7F0;
        _ZdlPv(p);
    }
}

void func_001A742C(Object *p)
{
    destroy(p, 0);
}

void func_001A7678(Object *p)
{
    destroy(p, 0);
}

void func_001A78C4(Object *p)
{
    destroy(p, 1);
}
