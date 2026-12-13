#include "common.h"

typedef struct {
    volatile u32 control;
    u32 reserved0[3];
    volatile u32 address;
    u32 reserved1[3];
    volatile u32 count;
} DmaChannel;

u32 dmaAddress(void *memory) __asm__("func_00412C50");
void WaitDma(DmaChannel *channel);

enum {
    DMA_DIRECTION = 1,
    DMA_CHAIN = 4,
    DMA_INTERLEAVE = 8,
    DMA_MODE_MASK = 12,
    DMA_START = 0x100
};

/* Each EE channel exposes CHCR, MADR and QWC at 16-byte register intervals. */
static inline void startTransfer(DmaChannel *channel, u32 count, int mode, int send)
{
    s32 control = channel->control;
    channel->count = count;
    control &= ~DMA_MODE_MASK;
    control |= mode;
    if (send)
        control |= DMA_DIRECTION;
    else
        control &= ~DMA_DIRECTION;
    channel->control = control | DMA_START;
}

void sceDmaSendN(DmaChannel *channel, void *memory, u32 count)
{
    u32 address = dmaAddress(memory);

    WaitDma(channel);
    if (channel->address != 0xffffffffU)
        channel->address = address;
    startTransfer(channel, count, 0, 1);
}

void sceDmaSendI(DmaChannel *channel, void *memory, u32 count)
{
    u32 address = dmaAddress(memory);

    WaitDma(channel);
    if (channel->address != 0xffffffffU)
        channel->address = address;
    startTransfer(channel, count, DMA_INTERLEAVE, 1);
}

void sceDmaRecv(DmaChannel *channel)
{
    WaitDma(channel);
    startTransfer(channel, 0, DMA_CHAIN, 0);
}

void sceDmaRecvN(DmaChannel *channel, void *memory, u32 count)
{
    u32 address = dmaAddress(memory);

    WaitDma(channel);
    if (channel->address != 0xffffffffU)
        channel->address = address;
    startTransfer(channel, count, 0, 0);
}

void sceDmaRecvI(DmaChannel *channel, void *memory, u32 count)
{
    u32 address = dmaAddress(memory);

    WaitDma(channel);
    if (channel->address != 0xffffffffU)
        channel->address = address;
    startTransfer(channel, count, DMA_INTERLEAVE, 0);
}
