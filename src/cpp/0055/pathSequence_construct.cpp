#include "common.h"

struct Name {
    s128 v[2];
};
struct Record {
    Name name;
    u128 v20;
    u128 v30;
    int i40, i44, i48, i4C, i50, i54, i58;
};

/* Fills one path sequence: its name, two vectors, two lists of names, the list of linked sequences and its flags. */
extern "C" void pathSequence_construct(Record *p, const Name &n, u128 a, u128 b, int c, int d, int e, int f, int g, int h, int i)
{
    /* matching device: load the name before the argument pointer and preserve the paired store order. */
    s128 first = n.v[0];
    __asm__ volatile("" : : "r"(&g), "r"(first));
    p->v20 = a;
    /* matching device: complete the first vector store before writing the name. */
    __asm__ volatile("" : : "m"(p->v20) : "memory");
    p->name.v[0] = first;
    p->v30 = b;
    /* matching device: order the adjacent field stores. */
    __asm__ volatile("" : : "m"(p->v30) : "memory");
    p->name.v[1] = n.v[1];
    p->i40 = c;
    p->i44 = d;
    /* matching device: separate adjacent operations. */
    __asm__ volatile("" : : : "memory");
    p->i48 = e;
    p->i4C = f;
    p->i50 = g;
    p->i54 = h;
    p->i58 = i;
}
