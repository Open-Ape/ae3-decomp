#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

/* matching device: pack scalar pairs in general registers before the final vector pack. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

/* Inferred from the state dispatch, camera calls and message lookups. */
struct Name { u128 lo, hi; };
struct Camera;
struct Pipe;
struct Object {
    virtual void slot0();
    virtual void slot1();
    virtual Pipe *find(s128);
};
struct Actor {
    u8 pad[0x60];
    s32 state;
    u8 gap64[8];
    f32 delay;
    u8 gap70[8], paused, gap79[0x67];
    void *model;
    u8 gapE4[12];
    s128 position, facing;
    u8 gap110[0x20], transform[0x6C];
    s32 mode;
    u8 gap1A0[6], active, gap1A7, clip[8], control[0x3E0];
    void *child;
    u8 gap594[12];
    s128 offset;
    Camera *camera;
    u8 gap5B4[0x3C];
    u8 *owner;
    u8 gap5F4[0x1AC];
    s128 start;
    f32 duration;
    u8 gap7B4[12];
    s128 end;
    Vec velocity;
    u8 gap7E0[4];
    f32 level, weight, elapsed, delta;
};
struct Request {
    Name header, names[4];
    f32 values[3];
};
struct Frame {
    Name child, warp, key;
    Request request;
    s32 first, second;
};

extern "C" {
extern const char D_006BE858[], D_006BE998[], D_006BE9B0[], D_006BE9C8[], D_006BEB90[];
extern const char D_006BF1D0[], D_006BF1D8[], D_006BF1E8[], D_006BF200[], D_006BF208[];
extern const char D_006BF210[], D_006BF218[], D_006BF228[], D_006BF238[], D_006BF248[];
extern const char D_006BF258[], D_006BF268[], D_006BF278[], D_006BF290[], D_006BF2A0[];
extern const char D_006BF2B8[], D_006BF2D0[], D_006BF2E8[], D_006BF300[], D_006BF318[];
extern const char *D_006A4BD8[], *D_006A4BE0[];
extern u8 D_00630C68[];
extern const s128 D_006BF1A0;
extern const Name D_006BF1B0;
void func_001043E8(Actor *, s32, u8);
void func_00104470(Actor *, s32);
void func_00105378(void *);
void func_00105FD4(s128);
void func_00107B3C(Camera *, const char *, const char *);
void boss_Util_MotionCamera_construct(Camera *, const char **, s32, const char *);
void func_00107E28(Camera *, s32);
void func_0010857C();
void func_001085B4();
void func_00108990(const char *, f32);
s32 func_00108AB8();
void func_0010AD6C(void *, u8);
void func_0010B1F0(s32);
void func_0010B208();
void func_0010B2AC(void *, const char *);
void func_0010B334(void *);
s32 func_0010B37C(void *);
s32 func_0010BC3C();
void func_0010BC58();
void func_0010BCD0();
void func_0010CD64(void *, f32);
void func_0010CD9C(void *);
void func_0010E4CC(void *, Actor *, const Name &, void *, s32);
void func_0010EFE0(void *, const char *);
f32 func_0010F7A8(void *, s32, f32);
s32 func_00112CC4();
void func_00202DE8(f32, f32);
void func_00207F90(void *);
void func_0020AD90(s32 *, s32, s32, s32, s32);
void entities_killKinds(s32);
Object *entities_find_0020B130(const Name &);
void func_0026CC74(s32);
void func_0026CCC0();
void func_0026CCF0(f32);
void func_0026CD6C(f32);
void func_0027651C(void *, s32);
f32 func_002773D4(void *, s32, s32);
void func_0027F0BC(void *);
void *func_00281870();
void *func_00281994(void *);
void Octaword_fromText(Name *, const char *);
void *BarEntity_create(const Request &);
void MessagePipe_send(Pipe *, const Name &);
void func_0037D93C(Pipe *, const char *);
void func_004748D0(Request *);
}

static inline void Hide(Name &key, const char *name)
{
    Octaword_fromText(&key, name);
    if (Object *obj = entities_find_0020B130(key))
        func_0037D93C(obj->find(D_006BF1A0), D_006BF290);
}

static inline void EnableWarp(Name &key, const char *name, Name &message)
{
    Octaword_fromText(&key, name);
    if (Object *obj = entities_find_0020B130(key)) {
        if (Pipe *pipe = obj->find(D_006BF1A0)) {
            message = D_006BF1B0;
            MessagePipe_send(pipe, message);
        }
    }
}

static inline void SetName(Name &dst, Name &key, const char *name)
{
    Octaword_fromText(&key, name);
    dst = key;
}

/* matching device: inline the shared ending at both sites to keep the distinct exit paths. */
static inline __attribute__((always_inline)) void Finish(Actor *p, Frame &f, bool skip)
{
    func_00202DE8(1.0f, 0.33f);
    func_0026CCC0();
#ifndef VERSION_SCPS_15096
    if (skip)
        func_0026CD6C(0.3f);
#endif
    func_00105378(p->transform);
    func_0010BC58();
    func_00104470(p, 1);
#ifndef VERSION_SCPS_15096
    if (!skip)
        p->position = Pack(0, 0, 0, 0);
#endif
    func_00105FD4(Pack(0, 0, -80, 0));
    func_00108990(D_006BF1D8, skip ? 0.8f : 0.0f);
    p->delay = 1.2f;
    func_004748D0(&f.request);
    SetName(f.request.names[0], f.key, D_006BF1D0);
    SetName(f.request.names[1], f.key, D_006BF1D0);
    SetName(f.request.names[2], f.key, D_006BF1E8);
    SetName(f.request.names[3], f.key, D_006BEB90);
    BarEntity_create(f.request);
    if (skip) {
        func_0010B208();
        func_001085B4();
    }
    func_0027651C(p->model, 0);
    func_0010AD6C(p->control, 0);
    if (skip)
        p->position = Pack(0, 1000, 0, 0);
    func_0010CD9C(p->owner + 0xB60);
    if (skip) {
        func_0010CD9C(p->owner + 0x2330);
    } else {
        func_0010B208();
        func_001085B4();
    }
}

/* matching device: -mvu0-use-vf1-vf31 keeps the child motion on VU0. */
extern "C" void func_0046F8CC(Actor *p)
{
    Frame f;
    s32 state = -1;
    if (!p->paused && !(p->delay > 0.0f))
        state = p->state;
    switch (state) {
    case 0:
        if (!func_00108AB8()) {
            func_001043E8(p, 0, 1);
            return;
        }
        func_0026CCF0(0.5f);
        func_0010BCD0();
        func_00207F90(p->transform);
        func_00104470(p, 1);
        p->delay = 0.5f;
        break;
    case 1:
        switch (func_00112CC4()) {
        case 0:
            func_0010B2AC(p->clip, D_006BF208);
            break;
        case 1:
            func_0010B2AC(p->clip, D_006BF200);
            break;
        }
        func_00104470(p, 1);
        func_0020AD90(&f.first, 4, 0, 0, 0);
        entities_killKinds(f.first);
        break;
    case 2:
#ifdef VERSION_SCPS_15096
        p->active = 0;
#else
        p->active = 1;
#endif
        if (func_0010B37C(p->clip)) {
            func_00104470(p, 1);
            func_0010857C();
        }
        break;
    case 3: {
        func_0026CD6C(0.5f);
        if (!p->child) {
            void *child = ::operator new(0x1F0);
            Octaword_fromText(&f.child, D_006BF1E8);
            func_0010E4CC(child, p, f.child, D_00630C68, 1);
            p->child = child;
            func_0010EFE0(child, D_006BE858);
            s128 start = Pack(0, 40, 0, 0);
            s128 end = Pack(0, 0, 0, 0);
            p->start = start;
            p->end = end;
            p->duration = 2;
            Vec diff = __builtin_mips5900_vsub(15, (Vec)end, (Vec)start, (Vec)end);
            p->velocity = __builtin_mips5900_vmulf(15, diff, 0.5f, diff);
        }
        p->offset = Pack(0, 0, 0, 0);
        func_00202DE8(0.4f, 0.33f);
        func_00104470(p, 1);
        switch (func_00112CC4()) {
        case 0: {
            func_0010BCD0();
            Camera *camera = (Camera *)::operator new(0xF0);
            boss_Util_MotionCamera_construct(camera, D_006A4BD8, 2, D_006BF218);
            p->camera = camera;
            func_0010EFE0(p->model, D_006BE998);
            func_0010CD64(p->owner + 0xB60, 10.66f);
            p->delay = 14.0f;
            EnableWarp(f.warp, D_006BF228, f.key);
            func_0010CD64(p->owner + 0x2330, 10.6f);
            func_0010B1F0(0);
            break;
        }
        case 1: {
            func_0010BCD0();
            Camera *camera = (Camera *)::operator new(0xF0);
            func_00107B3C(camera, D_006BF258, D_006BF248);
            p->camera = camera;
            func_0010EFE0(p->model, D_006BE9B0);
            func_0027F0BC(func_00281994(func_00281870()));
            func_0010CD64(p->owner + 0xB60, 12.0f);
            p->delay = 14.5f;
            EnableWarp(f.warp, D_006BF268, f.child);
            func_0010CD64(p->owner + 0x2330, 12.0f);
            Hide(f.key, D_006BF278);
            Hide(f.key, D_006BF2A0);
            Hide(f.key, D_006BF2B8);
            Hide(f.key, D_006BF2D0);
            Hide(f.key, D_006BF278);
            Hide(f.key, D_006BF2E8);
            Hide(f.key, D_006BF300);
            Hide(f.key, D_006BF318);
            break;
        }
        case 2: {
            Camera *camera = (Camera *)::operator new(0xF0);
            boss_Util_MotionCamera_construct(camera, D_006A4BE0, 3, D_006BF238);
            p->camera = camera;
            func_0010EFE0(p->model, D_006BE9C8);
            p->delay = 7.5f;
            break;
        }
        }
        func_00107E28(p->camera, 1);
        func_00108990(D_006BF210, 0);
        p->facing = Pack(0, 0, 1, 0);
        p->position = Pack(0, 0, 0, 0);
        func_00105FD4(Pack(0, 0, 80, 0));
        func_0026CC74(0);
        p->mode = 0;
        func_0020AD90(&f.second, 4, 0, 0, 0);
        entities_killKinds(f.second);
        p->weight = 1;
        p->elapsed = 0;
        p->delta = -p->level;
        func_0010CD9C(p->owner + 0x540);
        func_0010CD9C(p->owner + 0x620);
        break;
    }
    case 4:
        Finish(p, f, false);
        break;
    case 5:
        break;
    }
    if (func_0010BC3C() && p->state != 5 && p->state >= 3) {
        p->start = Pack(0, 0, 0, 0);
        p->duration = 0;
        func_0010F7A8(p->model, 0, func_002773D4(p->model, 0, 0));
        func_0010B334(p->clip);
        func_0010CD9C(p->owner + 0x2330);
        Finish(p, f, true);
    }
}
