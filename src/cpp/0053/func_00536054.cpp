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
extern const char D_006F2F28[], D_006F2F30[], D_006F2FC8[], D_006F2FD0[], D_006F2FD8[], D_006F2FE0[], D_006F2FE8[];
s32 func_0038FCC4(Loader *, const char *, const char *, const char *);
void func_0038D2DC(Model *, s32);
void func_0038D610(Model *, s32);
void func_0038DA5C(Model *, s32);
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
    s32 ids[3];
    s32 f10;
    s32 f14;
    f32 f18;
    f32 f1C;
    Model *second;
    f32 f24;
    f32 f28;
};

extern "C" void func_00536054(Obj *self)
{
    self->model = 0;
    Model *m = new Model;
    self->model = m;
    func_0038D2DC(m, func_0038FCC4(GetLoader(), D_006F2FC8, D_006F2F28, D_006F2F30));
    func_0038D610(m, 8);
    func_0038DA5C(self->model, 4);
    func_0038D280(self->model);
    self->ids[0] = func_0038E4BC(self->model, D_006F2FD0);
    self->ids[1] = func_0038E4BC(self->model, D_006F2FD8);
    self->ids[2] = func_0038E4BC(self->model, D_006F2FE0);
    func_0038E3D0(self->model, self->ids[0], 0);
    func_0038E3D0(self->model, self->ids[1], 0);
    self->f14 = 0;
    self->second = 0;
    self->f1C = self->model->header[2] - 1.0f;
    self->f18 = 0;

    Model *n = new Model;
    self->second = n;
    func_0038D2DC(n, func_0038FCC4(GetLoader(), D_006F2FE8, D_006F2F28, D_006F2F30));
    func_0038D610(n, 8);
    func_0038DA5C(self->second, 4);
    func_0038D280(self->second);
    self->f28 = self->second->header[2] - 1.0f;
    self->f24 = 0;
}
