#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");
struct Name { u128 a, b; };
extern int D_006B4AC0;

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
        table = &D_006B4AC0;
    }
};

extern "C" Item *func_00373494(const Name *src, bool state) {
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
