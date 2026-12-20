#include "common.h"
#include "mmi.h"

/* The two quadword comparisons and link loads suggest a keyed list. */
typedef struct Key32 {
    u128 lo;
    u128 hi;
} Key32;

typedef struct Node {
    Key32 key;
    u8 pad20[0x54];
    struct Node *next;
} Node;

typedef struct List {
    u8 pad0[0x140];
    Node *head;
} List;

void _ZdlPv(void *);

static inline u8 KeyEq(const Key32 *a, const Key32 *b) {
    u128 x = a->lo;
    u128 y = b->lo;
    /* matching device: preserve the order of the low quadword loads. */
    asm("" : "+r"(x));
    return EQ128(x, y) && EQ128(a->hi, b->hi);
}

void func_0054276C(List *self, const Key32 *key) {
    Node *n = self->head;
    if (n == 0) {
        return;
    }
    if (KeyEq(&n->key, key)) {
        self->head = n->next;
        _ZdlPv(n);
    }
    /* The original continues from the old head even after its release. */
    while (n->next != 0) {
        Node *next = n->next;
        if (KeyEq(&next->key, key)) {
            n->next = next->next;
            _ZdlPv(next);
            return;
        }
        n = next;
    }
}
