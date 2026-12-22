#include "common.h"

struct Loader { u8 empty; };

struct Layout {
    s32 image, group, slots, count;
    s32 font, layer;
    s32 unused;
    Layout() { image = 0; slots = 0; group = 0; count = 0; font = 0; layer = 0; }
};

enum Type { Window, TypeA, Plain, TypeC, Text, Empty };

/* One of 128 menu windows. */
struct Window_ {
    u8 active;
    s32 type;
    Layout *layout;
    s32 handle;
    f32 x, y, width, height;
};

struct Manager {
    Window_ windows[128];
};

extern "C" {
extern Loader *D_006A3320;
extern const char D_0071DFB0[], D_0071DFC0[], D_0071DFD0[], D_0071DFE0[], D_0071DFF0[], D_0071DFF8[];
s32 func_0038AC18(Manager *);
s32 func_0038AC48(Manager *, const char *);
void func_0038D2DC(Layout *, s32);
void func_0038D610(Layout *, s32);
void func_0038D9CC(Layout *, s32);
void func_0038DA5C(Layout *, s32);
void func_0038EBB8(Layout *, f32, f32);
s32 func_0038FCC4(Loader *, const char *, const char *, const char *);
}

static inline Loader *loader()
{
    if (!D_006A3320)
        D_006A3320 = new Loader;
    return D_006A3320;
}

extern "C" s32 func_0038AE10(Manager *self, s32 type, s32 layer)
{
    s32 index = func_0038AC18(self);
    self->windows[index].type = type;
    if (type != Empty)
        self->windows[index].layout = new Layout;
    else
        self->windows[index].layout = 0;

    switch (self->windows[index].type) {
    case Window: {
        Layout *layout = self->windows[index].layout;
        func_0038D2DC(layout, func_0038AC48(self, D_0071DFB0));
        func_0038D610(layout, layer);
        break;
    }
    case TypeA: {
        Layout *layout = self->windows[index].layout;
        func_0038D2DC(layout, func_0038AC48(self, D_0071DFC0));
        func_0038D610(layout, layer);
        break;
    }
    case TypeC: {
        Layout *layout = self->windows[index].layout;
        func_0038D2DC(layout, func_0038AC48(self, D_0071DFD0));
        func_0038D610(layout, layer);
        break;
    }
    case Text: {
        Layout *layout = self->windows[index].layout;
        func_0038D2DC(layout, func_0038FCC4(loader(), D_0071DFF8, D_0071DFE0, D_0071DFF0));
        func_0038D610(layout, layer);
        func_0038EBB8(self->windows[index].layout, 0, 0.26f);
        self->windows[index].x = 0.1f;
        self->windows[index].width = 1.0f;
        self->windows[index].y = 0.7f;
        self->windows[index].height = 1.0f;
        break;
    }
    case Empty:
        self->windows[index].active = 1;
        return index;
    }
    func_0038D9CC(self->windows[index].layout, 4);
    func_0038DA5C(self->windows[index].layout, 8);
    self->windows[index].active = 1;
    return index;
}
