#include "common.h"
#include "mmi.h"
typedef struct { u128 a, b; } Name;
typedef struct Node { struct Node *next, *prev; Name *key; } Node;
void _ZdlPv(void *);
void func_0027F67C(void *);
void **func_0051DA48(Node **, Node **, Node **);

void func_0051D47C(Node **list, const Name *target)
{
    /* The three iterator slots are 16 bytes apart on the stack. */
    struct {
        Node *iter;
        u8 pad[12];
        Node *end;
        u8 pad2[12];
        Node *copy;
    } it;
    /* matching device: keep the sentinel in t5 throughout the walk. */
    register Node *sentinel asm("t5") = *list;
    /* matching device: apply the t5 constraint after the load. */
    asm("" : "+r"(sentinel));
    /* matching device: carry the next node in t7. */
    register Node *n asm("t7") = sentinel->next;
    for (;;) {
        Name *key;
        int equal;
        /* matching device: apply the t7 constraint at loop entry. */
        asm("" : "+r"(n));
        it.iter = n;
        it.end = sentinel;
        if (n == sentinel)
            return;
        /* matching device: reload the iterator after the sentinel test. */
        asm("" : "+m"(it.iter));
        Node *cur = it.iter;
        key = cur->key;
        equal = EQ128(key->a, target->a) && EQ128(key->b, target->b);
        if (equal & 0xFF) {
            func_0027F67C(key);
            _ZdlPv(key);
            it.copy = it.iter;
            func_0051DA48(&it.end, list, &it.copy);
            return;
        }
        it.copy = cur;
        /* matching device: preserve the iterator copy on a miss. */
        asm("" : : "m"(it.copy));
        n = cur->next;
    }
}
