#include "common.h"
#include "mmi.h"

/* The entries begin with a 32-byte name. The remaining fields are opaque here. */
typedef struct { u128 first, second; } Entry;
typedef struct { Entry **begin, **end; } List;
void _ZdlPv(void *);
void func_002678C4(Entry *);
s32 func_00267E74(void *);
void *func_0051C954(void *, void *);

s32 func_0027A8E4(List *list, const Entry *key)
{
    /* matching device: keep the two endpoints in t7 and t6 for the empty check. */
    register Entry **begin asm("t7") = list->begin;
    register Entry **end asm("t6") = list->end;
    Entry **p = begin;
    Entry **saved = begin;
    /* matching device: spill the iterator before testing the endpoints. */
    asm("" : "+r"(begin) : "m"(saved), "r"(end));
    /* matching device: copy the limit to t3 in the branch delay slot. */
    register Entry **limit asm("t3") = end;
    asm("" : "+r"(limit) : "m"(saved), "r"(begin), "r"(p));

    if (begin != end) {
        do {
            Entry *obj = *p;
            int equal = 0;
            if (EQ128(obj->first, key->first))
                equal = EQ128(obj->second, key->second) != 0;

            if ((u8)equal) {
                func_00267E74(obj);
                /* matching device: reload the saved cursor after the call. */
                asm("" : "+m"(saved));
                Entry *found = *saved;
                if (found) {
                    func_002678C4(found);
                    _ZdlPv(found);
                }
                func_0051C954(list, saved);
                return 1;
            }
            Entry **next = p + 1;
            saved = next;
            /* matching device: leave the cursor update in the loop branch delay slot. */
            asm("" :: "r"(next));
            p = next;
        } while (p != limit);
    }
    /* matching device: separate the miss from the loop. */
    asm("");
    return 0;
}
