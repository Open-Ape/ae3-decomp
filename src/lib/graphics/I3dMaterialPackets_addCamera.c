#include "common.h"

/* A quadword of a DMA/VIF packet. */
typedef union {
    u128 q;
    u64 d[2];
    u32 w[4];
    u16 h[8];
} QW;

typedef struct {
    QW mtx[2][4];
    QW vec[2];
    QW padA0[52];
    QW eye;
    u64 scissor;
} Camera;

typedef struct {
    QW value;
    u64 reg;
} Extra;

extern void vu0_copyMatrix(void *dst, void *src);
extern void I3dVector_copy(void *dst, void *src);
/* matching device: the narrow count and tag types give the retail argument masks. The last word is declared with 32
   bits; the definition takes 64 and uses the low half. */
extern u64 *dmaPacket_addTag(void *packet, u16 qwc, u8 tag, s64 addr, u32 vif0, s32 vif1);

/* matching device: pack a GIF register pair and store it as one quadword. */
static inline void set_pair(QW *p, u64 lo, u64 hi) {
    u128 pair;
    __asm__ volatile("pcpyld %0,%2,%1\n\tsq %0,0(%3)" : "=&r"(pair) : "r"(lo), "r"(hi), "r"(p) : "memory");
}

/* Build the camera packet: GIF tag, SCISSOR and an optional extra register, then the VIF upload of the
 * view constants, the two matrices and two vectors. Returns the end of the packet. */
QW *I3dMaterialPackets_addCamera(QW *p, Camera *cam, Extra *extra) {
    QW *packet = p;
    QW *tag = packet + 1;
    QW *eye;
    u32 n;

    packet[1].d[0] = ((u64)2 << 32) | 0x11;
    set_pair(&packet[2], ((u64)1 << 60) | 0x8001, 0xE);
    set_pair(&packet[3], cam->scissor, 0x40);
    if (extra != NULL) {
        set_pair(&packet[4], extra->reg, 0x3D);
        packet[2].h[0] = 0x8002;
        packet[1].w[1]++;
        p = tag;
    }
    p += 4;
    if (extra != NULL) {
        p->w[0] = 0x190;
        p->w[1] = 0x3FA;
        p->w[2] = 0x3F8;
        p[1].q = extra->value.q;
        p += 2;
    } else {
        p->w[0] = 0x190;
        p->w[1] = 0x3FA;
        p->w[2] = 0x3F9;
        p++;
    }
    p->q = cam->eye.q;
    eye = p + 1;
    eye->w[0] = 0x190;
    eye->w[1] = 0x3EC;
    eye->w[2] = 0x3E2;
    vu0_copyMatrix(&p[2], cam->mtx[0]);
    vu0_copyMatrix(&p[6], cam->mtx[1]);
    I3dVector_copy(&p[10], &cam->vec[0]);
    I3dVector_copy(&p[11], &cam->vec[1]);
    p += 12;
    n = p - packet;
    p->w[0] = (n - 1) | 0x60028000;
    p->w[1] = 0xA;
    p->w[2] = 0;
    p->w[3] = 0x14000001;
    p++;
    dmaPacket_addTag(packet, n, 0x60, 0, 0x01000101, ((n - 1) << 16) | 0x6C008000);
    return p;
}
