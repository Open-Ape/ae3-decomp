#include "common.h"

typedef struct Obj2BE {
    u8 pad0[0x20];
    u8 sub[0x40];
    s32 count;
    u8 pad64[0xC];
    s32 f70;
} Obj2BE;

s32 GsState_construct(void *);
s32 RenderContext_useState(s32, s32);
u32 RenderContext_beginPacket(s32, f32);
void RenderContext_endPacket(s32, s32);
s32 RenderContext_getState(s32, void *);
s32 mgsGameoverScreen_drawLines(Obj2BE *self, s32 p);
void mgsGameoverScreen_chooseAnswer(Obj2BE *self, s32 a, void *sub);
extern void *renderContexts;

/* Counts a draw request and, while the count is not negative, emits the packet for it. */
void mgsGameoverScreen_update(Obj2BE *self)
{
    u8 sp[0x20];
    s32 base;
    s32 p;

    if (++self->count >= 0) {
        base = *(s32 *)((u8 *)renderContexts + 0x34);
        GsState_construct(sp);
        RenderContext_useState(base, RenderContext_getState(base, sp));
        p = RenderContext_beginPacket(base, 0.0f);
        p = mgsGameoverScreen_drawLines(self, p);
        RenderContext_endPacket(base, p);
        mgsGameoverScreen_chooseAnswer(self, self->f70, self->sub);
    }
}
