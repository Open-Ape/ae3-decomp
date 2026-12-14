#include "common.h"

struct Model {
    f32 *header;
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
s32 func_0038E4BC(Model *, const char *);
void func_0038E0F4(Model *, int);
}

static inline Loader *GetLoader()
{
    if (!D_006A3320)
        D_006A3320 = new Loader;
    return D_006A3320;
}

struct B_002B0F50 {
    Model *model;
    float frame, f8;
    int a, b, face, mask, c;
    bool flag;
    int d, e;
    B_002B0F50();
};

B_002B0F50::B_002B0F50()
{
    Model *m = new Model;
    model = m;
    func_0038D2DC(m, func_0038FCC4(GetLoader(), "ui_swimgauge", "/static", "ui_static"));
    func_0038D610(m, 4);
    func_0038DA5C(model, 4);
    func_0038E0F4(model, 5);
    face = func_0038E4BC(model, "s_face");
    mask = func_0038E4BC(model, "s_mask");
    frame = model->header[2] - 1.0f;
    flag = false;
    a = 0;
    b = 0;
    c = 0;
    d = 0;
    e = 0;
}
