#include "common.h"

typedef int Words __attribute__((vector_size(16)));

static inline s32 IsZero(s128 v)
{
    Words eq = __builtin_mips5900_pceqw((Words)v, (Words)(s128)0);
    s32 result;
    /* matching device: reduce the equality mask to a single flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(eq));
    return result;
}

/* List and result fields inferred from the virtual test and the removal loop. */
typedef struct {
    s128 a, b;
    f32 value;
} Result;

typedef struct List List;
struct List {
    struct {
        void *pad[2];
        s32 (*test)(List *, void **, s128 *, Result *);
    } *vt;
    u8 **items;
    s32 count;
};

void func_0035368C(List *, s128 *);
void **func_00352868(void *);
void func_00352BFC(void **, s32);

void func_00353560(List *self, s128 first, s128 second, u8 remove)
{
    s32 i = 0;
    while (i < self->count) {
        u8 *item = self->items[i];
        s128 *pair = (s128 *)(item + 0x30);
        if (!IsZero(first))
            pair[0] = first;
        if (!IsZero(second))
            *(s128 *)(item + 0x40) = second;
        func_0035368C(self, pair);
        void **p = func_00352868(item);
        Result result;
        s32 hit = p ? self->vt->test(self, p, pair, &result) : 0;
        if ((u8)hit) {
            *(f32 *)(item + 0x68) = result.value;
        } else {
            *(s32 *)(item + 0x68) = 0;
            if (remove) {
                func_00352BFC((void **)self, i);
                continue;
            }
        }
        i++;
    }
}
