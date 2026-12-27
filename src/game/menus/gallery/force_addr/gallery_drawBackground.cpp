/* A part of the gallery (../../gallery.cpp). matching device: this function needs -fforce-addr, so that all writes of the packet
 * use the pointer that the first one leaves. */
#include "game/menus/gallery_internal.h"

/* How a texture is put into a list of things to draw. */
struct TextureKey {
    f32 order;
    s32 *textures;
    u32 count;
    u32 unknown_0C[3];
};

extern "C" {
extern s32 pictureHeight;              /* the height of the screen in pixels */

void GsState_construct(TextureKey *);   /* constructor */
void *RenderContext_getState(void *lists, TextureKey *);     /* finds or makes the entry for these textures */
s32 RenderContext_useState(void *lists, void *entry);
/* The functions for packets take the end of the packet and return the new end. */
s128 *RenderContext_beginPacket(void *lists, f32);              /* begins a packet */
void RenderContext_endPacket(void *lists, s128 *end);         /* ends it */
s128 *dmaPacket_addTextureSettings(s128 *packet, s32 address);     /* sets the texture */
s128 *dmaPacket_addUvSprite(s128 *packet, u64 topLeft, u64 bottomRight, u64 topLeftTexel, u64 bottomRightTexel, u64 color); /* a sprite */
s32 GsStateEntry_useTexture(void *entry, s32);
/* values for registers of the Graphics Synthesizer */
u64 gs_packRgbaq(s32 red, s32 green, s32 blue, s32 alpha, f32 q);
u64 gs_packUv(s32 u, s32 v);
u64 gs_packXyz(s32 x, s32 y, s32 z);
s32 TexDb_find(TextureTable *, const simd::Octaword *name);              /* the number of a texture, -1 if there is none */
void TexDb_getSize(TextureTable *, s32 texture, s32 *width, s32 *height);
}

enum { CLAMP_1 = 0x08, ALPHA_1 = 0x42, TEST_1 = 0x47 };

static inline s128 join(u64 low, u64 high)
{
    s128 both;
    /* matching device: volatile, so that each pair gets a register of its own. */
    asm volatile("pcpyld %0,%1,%2" : "=r"(both) : "r"(high), "r"(low));
    return both;
}

/* Sets one register: a DMA tag, a GIF tag for "address and data", the value. */
static inline s128 *setRegister(s128 *packet, u64 address, u64 value)
{
    packet[0] = join(0x10000002, 0x5000000211000000ULL);
    packet[1] = join(0x1000000000008001ULL, 0xE);
    packet[2] = join(value, address);
    return packet + 3;
}

/* Fills the screen with a texture, which is repeated. x and y move it: 1.0 is 256 texels. (The registers count in 1/16 texel.)
 * SongPanel and CarPanel let it glide. */
void gallery_drawBackground(const simd::Octaword *texture, f32 x, f32 y)
{
    /* matching device: the key takes two quadwords on the stack. */
    TextureKey key __attribute__((aligned(16)));
    s32 number = TexDb_find(getTexDb(), texture);
    if (number < 0)
        return;

    void *lists = renderContexts[9];
    GsState_construct(&key);
    key.textures = &number;
    key.count = 1;
    void *entry = RenderContext_getState(lists, &key);
    RenderContext_useState(lists, entry);

    s128 *packet = RenderContext_beginPacket(lists, 0.0f);
    packet = setRegister(packet, ALPHA_1, 0x8000000064ULL);
    packet = setRegister(packet, CLAMP_1, 0xFF000FFF);
    packet = setRegister(packet, TEST_1, 0x30002);
    packet = dmaPacket_addTextureSettings(packet, GsStateEntry_useTexture(entry, 0));

    s32 width, height;
    TexDb_getSize(getTexDb(), number, &width, &height);
    width *= 16;
    height *= 16;
    s32 u = (s32)(x * 4096.0f);
    s32 v = (s32)(y * 4096.0f);
    u64 bottomRight = gs_packXyz(0x9000, (0x800 + pictureHeight / 2) << 4, 0);
    u64 topLeft = gs_packXyz(0x7000, (0x800 - pictureHeight / 2) << 4, 0);
    u64 topLeftTexel = gs_packUv(u + 8, v + 8);
    u64 bottomRightTexel = gs_packUv(width + u + 8, height + v + 8);
    u64 color = gs_packRgbaq(128, 128, 128, 128, 1.0f);
    packet = dmaPacket_addUvSprite(packet, topLeft, bottomRight, topLeftTexel, bottomRightTexel, color);
    RenderContext_endPacket(lists, packet);
}
