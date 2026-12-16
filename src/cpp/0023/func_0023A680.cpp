#include "common.h"

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Node {
    Vec4 pos;
    u8 pad[0x14];
    Node *next;
};

struct List {
    u8 pad[0x24];
    Node *head;
};

static inline bool Below(Node *n, s32 axis, f32 limit)
{
    return n->pos[axis] < limit;
}

extern "C" void func_0023A680(void *unused, List *list, Node **below, Node **above, s32 axis, f32 limit)
{
    Node *lo;
    Node *hi = 0;
    Node *n = list->head;
    lo = 0;
    while (n != 0) {
        Node *next = n->next;
        if (Below(n, axis, limit)) {
            n->next = lo;
            /* matching device: constrain the lifetime of n. */
            __asm__("" : "+r"(n) :  : "memory");
            lo = n;
        } else {
            n->next = hi;
            hi = n;
        }
        n = next;
    }
    {
        /* matching device: stage the value before its store. */
        __typeof__(*below) value = lo;
        __asm__("" : "+r"(value));
        *below = value;
    }
    *above = hi;
    list->head = 0;
}
