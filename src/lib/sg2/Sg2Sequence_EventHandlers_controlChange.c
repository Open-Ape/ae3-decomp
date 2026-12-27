/* Layout inferred from the event cursor at +0x60 and the loop state at +0x68 through +0x70. */
#include "common.h"

typedef struct {
    u8 pad[0x60];
    u8 *cursor;
    u32 pad2;
    u8 tag, saved;
    u8 pad3[2];
    u8 *start;
    s32 count;
} Stream;

u8 D_0072C688;
void (*D_0072C690)(u8, s32, u8);
s32 D_0072C694, D_0072C698;
extern u8 D_0074E840[];

/* matching device: widen the tag before masking so the callback delay slot contains only the low-nibble mask. */
static inline s32 channel(const Stream *s) { return s->tag; }

void Sg2Sequence_EventHandlers_controlChange(Stream *s) {
    s32 emit = 0;
    u8 control = *s->cursor++;
    u8 value = *s->cursor++;
    switch (control) {
    case 0x5A:
        if (D_0072C690) D_0072C690(D_0072C688, channel(s) & 15, value);
        break;
    case 0x66:
        s->count = value;
        break;
    case 0x63:
        if (value != 0x14) {
            if (value == 0x1E) {
                if (s->count != 127) --s->count;
                if (s->count > 0) {
                    s->tag = s->saved;
                    s->cursor = s->start;
                }
            } else {
                emit = 1;
            }
        } else {
            s->start = s->cursor;
            s->saved = s->tag;
        }
        break;
    default:
        emit = 1;
        break;
    }
    if (emit) {
        u8 tag = s->tag;
        if (D_0072C698 != tag) {
            D_0072C698 = tag;
            D_0074E840[D_0072C694++] = tag;
        }
        D_0074E840[D_0072C694++] = control;
        D_0074E840[D_0072C694++] = value;
    }
}
