#include "common.h"
#include "m2c_macros.h"
#include "game/entity/MGSBikkuriManEntity.h"

typedef struct {
    f32 f;
    u32 *data;
    u32 n, a, b, c;
} Key;

void GsState_construct(Key *);
void *RenderContext_getState(void *, Key *);
s32 RenderContext_useState(void *, void *);
u32 RenderContext_beginPacket(void *, f32);

s32 RenderContext_setCamera(void *, s32);
u64 *dmaPacket_beginBillboards(u64 *, const void *, u8);
extern void *renderContexts;
extern void *const D_0064943C;

/* Returns the drawing packet of the marks and opens it, together with their two textures, at the first use in a frame. */
u64 *MGSBikkuriManEntity_getPacket(MGSBikkuriManEntity *self)
{
    Key key __attribute__((aligned(16)));
    u64 *packet;
    /* matching device: test the cached pointer in a temporary. */
    register u64 *original asm("t7") = (u64 *)self->packet;
    __asm__("" : "+r"(original));
    packet = original;
    if (!original) {
        void *table = M2C_FIELD(renderContexts, void **, 0x2C);
        void *entry;
        self->context = table;
        RenderContext_setCamera(table, M2C_FIELD(D_0064943C, s32 *, 4));
        GsState_construct(&key);
        key.data = (u32 *)(&self->textures[0]);
        key.n = 2;
        entry = RenderContext_getState(self->context, &key);
        self->counts = entry;
        RenderContext_useState(self->context, entry);
        packet = (u64 *)RenderContext_beginPacket(self->context, 0.0f);
        self->packet = packet;
        packet = dmaPacket_beginBillboards(packet, self->context, 1);
        self->packet = packet;
    }
    return packet;
}
