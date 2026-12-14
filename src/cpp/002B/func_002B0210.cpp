#include "common.h"

// Constructor kept twice by retail: base-object copy (C2) at 0x002B0210, complete-object copy (C1) at 0x002B0490.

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
extern const char D_006F69C0[], D_006F69C8[], D_006F6FF8[], D_006F7008[], D_006F7010[], D_006F7018[];
extern const char D_006F7020[], D_006F7030[], D_006F7040[], D_006F7048[];
s32 func_0038FCC4(Loader *, const char *, const char *, const char *);
void func_0038D2DC(Model *, s32);
void func_0038D610(Model *, s32);
void func_0038DA5C(Model *, s32);
void func_0038E0F4(Model *, s32);
void func_0038E2C8(Model *, int, float, float);
void func_0038D950(Model *, int, int, void *);
s32 func_0038E4BC(Model *, const char *);
void func_0038F6A8(Model *, s32, f32, f32, f32, f32);
}

static inline Loader *GetLoader()
{
    if (!D_006A3320)
        D_006A3320 = new Loader;
    return D_006A3320;
}

struct B_002B0210 {
    int f0, f4;
    float f8;
    Model *model;
    int ids[5];
    float f24, f28;
    bool active;
    Model *second;
    float f34, last;

    B_002B0210();
};

B_002B0210::B_002B0210()
{
    Model *m = new Model;
    model = m;
    func_0038D2DC(m, func_0038FCC4(GetLoader(), D_006F6FF8, D_006F69C0, D_006F69C8));
    func_0038D610(m, 4);
    func_0038DA5C(model, 12);
    func_0038E0F4(model, 5);

    ids[0] = func_0038E4BC(model, D_006F7008);
    ids[1] = func_0038E4BC(model, D_006F7010);
    ids[2] = func_0038E4BC(model, D_006F7018);
    ids[3] = func_0038E4BC(model, D_006F7020);
    ids[4] = func_0038E4BC(model, D_006F7030);
    func_0038E2C8(model, ids[1], 0.0f, 1.0f);
    func_0038E2C8(model, ids[3], 0.0f, 1.0f);
    func_0038E2C8(model, ids[4], 0.0f, 1.0f);
    func_0038D950(model, ids[0], (int)D_006F7040, (void *)4);
    func_0038F6A8(model, ids[0], 0.0f, 1.0f, 0.0f, 0.0f);

    Model *n = new Model;
    second = n;
    func_0038D2DC(n, func_0038FCC4(GetLoader(), D_006F7048, D_006F69C0, D_006F69C8));
    func_0038D610(n, 4);
    func_0038DA5C(second, 12);
    func_0038E0F4(second, 5);

    last = second->header[2] - 1.0f;
    f34 = 0;
    f8 = 0;
    f24 = 0;
    f28 = 0;
    f0 = 0;
    f4 = 0;
    active = false;
}
