#include "common.h"
#include "game/entity/MGSBikkuriManEntity.h"

/* The slot layout follows the 0xC0 stride and the two halfword tests. */
typedef struct {
    u8 pad[0x60];
    s16 id;
    s16 type;
    u8 pad64[0x5C];
} Slot;

s32 mgsCodecScreen_isFinished(void);
u64 *MGSBikkuriManEntity_getPacket(void *);
s32 GsStateEntry_useTexture(void *, s32);
void *dmaPacket_addTextureSettings(s32, s32);
void *attentionMark_draw(void *, void *, Slot *);
s32 dmaPacket_endBillboards(s32);
void RenderContext_endPacket(void *, void *);

static inline void submit(MGSBikkuriManEntity *self, Slot *s, s32 type)
{
    s32 value;
    self->packet = MGSBikkuriManEntity_getPacket(self);
    value = GsStateEntry_useTexture(self->counts, type);
    self->packet = dmaPacket_addTextureSettings((s32)MGSBikkuriManEntity_getPacket(self), value);
    self->packet = attentionMark_draw(MGSBikkuriManEntity_getPacket(self), self->context, s);
}

void MGSBikkuriManEntity_draw(MGSBikkuriManEntity *self)
{
    Slot *s;
    s32 remaining;

    if (!mgsCodecScreen_isFinished())
        return;

    /* matching device: form the first slot in a2 separately from the saved receiver. */
    register Slot *first asm("a2") = (Slot *)&self->marks[0].id;
    asm("" : "+r"(self) : "r"(first));
    /* matching device: separate the saved receiver from the first loop iteration. */
    asm("" : "+r"(first), "+r"(self));
    /* matching device: initialize the saved slot and countdown together, in that order. */
    asm("move %0,%2\n\tli %1,15" : "=r"(s), "=r"(remaining) : "r"(first));
    do {
        switch (s->type) {
        case 0:
            if (s->id >= 0) {
                submit(self, s, 0);
            }
            break;
        case 1:
            if (s->id >= 0) {
                submit(self, s, 1);
            }
            break;
        }
        ++s;
    } while (--remaining >= 0);
    if (self->packet) {
        self->packet = (u64 *)dmaPacket_endBillboards((s32)self->packet);
        RenderContext_endPacket(self->context, self->packet);
        self->packet = 0;
    }
}
