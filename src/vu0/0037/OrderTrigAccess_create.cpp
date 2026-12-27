#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");
struct Name { u128 a, b; };
extern int OrderTrigAccess_vtable;

struct Item {
    int *table;
    Vec v1, v2;
    int a;
    int pad[3];
    int b;
    int tail[3];
    Name keys[1];
    bool state;
    int value;
    Item() {
        v2 = vz;
        table = &OrderTrigAccess_vtable;
    }
};

/* Makes the order that sets the trigger of an object on or off and ends after a delay in frames. */
extern "C" Item *OrderTrigAccess_create(const Name *src, bool state, int value) {
    Item *p = new Item;
    p->value = value;
    u128 first = src[0].a;
    p->keys[0].a = first;
    /* matching device: preserve store order */
    __asm__ volatile ("" ::: "memory");
    /* matching device: keep the key reload between the state and vector stores */
    ((volatile Item *)p)->state = state;
    u128 second = ((const volatile Name *)src)->b;
    ((volatile Item *)p)->v1 = vz;
    p->keys[0].b = second;
    /* matching device: preserve store order */
    __asm__ volatile ("" ::: "memory");
    p->b = 0;
    p->a = 0;
    return p;
}
