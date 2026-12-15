#include "common.h"

typedef struct {
    int unk0;
    u32 flags;
    u8 unk8[0x30];
    float scaleX, scaleY, scaleZ;
    float offsetX, offsetY;
    float rotationX, rotationY, rotationZ;
    float field58, field5C;
    float unk60;
    float u0, v0, u1, v1;
    u32 color[4];
    u8 field84, field85;
} UiSprite;

typedef struct {
    UiSprite *sprite;
    u8 unk4[3];
    s8 alpha;
    u8 unk8[16];
} UiSlot;

typedef struct {
    struct { u32 magic; u8 count; } *layout;
    u32 unk4;
    UiSlot *slots;
} UiGroup;

typedef struct {
    u8 pad[0x88];
    f32 u0, v0, u1, v1;
    void *offset, *alpha, *uv, *scale;
} LayoutEntry;

extern s32 func_0038E4E0(UiGroup *, s32);
extern f32 *func_0038E6CC(UiGroup *, s32, f32);

void func_0038F5D4(UiGroup *group, s32 index, f32 time)
{
    LayoutEntry *entry = (LayoutEntry *)func_0038E4E0(group, index);
    if (entry->uv) {
        f32 *key = func_0038E6CC(group, index, time);
        UiSprite *sprite = group->slots[index].sprite;
        f32 u0 = key[1] + 0.004f;
        f32 v0 = key[2] + 0.004f;
        f32 u1 = key[3] - 0.004f;
        f32 v1 = key[4] - 0.004f;
        sprite->u0 = u0;
        sprite->v0 = v0;
        sprite->u1 = u1;
        sprite->v1 = v1;
        entry->u0 = key[1];
        entry->v0 = key[2];
        entry->u1 = key[3];
        entry->v1 = key[4];
    }
}
