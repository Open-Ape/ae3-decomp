#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: use the constant VU vector for both resets */
register Vec vz asm("vf0");
struct Name { u128 a, b; };
extern int OrderQuake_vtable;

struct Item {
    int *table;
    Vec v1, v2;
    int a;
    int pad[3];
    int b;
    int tail[3];
    Name keys[1];
    Item() {
        /* matching device: keep the first vector store ahead of the second */
        ((volatile Item *)this)->v2 = vz;
    }
};

/* Makes the order that shakes the picture with the values of a group of script parameters. */
extern "C" Item *OrderQuake_create(const Name *src) {
    Item *p = new Item;
    /* matching device: preserve key and reset access order */
    ((volatile Item *)p)->v1 = vz;
    /* matching device: retain the first key in t5 */
    register u128 key asm("t5") = ((const volatile Name *)src)->a;
    ((volatile Item *)p)->table = &OrderQuake_vtable;
    ((volatile Item *)p)->keys[0].a = key;
    ((volatile Item *)p)->a = 0;
    u128 second = ((const volatile Name *)src)->b;
    ((volatile Item *)p)->b = 0;
    /* matching device: preserve store order */
    __asm__ volatile ("" ::: "memory");

    p->keys[0].b = second;
    return p;
}
