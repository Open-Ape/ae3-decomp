#include "common.h"

typedef struct { u8 pad[0x60]; u8 *cursor; s32 pad2; u8 tag; } Stream;

s32 D_0072C694, D_0072C698;
extern u8 D_0074E840[];

void Sg2Sequence_EventHandlers_forwardTwoBytes(Stream *s)
{
    u8 value = *s->cursor++;
    u8 second = *s->cursor++;
    u8 tag = s->tag;
    if (D_0072C698 != tag) {
        D_0072C698 = tag;
        D_0074E840[D_0072C694++] = tag;
    }
    D_0074E840[D_0072C694++] = value;
    D_0074E840[D_0072C694++] = second;
}
