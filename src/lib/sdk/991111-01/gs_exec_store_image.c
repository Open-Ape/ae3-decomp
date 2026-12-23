#include "common.h"

typedef struct {
    u32 vifcode[4];
    u64 giftag[2];
    u64 bitbltbuf, bitbltbufaddr;
    u64 trxpos, trxposaddr;
    u64 trxreg, trxregaddr;
    u64 finish, finishaddr;
    u64 trxdir, trxdiraddr;
} sceGsStoreImage __attribute__((aligned(16)));

/* matching device: the interrupt mask is declared with 32 bits here; both functions take and return 64. Only the low
   16 bits are in use. */
extern int GsGetIMR(void);
extern int GsPutIMR(int mask);
extern void scePrintf(const char *, ...);
extern const char D_00727DC0[], D_00727DF8[], D_00727E28[], D_00727E68[];
extern const u128 D_0069E2A0;

#define REG32(a) (*(volatile u32 *)(a))
#define REG64(a) (*(volatile u64 *)(a))
#define FIFO (*(volatile u128 *)0x10005000)
#define VIF1_STAT REG32(0x10003c00)
#define VIF1_DMA REG32(0x10009000)
#define GS_CSR REG64(0x12001000)
#define GS_BUSDIR REG64(0x12001040)
#define VIF1_DMA_MADR REG32(0x10009010)
#define VIF1_DMA_QWC  REG32(0x10009020)
#define GIF_CTRL      REG32(0x10003000)
#define VIF1_FBRST    REG32(0x10003c10)

/* A single spin count limits the complete transfer, including every FIFO read. */
#define WAIT_WHILE(test, error) \
    while (test) { \
        if (count++ > 0x1000000u) \
            goto error; \
    }

/* The DMA portion is a multiple of eight quadwords. The CPU reads the remainder. */
#define SPLIT_TRANSFER(size, bulk, whole, partial) { \
    (whole) = ((size) >> 4) & 7; \
    (partial) = (size) & 15; \
    (bulk) = ((size) >> 4) & 0xfffffff8u; \
}

static inline int padding_quadwords(int total, int dma, int fifo)
{
    register int remaining __asm__("$2") = total - dma - fifo;
    return remaining - 1;
}

static inline void write_packet_address(const void *packet)
{
    u32 address = (u32)packet;
    if ((address & 0x70000000) == 0x70000000)
        VIF1_DMA_MADR = (address & 0x0fffffff) | 0x80000000;
    else
        VIF1_DMA_MADR = address & 0x0fffffff;
}

int sceGsExecStoreImage(sceGsStoreImage *packet, u128 *destination)
{
    register int discard __asm__("$22") = 0;
    int dma = 0;
    u32 count = 0;
    int quadwords = 0;
    int tail = 0;
    int paddedHeight = 0;
    int width = packet->trxreg & 0xfff;
    int format = (packet->bitbltbuf >> 24) & 0x3f;
    int height = (packet->trxreg >> 32) & 0xfff;
    int bytes, i, calc;
    int oldMask;
    register const char *message __asm__("$4");
    union {
        u128 quad;
        u8 bytes[16];
    } partial;

    switch (format) {
    case 0x00: case 0x30: /* PSMCT32, PSMZ32 */
        bytes = width * height * 4;
        SPLIT_TRANSFER(bytes, dma, quadwords, tail);
        if (tail) {
            paddedHeight = (height + 3) & 0x1ffc;
            calc = (width * paddedHeight) >> 2;
            discard = padding_quadwords(calc, dma, quadwords);
        } else {
            paddedHeight = height;
            discard = 0;
        }
        break;
    case 0x01: case 0x31: /* PSMCT24, PSMZ24 */
        bytes = width * height * 3;
        SPLIT_TRANSFER(bytes, dma, quadwords, tail);
        if (tail) {
            register int remaining __asm__("$3");
            paddedHeight = (height + 15) & 0x1ff0;
            calc = (width * paddedHeight * 3) >> 4;
            remaining = calc - dma - quadwords;
            discard = remaining - 1;
        } else {
            paddedHeight = height;
            discard = 0;
        }
        break;
    case 0x02: case 0x0a: case 0x32: case 0x3a: /* 16-bit color and depth */
        bytes = width * height * 2;
        SPLIT_TRANSFER(bytes, dma, quadwords, tail);
        if (tail) {
            paddedHeight = (height + 7) & 0xfffffff8u;
            calc = (width * paddedHeight) >> 3;
            discard = padding_quadwords(calc, dma, quadwords);
        } else {
            paddedHeight = height;
            discard = 0;
        }
        break;
    case 0x13: case 0x1b: /* PSMT8, PSMT8H */
        bytes = width * height;
        SPLIT_TRANSFER(bytes, dma, quadwords, tail);
        if (tail) {
            paddedHeight = (height + 7) & 0xfffffff8u;
            calc = (width * paddedHeight) >> 4;
            discard = padding_quadwords(calc, dma, quadwords);
        } else {
            paddedHeight = height;
            discard = 0;
        }
        break;
    case 0x14: case 0x24: case 0x2c: /* PSMT4, PSMT4HL, PSMT4HH */
        bytes = (width * height) >> 1;
        SPLIT_TRANSFER(bytes, dma, quadwords, tail);
        if (!tail) {
            paddedHeight = height;
            discard = 0;
        } else {
            paddedHeight = (height + 7) & 0xfffffff8u;
            calc = (width * paddedHeight) >> 5;
            discard = padding_quadwords(calc, dma, quadwords);
        }
        break;
    }
    if (tail) {
        /* Amend TRXREG through the uncached alias before sending the setup packet. */
        *(volatile u64 *)((u32)&packet->trxreg | 0x20000000) =
            (u64)(int)(packet->trxreg & 0xfff) | ((u64)paddedHeight << 32);
    }

    WAIT_WHILE(VIF1_DMA & 0x100, dmaError);
    oldMask = GsPutIMR(GsGetIMR() | 0x200);
    GS_CSR = 2;
    VIF1_DMA_QWC = 7;
    write_packet_address(packet);
    VIF1_DMA = 0x101;
    WAIT_WHILE(VIF1_DMA & 0x100, dmaError);
    WAIT_WHILE(!(GS_CSR & 2), finishError);
    VIF1_STAT = 0x800000;
    GS_BUSDIR = 1;

    if (!dma)
        goto readFifo;
    VIF1_DMA_QWC = dma;
    if (((u32)destination & 0x70000000) != 0x70000000)
        goto writeNormal;
    VIF1_DMA_MADR = ((u32)destination & 0xfffffff) | 0x80000000;
    goto startRead;

dmaError:
    scePrintf(D_00727DC0);
    return -1;

finishError:
    scePrintf(D_00727DF8);
    {
        register const u128 *source __asm__("$2") = &D_0069E2A0;
        register volatile u128 *fifo __asm__("$4") = (volatile u128 *)0x10005000;
        register u128 value __asm__("$3") = *source;
        *fifo = value;
    }
    return -1;

receiveError:
    message = D_00727E28;
    goto reset;
fifoError:
    message = D_00727E68;
reset:
    scePrintf(message);
    {
        register volatile u64 *csr __asm__("$2") = (volatile u64 *)0x12001000;
        *csr = 0x100;
    }
    GS_BUSDIR = 0;
    GIF_CTRL = 1;
    VIF1_FBRST = 1;
    return -1;

writeNormal:
    VIF1_DMA_MADR = (u32)destination & 0xfffffff;
startRead:
    VIF1_DMA = 0x100;
    WAIT_WHILE(VIF1_DMA & 0x100, receiveError);

readFifo:
    /* Read complete FIFO quadwords, then copy only the valid bytes of the final one. */
    for (i = 0; i < quadwords; i++) {
        WAIT_WHILE(!(VIF1_STAT & 0x1f000000), fifoError);
        destination[dma + i] = FIFO;
    }
    if (tail) {
        WAIT_WHILE(!(VIF1_STAT & 0x1f000000), fifoError);
        partial.quad = FIFO;
        for (i = 0; i < tail; i++) {
            ((u8 *)(destination + (dma + quadwords)))[i] = partial.bytes[i];
        }
        for (i = 0; i < discard; i++) {
            WAIT_WHILE(!(VIF1_STAT & 0x1f000000), fifoError);
            partial.quad = FIFO;
        }
    }

    {
        register u64 *bus __asm__("$3") = (u64 *)0x12001040;
        register volatile u32 *vif __asm__("$2") = (u32 *)0x10003c00;
        register int mask __asm__("$4");

        /* Restore the transfer direction before unmasking the GS interrupt. */
        *vif = 0;
        __asm__("daddu %0,%1,$0" : "=r"(mask) : "r"(oldMask), "m"(*vif), "r"(bus));
        *bus = 0;
        GsPutIMR(mask);
    }
    GS_CSR = 2;
    FIFO = D_0069E2A0;
    return 0;
}
