/* matching device: -fno-strict-aliasing keeps the packet stores ahead of the index reload. */
#include "m2c_ee_packed.h"

/* First quadword of a packet block: DMA tag and the two VIF codes. */
struct Tag { u64 dma, vif; };

extern "C" {
extern s32 pictureHeight;
s64 screen_getDepthPage();
/* matching device: the packet helpers take and return whole-quadword pointers here;
   their own files use u64 and byte pointers. */
s128 *mgsTitleScreen_addDrawSettings(s128 *, u64, u64, u64, u64, u64);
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

struct Color { s32 r, g, b; };
extern "C" Color D_00693CF0[];

/* Draws the screen buffer full size. With a tint, two smaller quads are blended first:
   a grey one and one in the chosen table colour, both scaled by the given alpha. */
extern "C" s128 *mgsTitleScreen_subtractPictureCopy(s128 *packet, s32 tint, s32 alpha, s32 index)
{
    /* matching device: the array keeps alpha in its own 16-byte stack slot. */
    s32 stored[4];
    stored[0] = alpha;
    s64 target = screen_getDepthPage();
    f32 height = pictureHeight;
    /* matching device: the variable keeps the two halves of the VIF code apart. */
    u64 vif = 0x5000000600000000ULL;
    packet = begin(packet, 0x10000006, vif | 0x11000000);
    packet = mgsTitleScreen_addDrawSettings(packet, 0x156, 0x33001, 0x8000000042ULL, 0,
                           (target << 5) | 0x2A8020000ULL);
    if (tint) {
        f32 level = stored[0];
        packet = begin(packet, 0x10000025, 0x5000002500000000ULL);
        packet = mgsTitleScreen_addSlicedSpriteUv(packet, ((s32)(level * 0.546875f) << 24) | 0x808080, -0x1000,
                               (s32)(-height * 8.0f), 0x808, 0x708, 0x1000,
                               (s32)(height * 8.0f), 0x17E8,
                               (s32)((height - 1.5f - 112.0f) * 16.0f));
        packet = state(packet, 0x42, 0x8000000048ULL);
        packet = begin(packet, 0x10000025, 0x5000002500000000ULL);
        const Color &color = D_00693CF0[index];
        packet = mgsTitleScreen_addSlicedSpriteUv(packet,
                               color.r | (color.g << 8) | (color.b << 16)
                                   | ((s32)(level * 0.625f) << 24),
                               -0x1000,
                               (s32)(-height * 8.0f), 0x808, 0x708, 0x1000,
                               (s32)(height * 8.0f), 0x17E8,
                               (s32)((height - 1.5f - 112.0f) * 16.0f));
        /* matching device: load alpha into t6 and keep it live past the shift. */
        register s32 fix asm("$14");
        fix = stored[0];
        u64 blend = ((s64)fix << 32) | 0x62;
        asm("" : "+r"(blend) : "r"(fix));
        packet = state(packet, 0x42, blend);
    } else {
        packet = state(packet, 0x42, 0x8000000062ULL);
    }
    packet = begin(packet, 0x10000025, 0x5000002500000000ULL);
    return mgsTitleScreen_addSlicedSpriteUv(packet, 0x80808080, -0x1000, (s32)(-height * 8.0f), 8, 8,
                         0x1000, (s32)(height * 8.0f), 0x1FE8,
                         (s32)((height - 1.5f) * 16.0f));
}
