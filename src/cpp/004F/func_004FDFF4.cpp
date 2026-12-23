// func_004FDFF4: unlinks the node whose 32-byte name equals *name from the singly linked list at self+0x10 (next
// pointer at node+0x64), then frees it with func_0036F274(self, node). Returns 1 if found, 0 otherwise. The free
// call is written in both arms of the unlink; cross-jumping merges them, leaving the a0 copy in each arm like
// retail.
#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

struct Name { v4si a, b; };

struct Node {
    Name name;
    u8 pad20[0x44];
    Node *next;
};

struct List {
    u8 pad0[0x10];
    Node *head;
};

extern "C" s32 func_0036F274(List *pool, void *p);

static inline bool Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

static inline bool operator==(const Name &x, const Name &y)
{
    return Eq128(x.a, y.a) && Eq128(x.b, y.b);
}

extern "C" s32 func_004FDFF4(List *self, const Name *name)
{
    Node *prev = 0;
    Node *n;
    for (n = self->head; n != 0; prev = n, n = n->next) {
        if (n->name == *name) {
            if (prev != 0) {
                prev->next = n->next;
                func_0036F274(self, n);
            } else {
                self->head = n->next;
                func_0036F274(self, n);
            }
            return 1;
        }
    }
    return 0;
}
