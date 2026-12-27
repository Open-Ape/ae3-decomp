#include "common.h"
#include "m2c_macros.h"

void sound_stop(s32, u8);
s32 SHandle_isAlive(s32);
void deque_clear_SeHandle(void *);

/* Stops all sounds that this holder has started and forgets them. */
/* matching device: limit the pending list to seven for the cursor copies. */
void SeEntityHolder_stopAll(void *self)
{
    /* Two 16-byte cursors, inferred from the block boundary and map pointer. */
    u8 cursors[0x20] __attribute__((aligned(16)));
    s32 *last;
    /* matching device: keep the block start in t5 during the cursor copies. */
    register s32 *first asm("t5");
    s32 *cur;
    int more;
    s32 *next;
    s32 *block;
    s32 limit;
    void *queue;
    void *node;
    void *begin;
    void *owner;

    M2C_FIELD(cursors, s32 **, 0x0) = 0;
    owner = self;
    begin = M2C_FIELD(self, void **, 0x30);
    M2C_FIELD(cursors, s32 **, 0x4) = 0;
    M2C_FIELD(cursors, s32 *, 0xC) = 0;
    cur = M2C_FIELD(begin, s32 **, 8);
    node = M2C_FIELD(begin, void **, 0x14);
    first = M2C_FIELD(begin, s32 **, 0xC);
    /* matching device: keep the initial field reads together. */
    while (0) {}

    M2C_FIELD(cursors, s32 *, 0x8) = 0;
    M2C_FIELD(cursors, s32 **, 0x10) = cur;
    limit = M2C_FIELD(begin, s32 *, 0x10);
    M2C_FIELD(cursors, s32 **, 0x14) = first;
    /* matching device: keep the two cursor copies in order. */
    __asm__ volatile("" : : "m"(M2C_FIELD(cursors, s32 **, 0x14)) : "memory");
    M2C_FIELD(cursors, s32 **, 0x0) = cur;
    M2C_FIELD(cursors, s32 **, 0x4) = first;
    M2C_FIELD(cursors, s32 *, 0x8) = limit;
    M2C_FIELD(cursors, s32 *, 0xC) = (s32)node;
    /* matching device: keep the two cursor copies in order. */
    __asm__ volatile("" : : "m"(M2C_FIELD(cursors, s32 *, 0xC)) : "memory");
    M2C_FIELD(cursors, s32 *, 0x18) = limit;
    M2C_FIELD(cursors, void **, 0x1C) = node;
again:
    queue = M2C_FIELD(owner, void **, 0x30);

    last = M2C_FIELD(queue, s32 **, 0x18);
    M2C_FIELD(cursors, s32 **, 0x14) = M2C_FIELD(queue, s32 **, 0x1C);
    M2C_FIELD(cursors, s32 *, 0x18) = M2C_FIELD(queue, s32 *, 0x20);
    M2C_FIELD(cursors, void **, 0x1C) = M2C_FIELD(queue, void **, 0x24);
    more = (M2C_FIELD(cursors, s32 **, 0x0)) != last;
    M2C_FIELD(cursors, s32 **, 0x10) = last;
    if (!more) {
        deque_clear_SeHandle(queue);
        return;
    }
    if (SHandle_isAlive(*M2C_FIELD(cursors, s32 **, 0x0)) & 0xFF) {
        sound_stop(*M2C_FIELD(cursors, s32 **, 0x0), 0);
    }
    next = (M2C_FIELD(cursors, s32 **, 0x0)) + 1;
    M2C_FIELD(cursors, s32 **, 0x0) = next;
    if ((s32)next == (M2C_FIELD(cursors, s32 *, 0x8))) {
        block = *(s32 **)(M2C_FIELD(cursors, s32 *, 0xC) + 4);
        M2C_FIELD(cursors, s32 *, 0xC) += 4;
        M2C_FIELD(cursors, s32 **, 0x0) = block;
        M2C_FIELD(cursors, s32 **, 0x4) = block;
        M2C_FIELD(cursors, s32 *, 0x8) = (s32)(block + 128);
    }
    goto again;
}
