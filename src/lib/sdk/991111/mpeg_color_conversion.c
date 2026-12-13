#include "common.h"

typedef struct {
    u8 reserved[0x868];
    void *mpeg;
} Decoder;

typedef struct {
    volatile int completed;
    int busy, blocks;
    u32 address;
    int batches;
} ColorTransfer;

int _ch3dmaCSC(int, ColorTransfer *);
int addDmaHandler(int, int (*)(int, ColorTransfer *), int, ColorTransfer *) __asm__("func_00435800");
int enableDma(int) __asm__("func_004366F8");
int disableDma(int) __asm__("func_00436690");
int removeDmaHandler(int, int) __asm__("func_00435810");
int DIntr(void);
int enableInterrupts(void) __asm__("func_0043FBF0");
int _sceMpegDispatchMpegCallback(void *, void *);
void _sceMpegError(Decoder *, const char *);
extern const char busyDma[] __asm__("D_007284D8");

#define REG32(address) (*(volatile u32 *)(address))
#define IPU_CTRL REG32(0x10002010)
#define IPU_CMD REG32(0x10002000)
#define D3_CHCR REG32(0x1000b000)
#define D3_MADR REG32(0x1000b010)
#define D3_QWC REG32(0x1000b020)

static inline void waitForIpu(void)
{
    int status;
    do {
        status = IPU_CTRL;
    } while (status < 0);
}

void _doCSC2(Decoder *s, void *output, int blocks)
{
    struct { int type; u8 payload[28]; } event;
    ColorTransfer transfer;
    int id, enabled, busy;

    transfer.batches = blocks / 1023 + 1;
    transfer.blocks = blocks;
    transfer.address = ((u32)output + 0xffc00) & 0x0fffffff;
    transfer.busy = 0;
    transfer.completed = 0;
    waitForIpu();
    id = addDmaHandler(3, _ch3dmaCSC, 0, &transfer);
    {
        u32 *dmaStatus = (u32 *)0x1000e010;
        __asm__("" : "+r"(dmaStatus));
        *dmaStatus = 8;
    }
    enableDma(3);
    enabled = DIntr();
    D3_MADR = (u32)output & 0x0fffffff;
    {
        register u32 quadwords __asm__("$3") = 0xffc0;
        D3_QWC = quadwords;
    }
    D3_CHCR = 0x100;
    if (enabled)
        enableInterrupts();

    IPU_CMD = 0x700003ff;
    event.type = 4;
    _sceMpegDispatchMpegCallback(s->mpeg, &event);
    busy = transfer.busy;
    while (transfer.completed < transfer.batches) {
    }
    if (busy)
        _sceMpegError(s, busyDma);
    waitForIpu();
    disableDma(3);
    removeDmaHandler(3, id);
}
