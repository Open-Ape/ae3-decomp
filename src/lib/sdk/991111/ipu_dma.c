#include "common.h"

#define REG32(a) (*(volatile u32 *)(a))
#define IPU_CTRL REG32(0x10002010)
#define IPU_CMD REG32(0x10002000)
#define IPU_BP REG32(0x10002020)
#define D4_CHCR REG32(0x1000b400)
#define D4_MADR REG32(0x1000b410)
#define D4_QWC REG32(0x1000b420)
#define D4_TADR REG32(0x1000b430)
#define D3_CHCR REG32(0x1000b000)
#define D3_MADR REG32(0x1000b010)
#define D3_QWC REG32(0x1000b020)

typedef struct {
    u32 inAddress, inTag, inCount, inControl;
    u32 outAddress, outCount, outControl;
    u32 bitPointer, ipuControl;
} IpuDmaState;
void setD3_CHCR(u32 control);
void setD4_CHCR_00412590(u32 control);

int sceIpuSync(int mode, int unused)
{
    int result = 0;
    switch (mode) {
    case 0: {
        int control;
        do {
            control = IPU_CTRL;
            __asm__ volatile("nop");
        } while (control < 0);
        result = 0;
        break;
    }
    case 1:
        result = IPU_CTRL >> 31;
        break;
    }
    return result;
}

void sceIpuStopDMA(IpuDmaState *s)
{
    u32 status;
    setD4_CHCR_00412590(1);
    s->inAddress = D4_MADR;
    s->inTag = D4_TADR;
    s->inCount = D4_QWC;
    s->inControl = D4_CHCR;
    do {
        status = IPU_CTRL & 0xf0;
        __asm__ volatile("nop");
    } while (status);
    setD3_CHCR(0);
    s->outAddress = D3_MADR;
    s->outCount = D3_QWC;
    s->outControl = D3_CHCR;
    s->bitPointer = IPU_BP;
    s->ipuControl = IPU_CTRL;
}

void sceIpuRestartDMA(IpuDmaState *s)
{
    u32 bit = s->bitPointer & 0x7f;
    u32 queued = ((s->bitPointer >> 16) & 3) + ((s->bitPointer >> 8) & 15);
    u32 address = s->inAddress - (queued << 4);
    u32 count = s->inCount + queued;
    u32 status;
    if (s->outAddress && s->outCount) {
        D3_MADR = s->outAddress;
        D3_QWC = s->outCount;
        setD3_CHCR(s->outControl | 0x100);
    }
    do {
        status = IPU_CTRL;
        __asm__ volatile("nop");
    } while ((int)status < 0);
    IPU_CMD = bit;
    do {
        status = IPU_CTRL;
        __asm__ volatile("nop");
    } while ((int)status < 0);
    if (address && count) {
        D4_MADR = address;
        D4_TADR = s->inTag;
        D4_QWC = count;
        setD4_CHCR_00412590(s->inControl | 0x100);
    }
}
