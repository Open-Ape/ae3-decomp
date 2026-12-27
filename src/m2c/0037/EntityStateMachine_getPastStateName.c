#include "common.h"
#include "game/objects/State_majin_jar.h"

typedef struct {
    State_majin_jar *cur;
    State_majin_jar *first;
    State_majin_jar *last;
    State_majin_jar **node;
} Iter;
typedef struct { u8 pad[0x20]; Iter first, last; } Queue;

void _ZSt19__throw_range_errorPKc(const char *);
Iter *deque_advanceIterator_Octaword(Iter *, s32);
void deque_copyIterator_Octaword(Iter *, const Iter *);
extern const char D_007191F0[];

/* Name of an earlier state, 0 being the latest entry; the machine remembers five. Gives an empty name if it does not
 * go back that far. */
State_majin_jar *EntityStateMachine_getPastStateName(State_majin_jar *out, Queue **queue, s32 offset)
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
        deque_copyIterator_Octaword(&tmp[1], start);
        deque_copyIterator_Octaword(&tmp[0], deque_advanceIterator_Octaword(&tmp[1], index));
        *(s128 *)&out->vtable = *(s128 *)&tmp[0].cur->vtable;
        tail = *(s128 *)((u8 *)tmp[0].cur + stride);
    } else {
        tail = 0;
        *(s128 *)&out->vtable = tail;
    }
    *(s128 *)((u8 *)out + stride) = tail;
    return out;
}
