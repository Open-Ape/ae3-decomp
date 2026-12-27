#include "common.h"

typedef struct {
    u8 reserved0[0xe8];
    int firstPictureStructure;
    u8 reservedEC[0x48];
    int width, height, mbWidth, mbHeight, bitRate, vbvSize;
    u8 reserved14C[0x6dc];
    int ipuPending, ipuCommand;
    u8 reserved830[0x20];
    int hasIntraMatrix, hasNonIntraMatrix;
    u8 reserved858[0x10];
    void *mpeg;
} Decoder;

extern const char badHeight[] __asm__("D_00728718");
extern const u8 defaultIntra[64] __asm__("D_0069E4C0");
extern const u8 defaultNonIntra[64] __asm__("D_0069E500");
void _sceMpegError(Decoder *, const char *);
u32 _sceMpegNextBit(Decoder *, int);
void mpeg_waitIpuIdle_header(Decoder *);
int DIntr(void);
int EIntr(void);
int _sceMpegDispatchMpegCallback(void *, void *);
void _extensionAndUserData(Decoder *);
void _initSeq(void *);

#define REG32(address) (*(volatile u32 *)(address))

static inline void clearIpuCommand(void)
{
    /* Materialize the IPU command port across the firmware wait calls. */
    u32 *port = (u32 *)0x10002000;
    __asm__("" : "+r"(port));
    *port = 0;
}

void _sequenceHeader(Decoder *s)
{
    struct { int type; u8 payload[28]; } event;
    u32 bits;
    s->firstPictureStructure = 0;
    bits = _sceMpegNextBit(s, 32);
    s->width = bits >> 20;
    s->height = (bits >> 8) & 0xfff;
    if (s->height > 2800)
        _sceMpegError(s, badHeight);
    bits = _sceMpegNextBit(s, 30);
    s->bitRate = bits >> 12;
    s->vbvSize = (bits >> 1) & 0x3ff;
    if ((s->hasIntraMatrix = _sceMpegNextBit(s, 1)) != 0) {
        mpeg_waitIpuIdle_header(s);
        REG32(0x10002000) = 0x50000000;
        s->ipuCommand = 0x50000000;
        s->ipuPending = 1;
        mpeg_waitIpuIdle_header(s);
    } else {
        const u8 *source = defaultIntra;
        u32 op;
        int enabled;

        op = 0x50000000;
        event.type = 2;
        _sceMpegDispatchMpegCallback(s->mpeg, &event);
        mpeg_waitIpuIdle_header(s);
        clearIpuCommand();
        mpeg_waitIpuIdle_header(s);
        enabled = DIntr();
        {
            volatile u32 *madr, *qwc;
            register u32 count __asm__("$4"), base __asm__("$3");
            u32 *chcr;
            madr = (volatile u32 *)0x1000b410;
            *madr = (u32)source & 0x0fffffff;
            qwc = (volatile u32 *)0x1000b420;
            count = 4;
            __asm__("" : "+r"(qwc));
            base = 0x10000000;
            __asm__("" : "+r"(base));
            *qwc = count;
            chcr = (u32 *)(base | 0xb400);
            *chcr = 0x101;
        }
        if (enabled) EIntr();
        *(u32 *)0x10002000 = op;
        s->ipuCommand = op;
        s->ipuPending = 1;
        mpeg_waitIpuIdle_header(s);
        event.type = 3;
        _sceMpegDispatchMpegCallback(s->mpeg, &event);
    }
    if ((s->hasNonIntraMatrix = _sceMpegNextBit(s, 1)) != 0) {
        mpeg_waitIpuIdle_header(s);
        REG32(0x10002000) = 0x58000000;
        s->ipuCommand = 0x50000000;
        s->ipuPending = 1;
        mpeg_waitIpuIdle_header(s);
    } else {
        const u8 *source = defaultNonIntra;
        int enabled;
        register u32 cmd __asm__("$2");

        event.type = 2;
        _sceMpegDispatchMpegCallback(s->mpeg, &event);
        mpeg_waitIpuIdle_header(s);
        clearIpuCommand();
        mpeg_waitIpuIdle_header(s);
        enabled = DIntr();
        REG32(0x1000b410) = (u32)source & 0x0fffffff;
        REG32(0x1000b420) = 4;
        REG32(0x1000b400) = 0x101;
        if (enabled) EIntr();
        cmd = 0x58000000;
        *(u32 *)0x10002000 = cmd;
        s->ipuCommand = 0x50000000;
        s->ipuPending = 1;
        mpeg_waitIpuIdle_header(s);
        event.type = 3;
        _sceMpegDispatchMpegCallback(s->mpeg, &event);
    }
    _extensionAndUserData(s);
    _initSeq(s->mpeg);
}
