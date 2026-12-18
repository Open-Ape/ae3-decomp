#include "common.h"
typedef struct { s128 lo, hi; } Name;

typedef struct {
    Name *cur, *first, *last;
    Name **node;
} Iterator;
typedef struct { void *map; s32 count; Iterator begin, end; } Queue;
extern const char D_006DB6F0[];
u32 func_001E1A58(void **);
void _ZSt19__throw_range_errorPKc(const char *);
Iterator *func_004C6F18(Iterator *, s32);
void func_004C8C08(Iterator *, Iterator *);

Name *func_001E1AA8(Name *out, void **owner, u32 index)
{
    if (index < func_001E1A58(owner)) {
        Queue *q = *owner;
        int one = 1;
        Iterator *end = &q->end;
        Iterator *begin = &q->begin;
        u32 length = 16 * (end->node - begin->node - one)
                   + (q->end.cur - end->first) + (begin->last - q->begin.cur);
        if (index >= length)
            _ZSt19__throw_range_errorPKc(D_006DB6F0);
        Iterator result;
        Iterator start;
        start.cur = q->begin.cur;
        start.first = q->begin.first;
        start.last = q->begin.last;
        start.node = q->begin.node;
        func_004C8C08(&result, func_004C6F18(&start, index));
        *out = *result.cur;
    } else {
        out->lo = 0;
        out->hi = 0;
    }
    return out;
}
