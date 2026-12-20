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
/* matching device: weak binding keeps the second loader read in the branch delay slot. */
extern Loader *D_006A3320 __attribute__((weak));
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

struct Screen {
    u8 pad[0x20], data[0x40];
    s32 field60, field64, field68, handle;
    Model *model;
};

extern "C" {
extern const char D_006F9758[], D_006F9768[], D_006F9780[];
extern char D_006931D8[];
extern void *D_006981A8;
extern s32 D_006939A8;
void func_00288498(s32, s32, s32);
void func_002BECF4(Model *, void *);
s32 func_0035E404(const char *);
void func_0035E4AC(s32);
f32 func_00367E20(void *, f32);
void func_0035E678(s32, s32);
void func_002BEC24(Screen *);
}

extern "C" s32 func_002BED80(Screen *self)
{
    /* matching device: merge the success and failure results in t6. */
    register s32 result asm("t6");
    func_00288498(16, 4, 8);
    Model *m = new Model;
    self->model = m;
    if (!m) {
        result = -1;
        return result;
    }
    s32 id = func_0038FCC4(GetLoader(), D_006F9758, D_006F9768, D_006F9780);
    if (!id) {
        result = -1;
        return result;
    }
    func_0038D2DC(m, id);
    func_0038D610(m, 16);
    func_0038DA5C(m, 4);
    func_002BECF4(m, self->data);
    self->field60 = -16;
    self->field64 = 1;
    self->field68 = 0;
    self->handle = -1;
    if (D_006931D8[0])
        self->handle = func_0035E404(D_006931D8);
    if (self->handle != -1) {
        func_0035E4AC(self->handle);
        f32 value = func_00367E20(D_006981A8, 1.0f);
        func_0035E678(self->handle, (s32)(value * 100.0f));
    }
    if (!D_006939A8) {
        func_002BEC24(self);
        D_006939A8 = 1;
    }
    result = 0;
    /* matching device: retain t6 up to the shared return. */
    asm("" : "+r"(result));
    return result;
}
