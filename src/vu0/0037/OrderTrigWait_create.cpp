#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");
struct Name { u128 a, b; };
extern int OrderTrigWait_vtable;

struct Item {
    int *table;
    Vec v1, v2;
    int a;
    int pad[3];
    int b;
    int tail[3];
    Name keys[1];
    bool state;
    Item() {
        v2 = vz;
        table = &OrderTrigWait_vtable;
    }
};

/* Makes the order that waits until the trigger of an object is on, or off, as wanted. */
extern "C" Item *OrderTrigWait_create(const Name *src, bool state) {
    Item *p = new Item;
    p->state = state;
    u128 first = src[0].a;
    p->keys[0].a = first;
    /* matching device: preserve store order */
    __asm__ volatile ("" ::: "memory");
    /* matching device: preserve key and reset access order */
    ((volatile Item *)p)->v1 = vz;
    u128 second = ((const volatile Name *)src)->b;
    ((volatile Item *)p)->a = 0;
    ((volatile Item *)p)->keys[0].b = second;
    ((volatile Item *)p)->b = 0;
    /* matching device: preserve store order */
    __asm__ volatile ("" ::: "memory");
    return p;
}
