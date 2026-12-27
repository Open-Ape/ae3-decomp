#include "m2c_ee_packed.h"

/* First quadword of a packet block: DMA tag and the two VIF codes. */
struct Tag { u64 dma, vif; };

extern "C" {
extern s32 pictureHeight;
s64 screen_getDrawPage(); /* frame page of the screen */
s64 screen_getDepthPage();
/* matching device: the packet helpers take and return whole-quadword pointers here;
   their own files use u64 and byte pointers. */
s128 *mgsTitleScreen_addDrawSettings(s128 *, u64, u64, u64, u64, u64);
s128 *mgsTitleScreen_addSlicedSpriteSt(s128 *, s32, f32, f32, f32, f32, f32, f32, f32, f32);
s128 *mgsTitleScreen_addSlicedSpriteUv(s128 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
}

/* matching device: each packet word combines two 64-bit values in a fresh register. */
static inline s128 word(u64 lo, u64 hi)
{
    s128 q;
    asm volatile("pcpyld %0,%1,%2" : "=r"(q) : "r"(hi), "r"(lo));
    return q;
}

/* One GS register write in its own packet. */
static inline s128 *state(s128 *packet, u64 reg, u64 value)
{
    packet[0] = word(0x10000002, 0x5000000211000000ULL);
    packet[1] = word(0x1000000000008001ULL, 0xE);
    packet[2] = word(value, reg);
    return packet + 3;
}

static inline s128 *begin(s128 *packet, u64 dma, u64 vif)
{
    Tag *tag = (Tag *)packet;
    tag->dma = dma;
    tag->vif = vif;
    return packet + 1;
}

/* Copies one screen buffer over the other, then optionally darkens it with a
   subtractive full-screen quad. */
extern "C" s128 *mgsTitleScreen_addPictureCopy(s128 *packet, s32 fade)
{
    s64 target = screen_getDepthPage();
    s64 source = screen_getDrawPage();
    packet = state(packet, 0x4C, target | 0x80000);
    packet = begin(packet, 0x10000006, 0x5000000600000000ULL);
    packet = mgsTitleScreen_addDrawSettings(packet, 0x116, 0x33001, 0x800000002AULL, 0x7FC007FC005ULL,
                           (source << 5) | 0x2A8020000ULL);
    packet = begin(packet, 0x10000025, 0x5000002500000000ULL);
    f32 height = pictureHeight;
    packet = mgsTitleScreen_addSlicedSpriteUv(packet, 0x80808080, -0x1000, (s32)(-height * 8.0f), 8, 8,
                           0x1000, (s32)(height * 8.0f), 0x1FE8,
                           (s32)((height - 1.5f) * 16.0f));
    if (fade) {
        packet = begin(packet, 0x10000006, 0x5000000600000000ULL);
        packet = mgsTitleScreen_addDrawSettings(packet, 0x46, 0x33001, 0x80000000A4ULL, 0, 0);
        packet = begin(packet, 0x10000025, 0x5000002500000000ULL);
        packet = mgsTitleScreen_addSlicedSpriteSt(packet, 0x80FFFFFF, -256.0f, -height * 0.5f, 0, 0,
                               256.0f, height * 0.5f, 1.0f, 1.0f);
    }
    /* matching device: keep the advanced pointer in the packet variable before returning it. */
    packet = state(packet, 0x4C, source | 0x80000);
    return packet;
}
