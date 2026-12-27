#include "common.h"

/* Shrinks the screen through two small buffers, shifting the texture coordinates of the second pass by a table, and
   draws the result over the screen. Names are guesses. */

enum {
    GS_XYZ2 = 0x05,
    GS_TEX0_1 = 0x06,
    GS_CLAMP_1 = 0x08,
    GS_TEX1_1 = 0x14,
    GS_XYOFFSET_1 = 0x18,
    GS_SCISSOR_1 = 0x40,
    GS_ALPHA_1 = 0x42,
    GS_TEST_1 = 0x47,
    GS_FRAME_1 = 0x4C
};

struct Key;
struct Context;
extern "C" {
void GsState_construct(Key *);
/* matching device: an s32 id here; the definition returns a pointer. */
s32 RenderContext_getState(Context *, const Key *);
/* matching device: an s32 id here; the definition takes a pointer. */
s32 RenderContext_useState(Context *, s32);
/* matching device: returns the packet pointer here; the definition returns a u32. */
u64 *RenderContext_beginPacket(Context *, f32);
/* matching device: the packet end is passed as a pointer here; the definition takes the address as an s32. */
void RenderContext_endPacket(Context *, u64 *);
u64 *dmaPacket_addDirect(u64 *, u16, u8, s64);
/* matching device: the value is 64-bit here; the definition takes an s32. */
u64 *dmaPacket_addGsRegister(u64 *, u64, u64);
u64 *dmaPacket_addSprite(u64 *, u64, u64, u64);
u64 *dmaPacket_addUvSprite(u64 *, u64, u64, u64, u64, u64);
u64 *fullScreenPass_addQuad(u64 *, u64, u64, u64, u64, u64, u64, u64, u64, u64);
/* matching device: unsigned here; the definitions return s64. */
u64 screen_getDrawPage();
u64 screen_getDepthPage();
void *memcpy(void *, const void *, u32);
extern s32 pictureHeight; /* screen height in lines */
extern Context **renderContexts;
}

struct Key {
    f32 sort;
    s32 *data;
    u32 count;
    u32 params[3];
};

/* One GS register write: the value, then the register number. */
struct Reg {
    u64 value, address;
    void set(u64 a, u64 v) { address = a; value = v; }
};

static inline u64 *begin(Context *ctx, f32 sort)
{
    Key key;
    GsState_construct(&key);
    key.count = 0;
    key.sort = sort;
    RenderContext_useState(ctx, RenderContext_getState(ctx, &key));
    return RenderContext_beginPacket(ctx, 0);
}

/* The size is a variable here, so the copy stays a call. */
static inline u64 *send(u64 *p, const Reg *regs, s32 count)
{
    p = dmaPacket_addDirect(p, count + 1, 0x10, 0);
    p[0] = (1ULL << 60) | 0x8000 | count;
    p[1] = 0xE;
    p += 2;
    memcpy(p, regs, count * sizeof(Reg));
    p += count * 2;
    return p;
}

static inline u64 exponent(u64 size)
{
    u64 bits = 1;
    while ((1ULL << (s32)bits) < size)
        ++bits;
    return bits;
}

static inline u64 scissor(u64 right, u64 bottom) { return (right << 16) | (bottom << 48); }
static inline u64 offset(u64 x, u64 y) { return (y << 32) | x; }
static inline u64 coord(u64 x, u64 y, u64 z) { return (y << 20) | x | (z << 32); }

static inline u64 *target(u64 *p, Reg *r, u64 frame, u64 area, u64 origin)
{
    r[0].set(GS_FRAME_1, frame);
    r[1].set(GS_SCISSOR_1, area);
    r[2].set(GS_XYOFFSET_1, origin);
    return send(p, r, 3);
}

static inline u64 *texture(u64 *p, Reg *r, u64 base, u64 width, u64 height)
{
    r[0].address = GS_TEX0_1;
    u64 tex = (base << 5) | (1ULL << 34);
    u64 sized = tex | (exponent(width) << 26);
    r[0].value = sized | ((width / 64) << 14 | (exponent(height) << 30));
    r[1].set(GS_TEX1_1, 0x60);
    r[2].set(GS_CLAMP_1, (height << 34) | (width << 14) | 0xA);
    return send(p, r, 3);
}

extern "C" void drawShimmer(u32 shift, s32 enabled)
{
    u64 height = pictureHeight;
    u64 half = height >> 1;
    u64 buffer = screen_getDepthPage();
    u64 screen = screen_getDrawPage();
    u64 small = buffer + 0x20;
    Context *ctx = renderContexts[11];

    u64 *p = begin(ctx, 19999.0f);
    p = dmaPacket_addGsRegister(p, GS_TEST_1, 0x31001);
    p = dmaPacket_addGsRegister(p, GS_ALPHA_1, 0x68);
    u64 first = ((0x800 - half) << 20) | 0x7000;
    u64 last = ((0x800 + half) << 20) | 0x9000;
    p = dmaPacket_addSprite(p, first, last, 0);
    p = dmaPacket_addGsRegister(p, GS_TEST_1, 0x71001);
    p = dmaPacket_addGsRegister(p, GS_ALPHA_1, 0x68);
    if (enabled > 0)
        p = dmaPacket_addSprite(p, first | (0x2000ULL << 32), last | (0x2000ULL << 32), 0x80000000);
    RenderContext_endPacket(ctx, p);

    Reg frame[3] __attribute__((aligned(16)));
    Reg source[3] __attribute__((aligned(16)));
    p = begin(ctx, 20001.0f);
    p = target(p, frame, buffer | 0x40000, scissor(255, 255), offset(0x7800, 0x7800));
    p = texture(p, source, screen, 512, height);
    p = dmaPacket_addGsRegister(p, GS_TEST_1, 0x31001);
    p = dmaPacket_addGsRegister(p, GS_ALPHA_1, 0x28);
    p = dmaPacket_addUvSprite(p, (0x7800 << 16) | 0x7800, (0x8800 << 16) | 0x8800, 0x10, ((height * 16 + 16) << 16) | 0x2010, 0x80808080);

    p = target(p, frame, small | 0x20000, scissor(127, 127), offset(0x7C00, 0x7C00));
    p = texture(p, source, buffer, 256, 256);
    for (s32 i = 0; i < 128; i += 8) {
        s32 next = i + 8;
        u64 top = ((u64)i + 0x7C0) << 20;
        u64 bottom = ((u64)next + 0x7C0) << 20;
        u64 v = i * 32;
        const u64(*uv)[2] = (const u64(*)[2])(i / 8 * 16 + shift);
        p = fullScreenPass_addQuad(p, top | 0x7C00, top | 0x8400, bottom | 0x7C00, bottom | 0x8400,
                          uv[0][0] + ((v + 16) << 16 | 0x10), uv[0][1] + ((v + 16) << 16 | 0x1010),
                          uv[1][0] + ((v + 272) << 16 | 0x10), uv[1][1] + ((v + 272) << 16 | 0x1010), 0x80808080);
    }

    p = target(p, frame, screen | 0x80000, scissor(511, height - 1), offset(0x7000, (0x800 - (height >> 1)) << 4));
    p = texture(p, source, small, 128, 128);
    p = dmaPacket_addGsRegister(p, GS_ALPHA_1, 0x44);
    p = dmaPacket_addUvSprite(p, coord(0x7000, 0x800 - (height >> 1), 0), coord(0x9000, 0x800 + (height >> 1), 0), 0x80008, 0x8080808,
                      0x80808080);
    RenderContext_endPacket(ctx, p);
}
