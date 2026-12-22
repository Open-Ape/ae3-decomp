/* matching device: -fno-gcse keeps the copied menu pointers in separate registers. */
#include "common.h"

/* Layouts inferred from the group calls and the menu stores. */
struct GroupData {
    s32 unk0, unk4;
    f32 width;
};

struct Group {
    /* matching device: the integer type orders the first store ahead of the mode test. */
    s32 data;
    s32 unk4;
    s32 entries;
    s32 unkC, unk10, unk14, unk18;
    Group() {
        data = 0;
        entries = 0;
        unk4 = 0;
        unkC = 0;
        unk10 = 0;
        unk14 = 0;
    }
    void init(const char *name);
};

struct Loader {
    char unk0;
};

enum Mode { MODE_FIRST, MODE_SECOND };

struct Status {
    Mode mode;
    u8 pad4[0x1C];
    s32 characters[7];
};

union Value {
    f32 value;
    s32 bits;
};

struct Menu {
    Group *group;
    s32 icon[8];
    s32 button[8];
    s32 base[8];
    s32 effect[8];
    f32 width;
    f32 scroll;
    Value alpha;
};

extern "C" {
void func_0038D280(Group *) throw();
void func_0038D2DC(Group *, void *) throw();
void func_0038D610(Group *, s32) throw();
void func_0038DA5C(Group *, s32) throw();
void func_0038DF98(Group *, s32, s32, u8, f32, f32, f32) throw();
void func_0038E094(Group *, s32) throw();
s32 func_0038E4BC(Group *, const char *) throw();
void *func_0038FCC4(Loader *, const char *, const char *, const char *) throw();
extern Loader *D_006A3320;
extern Status D_00649910;
extern const char *D_006AFC78[8], *D_006AFC98[8], *D_006AFCB8[8], *D_006AFCD8[8];
extern char D_006EFF80[], D_006EFF90[], D_006F0208[], D_006F0218[];
}

static inline Loader *loader() {
    if (!D_006A3320) {
        D_006A3320 = new Loader;
    }
    return D_006A3320;
}

inline void Group::init(const char *name) {
    func_0038D2DC(this, func_0038FCC4(loader(), name, D_006EFF80, D_006EFF90));
    func_0038D610(this, 5);
}

extern "C" void func_00528524(Menu *self) {
    Group *group = new Group;
    self->group = group;
    Status *status = &D_00649910;
    if (D_00649910.mode == MODE_FIRST) {
        group->init(D_006F0208);
    } else {
        group->init(D_006F0218);
    }
    /* matching device: separate pointer copies keep the setup, loop and color steps in their own registers. */
    Menu *names = self;
    func_0038DA5C(names->group, 12);
    func_0038D280(names->group);
    names->base[0] = func_0038E4BC(names->group, D_006AFCB8[0]);
    names->icon[0] = func_0038E4BC(names->group, D_006AFC78[0]);
    names->effect[0] = func_0038E4BC(names->group, D_006AFCD8[0]);
    for (s32 i = 1; i < 8; i++) {
        /* matching device: add the scaled index first, then address all four tables from the icon slot. */
        s32 *icon = names->icon;
        s32 *slot = (s32 *)(i * 4 + (u32)icon);
        slot[0] = func_0038E4BC(names->group, D_006AFC78[i]);
        slot[8] = func_0038E4BC(names->group, D_006AFC98[i]);
        slot[16] = func_0038E4BC(names->group, D_006AFCB8[i]);
        slot[24] = func_0038E4BC(names->group, D_006AFCD8[i]);
    }
    Menu *menu = names;
    menu->alpha.bits = 0;
    f32 zero = menu->alpha.value;
    func_0038DF98(menu->group, menu->base[0], 0, 1, zero, zero, 1.0f);
    func_0038DF98(menu->group, menu->base[0], 1, 1, zero, zero, 0.7f);
    func_0038DF98(menu->group, menu->base[0], 2, 1, zero, zero, 0.7f);
    func_0038DF98(menu->group, menu->base[0], 3, 1, zero, zero, zero);
    func_0038E094(menu->group, menu->base[0]);
    if (status->characters[0] == 2) {
        func_0038DF98(menu->group, menu->base[1], 0, 1, 0.8984375f, 0.8984375f, 0.8984375f);
        func_0038DF98(menu->group, menu->base[1], 1, 1, 0.71875f, 0.71875f, 0.71875f);
        func_0038DF98(menu->group, menu->base[1], 2, 1, 0.71875f, 0.71875f, 0.71875f);
        func_0038DF98(menu->group, menu->base[1], 3, 1, 0.44921875f, 0.44921875f, 0.44921875f);
    } else {
        func_0038DF98(menu->group, menu->base[1], 0, 1, 0.79999995f, 0.74901956f, 0.8823529f);
        func_0038DF98(menu->group, menu->base[1], 1, 1, 0.9568627f, 0.93725485f, 0.97647053f);
        func_0038DF98(menu->group, menu->base[1], 2, 1, 0.38039213f, 0.3490196f, 0.572549f);
        func_0038DF98(menu->group, menu->base[1], 3, 1, 0.90196073f, 0.83921564f, 0.9568627f);
    }
    func_0038E094(menu->group, menu->base[1]);
    if (status->characters[1] == 2) {
        func_0038DF98(menu->group, menu->base[2], 0, 1, 0.0f, 0.6953125f, 0.9375f);
        func_0038DF98(menu->group, menu->base[2], 1, 1, 0.0f, 0.55625f, 0.75f);
        func_0038DF98(menu->group, menu->base[2], 2, 1, 0.0f, 0.55625f, 0.75f);
        func_0038DF98(menu->group, menu->base[2], 3, 1, 0.0f, 0.34765625f, 0.46875f);
    } else {
        func_0038DF98(menu->group, menu->base[2], 0, 1, 0.79999995f, 0.74901956f, 0.8823529f);
        func_0038DF98(menu->group, menu->base[2], 1, 1, 0.9568627f, 0.93725485f, 0.97647053f);
        func_0038DF98(menu->group, menu->base[2], 2, 1, 0.38039213f, 0.3490196f, 0.572549f);
        func_0038DF98(menu->group, menu->base[2], 3, 1, 0.90196073f, 0.83921564f, 0.9568627f);
    }
    func_0038E094(menu->group, menu->base[2]);
    if (status->characters[2] == 2) {
        func_0038DF98(menu->group, menu->base[3], 0, 1, 1.0f, 0.859375f, 0.09375f);
        func_0038DF98(menu->group, menu->base[3], 1, 1, 0.8f, 0.6875f, 0.074999996f);
        func_0038DF98(menu->group, menu->base[3], 2, 1, 0.8f, 0.6875f, 0.074999996f);
        func_0038DF98(menu->group, menu->base[3], 3, 1, 0.5f, 0.4296875f, 0.046875f);
    } else {
        func_0038DF98(menu->group, menu->base[3], 0, 1, 0.79999995f, 0.74901956f, 0.8823529f);
        func_0038DF98(menu->group, menu->base[3], 1, 1, 0.9568627f, 0.93725485f, 0.97647053f);
        func_0038DF98(menu->group, menu->base[3], 2, 1, 0.38039213f, 0.3490196f, 0.572549f);
        func_0038DF98(menu->group, menu->base[3], 3, 1, 0.90196073f, 0.83921564f, 0.9568627f);
    }
    func_0038E094(menu->group, menu->base[3]);
    if (status->characters[3] == 2) {
        func_0038DF98(menu->group, menu->base[4], 0, 1, 0.953125f, 0.234375f, 0.9765625f);
        func_0038DF98(menu->group, menu->base[4], 1, 1, 0.7625f, 0.1875f, 0.78125f);
        func_0038DF98(menu->group, menu->base[4], 2, 1, 0.7625f, 0.1875f, 0.78125f);
        func_0038DF98(menu->group, menu->base[4], 3, 1, 0.4765625f, 0.1171875f, 0.48828125f);
    } else {
        func_0038DF98(menu->group, menu->base[4], 0, 1, 0.79999995f, 0.74901956f, 0.8823529f);
        func_0038DF98(menu->group, menu->base[4], 1, 1, 0.9568627f, 0.93725485f, 0.97647053f);
        func_0038DF98(menu->group, menu->base[4], 2, 1, 0.38039213f, 0.3490196f, 0.572549f);
        func_0038DF98(menu->group, menu->base[4], 3, 1, 0.90196073f, 0.83921564f, 0.9568627f);
    }
    func_0038E094(menu->group, menu->base[4]);
    if (status->characters[4] == 2) {
        func_0038DF98(menu->group, menu->base[5], 0, 1, 1.1328125f, 0.0f, 0.03125f);
        func_0038DF98(menu->group, menu->base[5], 1, 1, 0.90625f, 0.0f, 0.025f);
        func_0038DF98(menu->group, menu->base[5], 2, 1, 0.90625f, 0.0f, 0.025f);
        func_0038DF98(menu->group, menu->base[5], 3, 1, 0.56640625f, 0.0f, 0.015625f);
    } else {
        func_0038DF98(menu->group, menu->base[5], 0, 1, 0.79999995f, 0.74901956f, 0.8823529f);
        func_0038DF98(menu->group, menu->base[5], 1, 1, 0.9568627f, 0.93725485f, 0.97647053f);
        func_0038DF98(menu->group, menu->base[5], 2, 1, 0.38039213f, 0.3490196f, 0.572549f);
        func_0038DF98(menu->group, menu->base[5], 3, 1, 0.90196073f, 0.83921564f, 0.9568627f);
    }
    func_0038E094(menu->group, menu->base[5]);
    if (status->characters[5] == 2) {
        func_0038DF98(menu->group, menu->base[6], 0, 1, 0.6875f, 0.4765625f, 0.6953125f);
        func_0038DF98(menu->group, menu->base[6], 1, 1, 0.54999995f, 0.38125f, 0.55625f);
        func_0038DF98(menu->group, menu->base[6], 2, 1, 0.54999995f, 0.38125f, 0.55625f);
        func_0038DF98(menu->group, menu->base[6], 3, 1, 0.34375f, 0.23828125f, 0.34765625f);
    } else {
        func_0038DF98(menu->group, menu->base[6], 0, 1, 0.79999995f, 0.74901956f, 0.8823529f);
        func_0038DF98(menu->group, menu->base[6], 1, 1, 0.9568627f, 0.93725485f, 0.97647053f);
        func_0038DF98(menu->group, menu->base[6], 2, 1, 0.38039213f, 0.3490196f, 0.572549f);
        func_0038DF98(menu->group, menu->base[6], 3, 1, 0.90196073f, 0.83921564f, 0.9568627f);
    }
    func_0038E094(menu->group, menu->base[6]);
    if (status->characters[6] == 2) {
        func_0038DF98(menu->group, menu->base[7], 0, 1, 1.0f, 1.0f, 0.25f);
        func_0038DF98(menu->group, menu->base[7], 1, 1, 0.8f, 0.8f, 0.2f);
        func_0038DF98(menu->group, menu->base[7], 2, 1, 0.8f, 0.8f, 0.2f);
        func_0038DF98(menu->group, menu->base[7], 3, 1, 0.5f, 0.5f, 0.125f);
    } else {
        func_0038DF98(menu->group, menu->base[7], 0, 1, 0.79999995f, 0.74901956f, 0.8823529f);
        func_0038DF98(menu->group, menu->base[7], 1, 1, 0.9568627f, 0.93725485f, 0.97647053f);
        func_0038DF98(menu->group, menu->base[7], 2, 1, 0.38039213f, 0.3490196f, 0.572549f);
        func_0038DF98(menu->group, menu->base[7], 3, 1, 0.90196073f, 0.83921564f, 0.9568627f);
    }
    func_0038E094(menu->group, menu->base[7]);
    menu->width = ((GroupData *)menu->group->data)->width - 1.0f;
    menu->scroll = 0.0f;
}
