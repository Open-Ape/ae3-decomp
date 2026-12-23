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

/* Layout inferred from the state machine, transform calls and three sets of tracks. */
struct Name { u128 lo, hi; };
struct Matrix { s128 row[4]; };
struct Camera;
struct Actor;
struct ActorTable {
    void *slots[11];
    void (*matrix)(Matrix *, Actor *);
};
struct Track {
    s128 start;
    f32 time;
    u8 gap14[12];
    Vec end;
    Vec velocity;
    u8 gap40[16];
};
struct Effect { u8 data[0xE0]; };
struct Actor {
    ActorTable *vt;
    u8 pad[0x5C];
    s32 state;
    u8 gap64[8];
    f32 delay;
    u8 gap70[8], paused, gap79[2], flag, gap7C[0x64];
    void *model;
    u8 gapE4[12];
    s128 position;
    u8 gap100[0x30];
    void *other;
    u8 gap134[12], transform[0x220];
    Effect source, lift, first[3], second[3];
    u8 gapA60[0x440], effectEA0[0xA80], effect1920[0x80], effect19A0[0x784];
    f32 level, duration, elapsed, rate;
    u8 gap2134[0x1C];
    Track track[3];
    u8 gap2240[0xB54];
    Camera *camera;
    u8 gap2D98[0x18];
    s128 center;
    f32 angle;
    u8 gap2DC4[12];
    s128 radius;
};

struct Target {
    virtual void slot0();
    virtual void slot1();
    virtual void set(s32, s32);
};
struct Manager {
    virtual void slot0();
    virtual void slot1();
    virtual Target *find(s128);
};
struct Frame {
    union { Name key; char buffer[32]; };
    Name name;
    Matrix matrix, scratch;
};

extern "C" {
extern const char D_006C00F0[], D_006C0A48[], D_006C0A58[], D_006C00C8[];
extern const char D_006BFDA0[], D_006C0A68[], D_006C08D0[], D_006BF9E0[];
extern s128 D_006C0940;
extern u8 D_00698E48[];
void func_001043E8(Actor *, s32, u8);
void func_00104470(Actor *, s32);
f32 func_001044B8(Actor *, s32);
void func_00105378(void *);
void func_00107B3C(Camera *, const char *, const char *);
void func_00107FC0(Camera *);
void func_00107FDC(Camera *, const Matrix &);
s128 func_00108830();
void func_00108990(const char *, f32);
void func_0010BC58();
void func_0010BCD0();
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_0010CD9C(void *);
void func_0010D080(void *, s128);
void func_0010EFE0(void *, const char *);
void func_00207F90(void *);
Actor *entities_find_0020B130(const Name &);
Manager *getPlayer();
void func_0027651C(void *, s32);
void Octaword_fromText(Name *, const char *);
f32 fastSin(f32);
f32 fastCos(f32);
f32 func_0036F548(void *, f32, f32);
void func_00441F40(Matrix *);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_00468E24(const Matrix *, s128);
s128 func_0047DACC(s128, f32);
void boss_FakeSpecter_construct(void *, s32, s32);
int sprintf(char *, const char *, ...);
}

static inline Actor *Find(Name &name, const char *text)
{
    Octaword_fromText(&name, text);
    return entities_find_0020B130(name);
}

static inline void RotateY(Matrix &out, Matrix &m, f32 angle)
{
    func_00441F40(&m);
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 x = func_0044BD3C(c, 0, -s, 0);
    s128 y = func_0044BD3C(0, 1, 0, 0);
    s128 z = func_0044BD3C(s, 0, c, 0);
    s128 w = func_0044BD3C(0, 0, 0, 1);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    out = m;
}

/* matching device: -mvu0-use-vf1-vf31 keeps the track arithmetic on VU0.
   -fno-live-range keeps the first update loop index in s0. */
extern "C" void func_0047AAB8(Actor *p)
{
    Frame frame;
    s32 state = -1;
    if (!p->paused && !(p->delay > 0.0f))
        state = p->state;
    switch (state) {
    case 0:
        if (Actor *field = Find(frame.name, D_006C00F0))
            func_001043E8(field, 8, 1);
        func_00104470(p, 1);
        p->delay = 0.1f;
        break;
    case 1: {
        getPlayer()->find(D_006C0940)->set(1, 0);
        func_00207F90(p->transform);
        func_0010BCD0();
        Camera *cam = (Camera *)::operator new(0xF0);
        func_00107B3C(cam, D_006C0A58, D_006C0A48);
        p->camera = cam;
        p->vt->matrix(&frame.matrix, p);
        func_00107FDC(p->camera, frame.matrix);
        func_00108990(D_006C00C8, 0);
        func_0010EFE0(p->model, D_006BFDA0);
        func_0010EFE0(p->other, D_006BFDA0);
        func_0010CD64(&p->lift, 1.0f);
        Vec rise = (Vec)Pack(0, 20, 0, 0);
        func_0010D080(&p->lift, (s128)__builtin_mips5900_vadd(15, (Vec)p->position, rise, rise));
        func_00104470(p, 1);
        p->delay = 1.5f;
        func_0010CD14(p->effectEA0);
        p->flag = 0;
        break;
    }
    case 2:
        p->duration = 0.5f;
        p->elapsed = 0;
        p->rate = -p->level / p->duration;
        func_00104470(p, 1);
        p->delay = 0.5f;
        break;
    case 3:
        func_00108990(D_006C0A68, 0.5f);
        func_00104470(p, 1);
        func_00107FC0(p->camera);
        func_00105378(p->transform);
        func_0010BC58();
        if (Actor *field = Find(frame.key, D_006C00F0))
            func_001043E8(field, 9, 1);
        p->center = func_00108830();
        p->angle = func_0036F548(D_00698E48, 0, 100);
        for (s32 i = 0; i < 3; ++i) {
            Track *entry = &p->track[i];
            entry->start = p->position;
            entry->time = 0;
            RotateY(frame.matrix, frame.scratch, i * 2.09439492f + p->angle * 0.2f);
            Vec delta = (Vec)func_00468E24(&frame.matrix, p->radius);
            delta = __builtin_mips5900_vmulf(15, delta, 2.0f, delta);
            Vec point = __builtin_mips5900_vadd(15, (Vec)p->center, delta, delta);
            p->track[i].end = (Vec)func_0047DACC((s128)point, 10.0f);
            p->track[i].time = 0.5f;
            Vec diff = __builtin_mips5900_vsub(15, p->track[i].end, (Vec)p->track[i].start, point);
            p->track[i].velocity = __builtin_mips5900_vmulf(15, diff, 2.0f, diff);
            func_0010CD14(&p->second[i]);
        }
        func_0027651C(p->model, 0);
        func_0027651C(p->other, 0);
        func_0010CD9C(&p->source);
        func_0010CD14(p->effect1920);
        break;
    case 4:
        for (s32 i = 0; i < 3; ++i) {
            Track *track = &p->track[i];
            func_0010D080(&p->second[i], track->start);
        }
        if (func_001044B8(p, 1) > 0.5f) {
            for (s32 i = 0; i < 3; ++i) {
                func_0010CD14(&p->first[i]);
                Track *track = &p->track[i];
                func_0010D080(&p->first[i], track->start);
                func_0010CD9C(&p->second[i]);
            }
            func_00104470(p, 1);
            p->delay = 0.3f;
        }
        break;
    case 5:
        p->position = p->track[0].start;
        for (s32 i = 0; i < 3; ++i) {
            boss_FakeSpecter_construct(::operator new(0x740), i, i == 0);
            Track *track = &p->track[i];
            s128 pos = track->start;
            sprintf(frame.buffer, D_006C08D0, i);
            if (Actor *child = Find(frame.name, frame.buffer))
                child->position = pos;
        }
        func_0010CD14(p->effect19A0);
        func_001043E8(p, 6, 1);
#ifndef VERSION_SCPS_15096
        func_0010EFE0(p->model, D_006BF9E0);
        func_0010EFE0(p->other, D_006BF9E0);
#endif
        break;
    }
}
