/* Draws a full-screen black quad with alpha min(x * 128, 128) (GS packet: TEST/ALPHA/PRIM, RGBAQ, two XYZ2 corners
   centred on 0x800 with half the screen height pictureHeight).
   min.s is the game's one-instruction helper here: written as C (or g++'s <? operator) the compiler schedules it
   after the mul.s latency, later than retail has it. */
#include "common.h"

static inline f32 fmin_asm(f32 a, f32 b) { f32 r; __asm__("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
extern "C" {
extern void *renderContexts;
extern s32 pictureHeight;
u32 RenderContext_beginPacket(s32, f32);
u64 *dmaPacket_addGsRegister(u64 *, u64, u64);
u64 gs_packRgbaq(s32, s32, s32, s32, f32);
u64 gs_packXyz(s32, s32, s32);
u64 *dmaPacket_addSprite(u64 *, u64, u64, u64);
void RenderContext_endPacket(s32, s32);

void wipe_drawBlack(f32 x) {
    s32 base = *(s32 *)((u8 *)renderContexts + 0x3C);
    u64 *p;
    u64 c, b, a;

    p = (u64 *)RenderContext_beginPacket(base, 0.0f);
    p = dmaPacket_addGsRegister(p, 0x42, 0x8000000044ULL);
    p = dmaPacket_addGsRegister(p, 8, 5);
    p = dmaPacket_addGsRegister(p, 0x47, 0x31001);
    c = gs_packRgbaq(0, 0, 0, (s32)fmin_asm(x * 128.0f, 128.0f), 1.0f);
    b = gs_packXyz(0x9000, (pictureHeight / 2 + 0x800) << 4, 0);
    a = gs_packXyz(0x7000, (0x800 - pictureHeight / 2) << 4, 0);
    RenderContext_endPacket(base, (s32)dmaPacket_addSprite(p, a, b, c));
}
}
