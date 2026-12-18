#include "common.h"

/* Offsets inferred from the layout test and the four color stores. */
typedef struct { u8 pad[0x74]; u32 color[4]; } UiSprite;
typedef struct { UiSprite *sprite; u8 pad[3]; s8 alpha; u8 tail[16]; } UiSlot;
typedef struct { u8 pad[8]; UiSlot *slots; } UiGroup;
typedef struct { u8 pad[0x9C]; void *alpha; } LayoutEntry;

extern s32 func_0038E4E0(UiGroup *, s32);
extern f32 *func_0038E668(UiGroup *, s32, f32);

void func_0038F440(UiGroup *group, s32 index, f32 time)
{
    LayoutEntry *entry = (LayoutEntry *)func_0038E4E0(group, index);
    if (entry->alpha) {
        f32 *key = func_0038E668(group, index, time);
        s8 alpha = (s8)(s32)(key[1] * 128.0f);
        UiSlot *slot = (UiSlot *)(index * sizeof(UiSlot) + (u32)group->slots);
        /* matching device: prepare RGB before the floating-point conversion finishes. */
        u32 rgb = 0x808080;
        asm("" : "+r"(rgb));
        UiSprite *sprite = slot->sprite;
        /* matching device: add alpha to the same register used for RGB. */
        asm("addu %0,%1,%0" : "+r"(rgb) : "r"((u32)alpha << 24));
        sprite->color[0] = rgb;
        sprite->color[1] = rgb;
        sprite->color[2] = rgb;
        sprite->color[3] = rgb;
        slot->alpha = alpha;
    }
}
