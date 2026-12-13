typedef struct Child { void (**vtable)(); } Child;
typedef struct { char pad[0x5C]; Child *child; } Slot;
typedef struct {
    void *vtable;
    char pad[0x2C];
    int state[3];
    Slot *slots[2];
} Object;

extern char D_006B2898[];
extern void func_00350A30(int, int);
extern void func_0020AF68(Slot *);
extern void func_00593740(int *);
extern void func_00323730(Object *);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(Object *p)
{
    int i;
    Slot *slot;
    Child *child;

    p->vtable = D_006B2898;
    for (i = 0; i < 2; i++) {
        func_00350A30(1 << i, p->slots[i] != 0);
        if ((slot = p->slots[i])) {
            if ((child = slot->child)) {
                child->vtable[1](child);
                slot->child = 0;
            }
            func_0020AF68(slot);
            p->slots[i] = 0;
        }
    }
    func_00593740(p->state);
    func_00323730(p);
    /* Keep the destructor epilogue after the last call. */
    __asm__ volatile ("" ::: "memory");
}

void func_0032DB0C(Object *p)
{
    destroy(p);
}

void func_0032DBC4(Object *p)
{
    destroy(p);
}

void func_0032DC7C(Object *p)
{
    destroy(p);
    _ZdlPv(p);
}
