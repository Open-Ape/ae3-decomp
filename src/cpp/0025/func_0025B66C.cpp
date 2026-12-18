#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline s32 Eq128(v4si a, v4si b)
{
    /* matching device: reserve v0 for the packed mask and its low-word test. */
    register u128 bits asm("v0");
    register s32 flag asm("v0");
    /* matching device: keep the comparison result separate from both input keys. */
    asm("pceqw %0,%1,%2" : "=&r"(bits) : "r"(a), "r"(b));
    /* matching device: pack the four word masks into the low 64 bits. */
    typedef short v8hi __attribute__((vector_size(16)));
    bits = (u128)__builtin_mips5900_ppach((v8hi)bits, (v8hi)bits);
    /* matching device: test whether the packed mask is less than all ones. */
    asm("sltiu %0,%1,-1" : "=r"(flag) : "r"(bits));
    /* matching device: keep the inverted predicate in t7 for the byte store. */
    register s32 ok asm("t7") = flag ^ 1;
    asm("" : "+r"(ok));
    return ok;
}

struct Node {
    u8 pad0[4];
    Node *next;
    u8 pad8[4];
    void *item;
};

struct Obj {
    u8 pad0[0x214];
    s32 mode;
    u8 pad218[8];
    v4si key;
    Node *cur;
};

/* matching device: keep the 16-byte stack slot for the result byte. */
struct Flag {
    u8 b;
    u8 pad[15];
};

extern "C" s32 func_0025B1D4(s32) throw();

extern "C" void *func_0025B66C(Obj *self)
{
    Node *n = self->cur;
    while (n->next) {
        n = n->next;
        if (n->item) {
            Flag f;
            v4si *k = (v4si *)func_0025B1D4((s32)n->item);
            v4si rhs = *k;
            /* matching device: fetch the item key before reading the search key. */
            asm volatile("" ::: "memory");
            v4si lhs = self->key;
            f.b = Eq128(lhs, rhs);
            if (f.b) {
                self->cur = n->next;
                return n->item;
            }
        } else if (self->mode == 1) {
            break;
        }
    }
    self->cur = n;
    return 0;
}
