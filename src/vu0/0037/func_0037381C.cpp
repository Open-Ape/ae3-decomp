#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");
struct Name { u128 a, b; };
extern int D_006B4A78;

struct Item {
    int *table;
    Vec v1, v2;
    int a;
    int pad[3];
    int b;
    int tail[3];
    Name keys[2];
    bool x, y;
    Item() {
        v2 = vz;
        table = &D_006B4A78;
    }
};

extern "C" Item *func_0037381C(const Name *src) {
    Item *p = new Item;
    p->x = false;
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

    p->keys[1] = src[1];
    p->y = false;
    return p;
}
