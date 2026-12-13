#include "common.h"

typedef struct { u64 tag, pad; } Tag;
typedef struct {
    void *work, *samples;
    const void *left[4], *right[4];
    u8 reserved028[0x104];
    int count;
    u8 reserved130[0x10];
} Macroblock;
typedef struct {
    u8 reserved[0x5a0];
    Macroblock block[2];
    int active;
    u8 reserved824[0x58];
    int mode;
} Decoder;

extern Tag tags[] __asm__("D_00757E40");
int DIntr(void);
void enableInterrupts(void) __asm__("func_0043FBF0");

#define REG32(a) (*(volatile u32 *)(a))
#define PHYSICAL(p) ((u32)(p) & 0x0fffffff)

/* A REF tag continues the chain and a REFE tag ends it after the transfer. */
#define DMA_REF 3
#define DMA_REFE 0
#define QUADWORDS_PER_REFERENCE 48

void dmaRefImage(Decoder *s)
{
    int i, count, index, enabled;
    Tag *dest;

    if (s->mode)
        return;
    index = s->active;
    count = s->block[index].count;
    dest = (Tag *)(PHYSICAL(tags) | 0x20000000);
    for (i = 0; i < count; i++) {
        u64 leftAddress = (u64)PHYSICAL(s->block[index].left[i]) << 32;
        u64 rightAddress = (u64)PHYSICAL(s->block[index].right[i]) << 32;
        u64 kind = i == count - 1 ? DMA_REFE : DMA_REF;
        u64 quadwords = QUADWORDS_PER_REFERENCE;
        u64 left, right;

        left = leftAddress | ((u64)DMA_REF << 28);
        right = rightAddress | (kind << 28);
        dest[0].tag = left | quadwords;
        dest[1].tag = right | quadwords;
        dest += 2;
    }
    enabled = DIntr();
    __asm__ volatile("sync");
    REG32(0x1000d480) = (u32)s->block[s->active].work;
    REG32(0x1000d430) = (u32)tags;
    REG32(0x1000d420) = 0;
    REG32(0x1000d400) = 0x105;
    if (!enabled)
        return;
    enableInterrupts();
}
