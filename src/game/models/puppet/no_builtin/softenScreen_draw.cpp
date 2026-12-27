/*
 * Part of puppet.cpp: makes the picture less sharp. It is drawn into one with half the size and back over itself.
 * matching device: -fno-builtin, with which memcpy is a call.
 */
#include "game/types.h"
#include "game/models/puppet_screen.h"

/* The commands for one rectangle with a texture. */
struct SoftenPacket {
    struct Register { u64 value, reg; };

    Register setup[10];
    u8 r, g, b, a;
    u32 q;
    u64 colorReg;
    Register points[5];
};

extern "C" {
u64 *screen_addDrawEnvironment(u64 *packet);
u64 *screen_addDepthClear(u64 *packet);

/* x, y, w, h: the part of the texture that is drawn. frame, texture: the first pages of the target and of the texture. */
void SoftenPacket_setShrink(SoftenPacket *p, u32 x, u32 y, u32 w, s32 h, u64 frame, u32 texture);
void SoftenPacket_setEnlarge(SoftenPacket *p, u32 x, u32 y, u32 w, s32 h, u64 frame, u32 texture, u32 alpha);
}

/* The head of a block with 16 registers. */
#define BEGIN_PACKET(out)                          \
    do {                                           \
        out = dmaPacket_addDirect(out, 0x11, 0x10, 0);   \
        out[0] = (1ULL << 60) | 0x8010;            \
        out[1] = 0xE;                              \
        out += 2;                                  \
    } while (0)

/* Two times: the picture into the small one, and the small one back over it with a share of 0x78 of 128. */
extern "C" void softenScreen_draw(s32 unused)
{
    SoftenPacket packet;
    RenderContext *context = renderContexts[13];
    u64 *out;
    s32 height, half;
    s32 i;

    for (i = 0; i < 2; i++) {
        out = RenderContext_beginFirstPacket(context);
        height = pictureHeight;
        SoftenPacket_setShrink(&packet, 0x10, 0x10, 0x200, height, screen_getDepthPage(), 0);
        BEGIN_PACKET(out);
        memcpy(out, &packet, sizeof(packet));
        out += sizeof(packet) / sizeof(u64);
        RenderContext_endFirstPacket(context, out);

        out = RenderContext_beginFirstPacket(context);
#ifdef VERSION_SCPS_15096
        half = 448 / 2;
#else
        half = pictureHeight;
        half /= 2;
#endif
        SoftenPacket_setEnlarge(&packet, 0, 0, 0x100, half, 0, screen_getDepthPage(), 0x78);
        BEGIN_PACKET(out);
        memcpy(out, &packet, sizeof(packet));
        out += sizeof(packet) / sizeof(u64);
        RenderContext_endFirstPacket(context, out);
    }
    RenderContext_endFirstPacket(context, screen_addDrawEnvironment(RenderContext_beginFirstPacket(context)));
    RenderContext_endFirstPacket(context, screen_addDepthClear(RenderContext_beginFirstPacket(context)));
}

/* Draws the picture (texture 0) into one with half the size (frame). */
extern "C" void SoftenPacket_setShrink(SoftenPacket *p, u32 x, u32 y, u32 w, s32 h, u64 frame, u32 texture)
{
#ifdef VERSION_SCPS_15096
    const u64 height = 448 / 2;
    /* matching device: the three register numbers that are stored twice stay in registers of their own. */
    register u64 clampReg asm("t3") = GS_CLAMP_1;
    register u64 uvReg asm("t5") = GS_UV;
    register u64 xyzReg asm("t4") = GS_XYZ2;
#else
    u64 height = pictureHeight / 2;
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

/* Draws the small picture over the large one. x and y are not used. */
extern "C" void SoftenPacket_setEnlarge(SoftenPacket *p, u32 x, u32 y, u32 w, s32 h, u64 frame, u32 texture, u32 alpha)
{
#ifdef VERSION_SCPS_15096
    const u64 height = 448;
#else
    u64 height = pictureHeight;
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
