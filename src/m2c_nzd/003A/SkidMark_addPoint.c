/* matching device: -mno-check-zero-division preserves the unchecked remainder. */
#include "common.h"

typedef struct {
    u128 first, second;
} Entry;

/* Inferred from the 32-byte stride and the parallel array of word flags. */
typedef struct {
    s32 size;
    s32 head;
    _Bool dirty;
    u8 pad09[3];
    Entry *entries;
    u8 pad10[8];
    s32 *used;
} Ring;

/* Extends the skid mark by a place on the ground and its normal, over the oldest point; called while a wheel of the
 * braking or sliding car touches the ground. */
void SkidMark_addPoint(Ring **owner, const Entry *entry)
{
    Ring *ring = *owner;
    s32 head = ring->head;
    u128 first = entry->first;
    /* matching device: hold the address of the busy flag in t6. */
    register s32 *slot asm("t6") = &ring->used[head];
    Entry *base = ring->entries;
    u32 offset;
    Entry *dst;

    *slot = 1;
    ring->dirty = 0;
    /* matching device: schedule the index shift after the flag store. */
    __asm__("sll %0,%1,5" : "=r"(offset) : "r"(head), "m"(ring->used[head]));
    dst = (Entry *)((u8 *)base + offset);
    /* matching device: separate address setup from the entry copy. */
    __asm__ volatile("");
    dst->first = first;
    /* matching device: defer the second load until the first store. */
    __asm__("" : "+r"(entry));
    dst->second = entry->second;
    ring->head = (ring->head + 1) % ring->size;
    *(s32 *)((u8 *)ring->used + (ring->head << 2)) = 0;
}
