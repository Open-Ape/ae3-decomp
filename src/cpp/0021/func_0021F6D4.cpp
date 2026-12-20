#include "common.h"

/* Layout inferred from the table count and circular list links. */
struct Node { Node *next, *prev; void *value; };
struct Iter {
    Node *p;
    Iter(Node *n) : p(n) {}
    Iter(const Iter &other) : p(other.p) {}
};
struct List { Node *root; };
struct Table { u8 pad[0x14]; s32 count; };
struct State { Table *table; List *list; };

typedef float Vec __attribute__((vector_size(16)));
extern "C" {
s32 func_0021D884(void *, u32);
Vec func_0021B468(void *);
f32 func_0021EF3C(Vec, Vec, Vec, Vec, s32);
bool func_004E3DAC(List *, void *);
void *func_0044E420(u32);
}

static inline Iter insert(const Iter &it, void *const &value)
{
    Node *node = (Node *)func_0044E420(sizeof(Node));
    /* The placement check tests the address of the payload. */
    u32 slot = (u32)node + 8;
    if (slot)
        node->value = value;
    node->next = it.p;
    node->prev = it.p->prev;
    it.p->prev->next = node;
    it.p->prev = node;
    return Iter(node);
}

extern "C" void func_0021F6D4(State *self, Vec x, Vec y, Vec z)
{
    for (s32 i = 0; i < self->table->count; ++i) {
        void *item = (void *)func_0021D884(self->table, i);
        if (func_0021EF3C(x, y, z, func_0021B468(item), 0) == 0.0f) {
            List *list = self->list;
            void *value = item;
            /* matching device: retain the value in its own slot across the lookup. */
            asm("" : "+m"(value));
            if (!func_004E3DAC(list, item))
                insert(Iter(list->root), value);
        }
    }
}
