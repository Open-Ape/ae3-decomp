#include "common.h"

typedef struct {
    f32 range;
    u8 rest[0x1C];
} Param;

void GsState_construct(Param *);
void *RenderContext_getState(void *, Param *);
s32 RenderContext_useState(void *, void *);
u32 RenderContext_beginPacket(void *, f32);
void *packet_copyChannel(void *, s32, u64, u64);
void RenderContext_endPacket(void *, void *);

void copyChannel(void *ctx, s32 a, u64 b, u64 c) {
    Param p;
    GsState_construct(&p);
    p.range = 100000.0f;
    RenderContext_useState(ctx, RenderContext_getState(ctx, &p));
    RenderContext_endPacket(ctx, packet_copyChannel(RenderContext_beginPacket(ctx, 0.0f), a, b, c));
}
