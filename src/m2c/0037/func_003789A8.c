#include "common.h"

typedef struct { s128 a, b; } Item;
typedef struct {
    Item *cur;
    Item *first;
    Item *last;
    Item **node;
} Iter;
typedef struct { u8 pad[0x20]; Iter first, last; } Queue;

void _ZSt19__throw_range_errorPKc(const char *);
Iter *func_004C6F18(Iter *, s32);
void func_004C8C08(Iter *, const Iter *);
extern const char D_007191F0[];

Item *func_003789A8(Item *out, Queue **queue, s32 offset)
{
    Iter tmp[2] __attribute__((aligned(16)));
    s128 tail;
    /* matching device: retain the common stride for the block count and tail copy. */
    int stride = 0x10;
    s32 position;
    s32 index;
    u32 size;
    Queue *q = *queue;
    Iter *end = &q->last;
    Iter *start = &q->first;
    s32 blocks = ((((s32)end->node - (s32)start->node) >> 2) - 1) * stride;

    size = blocks + (((s32)end->cur - (s32)end->first) >> 5)
                  + (((s32)start->last - (s32)start->cur) >> 5);
    position = size - offset;
    index = position - 1;
    if (index >= 0) {
        if ((u32)index >= size) {
            _ZSt19__throw_range_errorPKc(D_007191F0);
        }
        func_004C8C08(&tmp[1], start);
        func_004C8C08(&tmp[0], func_004C6F18(&tmp[1], index));
        out->a = tmp[0].cur->a;
        tail = *(s128 *)((u8 *)tmp[0].cur + stride);
    } else {
        tail = 0;
        out->a = tail;
    }
    *(s128 *)((u8 *)out + stride) = tail;
    return out;
}
