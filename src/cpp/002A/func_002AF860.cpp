#include "common.h"

/* Slot numbers, the selection and the three opacity groups are inferred from the UI calls. */
struct UiGroup;
struct SelectionPanel {
    UiGroup *group;
    u8 pad4[8];
    f32 position;
    s32 unk10;
    s32 active;
    s8 slot[8];
    s32 unk20;
    f32 alpha[3];
};

struct SelectionMenu {
    u8 pad0[0x50];
    s32 mode;
    u8 pad54[0x2C];
    s32 selected;
    s32 unk84;
    s32 value[2];
};

extern "C" {
extern SelectionMenu D_00649910;
extern s32 D_006A3318;
f32 func_002ABCB4(s32);
void func_0038D9CC(UiGroup *, s32);
void func_0038DAC8(UiGroup *, s32, u32);
void func_0038DB5C(UiGroup *, s32, f32);
void func_0038DBF8(UiGroup *, f32, u8);
void func_0038DC78(UiGroup *, s32, f32, u8);
void func_0038EC34(UiGroup *, s32, f32, f32);
void func_0038F10C(UiGroup *, f32);
void func_0038F5D4(UiGroup *, s32, f32);
}

static inline void highlight(SelectionPanel *p, int i, f32 fade) {
    if (!p->active)
        func_0038DB5C(p->group, p->slot[i], 2.0f * fade);
    else
        func_0038DB5C(p->group, p->slot[i], p->alpha[i] * fade);
}

extern "C" void func_002AF860(SelectionPanel *p) {
    SelectionMenu *menu = &D_00649910;
    s32 value[2];
    f32 offset[3];

    if (menu->mode != 2)
        return;

    func_0038D9CC(p->group, 8);
    func_0038F10C(p->group, p->position);
    value[0] = menu->value[0];
    value[1] = menu->value[1];
    func_0038DAC8(p->group, value[0] != -1 ? p->slot[4] : p->slot[6], 12);
    func_0038DAC8(p->group, value[1] != -1 ? p->slot[5] : p->slot[7], 12);
    func_0038F5D4(p->group, p->slot[6], value[0]);
    func_0038F5D4(p->group, p->slot[7], value[1]);

    f32 fade = func_002ABCB4(D_006A3318);
    func_0038DBF8(p->group, fade, 0);
    func_0038DC78(p->group, p->slot[0], p->alpha[0] * fade, 0);
    func_0038DC78(p->group, p->slot[3], p->alpha[0] * fade, 0);
    func_0038DC78(p->group, p->slot[1], p->alpha[1] * fade, 0);
    func_0038DC78(p->group, p->slot[4], p->alpha[1] * fade, 0);
    func_0038DC78(p->group, p->slot[6], p->alpha[1] * fade, 0);
    func_0038DC78(p->group, p->slot[2], p->alpha[2] * fade, 0);
    func_0038DC78(p->group, p->slot[5], p->alpha[2] * fade, 0);
    func_0038DC78(p->group, p->slot[7], p->alpha[2] * fade, 0);

    if (menu->selected == 0)
        highlight(p, 0, fade);
    else if (menu->selected == 1)
        highlight(p, 1, fade);
    else if (menu->selected == 2)
        highlight(p, 2, fade);

    offset[0] = p->alpha[0] - 1.0f;
    /* matching device: keep zero in the first source of both max.s instructions. */
    f32 zero = 0.0f;
    asm("" : "+f"(zero));
    if (offset[0] <= zero)
        offset[0] = zero;
    /* matching device: store both clamped offsets before scaling them. */
    volatile f32 *clamped = offset;
    clamped[1] = zero >? (p->alpha[1] - 1.0f);
    clamped[2] = zero >? (p->alpha[2] - 1.0f);
    offset[0] *= -0.02f;
    offset[1] *= -0.02f;
    offset[2] *= -0.02f;

    func_0038EC34(p->group, p->slot[0], offset[0], zero);
    func_0038EC34(p->group, p->slot[3], offset[0], zero);
    func_0038EC34(p->group, p->slot[1], offset[1], zero);
    func_0038EC34(p->group, p->slot[4], offset[1], zero);
    func_0038EC34(p->group, p->slot[6], offset[1], zero);
    func_0038EC34(p->group, p->slot[2], offset[2], zero);
    func_0038EC34(p->group, p->slot[5], offset[2], zero);
    func_0038EC34(p->group, p->slot[7], offset[2], zero);
}
