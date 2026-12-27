#include "common.h"

/* matching device: -fno-strict-aliasing keeps the register load behind the header stores. */

typedef union {
    u128 q;
    u64 d[2];
    u32 w[4];
} QW;

typedef struct {
    QW value;
    u64 data;
} Args;

/* Close a GIF A+D block opened at tag: loop count, end of packet and the register list. */
static inline void end_gif(QW *tag, u32 *p, u32 nreg, u32 eop, u64 regs) {
    s32 nloop = (((u32)p - (u32)tag - 16) >> 4) / nreg;
    tag->d[1] = regs;
    tag->d[0] = (((u64)nreg << 60) | nloop) | ((u64)eop << 15);
}

/* Close the count of the VU header opened at tag. */
static inline void end_header(QW *tag, u32 *p) {
    tag->d[0] = ((u64)((u32)((u32)p - (u32)tag) >> 4) - 1) << 32 | 0x11;
    tag->d[1] = 0;
}

/* Close the UNPACK command at vif: quadword count and command bits. */
static inline void end_unpack(u32 *vif, u32 *p, u32 cmd) {
    u32 code = (((u32)p - (u32)vif - 4) >> 4) << 16;
    code |= 0x60000000;
    code |= cmd;
    *vif = code;
}

/* Close the DMA RET tag at the start of the packet. */
static inline void end_chain(u32 *tag, u32 *p) {
    u64 qwc = ((u32)p - (u32)tag - 16) >> 4;
    *(u64 *)tag = qwc | 0x60000000;
}

/* matching device: four single stores that take their zeros from registers. */
static inline void put_words(u32 *p, u32 x, u32 y, u32 z, u32 w) {
    __asm__ volatile("sw %1,0(%0)\n\tsw %2,4(%0)\n\tsw %3,8(%0)\n\tsw %4,12(%0)"
                     : : "r"(p), "r"(x), "r"(y), "r"(z), "r"(w) : "memory");
}

/* Build a packet that sets one GS register and, if given, uploads one vector. Returns the end of the packet. */
u32 *I3dFog_buildPacket(u32 *p, Args *arg) {
    u32 *volatile saved = p; /* matching device: retail also stores the start of the packet on the stack. */
    u32 *start = p;
    u32 *vif;
    QW *header;
    QW *gif;

    p += 2;
    *p++ = 0x01000101;
    vif = p++;
    header = (QW *)p;
    p += 4;
    gif = (QW *)p;
    p += 4;
    ((QW *)p)->d[0] = arg->data;
    ((QW *)p)->d[1] = 0x3D;
    p += 4;
    end_gif(gif, p, 1, 1, 0xE);
    end_header(header, p);
    if (arg != NULL) {
        register QW *head asm("t1") = (QW *)p; /* matching device: register of the header pointer. */
        p += 4;
        *(u128 *)p = arg->value.q;
        p += 4;
        head->d[1] = 0x3F8;
        head->d[0] = ((u64)((u32)((u32)p - (u32)head) >> 4) + 0x3F7) << 32 | 0x190;
    }
    *p = 10;
    p += 4;
    *p = 0;
    p += 4;
    end_unpack(vif, p, 0x0C008000);
    put_words(p, 0x14000001, 0, 0, 0);
    p += 4;
    end_chain(start, p);
    return p;
}
