#include "common.h"

/* Model and track layouts are inferred from the allocation sizes and frame reads. */
struct Header {
    u8 pad0[8];
    f32 endFrame;
};
struct Model {
    Header *header;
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
struct Loader {
    u8 pad;
};

extern "C" {
extern Loader *D_006A3320;
s32 func_0038FCC4(Loader *, const char *, const char *, const char *);
void func_0038D2DC(Model *, s32);
void func_0038D610(Model *, s32);
void func_0038DA5C(Model *, s32);
void func_0038D280(Model *);
}

static inline Loader *GetLoader()
{
    if (!D_006A3320) {
        D_006A3320 = new Loader;
    }
    return D_006A3320;
}

struct Track { Model *model; float frame, end; };
struct Duo { Track first, second; };
extern "C" void func_00528100(void *);
extern "C" void func_00528524(void *);
extern "C" void func_005280E4(Model *);
extern "C" void *func_004D259C();
extern "C" void func_0038BE4C(void *, void (*)());
extern "C" void func_00292988();
extern void *D_00692020, *D_00692028;
extern Duo *D_00692024;
extern Track *D_0069202C;
extern char D_006EFF88[], D_006EFF80[], D_006EFF90[], D_006EFFA0[], D_006EFFA8[], D_00692010[];

extern "C" void func_002929D8()
{
    u32 bytes = 0x44;
    /* matching device: keep the size materialization ahead of the shared address loads. */
    asm("" : "+r"(bytes));
    /* matching device: save ra before the five saved general registers. */
    asm("" ::: "ra");

    void *p = ::operator new(bytes);
    /* matching device: separate the allocation from the first initialization call. */
    while (0) {}
    func_00528100(p);
    D_00692020 = p;
    p = ::operator new(0x158);
    func_00528524(p);
    D_00692028 = p;

    Duo *duo = new Duo;
    Model *m = new Model;
    duo->first.model = m;
    func_0038D2DC(m, func_0038FCC4((Loader *)func_004D259C(), D_006EFF88, D_006EFF80, D_006EFF90));
    func_0038D610(m, 5);
    func_0038DA5C(duo->first.model, 12);
    func_0038D280(duo->first.model);
    duo->first.end = duo->first.model->header->endFrame - 1.0f;
    duo->first.frame = 0;

    m = (Model *)::operator new(sizeof(Model));
    func_005280E4(m);
    duo->second.model = m;
    func_0038D2DC(m, func_0038FCC4((Loader *)func_004D259C(), D_006EFFA0, D_006EFF80, D_006EFF90));
    func_0038D610(m, 5);
    func_0038DA5C(duo->second.model, 12);
    func_0038D280(duo->second.model);
    duo->second.end = duo->second.model->header->endFrame - 1.0f;
    duo->second.frame = 0;
    D_00692024 = duo;

    Track *last = new Track;
    m = new Model;
    last->model = m;
    func_0038D2DC(m, func_0038FCC4(GetLoader(), D_006EFFA8, D_006EFF80, D_006EFF90));
    func_0038D610(m, 4);
    func_0038DA5C(last->model, 4);
    D_0069202C = last;
    func_0038BE4C(D_00692010, func_00292988);
}
