#include "common.h"

struct Header {
    u8 pad0[8];
    f32 f8;
};
struct Model {
    Header *f0;
    s32 f4, f8, fC, f10, f14, f18;
    void Clear()
    {
        f0 = 0;
        f8 = 0;
        f4 = 0;
        fC = 0;
        f10 = 0;
        f14 = 0;
    }
};
struct Loader {
    u8 pad;
};

extern "C" {
extern Loader *D_006A3320;
s32 func_0038FCC4(Loader *, const char *, const char *, const char *);
void func_0038D2DC(Model *, s32);
void func_0038D610(Model *, s32);
void func_0038DA5C(Model *, s32);
void func_0038E0F4(Model *, s32);
void func_0038E364(Model *, s32);
void func_0038D280(Model *);
}

static inline Loader *GetLoader()
{
    if (!D_006A3320) {
        D_006A3320 = new Loader;
    }
    return D_006A3320;
}

struct Screen { Model *model; float end, frame; };
extern int D_00647C70, D_00647C74, D_00647C78, D_0073B65C;
extern void *D_00647C6C, *D_00647C7C, *D_00647C80, *D_00647C84, *D_00647C88;
extern Screen *D_00647C68;
extern Model *D_00647C60;
extern char D_006E6000[], D_006E5D90[], D_006E5DA0[], D_00647C40[];
extern "C" void func_0022C024();
extern "C" void func_0022AAD8();
extern "C" void func_004ED574(Model *);
extern "C" void func_0038BE60(void *, void (*)());

extern "C" void func_0022C498()
{
    D_00647C70 = 0;
    D_00647C74 = 0;
    D_00647C78 = 0;
    D_00647C6C = 0;
    D_00647C68 = 0;
    D_00647C60 = 0;
    D_00647C7C = 0;
    D_00647C80 = 0;
    D_00647C84 = 0;
    D_00647C88 = 0;
    Screen *screen = new Screen;
    Model *m = new Model;
    m->Clear();
    screen->model = m;
    func_0038D2DC(m, func_0038FCC4(GetLoader(), D_006E6000, D_006E5D90, D_006E5DA0));
    func_0038D610(m, 17);
    func_0038DA5C(screen->model, 12);
    func_0038E0F4(screen->model, 5);
    func_0038E364(screen->model, 2);
    func_0038D280(screen->model);
    screen->end = screen->model->f0->f8 - 1.0f;
    screen->frame = 0;
    D_00647C68 = screen;
    m = new Model;
    func_004ED574(m);
    D_00647C60 = m;
    switch (D_0073B65C) {
    case 0:
        func_0038BE60(D_00647C40, func_0022C024);
        break;
    case 1:
        func_0038BE60(D_00647C40, func_0022AAD8);
        break;
    case 2:
        break;
    }
}
