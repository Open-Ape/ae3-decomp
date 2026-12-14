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
extern const char D_006E5D90[], D_006E5DA0[], D_006E6040[], D_006E6050[], D_006E6058[], D_006E6060[], D_006E6068[],
    D_006E6078[];
s32 func_0038FCC4(Loader *, const char *, const char *, const char *);
void func_0038D2DC(Model *, s32);
void func_0038D610(Model *, s32);
void func_0038DA5C(Model *, s32);
void func_0038E0F4(Model *, s32);
void func_0038D280(Model *);
s32 func_0038E4BC(Model *, const char *);
void func_0038E3D0(Model *, s32, s32);
}

static inline Loader *GetLoader()
{
    if (!D_006A3320)
        D_006A3320 = new Loader;
    return D_006A3320;
}

struct Obj {
    Model *model;
    f32 f4;
    f32 f8;
    s32 ids[3];
    Model *second;
    f32 f1C;
    f32 f20;
    bool f24;
};

extern "C" void func_004ED848(Obj *self)
{
    Model *m = new Model;
    self->model = m;
    func_0038D2DC(m, func_0038FCC4(GetLoader(), D_006E6040, D_006E5D90, D_006E5DA0));
    func_0038D610(m, 0x11);
    func_0038DA5C(self->model, 12);
    func_0038E0F4(self->model, 5);
    func_0038D280(self->model);
    self->f4 = self->model->header[2] - 1.0f;
    self->f8 = 0;
    self->ids[0] = func_0038E4BC(self->model, D_006E6050);
    self->ids[1] = func_0038E4BC(self->model, D_006E6058);
    self->ids[2] = func_0038E4BC(self->model, D_006E6060);

    Model *n = new Model;
    self->second = n;
    func_0038D2DC(n, func_0038FCC4(GetLoader(), D_006E6068, D_006E5D90, D_006E5DA0));
    func_0038D610(n, 0x11);
    func_0038DA5C(self->second, 12);
    func_0038E3D0(self->second, func_0038E4BC(self->second, D_006E6078), 1);
    func_0038E0F4(self->second, 5);
    func_0038D280(self->second);
    self->f24 = false;
    self->f1C = self->second->header[2] - 1.0f;
    self->f20 = 0;
}
