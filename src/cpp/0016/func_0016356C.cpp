#include "m2c_ee_packed.h"

/* The callback receives the source, its owner and an 80-byte transform block. */
struct Model {
    u8 pad[0x40];
    s128 scale;
};
struct Link {
    Link *next, *prev;
    void *item;
};
struct Owner {
    u8 pad[4];
    void *data;
    u8 pad8[12];
    Link **list;
};
struct Context {
    Model *model;
    void *data;
    Owner *owner;
    f32 mean;
    s128 transform[5];
    Link *current;
    u8 pad64[12];
    Link *end;
};

extern "C" {
void func_00441F40(s128 *);
void func_00162BC4(Owner *, Model *, s128 *);
void func_00167AB4(void *, Context *, f32);
}

static inline f32 first(s128 value)
{
    f32 x;
    /* matching device: move the low word without converting its float bits. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(value));
    return x;
}

extern "C" void func_0016356C(Owner *self, Model *model, f32 dt)
{
    Context c;
    func_00441F40(c.transform);
    c.model = model;
    c.data = self->data;
    c.owner = self;
    func_00162BC4(self, model, c.transform);
    s128 scale = model->scale;
    f32 x = first(scale), y = first(m2c_ee_prot3w(scale));
    f32 z = first(m2c_ee_pcpyud(scale, 0));
    c.mean = (x + y + z) * 0.3333333134651184f;

    Link *head = *self->list;
    c.current = head->next;
    c.end = head;
    while (c.current != c.end) {
        if (c.current->item)
            func_00167AB4(c.current->item, &c, dt);
        Link *node = c.current;
        /* matching device: keep the iterator copy before refreshing the sentinel. */
        c.end = node;
        Link *sentinel = *self->list;
        c.current = node->next;
        c.end = sentinel;
    }
}
