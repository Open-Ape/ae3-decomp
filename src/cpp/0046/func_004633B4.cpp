#include "common.h"

typedef int Vec __attribute__((vector_size(16)));

/* matching device: pack each pair of float words before combining the four lanes. */
static inline Vec vec(f32 x, f32 y, f32 z, f32 w)
{
    Vec xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Name { s128 lo, hi; };

struct Link { u8 pad[0xAC]; u8 active; };

/* The base part of every actor. Field names are inferred from the constructors below. */
struct Actor {
    void *vt;
    u8 pad4[0x75];
    bool started;
    u8 pad7A[0x62];
    void *motion;
    Link *model;
    u8 padE4[0xC];
    s128 position;
};

struct Pillar : Actor {
    u8 pad100[0x30];
    s128 home;
    f32 height;
    u8 pad144[8];
    f32 speed;
};

struct Curtain : Actor { u8 pad100[0x30]; };

struct Music : Actor {
    u8 pad100[0x24];
    s32 track;
    bool enabled, f129, f12A, f12B;
    u8 pad12C[0x14];
};

struct Enemies : Actor {
    u8 pad100[0x50];
    u8 list[0x40];
};

struct Gimmicks : Actor {
    u8 pad100[0x24];
    Pillar *pillars[4];
    Curtain *curtain;
    Music *music;
    void *f13C;
    Enemies *enemies;
    u8 pad144[0xC];
    u8 fly[0x80], reset[0x80];
};

/* The answer to the query fills the four points. */
struct Query { void *vt; u8 pad[0xC]; s128 points[4]; s32 count; };
struct Path { Name name; u8 found; };

extern "C" {
extern u8 D_006308B8[], D_006A4670[], D_006A46B8[], D_006A4700[], D_006A4748[], D_006A4790[];
extern const char D_006BD280[], D_006BD410[], D_006BD420[], D_006BD430[], D_006BD440[], D_006BD448[];
extern const char D_006BD450[], D_006BD468[], D_006BD480[], D_006BD488[], D_006BD490[];
extern void *D_00649D60;
Name func_0035AB88(const char *);
void func_00103AB0(void *, const Name &, Vec, s32);
void *func_00103E60(void *, const char *, const char *);
void func_0010D530(void *);
void func_0010D6D4(void *, void *, const char *, s32);
void func_0046A338(Query *);
void func_0027242C(void *, Query *);
Vec func_0044BD3C(f32, f32, f32, f32);
void func_0010E4CC(void *, void *, const Name &, void *, s32);
void *func_002410F8();
s32 func_0010F894(void *);
void func_00241200(void *, const Name &, s32);
void func_001072A4(Path *, const char *);
s128 func_0010764C(Path *, s32);
void func_00469264(Curtain *);
void func_00469F6C(void *);
void func_00468EF0(void *);
}

static inline void AddMusic(Gimmicks *self)
{
    Music *p = (Music *)::operator new(0x140);
    Name name = func_0035AB88(D_006BD488);
    func_00103AB0(p, name, (Vec)(__int128_t)0, 1);
    p->vt = D_006A46B8;
    p->enabled = true;
    p->f12A = false;
    p->f129 = false;
    p->f12B = false;
    p->track = 0;
    self->music = p;
}

static inline void AddEnemies(Gimmicks *self)
{
    Enemies *p = (Enemies *)::operator new(0x190);
    Name name = func_0035AB88(D_006BD490);
    func_00103AB0(p, name, vec(0.0f, 0.0f, 0.0f, 0.0f), 6);
    p->vt = D_006A4700;
    func_00468EF0(p->list);
    self->enemies = p;
}

extern "C" void func_004633B4(Gimmicks *self)
{
    {
        Vec zero = vec(0.0f, 0.0f, 0.0f, 0.0f);
        Name name = func_0035AB88(D_006BD410);
        func_00103AB0(self, name, zero, 6);
    }
    self->vt = D_006A4670;
    func_0010D530(self->fly);
    func_0010D530(self->reset);
    func_0010D6D4(self->reset, self, D_006BD420, 0);
    func_0010D6D4(self->fly, self, D_006BD430, 0);
    void *world = D_00649D60;
    Query query;
    func_0046A338(&query);
    func_0027242C(world, &query);
    for (s32 i = 0; i < 4; i++) {
        Pillar *p = (Pillar *)::operator new(0x150);
        s128 position = query.points[i];
        Name name = func_0035AB88(D_006BD440);
        func_00103AB0(p, name, func_0044BD3C(0.0f, 0.0f, 0.0f, 0.0f), 6);
        p->vt = D_006A4790;
        p->motion = func_00103E60(p, D_006BD448, D_006BD450);
        self->pillars[i] = p;
        p->home = position;
        p->position = position;
        p->height = 150.0f;
        p->speed = 1.5f;
        p->started = true;
    }
    {
        Curtain *p = (Curtain *)::operator new(0x130);
        Name name = func_0035AB88(D_006BD480);
        func_00103AB0(p, name, func_0044BD3C(0.0f, 0.0f, 0.0f, 0.0f), 6);
        p->vt = D_006A4748;
        Link *model = (Link *)::operator new(0x1F0);
        Name modelName = func_0035AB88(D_006BD468);
        func_0010E4CC(model, p, modelName, D_006308B8, 2);
        p->model = model;
        model->active = 0;
        void *models = func_002410F8();
        Name key = func_0035AB88(D_006BD468);
        func_00241200(models, key, func_0010F894(p->model));
        p->started = true;
        Path path;
        func_001072A4(&path, D_006BD280);
        p->position = func_0010764C(&path, 0);
        func_00469264(p);
        self->curtain = p;
    }
    AddMusic(self);
    void *other = ::operator new(0x440);
    func_00469F6C(other);
    self->f13C = other;
    AddEnemies(self);
}
