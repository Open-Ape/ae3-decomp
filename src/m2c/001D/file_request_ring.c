typedef unsigned char u8;
typedef struct {
    int pad[2];
    unsigned base;
    u8 *start, *end, *write, *read, *pending, *completed;
    int command, dma;
    int pad2c[2];
    struct { unsigned magic, sequence, status; int result; } slots[16];
} FileRing __attribute__((aligned(64)));

extern char D_0063F800[];
int func_00435E80(int);
int DIntr(void);
void func_0043FBF0(void);
int func_00438E28(int, void *, int, void *, unsigned, int);

int func_001DD010(FileRing *ring)
{
    if (ring->dma) {
        if (func_00435E80(ring->dma) >= 0)
            return 0;
        ring->read = ring->pending;
    }
    if (ring->write == ring->read)
        return 0;

    /* Submit only the contiguous part before the end of the ring. */
    int enabled = DIntr();
    u8 *src = ring->read;
    int count = (src < ring->write ? ring->write : ring->end) - src;
    unsigned dest = ring->base + (src - ring->start);
    if (enabled) func_0043FBF0();

    ring->dma = func_00438E28(ring->command, D_0063F800, 16, src, dest, count);
    if (!ring->dma)
        return 0;

    enabled = DIntr();
    ring->pending = ring->read + count;
    if (ring->pending >= ring->end)
        ring->pending = ring->start;
    if (enabled) func_0043FBF0();
    return 1;
}

int func_001DC578(FileRing *, void *, u8);

int func_001DC650(FileRing *self, int id, u8 option)
{
    int result = func_001DC578(self, &self->slots[id], option);
    __asm__ volatile("" ::: "memory");
    return result;
}
