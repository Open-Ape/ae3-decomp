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
    u8 unk74[0x10];
    u8 field84, field85;
} UiSprite;

typedef struct {
    UiSprite *sprite;
    u8 unk4[0x14];
} UiSlot;

typedef struct {
    struct { u32 magic; u8 count; } *layout;
    u32 unk4;
    UiSlot *slots;
} UiGroup;

static inline UiSprite *spriteAt(UiGroup *group, int index) {
    return group->slots[index].sprite;
}

void func_0038DA38(UiGroup *group, int index, u32 flags) {
    spriteAt(group, index)->flags |= flags;
}

void func_0038DAC8(UiGroup *group, int index, u32 flags) {
    spriteAt(group, index)->flags &= ~flags;
}

void func_0038E160(UiGroup *group, int index, int value) {
    spriteAt(group, index)->field85 = value;
}

void func_0038E17C(UiGroup *group, int index, int value) {
    spriteAt(group, index)->field84 = value;
}

void func_0038E198(UiGroup *group, int index, float angle) {
    UiSprite *sprite = spriteAt(group, index);
    register float zero asm("$f0") = 0.0f;
    sprite->rotationX = zero;
    sprite->rotationY = zero;
    sprite->rotationZ = angle;
}

void func_0038E22C(UiGroup *group, int index, float x, float y) {
    UiSprite *sprite = spriteAt(group, index);
    sprite->field58 = x;
    sprite->field5C = y;
}

void func_0038E2C8(UiGroup *group, int index, float x, float y) {
    UiSprite *sprite = spriteAt(group, index);
    sprite->offsetX = x;
    sprite->offsetY = y;
}

extern void func_00288BD4(UiSprite *, int, int);

void func_0038E3D0(UiGroup *group, int index, int value) {
    func_00288BD4(spriteAt(group, index), value, 1);
}

UiSprite *func_0038EBA0(UiGroup *group, int index) {
    return spriteAt(group, index);
}

void func_0038EDF4(UiGroup *group, int index, float u0, float v0, float u1, float v1) {
    UiSprite *sprite = spriteAt(group, index);
    sprite->u0 = u0;
    sprite->v0 = v0;
    sprite->u1 = u1;
    sprite->v1 = v1;
}

extern void func_002885D8(void *, int);
extern int func_00288684(void *, int);
extern void func_00288AB0(UiSprite *, int, int, int);

void func_0038D950(UiGroup *group, int index, int id, void *source) {
    int handle;
    func_002885D8(source, id);
    handle = func_00288684(source, id);
    func_00288AB0(spriteAt(group, index), handle, -1, -1);
}

extern void func_0038DC78(UiGroup *, int, float, u8);
void func_0038DBF8(UiGroup *group, float value, u8 mode) {
    int i;
    for (i = 0; i < group->layout->count; ++i)
        func_0038DC78(group, i, value, mode);
}
