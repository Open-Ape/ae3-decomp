#include "common.h"

struct Model {
    void *header;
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

struct Loader { u8 pad; };

extern "C" {
extern Loader *D_006A3320;
s32 func_0038FCC4(Loader *, const char *, const char *, const char *);
void func_0038D2DC(Model *, s32);
void func_0038D610(Model *, s32);
void func_0038DA5C(Model *, s32);
void func_0038E0F4(Model *, s32);
void func_0038D280(Model *);
s32 func_0038E4BC(Model *, const char *);
void func_0038F10C(Model *, f32);
f32 func_0038F340(Model *, s32);
void func_0038F6A8(Model *, s32, f32, f32, f32, f32);
}

static inline Loader *GetLoader()
{
    if (!D_006A3320)
        D_006A3320 = new Loader;
    return D_006A3320;
}

struct B_002ACCD0 {
    Model *model;
    bool active;
    s32 f8, fC, f10;
    f32 frame, f18;
    s32 saru[4], specter, nokori, xxx, num[2];
    s32 f40, f44, f48, lastFx, f50;
    s32 offsets[4];
    s32 f64, f68;
    bool b6C, b6D;

    B_002ACCD0();
};

B_002ACCD0::B_002ACCD0()
{
    Model *m = new Model;
    model = m;
    func_0038D2DC(m, func_0038FCC4(GetLoader(), "info_rest_saru", "/static", "ui_static"));
    func_0038D610(m, 4);
    func_0038DA5C(model, 12);
    func_0038E0F4(model, 5);
    func_0038D280(model);

    active = true;
    f40 = 0;
    f50 = 0;
    f10 = 0;
    fC = 0;
    frame = 60.0f;
    f8 = 0;

    nokori = func_0038E4BC(model, "nokori");
    saru[0] = func_0038E4BC(model, "saru0");
    saru[1] = func_0038E4BC(model, "saru1");
    saru[2] = func_0038E4BC(model, "saru2");
    saru[3] = func_0038E4BC(model, "saru3");
    xxx = func_0038E4BC(model, "xxx");
    num[0] = func_0038E4BC(model, "num0");
    num[1] = func_0038E4BC(model, "num1");
    lastFx = func_0038E4BC(model, "lastFx");
    specter = func_0038E4BC(model, "specter");
    func_0038F10C(model, frame);
    f18 = func_0038F340(model, 0);

    func_0038F6A8(model, nokori, 0.0f, 1.0f, 0.0f, 0.0f);
    func_0038F6A8(model, saru[0], 0.0f, 1.0f, 0.0f, 0.0f);
    func_0038F6A8(model, saru[1], 0.0f, 1.0f, 0.0f, 0.0f);
    func_0038F6A8(model, saru[2], 0.0f, 1.0f, 0.0f, 0.0f);
    func_0038F6A8(model, saru[3], 0.0f, 1.0f, 0.0f, 0.0f);

    for (s32 i = 0; i < 4; ++i) {
        s32 *values = offsets;
        values[i] = 7 * i;
    }
    f64 = 0;
    f68 = 0;
    b6C = false;
    b6D = false;
}
