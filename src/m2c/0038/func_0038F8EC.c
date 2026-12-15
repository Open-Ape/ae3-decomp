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
extern f32 *func_0038E874(UiGroup *, s32, f32);

void func_0038F8EC(UiGroup *group, s32 index, f32 time, f32 x, f32 y)
{
    LayoutEntry *entry = (LayoutEntry *)func_0038E4E0(group, index);
    if (entry->scale) {
        f32 *key = func_0038E874(group, index, time);
        UiSprite *sprite = group->slots[index].sprite;
        f32 scaleX = key[1] * x;
        f32 scaleY = key[2] * y;
        f32 scaleZ = 1.0f;
        sprite->scaleX = scaleX;
        sprite->scaleY = scaleY;
        sprite->scaleZ = scaleZ;
    }
}
