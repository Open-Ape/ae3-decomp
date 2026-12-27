/* matching device: -fno-strict-aliasing is needed for the retail code. */
#include "common.h"

/* Draws a full-screen sprite from another screen buffer into the given frame. An optional colour table is uploaded
   first. Names are guesses. */

enum {
    GS_PRIM = 0x00,
    GS_RGBAQ = 0x01,
    GS_UV = 0x03,
    GS_XYZ2 = 0x05,
    GS_TEX0_2 = 0x07,
    GS_CLAMP_2 = 0x09,
    GS_XYZ3 = 0x0D,
    GS_TEX1_2 = 0x15,
    GS_XYOFFSET_2 = 0x19,
    GS_TEXFLUSH = 0x3F,
    GS_SCISSOR_2 = 0x41,
    GS_ALPHA_2 = 0x43,
    GS_TEST_2 = 0x48,
    GS_FRAME_2 = 0x4D
};

extern s32 pictureHeight; /* screen height in lines */
void *memcpy(void *, const void *, u32);
u64 *packet_addPalette(u64 *packet, s32 *clut);
u64 screen_getDisplayPage(void);
u64 *dmaPacket_addTag(u64 *, s32, s32, s64, u32, s64);
u64 *dmaPacket_addDirect(u64 *, s32, s32, s64);

u64 *packet_drawIndexed(u64 *packet, u64 frame, u64 test, u64 alpha, u64 color, s32 *clut)
{
    u64 setup[6] __attribute__((aligned(16)));

    if (clut) {
        packet = packet_addPalette(packet, clut);
    }
    setup[0] = frame | 0x80000;
    setup[1] = GS_FRAME_2;
    setup[2] = (((u64)pictureHeight - 1) << 48) | 0x1FF0000;
    setup[3] = GS_SCISSOR_2;
    setup[4] = ((0x800 - ((u64)pictureHeight >> 1)) << 36) | 0x7000;
    setup[5] = GS_XYOFFSET_2;
    {
        u64 *out = dmaPacket_addDirect(packet, 4, 0x10, 0);
        s32 size = sizeof(setup); /* held in a variable, so the copy stays a call */

        out[0] = (1ULL << 60) | 0x8003;
        out[1] = 0xE;
        out += 2;
        packet = out + 6;
        memcpy(out, setup, size);
    }
    packet = dmaPacket_addTag(packet, 0xD, 0x10, 0, 0x13000000, 0x5000000D);
    packet[0] = (1ULL << 60) | 0x800C;
    packet[1] = 0xE;
    packet[2] = 0;
    packet[3] = GS_TEXFLUSH;
    {
        u64 texture = screen_getDisplayPage() << 5;
#ifdef VERSION_SCPS_15096
        const s32 height = 448;
        u64 top = (0x800 - height / 2) * 16;
        u64 bottom = (0x800 + height / 2) * 16;
#else
        s32 height = pictureHeight;
        /* matching device: the pinned registers keep each widening move apart from the shift that follows it. */
        register u64 top asm("t5") = (0x800 - height / 2) * 16;
        s32 lastLine = 0x800 + height / 2;
        register u64 bottom asm("t6") = lastLine * 16;
#endif

        packet[4] = texture | (0x332D9ULL << 17);
        packet[5] = GS_TEX0_2;
        packet[6] = 0x60;
        packet[7] = GS_TEX1_2;
        packet[8] = 5;
        packet[9] = GS_CLAMP_2;
        packet[10] = test;
        packet[11] = GS_TEST_2;
        packet[12] = alpha;
        packet[13] = GS_ALPHA_2;
        packet[14] = 0x356;
        packet[15] = GS_PRIM;
        packet[16] = color;
        packet[17] = GS_RGBAQ;
        packet[18] = 0x80008;
        packet[19] = GS_UV;
        packet[20] = 0x7000 | (top << 16);
        packet[21] = GS_XYZ3;
        packet[22] = ((u64)(height * 16 + 8) << 16) | 0x2008;
        packet[23] = GS_UV;
        packet[24] = 0x9000 | (bottom << 16);
        packet[25] = GS_XYZ2;
    }
    packet += 26;
    return packet;
}
