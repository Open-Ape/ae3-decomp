#include "m2c_ee_packed.h"

/* matching device: the float view keeps the packet writes ahead of the size loads. */
union Qword {
    s128 q;
    f32 f[4];
};

/* Layout inferred from the packet calls and from the script in attentionMark_runScript. */
struct Sprite {
    s128 position;
    f32 u0, v0, u1, v1;
    f32 width, height;
    u8 pad28[8];
    s16 color[4];
};

struct Particle {
    u8 pad0[0x70];
    Sprite sprite;
};

struct Key {
    s32 word0;
    void *data;
    s32 count;
    s32 padC[5];
};

struct Graphics {
    u8 pad[0x2C];
    void *table;
};

struct Color {
    s128 q;
    Color(f32 r, f32 g, f32 b, f32 a)
    {
        s128 rg = m2c_ee_ppacw_bits(g, r);
        s128 ba = m2c_ee_ppacw_bits(a, b);
        q = m2c_ee_ppacw(ba, rg);
    }
};

extern "C" {
extern Graphics *renderContexts;
extern s32 D_007406F8;
Qword *dmaPacket_addScaledBillboardAxes(Qword *, void *, f32, f32);
Qword *dmaPacket_addBillboardTexRect(Qword *, const void *);
Qword *dmaPacket_addBillboard(Qword *, const s128 *, const s128 *);
void GsState_construct(Key *);
void *RenderContext_getState(void *, Key *);
void RenderContext_useState(void *, void *);
Qword *RenderContext_beginPacket(void *, f32);
s32 GsStateEntry_useTexture(void *, s32);
Qword *dmaPacket_addTextureSettings(Qword *, s32);
Qword *LaserSight_drawLine(Qword *, void *);
Qword *LaserSight_drawGlow(Qword *, void *);
void RenderContext_endPacket(void *, Qword *);
}

/* matching device: each packet quadword joins two 64-bit values in a fresh register. */
static inline s128 join(u64 lo, u64 hi)
{
    s128 q;
    asm volatile("pcpyld %0,%1,%2" : "=r"(q) : "r"(hi), "r"(lo));
    return q;
}

/* Sets one GS register: a DMA tag with FLUSH and DIRECT, a GIF tag for A+D, then the register. */
static inline Qword *setRegister(Qword *packet, u64 reg, u64 value)
{
    packet[0].q = join(0x10000002, 0x5000000211000000ULL);
    packet[1].q = join(0x1000000000008001ULL, 0xE);
    packet[2].q = join(value, reg);
    return packet + 3;
}

/* Draws the sprite twice, with the ALPHA_1 values 0x8000000044 and 0x8000000048. */
extern "C" Qword *attentionMark_draw(Qword *packet, void *view, Particle *particle)
{
    /* matching device: take this address before the packet writes. */
    const s128 *position = &particle->sprite.position;
    /* The scale is one step below 1.0f / 255.0f. */
    Color color(particle->sprite.color[0] * 0.0039215684f, particle->sprite.color[1] * 0.0039215684f,
                particle->sprite.color[2] * 0.0039215684f, particle->sprite.color[3] * 0.0039215684f);
    packet = setRegister(packet, 0x47, 0x53001); /* TEST_1 */
    packet = setRegister(packet, 0x42, 0x8000000044ULL);
    packet = dmaPacket_addScaledBillboardAxes(packet, view, particle->sprite.width, particle->sprite.height);
    packet = dmaPacket_addBillboardTexRect(packet, &particle->sprite.u0);
    packet = dmaPacket_addBillboard(packet, position, &color.q);
    packet = setRegister(packet, 0x42, 0x8000000048ULL);
    return dmaPacket_addBillboard(packet, position, &color.q);
}

/* Draws an object with the primitive settings taken from PRMODE, then switches back to PRIM. */
extern "C" void LaserSight_draw(void *self)
{
    Key key;
    void *table = renderContexts->table;
    GsState_construct(&key);
    key.count = 5;
    key.data = &D_007406F8;
    void *entry = RenderContext_getState(table, &key);
    RenderContext_useState(table, entry);
    Qword *packet = RenderContext_beginPacket(table, 0.0f);
    packet = dmaPacket_addTextureSettings(packet, GsStateEntry_useTexture(entry, 3));
    packet = setRegister(packet, 0x1A, 0); /* PRMODECONT */
    packet = setRegister(packet, 0x1B, 0x58); /* PRMODE */
    packet = LaserSight_drawLine(packet, self);
    packet = LaserSight_drawGlow(packet, self);
    packet = setRegister(packet, 0x1A, 1);
    RenderContext_endPacket(table, packet);
}
