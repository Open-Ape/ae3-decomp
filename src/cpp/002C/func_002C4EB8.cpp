#include "common.h"

/* Partial layouts inferred from the allocation and field accesses. */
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

extern "C" {
s32 func_0038E4BC(Model *, const char *);
void func_0038F5D4(Model *, s32, f32);
void func_0038E0F4(Model *, s32);
extern const char D_006FA908[], D_006FA8E8[], D_006FA8F8[], D_006FA918[];

struct Owner_002C4EB8 {
    u8 pad[0x30];
    Model *model;
    s32 field34;
};

s32 func_002C4EB8(Owner_002C4EB8 *self, s32 value)
{
    self->model = 0;
    self->field34 = 0x80;
    s32 id = func_0038FCC4(GetLoader(), D_006FA908, D_006FA8E8, D_006FA8F8);
    if (!id)
        return -1;
    Model *m = new Model;
    self->model = m;
    if (!m)
        return -1;
    func_0038D2DC(m, id);
    func_0038D610(m, 4);
    func_0038DA5C(m, 4);
    func_0038E0F4(m, 5);
    func_0038F5D4(m, func_0038E4BC(m, D_006FA918), (f32)value);
    return 0;
}
}
