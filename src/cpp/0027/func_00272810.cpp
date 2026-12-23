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
void func_003AFC08(Key *);
/* matching device: an s32 id here; the definition returns a pointer. */
s32 func_003B7A00(Context *, const Key *);
/* matching device: an s32 id here; the definition takes a pointer. */
s32 func_003B76D0(Context *, s32);
/* matching device: returns the packet pointer here; the definition returns a u32. */
u64 *func_003B7740(Context *, f32);
/* matching device: the packet end is passed as a pointer here; the definition takes the address as an s32. */
void func_003B7798(Context *, u64 *);
u64 *func_003AFDD8(u64 *, u16, u8, s64);
/* matching device: the value is 64-bit here; the definition takes an s32. */
u64 *func_003AFE58(u64 *, u64, u64);
u64 *func_003B0A48(u64 *, u64, u64, u64);
u64 *func_003B0AA8(u64 *, u64, u64, u64, u64, u64);
u64 *func_002724CC(u64 *, u64, u64, u64, u64, u64, u64, u64, u64, u64);
/* matching device: unsigned here; the definitions return s64. */
u64 func_00283F24();
u64 func_00283F44();
void *memcpy(void *, const void *, u32);
extern s32 D_00649DC4; /* screen height in lines */
extern Context **D_00649434;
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
    func_003AFC08(&key);
    key.count = 0;
    key.sort = sort;
    func_003B76D0(ctx, func_003B7A00(ctx, &key));
    return func_003B7740(ctx, 0);
}

/* The size is a variable here, so the copy stays a call. */
static inline u64 *send(u64 *p, const Reg *regs, s32 count)
{
    p = func_003AFDD8(p, count + 1, 0x10, 0);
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

extern "C" void func_00272810(u32 shift, s32 enabled)
{
    u64 height = D_00649DC4;
    u64 half = height >> 1;
    u64 buffer = func_00283F44();
    u64 screen = func_00283F24();
    u64 small = buffer + 0x20;
    Context *ctx = D_00649434[11];

    u64 *p = begin(ctx, 19999.0f);
    p = func_003AFE58(p, GS_TEST_1, 0x31001);
    p = func_003AFE58(p, GS_ALPHA_1, 0x68);
    u64 first = ((0x800 - half) << 20) | 0x7000;
    u64 last = ((0x800 + half) << 20) | 0x9000;
    p = func_003B0A48(p, first, last, 0);
    p = func_003AFE58(p, GS_TEST_1, 0x71001);
    p = func_003AFE58(p, GS_ALPHA_1, 0x68);
    if (enabled > 0)
        p = func_003B0A48(p, first | (0x2000ULL << 32), last | (0x2000ULL << 32), 0x80000000);
    func_003B7798(ctx, p);

    Reg frame[3] __attribute__((aligned(16)));
    Reg source[3] __attribute__((aligned(16)));
    p = begin(ctx, 20001.0f);
    p = target(p, frame, buffer | 0x40000, scissor(255, 255), offset(0x7800, 0x7800));
    p = texture(p, source, screen, 512, height);
    p = func_003AFE58(p, GS_TEST_1, 0x31001);
    p = func_003AFE58(p, GS_ALPHA_1, 0x28);
    p = func_003B0AA8(p, (0x7800 << 16) | 0x7800, (0x8800 << 16) | 0x8800, 0x10, ((height * 16 + 16) << 16) | 0x2010, 0x80808080);

    p = target(p, frame, small | 0x20000, scissor(127, 127), offset(0x7C00, 0x7C00));
    p = texture(p, source, buffer, 256, 256);
    for (s32 i = 0; i < 128; i += 8) {
        s32 next = i + 8;
        u64 top = ((u64)i + 0x7C0) << 20;
        u64 bottom = ((u64)next + 0x7C0) << 20;
        u64 v = i * 32;
        const u64(*uv)[2] = (const u64(*)[2])(i / 8 * 16 + shift);
        p = func_002724CC(p, top | 0x7C00, top | 0x8400, bottom | 0x7C00, bottom | 0x8400,
                          uv[0][0] + ((v + 16) << 16 | 0x10), uv[0][1] + ((v + 16) << 16 | 0x1010),
                          uv[1][0] + ((v + 272) << 16 | 0x10), uv[1][1] + ((v + 272) << 16 | 0x1010), 0x80808080);
    }

    p = target(p, frame, screen | 0x80000, scissor(511, height - 1), offset(0x7000, (0x800 - (height >> 1)) << 4));
    p = texture(p, source, small, 128, 128);
    p = func_003AFE58(p, GS_ALPHA_1, 0x44);
    p = func_003B0AA8(p, coord(0x7000, 0x800 - (height >> 1), 0), coord(0x9000, 0x800 + (height >> 1), 0), 0x80008, 0x8080808,
                      0x80808080);
    func_003B7798(ctx, p);
}
