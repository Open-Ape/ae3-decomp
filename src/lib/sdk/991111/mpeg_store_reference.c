#include "common.h"

typedef struct {
    u8 reserved[0xec];
    void *output;
    u8 reservedF0[0x738];
    int ipuPending, ipuCommand;
    u8 reserved830[0x38];
    void *mpeg;
} Decoder;
typedef struct {
    void *pixels;
    int width, height, mbWidth, mbHeight;
} RefPicture;
typedef struct { int type; u8 data[28]; } Event;
typedef struct { u32 remaining, address; } IpuTransfer;

int _ch4dma(int, IpuTransfer *);
int addDmaHandler(int, int (*)(int, IpuTransfer *), int, IpuTransfer *) __asm__("func_00435800");
int enableDma(int) __asm__("func_004366F8");
int disableDma(int) __asm__("func_00436690");
int removeDmaHandler(int, int) __asm__("func_00435810");
void flushCache(int) __asm__("func_00435D60");
int DIntr(void);
int enableInterrupts(void) __asm__("func_0043FBF0");
int _sceMpegDispatchMpegCallback(void *, Event *);
void _doCSC2(Decoder *, void *, int);

#define REG32(a) (*(volatile u32 *)(a))
#define IPU_CMD REG32(0x10002000)
#define IPU_CTRL REG32(0x10002010)
#define PHYSICAL(a) ((u32)(a) & 0x0fffffff)

static inline void waitForIpu(void)
{
    while ((s32)IPU_CTRL < 0) {
    }
}

static inline void convert(Decoder *s, void *output, int blocks)
{
    Event event;
    register u32 command __asm__("$3");
    void *dest = output;
    int qwc = blocks << 6;
    int enabled;

    waitForIpu();
    enabled = DIntr();
    REG32(0x1000b010) = PHYSICAL(dest);
    REG32(0x1000b020) = qwc;
    REG32(0x1000b000) = 0x100;
    if (enabled)
        enableInterrupts();
    command = 0x70000000 | blocks;
    IPU_CMD = command;
    command &= 0xf0000000;
    s->ipuCommand = command;
    if (command == 0x20000000 || command == 0x30000000 || command == 0x40000000)
        s->ipuPending = 0;
    else
        s->ipuPending = 1;
    event.type = 4;
    _sceMpegDispatchMpegCallback(s->mpeg, &event);
    while ((REG32(0x1000b000) >> 8) & 1) {
    }
    waitForIpu();
}

void _sceMpegCscStoreRefImage(Decoder *s, RefPicture *pic)
{
    Event event;
    IpuTransfer transfer;
    int blocks = pic->mbWidth * pic->mbHeight;
    int id, enabled;

    event.type = 2;
    _sceMpegDispatchMpegCallback(s->mpeg, &event);
    if (IPU_CTRL & 0x4000)
        IPU_CTRL = 0x40000000;
    waitForIpu();
    IPU_CMD = 0;
    s->ipuPending = 1;
    s->ipuCommand = 0;
    waitForIpu();
    flushCache(0);
    transfer.remaining = blocks * 24;
    transfer.address = PHYSICAL(pic->pixels);
    if (transfer.remaining > 0xffff) {
        u32 *status;
        id = addDmaHandler(4, _ch4dma, 0, &transfer);
        status = (u32 *)0x1000e010;
        __asm__("" : "+r"(status));
        *status = 16;
        enableDma(4);
        enabled = DIntr();
        REG32(0x1000b410) = transfer.address;
        REG32(0x1000b420) = 0xffff;
        REG32(0x1000b400) = 0x101;
        if (enabled)
            enableInterrupts();
        transfer.address = PHYSICAL(transfer.address + 0xffff0);
        transfer.remaining -= 0xffff;
        if (blocks < 1024)
            convert(s, s->output, blocks);
        else
            _doCSC2(s, s->output, blocks);
        disableDma(4);
        removeDmaHandler(4, id);
    } else {
        enabled = DIntr();
        {
            u32 *madr, *chcr;
            register u32 *qwc __asm__("$6");
            u32 start;
            register u32 size __asm__("$3");
            u32 address = PHYSICAL(pic->pixels);

            madr = (u32 *)0x1000b410;
            __asm__("" : "+r"(madr));
            qwc = (u32 *)0x1000b420;
            __asm__ volatile("" : "+r"(qwc));
            *(volatile u32 *)madr = address;
            chcr = (u32 *)0x1000b400;
            __asm__("" : "+r"(chcr));
            start = 0x101;
            size = transfer.remaining;
            *(volatile u32 *)qwc = size;
            *chcr = start;
        }
        if (enabled)
            enableInterrupts();
        transfer.remaining = 0;
        if (blocks < 1024)
            convert(s, s->output, blocks);
        else
            _doCSC2(s, s->output, blocks);
    }
    event.type = 3;
    _sceMpegDispatchMpegCallback(s->mpeg, &event);
}
