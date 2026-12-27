/*
 * Part of puppet.cpp: a textured surface with four free corners, for the full-screen effects.
 * matching device: -fno-schedule-insns keeps the twelve values in the order in which they are written.
 */
#include "game/types.h"
#include "game/models/puppet_screen.h"

/* The registers that the ten values belong to, 4 bits for each: the kind of surface, the color, then the position in the texture and
 * the corner four times. */
extern "C" const u64 fullScreenPass_registers;

extern "C" u64 *fullScreenPass_addQuad(u64 *packet, u64 topLeft, u64 topRight, u64 bottomLeft, u64 bottomRight,
                                       u64 uvTopLeftIn, u64 uvTopRight, u64 uvBottomLeft, u64 uvBottomRight, u64 color)
{
    /* matching device: this argument stays in s2 during the call. */
    register u64 uvTopLeft asm("s2") = uvTopLeftIn;
    asm("" : "+r"(uvTopLeft));
    u64 *values = dmaPacket_addTag(packet, 6, 0x10, 0, 0, 0x50000006);
    values[0] = 0xA400000000008001ULL;      /* ten registers, one value for each */
    values[1] = fullScreenPass_registers;
    values[2] = 0x154;                      /* a strip of triangles with a texture, mixed with what is there */
    values[3] = color;
    values[4] = uvTopLeft;
    values[5] = topLeft;
    values[6] = uvTopRight;
    values[7] = topRight;
    values[8] = uvBottomLeft;
    values[9] = bottomLeft;
    values[10] = uvBottomRight;
    values[11] = bottomRight;
    return values + 12;
}
