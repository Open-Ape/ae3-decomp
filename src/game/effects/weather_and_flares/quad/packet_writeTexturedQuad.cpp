/*
 * The first function of weather_and_flares.cpp. matching device: it stands alone because it needs -fno-schedule-insns.
 */
#include "game/effects/weather_and_flares.h"

extern "C" {
extern const u64 packet_texturedQuadRegisters;
/* A tag for the DMA controller with two codes for the vector unit; writes at the packet and returns the end. */
u64 *dmaPacket_addTag(u64 *packet, s32 quadwords, s32 id, s64 address, u32 code0, s64 code1);
}

/* Writes one quad with a texture. Nothing in the game calls this function. */
u64 *packet_writeTexturedQuad(u64 *packet, u64 corner0, u64 corner1, u64 corner2, u64 corner3,
                              u64 firstPlace, u64 place1, u64 place2, u64 place3, u64 color)
{
    /* matching device: holds the first texture place in s2 across the call. */
    register u64 place0 asm("s2") = firstPlace;
    asm("" : "+r"(place0));
    u64 *out = dmaPacket_addTag(packet, 6, 0x10, 0, 0, 0x50000006);
    out[0] = 0xA400000000008001ULL;         /* ten registers follow */
    out[1] = packet_texturedQuadRegisters;  /* their numbers: PRIM, RGBAQ, and four times UV and XYZ2 */
    out[2] = 0x154;                         /* a strip of two triangles with a texture, mixed */
    out[3] = color;
    out[4] = place0;
    out[5] = corner0;
    out[6] = place1;
    out[7] = corner1;
    out[8] = place2;
    out[9] = corner2;
    out[10] = place3;
    out[11] = corner3;
    return out + 12;
}
