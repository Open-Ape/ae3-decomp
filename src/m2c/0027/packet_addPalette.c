#include "common.h"

s32 i3dManager_getTexturePage(void);
u64 *drawPacket_addImage(u64 *packet, u32 format, u32 width, u32 height, u32 address, u8 *data);
s64 screen_getDisplayPage(void);
u64 *dmaPacket_addTag(u64 *packet, s32, s32, s64, u32, s64);

extern const u64 D_006ED7A8;

/* Uploads a 16x16 palette and selects it for the 8-bit texture at screen_getDisplayPage(). Returns the end of the packet. */
u64 *packet_addPalette(u64 *packet, u8 *palette)
{
    /* matching device: the palette address stays in one saved register for both of its shifts. */
    register s32 address asm("s1");
    s64 paletteField;

    address = i3dManager_getTexturePage();
    address <<= 5;
    paletteField = (s64)address << 37;
    packet = drawPacket_addImage(packet, 0, 16, 16, address, palette);
    packet = dmaPacket_addTag(packet, 3, 16, 0, 0x13000000, 0x50000003);
    packet[0] = 0x1000000000008002;
    packet[1] = 0xE;
    packet[2] = 0;
    packet[3] = 0x3F;
    packet[4] = ((u64)screen_getDisplayPage() << 5) | paletteField | D_006ED7A8;
    packet[5] = 6;
    packet += 6;
    return packet;
}
