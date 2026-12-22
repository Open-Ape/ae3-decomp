// Creates the shared on-screen objects: three model pages and the two objects built by func_00536054 and
// func_00536558. Each page is published in its own global.
// Needed for the match: the model setup is an inline function that takes the model as a parameter, and the page end
// and frame counters are floats, so their zero stores stay behind the float loads.
#include "common.h"

/* Names and types are inferred from the stores here and the calls they feed. */
struct Header {
    u8 pad0[8];
    f32 length;
};
struct Model {
    Header *header;
    s32 f4, f8, fC, f10, f14, f18;
    Model()
    {
        header = 0;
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

struct Holder {
    Model *model;
    Holder() : model(0) {}
};
struct Page : Holder {
    f32 end, frame;
};
struct Cursor : Holder {
    s32 first, second;
    f32 fC, f10;
    s32 f14, f18, f1C;
};
struct Bar : Holder {
    s8 part[4];
    f32 frame;
    s32 fC;
    bool active;
};
struct Object2C {
    u8 data[0x2C];
};
struct Object98 {
    u8 data[0x98];
};

extern "C" {
extern Loader *D_006A3320;
extern Page *D_006925A4;
extern Cursor *D_006925A8;
extern Object2C *D_006925AC;
extern Bar *D_006925B0;
extern Object98 *D_006925B4;
extern s8 D_0073FE44;
extern const char D_006F2F28[], D_006F2F30[], D_006F2F40[], D_006F2F48[], D_006F2F50[], D_006F2F58[];
extern const char D_006F2F60[], D_006F2F68[], D_006F2F78[], D_006F2F88[], D_006F2F90[];
Loader *func_004D259C(void);
u8 func_00288498(s32, s32, s32);
s32 func_0038FCC4(Loader *, const char *, const char *, const char *);
void func_0038D2DC(Model *, s32);
void func_0038D610(Model *, s32);
void func_0038DA5C(Model *, s32);
void func_0038D280(Model *);
s32 func_0038E4BC(Model *, const char *);
void func_00536054(Object2C *);
void func_00536558(Object98 *);
}

static inline Loader *GetLoader()
{
    if (!D_006A3320) {
        D_006A3320 = new Loader;
    }
    return D_006A3320;
}

static inline void Load(Model *model, Loader *loader, const char *name)
{
    func_0038D2DC(model, func_0038FCC4(loader, name, D_006F2F28, D_006F2F30));
    func_0038D610(model, 8);
}

extern "C" void func_0029D148(void)
{
    func_00288498(8, 0x40, 0);

    Page *page = new Page;
    page->model = new Model;
    Load(page->model, GetLoader(), D_006F2F40);
    func_0038DA5C(page->model, 4);
    D_006925A4 = page;
    page->end = page->model->header->length - 1.0f;
    page->frame = 0.0f;

    Cursor *cursor = new Cursor;
    cursor->model = new Model;
    Load(cursor->model, func_004D259C(), D_006F2F48);
    func_0038DA5C(cursor->model, 4);
    cursor->first = func_0038E4BC(cursor->model, D_006F2F50);
    cursor->second = func_0038E4BC(cursor->model, D_006F2F58);
    cursor->fC = 0.5f;
    cursor->f10 = 1.0f;
    cursor->f14 = 0;
    cursor->f18 = 0;
    D_006925A8 = cursor;

    Object2C *second = new Object2C;
    func_00536054(second);
    D_006925AC = second;

    Bar *bar = new Bar;
    bar->model = new Model;
    Load(bar->model, func_004D259C(), D_006F2F60);
    func_0038DA5C(bar->model, 4);
    func_0038D280(bar->model);
    bar->part[0] = func_0038E4BC(bar->model, D_006F2F68);
    bar->part[1] = func_0038E4BC(bar->model, D_006F2F78);
    bar->part[2] = func_0038E4BC(bar->model, D_006F2F88);
    bar->part[3] = func_0038E4BC(bar->model, D_006F2F90);
    bar->frame = 0.0f;
    bar->active = false;
    D_006925B0 = bar;

    Object98 *last = new Object98;
    func_00536558(last);
    D_006925B4 = last;
    D_0073FE44 = 0;
}
