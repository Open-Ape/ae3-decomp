#include "common.h"

typedef struct {
    f32 f;
    u32 *data;
    u32 count;
    u32 rest[3];
} Key;

s32 i3dManager_getTexturePage(void);
s32 drawPacket_allocateData(s32);
u64 *packet_copyChannel(u64 *, s32, u64, u64);
u64 *packet_drawIndexed(u64 *, u64, u64, u64, u64, u32 *);
s64 screen_getDrawPage(void);
s64 screen_getDisplayPage(void);
void GsState_construct(char *);
s32 RenderContext_useState(void *, void *);
u32 RenderContext_beginPacket(void *, f32);
void RenderContext_endPacket(void *, s32);
void *RenderContext_getState(void *, Key *);

u64 *gsPacket_addSpriteSettings(u64 *);
u64 *gsPacket_addShrinkStep(u64 *, u64, u64, s32);
u64 *gsPacket_addEnlargeStep(u64 *, u64, u64, s32, s32, s32, u64);

void drawGlow(void *table)
{
    Key key;

    GsState_construct((char *)&key);
    s32 width = i3dManager_getTexturePage();
    key.f = 100000.0f;
    RenderContext_useState(table, RenderContext_getState(table, &key));
    u32 *pixels = (u32 *)drawPacket_allocateData(1024);

    {
        s32 threshold = 176;
        s32 i = 0;
        u32 *dst = pixels;
        u32 v = -16U * threshold;
        for (; i < 256; ++i, ++dst, v += 16) {
            if (i > threshold) {
                u32 c = v;
                if (c > 64)
                    c = 64;
                *dst = c | (c << 8) | (c << 16) | (c << 24);
            } else {
                *dst = 0;
            }
        }
    }

    u64 *p = (u64 *)RenderContext_beginPacket(table, 0.0f);
    u64 src = screen_getDrawPage();
    p = packet_copyChannel(p, 1, src, screen_getDisplayPage());
    p = packet_drawIndexed(p, screen_getDrawPage(), 0x31001, 100, 0x80808080ULL, pixels);
    p = gsPacket_addSpriteSettings(p);
    /* matching device: preserve the packet index in s2 across both calls. */
    register s32 i asm("s2");
    for (i = 0; i < 5; ++i) {
        p = gsPacket_addShrinkStep(p, (u32)width, 0x31001, i);
        p = gsPacket_addEnlargeStep(p, (u32)width, 0x33001, i, 8, 0, 72);
    }
    RenderContext_endPacket(table, (s32)p);
}
