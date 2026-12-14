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

}

static inline Loader *GetLoader()
{
    if (!D_006A3320)
        D_006A3320 = new Loader;
    return D_006A3320;
}

struct B_002B3104 {
    Model *model;
    float frame;
    B_002B3104();
};

B_002B3104::B_002B3104()
{
    Model *m = new Model;
    model = m;
    func_0038D2DC(m, func_0038FCC4(GetLoader(), "info_freeplay", "/static", "ui_static"));
    func_0038D610(m, 7);
    func_0038DA5C(model, 4);
    frame = model->header[2] - 1.0f;
}
