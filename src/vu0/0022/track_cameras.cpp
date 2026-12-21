#include "common.h"

/* matching device: enable VU0 operations with -mvu0-use-vf1-vf31. */
typedef float Vec __attribute__((vector_size(16)));

struct Point;
struct Lane {
    Point *const p;
    const s32 index;
    Lane(Point *p, s32 i) : p(p), index(i) {}
    operator f32() const;
    void operator=(f32) const;
};
struct Point {
    u128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};

extern "C" u128 func_0044BD80(u128, s32, f32);

inline Lane::operator f32() const
{
    u128 t;
    /* matching device: keep the shift latency before extracting a lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void Lane::operator=(f32 f) const
{
    p->q = func_0044BD80(p->q, index, f);
}

/* The byte after the state word marks first entry. */
struct State { s32 unk0; bool active; };
extern "C" {
void func_00254094(s32, f32);
void func_002540E4(s32, u128, u128, u128, f32);
void func_0038BE60(State *, void (*)(void));
extern State D_00647C40;
extern s32 D_00647C50;
extern s32 D_0064943C;
extern Point D_0073B670, D_0073B680, D_0073B690, D_0073B6A0;
}

/* Model and track sizes follow the allocations and frame reads. */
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

struct Track { Model *model; f32 end, time; };
struct VariantTrack : Track { s32 kind; };
struct Single { Model *model; };
struct Result { s32 time, index; };
struct Group { s32 unk0; u32 flags; };
struct Name { u128 part[2]; };
struct Overlay { u8 pad[0x24]; bool active; };

extern "C" {
extern const char D_006E5D90[], D_006E5DA0[], D_006E5DB0[], D_006E5DC8[], D_006E5DE0[];
extern const char D_006E5FD0[], D_006E5FE0[];
extern void *D_006A3320;
extern Result D_00647C58;
extern Track *D_00647C68, *D_00647C6C, *D_00647C70, *D_00647C7C;
extern VariantTrack *D_00647C74;
extern Overlay *D_00647C78;
extern Single *D_00647C80;
extern void *D_00647C84, *D_00647C88;
extern s32 D_0073B660, D_0073B740;
extern s8 D_0073B730, D_0073B738;
extern Point D_0073B750, D_0073B760;
extern bool D_00647C44;
void func_00229F64(void);
void func_0022AAD8(void);
void func_0022AFE8(void);
void func_0022BD10(void);
void func_0022C024(void);
void func_0038D280(Model *);
void func_0038D2DC(Model *, s32);
void func_0038D610(Model *, s32);
void func_0038DA5C(Model *, s32);
void func_0038E0F4(Model *, s32);
void func_0038E364(Model *, s32);
void func_0038EFC8(Model *, f32);
s32 func_0038FCC4(void *, const char *, const char *, const char *);
void *func_004D259C(void);
void func_004EDB48(void *);
void func_004EDE3C(void *, s32);
void func_004ED848(Overlay *);
void func_0026CF50(f32);
s32 func_00362178(Name *);
void func_003622A8(s32, s32);
void func_0038D9CC(Model *, s32);
extern Group **D_00647C64;
extern s8 D_0073B7F8;
extern bool D_0073B800;
extern s32 D_0073B808, D_0073B80C;
extern Name D_006E5FA0;
}

/* matching device: keep model setup in the calling handler. */
static inline __attribute__((always_inline)) void loadModel(Model *&slot, const char *name, bool alternate, bool special, void **loaderSlot)
{
    Model *model = new Model;
    slot = model;
    void *loader;
    if (alternate) {
        loader = func_004D259C();
    } else {
        if (!*loaderSlot)
            *loaderSlot = ::operator new(1);
        loader = *loaderSlot;
    }
    func_0038D2DC(model, func_0038FCC4(loader, name, D_006E5D90, D_006E5DA0));
    func_0038D610(model, 0x11);
    func_0038DA5C(slot, 12);
    func_0038E0F4(slot, 5);
    if (special)
        func_0038E364(slot, 2);
    func_0038D280(slot);
}

/* matching device: keep model setup in the calling handler. */
static inline __attribute__((always_inline)) Track *loadTrack(void **loaderSlot, const char *name, bool special = false)
{
    Track *track = new Track;
    loadModel(track->model, name, false, special, loaderSlot);
    track->end = track->model->header[2] - 1.0f;
    track->time = 0.0f;
    return track;
}

/* matching device: keep model setup in the calling handler. */
static inline __attribute__((always_inline)) VariantTrack *loadVariant(void **loaderSlot)
{
    VariantTrack *track = new VariantTrack;
    loadModel(track->model, D_006E5FE0, false, false, loaderSlot);
    track->end = track->model->header[2] - 1.0f;
    track->time = 0.0f;
    track->kind = 0;
    return track;
}

void func_0022AAD8(void)
{
    if (!D_00647C40.active) {
        D_00647C7C = loadTrack(&D_006A3320, D_006E5DB0);

        Single *item = new Single;
        s32 index = D_00647C58.index;
        loadModel(item->model, D_006E5DC8, true, false, &D_006A3320);
        if (index < 3)
            func_0038EFC8(item->model, (f32)index);
        D_00647C80 = item;

        void *timer = ::operator new(0x40);
        func_004EDB48(timer);
        D_00647C84 = timer;
        void *indicator = ::operator new(0x10);
        func_004EDE3C(indicator, D_00647C58.index);
        D_00647C88 = indicator;

        D_00647C6C = loadTrack(&D_006A3320, D_006E5DE0);
        D_0073B740 = 0;
        D_00647C40.active = true;
    }
    if (!D_0073B730)
        D_0073B730 = 1;
    if (!D_0073B738)
        D_0073B738 = 1;
    D_0073B760 = D_0073B6A0;
    D_0073B750 = D_0073B690;
    D_0073B760[1] = D_0073B6A0[1] + 2.0f;
    s32 camera = D_0064943C;
    /* matching device: construct negative Y from the vf0 constant and vf1. */
    register Vec zero asm("vf0");
    register Vec up asm("vf1");
    Vec down;
    up = __builtin_mips5900_vsub(13, zero, zero, up);
    down = __builtin_mips5900_vsub(15, zero, zero, down);
    up = __builtin_mips5900_vaddbc(2, zero, zero, 8, up);
    down = __builtin_mips5900_vsub(15, down, up, down);
    func_002540E4(camera, D_0073B760.q, D_0073B750.q, (u128)down, 0.0f);
    func_00254094(camera, 60.0f);

    func_0038BE60(&D_00647C40, func_00229F64);
}

static inline void play(Track *track)
{
    func_0038D9CC(track->model, 8);
    func_0038EFC8(track->model, track->time);
}

void func_0022BD10(void)
{
    Point eye, target;
    if (!D_0073B7F8) {
        D_0073B7F8 = 1;
        D_0073B808 = 0;
    }
    if (!D_00647C40.active) {
        D_0073B80C = 0;
        D_0073B800 = false;
        func_0026CF50(0.2f);
        D_00647C40.active = true;
    }
    s32 camera = D_0064943C;
    if (D_00647C50 == 3) {
        eye = D_0073B670;
        target = D_0073B680;
        eye[1] = D_0073B670[1] + 2.0f;
    } else {
        eye = D_0073B6A0;
        target = D_0073B690;
        eye[1] = D_0073B6A0[1] + 2.0f;
    }

    /* matching device: construct negative Y from the vf0 constant and vf1. */
    register Vec zero asm("vf0");
    register Vec up asm("vf1");
    Vec down;
    up = __builtin_mips5900_vsub(13, zero, zero, up);
    down = __builtin_mips5900_vsub(15, zero, zero, down);
    up = __builtin_mips5900_vaddbc(2, zero, zero, 8, up);
    down = __builtin_mips5900_vsub(15, down, up, down);
    func_002540E4(camera, eye.q, target.q, (u128)down, 0.0f);
    func_00254094(camera, 60.0f);

    (*D_00647C64)->flags |= 8;
    play(D_00647C6C);
    if (D_00647C6C->end <= D_00647C6C->time)
        D_00647C6C->time = 0.0f;
    else
        D_00647C6C->time += 1.0f;

    if (D_0073B80C >= 120) {
        if (!D_0073B800) {
            Name name = D_006E5FA0;
            D_0073B808 = func_00362178(&name);
            D_0073B800 = true;
        }
        play(D_00647C68);
        if (D_00647C68->end <= D_00647C68->time)
            D_00647C68->time = 0.0f;
        else
            D_00647C68->time += 1.0f;
    }
    if (D_0073B80C >= 180) {
        func_003622A8(D_0073B808, 1);
        func_0038BE60(&D_00647C40, func_0022AFE8);
    }
    ++D_0073B80C;
}

void func_0022C024(void)
{
    Point eye, target;
    if (!D_00647C44) {
        /* matching device: take the loader address once for the third model. */
        void **loaderSlot = &D_006A3320;
        D_00647C6C = loadTrack(&D_006A3320, D_006E5DE0);
        D_00647C70 = loadTrack(&D_006A3320, D_006E5FD0, true);
        D_00647C74 = loadVariant(loaderSlot);

        Overlay *overlay = (Overlay *)::operator new(0x28);
        func_004ED848(overlay);
        D_00647C78 = overlay;
        D_00647C74->kind = D_0073B660;
        if (D_00647C50 == 2)
            overlay->active = true;
        else
            overlay->active = false;
        D_00647C44 = true;
    }
    s32 camera = D_0064943C;
    Point *eyePtr = &eye;
    if (D_00647C50 == 3) {
        eye = D_0073B670;
        target = D_0073B680;
        (*eyePtr)[1] = D_0073B670[1] + 2.0f;
    } else {
        eye = D_0073B6A0;
        target = D_0073B690;
        (*eyePtr)[1] = D_0073B6A0[1] + 2.0f;
    }

    /* matching device: construct negative Y from the vf0 constant and vf1. */
    register Vec zero asm("vf0");
    register Vec up asm("vf1");
    Vec down;
    /* matching device: move the camera to a0 after the target argument. */
    register s32 handle asm("a0") = camera;
    asm("" : "+r"(handle));
    up = __builtin_mips5900_vsub(13, zero, zero, up);
    down = __builtin_mips5900_vsub(15, zero, zero, down);
    up = __builtin_mips5900_vaddbc(2, zero, zero, 8, up);
    down = __builtin_mips5900_vsub(15, down, up, down);
    func_002540E4(handle, eye.q, target.q, (u128)down, 0.0f);
    func_00254094(camera, 60.0f);

    if (D_00647C50 >= 2 && D_00647C50 <= 4)
        func_0038BE60(&D_00647C40, func_0022AFE8);
    else
        func_0038BE60(&D_00647C40, func_0022BD10);
}
