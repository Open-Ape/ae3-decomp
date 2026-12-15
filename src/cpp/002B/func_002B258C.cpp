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
void func_0038EBB8(Model *, float, float);
}

static inline Loader *GetLoader()
{
    if (!D_006A3320)
        D_006A3320 = new Loader;
    return D_006A3320;
}

struct B_002B258C {
    Model *models[5];
    float end[5], x[5], y[5];
    B_002B258C();
};

B_002B258C::B_002B258C()
{
    for (int i = 0; i < 5; ++i) {
        Model **items = models;
        Model *m = new Model;
        items[i] = m;
        func_0038D2DC(m, func_0038FCC4(GetLoader(), "ui_getyou", "/static", "ui_static"));
        func_0038D610(m, 7);
        func_0038DA5C(items[i], 4);
        func_0038EBB8(items[i], 0.0f, i * 0.08f);
        float *ends = end;
        float *xs = x;
        float *ys = y;
        /* matching device: place the frame in f1 */
        register float frame asm("$f1") = items[i]->header[2];
        asm("" : "+f"(frame));
        ends[i] = frame - 1.0f;
        ys[i] = 0;
        xs[i] = 0;
    }
}
