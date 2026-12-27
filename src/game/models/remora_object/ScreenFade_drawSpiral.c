/*
 * ScreenFade::spiral: a black spiral around the middle of the picture, made of up to 100 triangles, that has turned twice at the
 * end. The last tenth of it is transparent. Nothing is drawn at 0 and at 1.
 *
 * The function is in a file of its own because it does not match in remora_object.cpp yet. The classes: include/game/models/remora_object.h.
 */
#include "common.h"

extern void *renderContexts;
extern s32 pictureHeight;

s32 GsState_construct(void *);
s32 RenderContext_getState(s32, void *);
s32 RenderContext_useState(s32, s32);
u32 RenderContext_beginPacket(s32, f32);
u64 *dmaPacket_addGsRegister(u64 *, u64, u64);
u64 gs_packXyz(s32, s32, s32);
u64 gs_packRgbaq(s32, s32, s32, s32, f32);
u64 *dmaPacket_addSprite(u64 *, u64, u64, u64);
u64 *dmaPacket_addTriangle(u64 *, u64, u64, u64, u64);
void RenderContext_endPacket(s32, s32);
f32 fastCos(f32);
f32 fastSin(f32);

void ScreenFade_drawSpiral(f32 *value) {
    u8 settings[32];
    s32 queue;
    u64 *out;
    s32 height;
    s32 top;
    u64 a;
    u64 b;
    u64 color;
    f32 at;
    f32 next;
    f32 radius;
    f32 nextRadius;
    f32 angle;
    f32 nextAngle;
    s64 x1;
    s64 y1;
    s64 x2;
    s64 y2;
    s32 alpha;
    f32 rest;
    u64 middle;
    u64 from;
    u64 to;

    if (*value == 0.0f) {
        return;
    }
    if (1.0f <= *value) {
        return;
    }
    queue = *(s32 *)((u8 *)renderContexts + 0x3C);
    GsState_construct(settings);
    RenderContext_useState(queue, RenderContext_getState(queue, settings));
    out = dmaPacket_addGsRegister(dmaPacket_addGsRegister((u64 *)RenderContext_beginPacket(queue, 0.0f), 0x47, 0x30002), 0x42, 0x64);
    height = pictureHeight;
    top = 0x800 - height / 2;
    a = gs_packXyz(0x7000, top << 4, 0);
    b = gs_packXyz(0x9000, (top + height) << 4, 0);
    color = gs_packRgbaq(0, 0, 0, 0, 0.0f);
    out = dmaPacket_addGsRegister(dmaPacket_addSprite(out, a, b, color), 0x47, 0x70002);
    at = 0.0f;
    if (at < *value) {
        do {
            next = at + 0.01f;
            radius = at * 512.0f * 0.9939999f;
            nextRadius = next * 512.0f * 0.9939999f;
            angle = at * 12.566368f;
            nextAngle = next * 12.566368f;
            x1 = (s32)(fastCos(angle) * radius);
            y1 = (s32)(fastSin(angle) * radius);
            x2 = (s32)(fastCos(nextAngle) * nextRadius);
            y2 = (s32)(fastSin(nextAngle) * nextRadius);
            alpha = 0x80;
            rest = *value - at;
            if (rest < 0.099999994f) {
                alpha = (s32)(rest * 1280.0f);
            }
            middle = gs_packXyz(0x8000, 0x8000, 1);
            from = gs_packXyz(((s32)x1 + 0x800) << 4, ((s32)y1 + 0x800) << 4, 1);
            to = gs_packXyz(((s32)x2 + 0x800) << 4, ((s32)y2 + 0x800) << 4, 1);
            out = dmaPacket_addTriangle(out, middle, from, to, gs_packRgbaq(0, 0, 0, alpha, 0.0f));
            at = next;
        } while (at < *value);
    }
    RenderContext_endPacket(queue, (s32)out);
}
