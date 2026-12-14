#include "m2c_ee_packed.h"

typedef struct Entry {
    s128 key[2];
    u8 pad[64];
    s32 value;
    struct Entry *next;
} Entry;
typedef struct { u8 pad[16]; Entry *head; } List;

s32 func_004FE164(List *list, const s128 *key)
{
    Entry *first = list->head;
    Entry *p = first;
    while (p) {
        s32 equal = 0;
        if (m2c_ee_eq128(p->key[0], key[0])) {
            s64 eq = m2c_ee_eq128(p->key[1], key[1]);
            /* matching device: reduce the second comparison to the byte flag used by the branch */
            asm("sltu %0,$0,%1" : "=r"(equal) : "r"(eq));
        }
        if ((u8)equal)
            return p->value;
        p = p->next;
    }
    Entry *tail = first;
    while (tail)
        tail = tail->next;
    return 0;
}
