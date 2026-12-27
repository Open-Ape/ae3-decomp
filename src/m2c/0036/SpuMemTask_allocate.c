#include "common.h"

typedef struct {
    s32 unk0;
    u32 unk4;
} Unk0036988C;

extern s32 D_006981C8;
extern s32 D_006981D4;
extern char D_00715128[];

s32 SpuLocalMemory_allocate(s32, s32, char *);
s32 sound_getSpuArea(u32);

/* Gets the address for a block of sound memory: a new region for kind 0, one of the fixed regions for music or voices
 * otherwise. */
void SpuMemTask_allocate(void *self, s32 size) {
    Unk0036988C *s = *(Unk0036988C **)((u8 *)self + 0x14);

    switch (s->unk4) {
    case 0:
        s->unk0 = SpuLocalMemory_allocate(D_006981C8, size, D_00715128);
        D_006981D4 += size;
        break;
    case 1:
        s->unk0 = sound_getSpuArea(s->unk4);
        break;
    case 2:
        s->unk0 = sound_getSpuArea(s->unk4);
        break;
    case 3:
        s->unk0 = sound_getSpuArea(s->unk4);
        break;
    case 4:
        s->unk0 = sound_getSpuArea(s->unk4);
        break;
    case 5:
        s->unk0 = sound_getSpuArea(s->unk4);
        break;
    }
}
