/* Draws a full-screen sprite of the frame texture, scaled around the screen center. Names are inferred. */
#include "common.h"

/* Key fields inferred from the hash and equality checks in RenderContext_getState. */
typedef struct {
    f32 sort;
    s32 *data;
    u32 count;
    u32 params[3];
} Key;

void GsState_construct(Key *);
void *RenderContext_getState(void *, Key *);
s32 RenderContext_useState(void *, void *);
u32 RenderContext_beginPacket(void *, f32);
/* matching device: the end of the packet is passed too; the definition does not name that argument. */
void RenderContext_endPacket(void *, u64 *);
s32 screen_isPictureDropped(void);
s64 screen_getDisplayPage(void);
u64 *dmaPacket_addTag(u64 *, s32, s32, s64, u32, s64);
extern s32 pictureHeight;

void drawZoomedPicture(void *ctx, s32 alpha, u32 color, f32 scale)
{
    Key key;
    u64 *p;
    u64 height, rows, du, dv;

    if (screen_isPictureDropped())
        return;
    GsState_construct(&key);
    key.sort = 100000.0f;
    RenderContext_useState(ctx, RenderContext_getState(ctx, &key));
    p = (u64 *)RenderContext_beginPacket(ctx, 0.0f);
    height = pictureHeight / 2;
    /* matching device: use the height once before narrowing it, which keeps the 64-bit to 32-bit conversion. */
    asm("" : "=r"(rows) : "0"(height));
    du = (u32)(s32)(256.0f / scale);
    dv = (u32)(s32)((f32)(s32)height / scale);
    p = dmaPacket_addTag(p, 13, 0x10, 0, 0x13000000, 0x5000000D);

    p[0] = (1ULL << 60) | 0x800C;
    p[1] = 0xE;
    p[2] = 0;
    p[3] = 0x3F;
    p[4] = ((u64)screen_getDisplayPage() << 5) | (0x33201ULL << 17);
    p[5] = 6;
    p[6] = 0x60;
    p[7] = 0x14;
    p[8] = 5;
    p[9] = 8;
    p[10] = 0x31001;
    p[11] = 0x47;
    p[12] = ((u64)alpha << 32) | 0x64;
    p[13] = 0x42;
    p[14] = 0x156;
    p[15] = 0;
    p[16] = (u32)color;
    p[17] = 1;
    p[18] = ((256 - du) * 16 + 8) | (((rows - dv) * 16 + 8) << 16);
    p[19] = 3;
    p[20] = 0x7000 | ((0x800 - rows) << 20);
    p[21] = 0xD;
    p[22] = ((256 + du) * 16 + 8) | (((rows + dv) * 16 + 8) << 16);
    p[23] = 3;
    p[24] = 0x9000 | ((0x800 + rows) << 20);
    p[25] = 5;

    p += 26;
    RenderContext_endPacket(ctx, p);
}
