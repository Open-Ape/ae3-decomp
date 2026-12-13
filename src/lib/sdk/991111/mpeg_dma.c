#include "common.h"

#define REG32(a) (*(volatile u32 *)(a))
#define D_STAT REG32(0x1000e010)
#define D3_MADR REG32(0x1000b010)
#define D3_QWC REG32(0x1000b020)
#define D3_CHCR REG32(0x1000b000)
#define D4_MADR REG32(0x1000b410)
#define D4_TADR REG32(0x1000b430)
#define D4_QWC REG32(0x1000b420)
#define D4_CHCR REG32(0x1000b400)
#define IPU_CMD REG32(0x10002000)

typedef struct {
    volatile int completed, busy, blocks;
    u32 address;
    int batches;
} ColorTransfer;

typedef struct {
    u32 remaining, address;
} IpuTransfer;

int _ch3dmaCSC(int cause, ColorTransfer *transfer)
{
    D_STAT = 8;
    ++transfer->completed;
    if (D3_QWC || (D3_CHCR & 0x100)) {
        transfer->busy = 1;
        __asm__ volatile("sync\nei");
        return 0;
    }
    if (transfer->completed < transfer->batches - 1) {
        D3_MADR = transfer->address;
        D3_QWC = 0xffc0;
        D3_CHCR = 0x100;
        IPU_CMD = 0x700003ff;
        transfer->address = (transfer->address + 0xffc00) & 0x0fffffff;
    } else if (transfer->completed == transfer->batches - 1) {
        transfer->blocks -= transfer->completed * 1023;
        D3_MADR = transfer->address;
        D3_QWC = transfer->blocks << 6;
        D3_CHCR = 0x100;
        IPU_CMD = transfer->blocks | 0x70000000;
    }
    __asm__ volatile("sync\nei");
    return 0;
}

int _ch4dma(int cause, IpuTransfer *transfer)
{
    D_STAT = 0x10;
    if (transfer->remaining == 0) {
        __asm__ volatile("sync\nei");
        return 1;
    }
    if (transfer->remaining > 0xffff) {
        D4_MADR = transfer->address;
        D4_QWC = 0xffff;
        D4_CHCR = 0x101;
        transfer->address = (transfer->address + 0xffff0) & 0x0fffffff;
        transfer->remaining -= 0xffff;
    } else {
        D4_MADR = transfer->address;
        D4_QWC = transfer->remaining;
        D4_CHCR = 0x101;
        transfer->remaining = 0;
    }
    __asm__ volatile("sync\nei");
    return 0;
}

typedef struct { u64 transfer, reserved; } IpuTag;
void flushCache(int mode) __asm__("func_00435D60");
int DIntr(void);
int enableInterrupts(void) __asm__("func_0043FBF0");

void _sendDataToIPU(void *work, u8 *data, int bytes)
{
    IpuTag *first = (IpuTag *)((((u32)work + 0x118f) >> 4) << 4);
    IpuTag *tag = first;
    int enabled;
    while (bytes > 0) {
        int size = bytes > 0xfff40 ? 0xfff40 : bytes;
        int id;
        u32 address;
        u32 count;
        bytes -= size;
        address = (u32)data & 0x0fffffff;
        id = bytes ? 3 : 0; /* REF continues the chain; REFE ends it. */
        count = (size + 15) / 16;
        tag->transfer = ((u64)address << 32) | ((u64)id << 28) | count;
        __asm__ volatile("sync");
        data += size;
        ++tag;
    }
    flushCache(0);
    enabled = DIntr();
    D4_TADR = (u32)first & 0x0fffffff;
    D4_QWC = 0;
    D4_CHCR = 0x105;
    if (enabled)
        enableInterrupts();
}
