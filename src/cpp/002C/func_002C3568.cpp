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
void func_0038EBB8(Model *, f32, f32);
extern const char D_006FA058[], D_006FA068[];

struct Owner_002C3568 {
    u8 pad[0x20];
    s32 index, field24;
    Model *model;
};

s32 func_002C3568(Owner_002C3568 *self, const char *name, const char *part, s32 mode, f32 x, f32 y, f32 value)
{
    s32 id = func_0038FCC4(GetLoader(), name, D_006FA058, D_006FA068);
    if (!id)
        return -1;
    Model *m = new Model;
    self->model = m;
    if (!m)
        return -1;
    func_0038D2DC(m, id);
    func_0038D610(m, mode);
    func_0038DA5C(m, 4);
    self->index = func_0038E4BC(m, part);
    self->field24 = 0;
    func_0038F5D4(m, self->index, value);
    func_0038EBB8(m, x, y);
    return 0;
}
}
