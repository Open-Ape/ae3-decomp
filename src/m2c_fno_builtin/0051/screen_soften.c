#include "common.h"

// Runs a full-screen image through a half-size copy and back, twice, to soften it. Names are guesses.

enum {
    GS_PRIM = 0x00,
    GS_RGBAQ = 0x01,
    GS_UV = 0x03,
    GS_XYZ2 = 0x05,
    GS_TEX0_1 = 0x06,
    GS_CLAMP_1 = 0x08,
    GS_TEX1_1 = 0x14,
    GS_XYOFFSET_1 = 0x18,
    GS_SCISSOR_1 = 0x40,
    GS_ALPHA_1 = 0x42,
    GS_TEST_1 = 0x47,
    GS_FRAME_1 = 0x4C,
    GS_ZBUF_1 = 0x4E
};

typedef struct { u64 value, reg; } RegisterWrite;
typedef struct {
    RegisterWrite setup[10];
    u8 r, g, b, a;
    u32 q;
    u64 colorReg;
    RegisterWrite points[5];
} SpritePacket;

typedef struct { u8 unk0[0x34]; void *chain; } Display;

extern s32 D_00649DC4;  // screen height in lines
extern Display *D_00649434;

void *memcpy(void *, const void *, u32);
u64 func_00283F44(void);
u64 *func_00283F54(void *out);
u64 *func_00283FC8(void *out);
u64 *func_003AFDD8(void *out, s32 quadwords, s32 id, s64 address);
u64 *func_003B7820(void *chain);
void func_003B7840(void *chain, void *end);

void func_00519118(SpritePacket *p, u32 x, u32 y, u32 w, s32 h, u64 frame, u32 texture);
void func_005192EC(SpritePacket *p, u32 x, u32 y, u32 w, s32 h, u64 frame, u32 texture, u32 alpha);

/* Opens a chain packet for one register list and leaves the write position after its tag. */
#define BEGIN_PACKET(out)                          \
    do {                                           \
        out = func_003AFDD8(out, 0x11, 0x10, 0);   \
        out[0] = (1ULL << 60) | 0x8010;            \
        out[1] = 0xE;                              \
        out += 2;                                  \
    } while (0)

void func_00518F68(void)
{
    SpritePacket packet;
    void *chain = D_00649434->chain;
    u64 *out;
    s32 height, half;
    s32 i;

    for (i = 0; i < 2; i++) {
        out = func_003B7820(chain);
        height = D_00649DC4;
        func_00519118(&packet, 0x10, 0x10, 0x200, height, func_00283F44(), 0);
        BEGIN_PACKET(out);
        memcpy(out, &packet, sizeof(packet));
        out += sizeof(packet) / sizeof(*out);
        func_003B7840(chain, out);

        out = func_003B7820(chain);
#ifdef VERSION_SCPS_15096
        half = 448 / 2;
#else
        half = D_00649DC4;
        half /= 2;
#endif
        func_005192EC(&packet, 0, 0, 0x100, half, 0, func_00283F44(), 0x78);
        BEGIN_PACKET(out);
        memcpy(out, &packet, sizeof(packet));
        out += sizeof(packet) / sizeof(*out);
        func_003B7840(chain, out);
    }
    func_003B7840(chain, func_00283F54(func_003B7820(chain)));
    func_003B7840(chain, func_00283FC8(func_003B7820(chain)));
}

// Copies the screen into the half-size image.
void func_00519118(SpritePacket *p, u32 x, u32 y, u32 w, s32 h, u64 frame, u32 texture)
{
#ifdef VERSION_SCPS_15096
    const u64 height = 448 / 2;
    /* matching device: the three register numbers that are stored twice stay in registers of their own. */
    register u64 clampReg asm("t3") = GS_CLAMP_1;
    register u64 uvReg asm("t5") = GS_UV;
    register u64 xyzReg asm("t4") = GS_XYZ2;
#else
    u64 height = D_00649DC4 / 2;
    const u64 clampReg = GS_CLAMP_1, uvReg = GS_UV, xyzReg = GS_XYZ2;
#endif
    p->setup[0].reg = GS_FRAME_1;
    p->setup[0].value = frame | 0x40000;
    p->setup[1].reg = GS_ZBUF_1;
    p->setup[1].value = 0x13ULL << 28;
    p->setup[2].reg = GS_SCISSOR_1;
    p->setup[2].value = ((height - 1) << 48) | 0xFF0000;
    p->setup[3].reg = GS_XYOFFSET_1;
    p->setup[3].value = ((0x800 - (height >> 1)) << 36) | 0x7800;
    p->setup[4].reg = GS_TEST_1;
    p->setup[4].value = 0x30000;
    p->setup[5].reg = GS_TEX0_1;
    p->setup[5].value = (texture << 5) | ((u64)(w >> 6) << 14) | (0x99ULL << 26);
    p->setup[6].reg = GS_TEX1_1;
    p->setup[6].value = 0x60;
    p->setup[7].reg = clampReg;
    p->setup[7].value = ((u64)h << 34) | 9;
    p->setup[8].reg = GS_PRIM;
    p->setup[8].value = 0x116;
    p->setup[9].reg = GS_ALPHA_1;
    p->setup[9].value = (1ULL << 39) | 0x44;
    p->r = 0x80; p->g = 0x80; p->b = 0x80;
    p->a = 0;
    p->q = 0;
    p->colorReg = GS_RGBAQ;
    p->points[0].reg = uvReg;
    p->points[0].value = x | ((u64)y << 16);
    p->points[1].reg = xyzReg;
    p->points[1].value = (((0x1000 - height) >> 1) << 20) | 0x7800;
    p->points[2].reg = uvReg;
    p->points[2].value = (x + w * 16) | ((u64)(y + h * 16) << 16);
    p->points[3].reg = xyzReg;
    p->points[3].value = (((height + 0x1000) >> 1) << 20) | 0x8800;
    p->points[4].reg = clampReg;
    p->points[4].value = 0;
}

// Blends the half-size image back over the screen. x and y are not used.
void func_005192EC(SpritePacket *p, u32 x, u32 y, u32 w, s32 h, u64 frame, u32 texture, u32 alpha)
{
#ifdef VERSION_SCPS_15096
    const u64 height = 448;
#else
    u64 height = D_00649DC4;
#endif
    p->setup[0].reg = GS_FRAME_1;
    p->setup[0].value = frame | 0x80000;
    p->setup[1].reg = GS_ZBUF_1;
    p->setup[1].value = 0x13ULL << 28;
    p->setup[2].reg = GS_SCISSOR_1;
    p->setup[2].value = ((height - 1) << 48) | 0x1FF0000;
    p->setup[3].reg = GS_XYOFFSET_1;
    p->setup[3].value = ((0x800 - (height >> 1)) << 36) | 0x7000;
    p->setup[4].reg = GS_TEST_1;
    p->setup[4].value = 0x30000;
    p->setup[5].reg = GS_TEX0_1;
    p->setup[5].value = (texture << 5) | ((u64)(w >> 6) << 14) | (0x99ULL << 26);
    p->setup[6].reg = GS_TEX1_1;
    p->setup[6].value = 0x60;
    p->setup[7].reg = GS_CLAMP_1;
#ifdef VERSION_SCPS_15096
    /* matching device: the shifted height stays in the register of the argument. */
    register u64 clamp asm("t0") = (u64)h << 34;
    p->setup[7].value = clamp | 9;
#else
    p->setup[7].value = ((u64)h << 34) | 9;
#endif
    p->setup[8].reg = GS_PRIM;
    p->setup[8].value = 0x156;
    p->setup[9].reg = GS_ALPHA_1;
    p->setup[9].value = (1ULL << 39) | 0x44;
    p->r = 100; p->g = 100; p->b = 100;
    p->a = alpha;
    p->q = 0;
    p->colorReg = GS_RGBAQ;
    p->points[0].reg = GS_UV;
    p->points[0].value = 0x40004;
    p->points[1].reg = GS_XYZ2;
    p->points[1].value = (((0x1000 - height) >> 1) << 20) | 0x7000;
    p->points[2].reg = GS_UV;
    p->points[2].value = (w * 16 + 4) | ((u64)((u32)h * 16 + 4) << 16);
    p->points[3].reg = GS_XYZ2;
    p->points[3].value = (((0x1000 + height) >> 1) << 20) | 0x9000;
    p->points[4].reg = GS_CLAMP_1;
    p->points[4].value = 0;
}
