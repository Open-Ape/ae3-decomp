#include "game/entity/boss_bossBase.h"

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

struct boss_Pillar : boss_bossBase {
    u8 pad124[0x130 - 0x124];
    s128 home;
    f32 height;
    u8 pad144[8];
    f32 speed;

    boss_Pillar();
};

struct boss_Curtain : boss_bossBase { boss_Curtain(); };

struct boss_BGMCtrl : boss_bossBase {
    s32 track;
    bool enabled, f129, f12A, f12B;
    u8 pad12C[0x14];

    boss_BGMCtrl();
};

struct boss_EnemyManager_006A4700 : boss_bossBase {
    u8 pad124[0x150 - 0x124];
    u8 list[0x40];

    boss_EnemyManager_006A4700();
};

struct boss_GimmickManager : boss_bossBase {
    boss_Pillar *pillars[4];
    boss_Curtain *curtain;
    boss_BGMCtrl *music;
    void *f13C;
    boss_EnemyManager_006A4700 *enemies;
    u8 pad144[0xC];
    u8 fly[0x80], reset[0x80];

    boss_GimmickManager();
};

/* The answer to the query fills the four points. */
struct Query { void *vt; u8 pad[0xC]; s128 points[4]; s32 count; };
struct Path { Name name; u8 found; };

extern "C" {
extern u8 D_006308B8[], boss_GimmickManager_vtable[], boss_BGMCtrl_vtable[], boss_EnemyManager_006A4700_vtable[], boss_Curtain_vtable[], boss_Pillar_vtable[];
extern const char D_006BD280[], D_006BD410[], D_006BD420[], D_006BD430[], D_006BD440[], D_006BD448[];
extern const char D_006BD450[], D_006BD468[], D_006BD480[], D_006BD488[], D_006BD490[];
extern void *D_00649D60;
Name Octaword_fromText(const char *);
void boss_bossBase_construct_base(void *, const Name &, Vec, s32);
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
void func_00469264(boss_Curtain *);
void boss_LightCtrl_construct(void *);
void func_00468EF0(void *);
}

static inline void AddMusic(boss_GimmickManager *self)
{
    boss_BGMCtrl *p = (boss_BGMCtrl *)::operator new(0x140);
    Name name = Octaword_fromText(D_006BD488);
    boss_bossBase_construct_base(p, name, (Vec)(__int128_t)0, 1);
    *(void **)p = boss_BGMCtrl_vtable;
    p->enabled = true;
    p->f12A = false;
    p->f129 = false;
    p->f12B = false;
    p->track = 0;
    self->music = p;
}

static inline void AddEnemies(boss_GimmickManager *self)
{
    boss_EnemyManager_006A4700 *p = (boss_EnemyManager_006A4700 *)::operator new(0x190);
    Name name = Octaword_fromText(D_006BD490);
    boss_bossBase_construct_base(p, name, vec(0.0f, 0.0f, 0.0f, 0.0f), 6);
    *(void **)p = boss_EnemyManager_006A4700_vtable;
    func_00468EF0(p->list);
    self->enemies = p;
}

extern "C" void boss_GimmickManager_construct(boss_GimmickManager *self)
{
    {
        Vec zero = vec(0.0f, 0.0f, 0.0f, 0.0f);
        Name name = Octaword_fromText(D_006BD410);
        boss_bossBase_construct_base(self, name, zero, 6);
    }
    *(void **)self = boss_GimmickManager_vtable;
    func_0010D530(self->fly);
    func_0010D530(self->reset);
    func_0010D6D4(self->reset, self, D_006BD420, 0);
    func_0010D6D4(self->fly, self, D_006BD430, 0);
    void *world = D_00649D60;
    Query query;
    func_0046A338(&query);
    func_0027242C(world, &query);
    for (s32 i = 0; i < 4; i++) {
        boss_Pillar *p = (boss_Pillar *)::operator new(0x150);
        s128 position = query.points[i];
        Name name = Octaword_fromText(D_006BD440);
        boss_bossBase_construct_base(p, name, func_0044BD3C(0.0f, 0.0f, 0.0f, 0.0f), 6);
        *(void **)p = boss_Pillar_vtable;
        p->scenery = func_00103E60(p, D_006BD448, D_006BD450);
        self->pillars[i] = p;
        p->home = position;
        *(s128 *)&p->origin = position;
        p->height = 150.0f;
        p->speed = 1.5f;
        p->f79 = true;
    }
    {
        boss_Curtain *p = (boss_Curtain *)::operator new(0x130);
        Name name = Octaword_fromText(D_006BD480);
        boss_bossBase_construct_base(p, name, func_0044BD3C(0.0f, 0.0f, 0.0f, 0.0f), 6);
        *(void **)p = boss_Curtain_vtable;
        Link *model = (Link *)::operator new(0x1F0);
        Name modelName = Octaword_fromText(D_006BD468);
        func_0010E4CC(model, p, modelName, D_006308B8, 2);
        p->model = model;
        model->active = 0;
        void *models = func_002410F8();
        Name key = Octaword_fromText(D_006BD468);
        func_00241200(models, key, func_0010F894(p->model));
        p->f79 = true;
        Path path;
        func_001072A4(&path, D_006BD280);
        *(s128 *)&p->origin = func_0010764C(&path, 0);
        func_00469264(p);
        self->curtain = p;
    }
    AddMusic(self);
    void *other = ::operator new(0x440);
    boss_LightCtrl_construct(other);
    self->f13C = other;
    AddEnemies(self);
}
