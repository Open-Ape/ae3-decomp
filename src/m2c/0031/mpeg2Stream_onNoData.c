#include "common.h"

/* Packet layout inferred from the eight-byte ring entries. */
typedef struct {
    void *addr;
    s32 size;
} Packet;

extern u8 D_00696D40[];
extern void *D_00696D54;
extern s32 D_00696D58;
extern Packet D_00696D88[];
extern s32 D_00696E88;
extern s32 D_00696E8C;

#define DMA_CHCR (*(volatile u32 *)0x1000B400)
#define DMA_MADR (*(volatile u32 *)0x1000B410)
#define DMA_QWC (*(volatile u32 *)0x1000B420)
#define IPU_STAT (*(volatile u32 *)0x10002020)

/* Called by the MPEG library when the decoder needs more input: sends it the next packet of the film, or 16 filler
 * bytes if none waits. */
s32 mpeg2Stream_onNoData(void)
{
    s32 head, tail;
    /* matching device: keep the wrapping index in t5 and the tail in t4. */
    register s32 next asm("t5");
    s32 size;

    if (DMA_MADR) {
        IPU_STAT;
        DMA_MADR;
    }
    head = D_00696E8C;
    tail = D_00696E88;

    next = head + 1;
    if (next >= 32)
        next = 0;

    if (tail == head) {
        D_00696D54 = D_00696D40;
        D_00696D58 = 16;
    } else {
        D_00696E8C = next;
        D_00696D54 = D_00696D88[head].addr;
        D_00696D58 = D_00696D88[head].size;
    }
    size = D_00696D58;
    size = (size + 15) / 16 * 16;
    DMA_QWC = size / 16;
    DMA_MADR = (u32)D_00696D54;
    DMA_CHCR = 0x101;
    return 1;
}
