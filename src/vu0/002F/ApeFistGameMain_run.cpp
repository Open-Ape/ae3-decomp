/* matching device: -mvu0-use-vf1-vf31 for the vectors. */
/* The main step function of the "apefist" minigame. */
#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the homogeneous row and unit basis. */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4sf xy, zw;
    /* matching device: pack the scalar lanes without a memory round trip; the halves are float vectors. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, (v4si)xy));
}

struct Vec4;

/* A lane of a vector: the read shifts it down. */
struct ElemRef {
    Vec4 *p;
    s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    f32 read(s32 shift) const;
    operator f32() const { return read(i * 4); }
};

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline f32 ElemRef::read(s32 shift) const
{
    u128 t;
    /* matching device: retain the EE shift latency and extract the low float word. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(shift), "r"(p->q));
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Step;
struct Name {
    s128 a, b;
};
struct Pad {
    u8 pad[0x10];
};
struct Buttons {
    s32 held;
    u8 pad4[0x14];
};
/* A menu: up to 32 animated layers. */
struct Layers {
    s32 group[32];
    s32 state[32];
    s32 flags[32];
    s32 index[32];
    f32 scale[32];
    f32 time[32];
    f32 next[32];
    f32 end[32];
    s32 a[32];
    s32 b[32];
    void setState(s32 i, s32 v) { state[i] = v; }
    void setTime(s32 i, f32 v) { time[i] = v; }
};
struct Menu {
    s32 key;
    Layers layers;
    s32 pad504;
};
struct Snd {
    u8 pad0[0x10];
    Name name;
    s32 handle;
    bool playing;
    f32 volume;
    u8 pad3C[0x44 - 0x3C];
    bool f44;
};
/* A playing field: its model and where it stands. */
struct Field {
    char name[0x40];
    s32 id;
    Vec4 position;
    Vec4 rotation;
    f32 size;
};
/* A camera move between two points and the demo scenes that use it. */
struct Shot {
    s32 field, unk4, unk8;
    f32 speed;
    Vec4 view[2];
    const char *scenes[4];
};
struct Character {
    u8 pad[0x88];
};
extern "C" {
void ApeFistPlayer_construct(void *) throw();
void ApeFistComputer_construct(void *) throw();
}
/* One of the two fighters. */
struct Fighter {
    virtual ~Fighter();
    virtual void init(s32 side, s32 model, Character *character, Field *field);
    u8 pad4[0x244 - 4];
    f32 life;
    u8 pad248[0x290 - 0x248];
    Fighter *opponent;
    void setLife(f32 v)
    {
        if (v < 0.0f)
            v = 0.0f;
        /* matching device: one more use of the clamped value gives it the first float register. */
        __asm__("" : "+f"(v));
        life = v;
    }
};
// The storage of the two kinds of fighter; the constructors are not part of this file.
struct Player {
    u8 pad[0x2D80];
    Player() { ApeFistPlayer_construct(this); }
};
struct Computer {
    u8 pad[0x2D70];
    Computer() { ApeFistComputer_construct(this); }
};
struct Sub {
    s32 f4;
    u8 pad8[0x74 - 8];
    u32 color[4];
    u8 pad84;
    u8 f85;
};
struct Sprite {
    s32 f0;
    Sub sub;
};
struct Mode {
    s32 players;
};
struct Obj {
    u8 pad0[0x23C];
    Menu menu;
    Menu arrows;
    u8 padC4C[0xC50 - 0xC4C];
    v4si eye;
    v4si target;
    u8 padC70[0xCA0 - 0xC70];
    s32 keys[2];
    s32 models[2];
    Fighter *fighters[2];
    s32 monitors[2];
    void *loader;
    Mode *mode;
    u8 padCC8[8];
    Matrix place;
    u8 padD10[0xD20 - 0xD10];
    s32 fD20;
    u8 padD24[4];
    s32 needed;
    s32 wins[2];
    s32 characters[2];
    s32 stage;
    s32 loaded;
    s32 fD44;
    s32 shot;
    s32 page;
    s32 finished;
    Snd *snd;
    u8 padD58[4];
    Sprite *sprite;
    u8 padD60[0xE34 - 0xD60];
    s32 monitor;
    void Round(Step *) __asm__("ApeFistGameMain_runRound");
};
typedef void (Obj::*Handler)(Step *);

extern "C" {
extern s32 D_00695450[];
extern f32 D_00695458[];
extern Field D_00695470[5];
extern s32 D_006956F0[];
extern Shot D_00695720[3];
extern Character D_006957E0[];
extern s32 game_buildKind;
extern Buttons pads_states[];
extern u8 gameRandom[];
extern u8 playerStatus[];
extern Pad menuKeys[];
extern void *D_0064943C;
extern const Name D_007020A0;
extern const Name D_007020C0;
/* matching device: several prototypes below differ from the definitions elsewhere. spriteLayers_findTexture, spriteLayers_addTexture,
   TaskList_find and ApeFistGameMain_unloadRound take the arguments that the calls here pass, Variables_setNumber, text_create and
   ApeFistGameMain_addTask take the name or handler as a class passed by address, vectors are s128/u128, flags are s32 or bool,
   MenuKeys_get returns a pointer and SHandle_h2p returns the object's address. */
u32 Task_getStep(Step *);
void Task_pushStep(Step *, s32, s32);
void Task_setStep(Step *, s32);
void Task_nextStep(Step *);
void Task_popStep(Step *);
s32 TaskList_find(Obj *, const char *);
void TaskList_deleteAll(Obj *);
void *ApeFistGameMain_addTask(Obj *, const char *, Handler, s32);
bool spriteLayers_create(s32, s32, s32);
void spriteLayers_delete(s32);
s32 spriteLayers_addTexture(s32, const char *);
s32 spriteLayers_findTexture(s32, const char *);
Sprite *spriteLayers_newSprite(s32);
void Sprite_setTexture(Sprite *, s32, s32, s32);
void Sprite_setRect(Sprite *, f32, f32, f32, f32);
void Sprite_setPriority(Sprite *, s32, s32);
void GameLayoutSet_load(Menu *, s32, s32, const char *, const char *, const char *);
void GameLayoutSet_takePicture(Menu *, s32, s32, const char *);
void GameLayoutSet_clear(Menu *);
void GameLayoutSet_update(Menu *);
s32 Random_int(void *, s32, s32);
s32 SHandle_isAlive(s32);
void *SHandle_h2p(s32);
void CTask_kill(void *);
s32 text_create(const char *, const char *, const Name &);
void TextLabel_setStays(void *, s32);
void TextLabel_setInstant(void *, s32);
void TextLabel_setFadesIn(void *, s32);
void TextLabel_setScreenPlace(void *, s128);
void bgm_stop(s32, s32);
void bgm_unload(s32);
s32 bgm_load(const char *, s32);
void bgm_play(s32);
void bgm_setVolume(s32, f32);
/* matching device: throw() here and on SceneCamera_lookAt keeps exception tables out of the function. */
Name Octaword_fromText(const char *) throw();
s32 sound_play(const Name &);
void *getGameValues();
s32 Variables_getNumber(void *, const Name &);
void Variables_setNumber(void *, const Name &, s32);
void PlayerStatus_addChips(void *, s32);
void MonkeyPacks_release(void *, s32);
void sceneCollision_deleteAll();
void *getSceneManager();
void SceneManager_remove(void *, Name *);
void SceneManager_create(void *, Name *);
void *MenuKeys_get(Pad *, s32);
void MenuMusic_fadeTo(void *, f32, f32);
void screenFade_fromBlack(f32);
void screenFade_toBlack(f32);
void screenFade_fromWhite(f32);
void screenFade_toWhite(f32);
s32 screenFade_isBusy();
void SceneCamera_lookAt(void *, u128, u128, u128, f32) throw();
void ApeFistGameMain_unloadRound(Obj *, s32);
void ApeFistGameMain_loadRound(Obj *);
void ApeFistGameMain_unloadArena(Obj *, s32);
void ApeFistGameMain_loadArena(Obj *);
void ApeFistGameMain_showNames(Obj *, u8);
s128 simd_Vector_make(f32, f32, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void ApeFistGameMain_run(Obj *self, Step *step);
}

struct Vector {
    v4sf value;
    Vector(v4sf v) : value(v) {}
    ~Vector() {}
    operator u128() const { return (u128)value; }
};

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline Matrix Translate(Vec4 t)
{
    Matrix m;
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t.q, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 r1 = (u128)__builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.r[3].q = Q(w);
    m.r[1].q = r1;
    m.r[0].q = Q(r0);
    m.r[2].q = Q(r2);
    return Matrix(m);
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f);
    u128 r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 r2 = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix RotX(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f);
    u128 r1 = simd_Vector_make(0.0f, c, s, 0.0f);
    u128 r2 = simd_Vector_make(0.0f, -s, c, 0.0f);
    u128 r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix RotZ(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, s, 0.0f, 0.0f);
    u128 r1 = simd_Vector_make(-s, c, 0.0f, 0.0f);
    u128 r2 = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
    u128 r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline bool operator==(const Name &a, const Name &b)
{
    return sameName(a.a, b.a) && sameName(a.b, b.b);
}
static inline bool operator!=(const Name &a, const Name &b)
{
    return !(a == b);
}

static inline s32 Held(s32 held, s32 mask)
{
    return held & mask;
}

static inline bool IsLocked(u8 value)
{
    return value != 1;
}
static inline void Unlock(const char *key)
{
    Variables_setNumber(getGameValues(), Octaword_fromText(key), 1);
}

// Replaces the background music without starting it.
static inline void Close(Snd *s)
{
    if ((u8)SHandle_isAlive(s->handle)) {
        bgm_stop(s->handle, 0);
        bgm_unload(s->handle);
        s->name = Octaword_fromText("");
    }
}

static inline void Load(Snd *s, const char *bgm)
{
    Close(s);
    s->playing = 0;
    s->f44 = 0;
    s->name = Octaword_fromText(bgm);
    s->handle = bgm_load(bgm, 1);
    s->volume = 1.0f;
}

static inline void SetView(Obj *self, const Vec4 &eye, const Vec4 &target)
{
    self->eye = (v4si)eye.q;
    self->target = (v4si)target.q;
}

static inline void Start(Snd *s)
{
    bgm_play(s->handle);
    bgm_setVolume(s->handle, s->volume);
    s->playing = 1;
}

static inline void Drop(const s32 &monitor)
{
    if ((u8)SHandle_isAlive(monitor)) {
        CTask_kill(SHandle_h2p(monitor));
    }
}

// Replaces the monitor by the one for the current page of the current scene.
static inline void Show(Obj *self)
{
    Drop(self->monitor);
    self->monitor =
        text_create("monitor", D_00695720[self->shot].scenes[self->page], Octaword_fromText("minigame_manual"));
    TextLabel_setStays(SHandle_h2p(self->monitor), 1);
    TextLabel_setInstant(SHandle_h2p(self->monitor), 1);
    TextLabel_setFadesIn(SHandle_h2p(self->monitor), 0);
    TextLabel_setScreenPlace(SHandle_h2p(self->monitor), MakeVec4(0.125f, 0.2f, 0.0f, 1.0f));
}

void ApeFistGameMain_run(Obj *self, Step *step)
{
    switch (Task_getStep(step)) {
    case 0:
        self->finished = 0;
        self->needed = D_00695450[Variables_getNumber(getGameValues(), Octaword_fromText("apefist_round"))];
        self->wins[0] = 0;
        self->wins[1] = 0;
        self->fD20 = 0;
        if (self->mode->players == 1) {
            self->characters[0] = 2;
            self->characters[1] = 3;
            self->stage = D_006956F0[3];
        } else {
            self->stage = Random_int(gameRandom, 0, 4);
            // Holding a shoulder button selects the stage.
            if (game_buildKind == 0) {
                for (s32 i = 0; i < self->mode->players; i++) {
                    s32 held = pads_states[i].held;
                    bool first = Held(held, 0x400) != 0;

                    if (first && Held(held, 0x800)) {
                        self->stage = 4;
                        break;
                    }
                    s32 second = held & 0x800;
                    if (first) {
                        self->stage = 0;
                        break;
                    }
                    if (second) {
                        self->stage = 1;
                        break;
                    }
                    if (Held(held, 0x2000)) {
                        self->stage = 2;
                        break;
                    }
                    if (Held(held, 0x4000)) {
                        self->stage = 3;
                        break;
                    }
                }
            }
            self->characters[0] = 0;
            self->characters[1] = 1;
        }
        spriteLayers_create(2, 0x40, 0);
        spriteLayers_create(3, 0x40, 2);
        spriteLayers_create(4, 0x40, 0);
        spriteLayers_addTexture(3, "menu_back");
        GameLayoutSet_load(&self->menu, 0, 3, "/minigame/apefist/static", "ui", "af_gauge");
        self->menu.layers.state[0] = 0;
        GameLayoutSet_takePicture(&self->menu, 1, 0, "play1_black");
        GameLayoutSet_takePicture(&self->menu, 2, 0, "play2_black");
        GameLayoutSet_takePicture(&self->menu, 3, 0, "play1_gray");
        GameLayoutSet_takePicture(&self->menu, 4, 0, "play2_gray");
        GameLayoutSet_takePicture(&self->menu, 5, 0, "play_2p");
        self->menu.layers.setTime(5, 0.0f);
        GameLayoutSet_takePicture(&self->menu, 6, 0, "figure_center_01");
        self->menu.layers.setTime(6, 9.0f);
        GameLayoutSet_takePicture(&self->menu, 7, 0, "figure_center_02");
        self->menu.layers.setTime(7, 9.0f);
        GameLayoutSet_takePicture(&self->menu, 8, 0, "figure_sl_01");
        self->menu.layers.setTime(8, 0.0f);
        GameLayoutSet_takePicture(&self->menu, 9, 0, "figure_sl_02");
        self->menu.layers.setTime(9, 0.0f);
        GameLayoutSet_takePicture(&self->menu, 10, 0, "win_l");
        GameLayoutSet_takePicture(&self->menu, 11, 0, "figure_sr_01");
        self->menu.layers.setTime(11, 0.0f);
        GameLayoutSet_takePicture(&self->menu, 12, 0, "figure_sr_02");
        self->menu.layers.setTime(12, 0.0f);
        GameLayoutSet_takePicture(&self->menu, 13, 0, "win_r");
        GameLayoutSet_takePicture(&self->menu, 14, 0, "hel_1p_1");
        self->menu.layers.setTime(14, 0.0f);
        GameLayoutSet_takePicture(&self->menu, 15, 0, "hel_1p_2");
        self->menu.layers.setTime(15, 0.0f);
        GameLayoutSet_takePicture(&self->menu, 16, 0, "hel_2p_1");
        self->menu.layers.setTime(16, 0.0f);
        GameLayoutSet_takePicture(&self->menu, 17, 0, "hel_2p_2");
        self->menu.layers.setTime(17, 0.0f);
        GameLayoutSet_takePicture(&self->menu, 18, 0, "name_1p");
        self->menu.layers.setTime(18, 0.0f);
        GameLayoutSet_takePicture(&self->menu, 19, 0, "name_2p");
        self->menu.layers.setTime(19, 0.0f);
        GameLayoutSet_load(&self->menu, 20, 3, "/minigame/apefist/static", "ui", "af_redy_go");
        self->menu.layers.state[20] = 4;
        GameLayoutSet_load(&self->menu, 21, 3, "/minigame/apefist/static", "ui", "af_ko");
        self->menu.layers.state[21] = 4;
        GameLayoutSet_load(&self->menu, 22, 3, "/minigame/apefist/static", "ui", "af_win");
        self->menu.layers.state[22] = 4;
        GameLayoutSet_load(&self->menu, 23, 3, "/minigame/apefist/static", "ui", "af_replay");
        self->menu.layers.state[23] = 4;
        GameLayoutSet_load(&self->menu, 24, 3, "/minigame/apefist/static", "ui", "af_gameover");
        self->menu.layers.state[24] = 4;
        GameLayoutSet_load(&self->menu, 28, 3, "/minigame/apefist/static", "ui", "timeup");
        self->menu.layers.state[28] = 4;
        GameLayoutSet_load(&self->menu, 29, 2, "/minigame/apefist/static", "ui", "textbox_l");
        self->menu.layers.state[29] = 4;
        GameLayoutSet_load(&self->menu, 30, 2, "/minigame/apefist/static", "ui", "textbox_s");
        self->menu.layers.state[30] = 4;
        GameLayoutSet_load(&self->menu, 25, 2, "/minigame/apefist/static", "ui", "ui_botan01");
        self->menu.layers.state[25] = 4;
        self->menu.layers.flags[25] |= 0x10;
        GameLayoutSet_load(&self->menu, 26, 2, "/minigame/apefist/static", "ui", "ui_botan02");
        self->menu.layers.state[26] = 4;
        self->menu.layers.flags[26] |= 0x10;
        GameLayoutSet_load(&self->arrows, 0, 2, "/minigame/apefist/static", "ui", "af_arrow");
        self->arrows.layers.state[0] = 2;
        GameLayoutSet_takePicture(&self->arrows, 1, 0, "arrowLeft2");
        self->arrows.layers.state[1] = 4;
        GameLayoutSet_takePicture(&self->arrows, 2, 0, "arrowLeft3");
        self->arrows.layers.state[2] = 4;
        GameLayoutSet_takePicture(&self->arrows, 3, 0, "arrowRight2");
        self->arrows.layers.state[3] = 4;
        GameLayoutSet_takePicture(&self->arrows, 4, 0, "arrowRight3");
        self->arrows.layers.state[4] = 4;
        if (self->mode->players == 1) {
            self->shot = 0;
            Task_nextStep(step);
            Task_pushStep(step, 4, 0);
            break;
        }
        self->shot = -1;
        Task_nextStep(step);
        /* fall through */
    case 1:
        ApeFistGameMain_unloadRound(self, -1);
        Task_nextStep(step);
        break;
    case 2: {
        ApeFistGameMain_loadRound(self);
        /* matching device: keep the X lane shift across the rotation calls. */
        s32 shift = 0;
        /* matching device: the Z lane index is a variable, so its shift is computed. */
        s32 zIndex = 2;
        self->place = Translate(D_00695470[self->stage].position);
        self->place = self->place * RotY(D_00695470[self->stage].rotation[1]) *
                      RotX(D_00695470[self->stage].rotation[0].read(shift)) * RotZ(D_00695470[self->stage].rotation[zIndex]);
        self->eye = (v4si)MakeVec4(0.0f, 7.0f, 30.0f, 1.0f);
        self->target = (v4si)MakeVec4(0.0f, 7.0f, 0.0f, 1.0f);
        self->fighters[0] = (Fighter *)new Player;
        if (self->mode->players == 1) {
            self->fighters[1] = (Fighter *)new Computer;
            self->menu.layers.setTime(5, 1.0f);
        } else {
            self->fighters[1] = (Fighter *)new Player;
            self->menu.layers.setTime(5, 0.0f);
        }
        self->fighters[0]->init(0, self->models[0], &D_006957E0[self->characters[0]], &D_00695470[self->stage]);
        self->fighters[1]->init(1, self->models[1], &D_006957E0[self->characters[1]], &D_00695470[self->stage]);
        self->fighters[0]->opponent = self->fighters[1];
        self->fighters[1]->opponent = self->fighters[0];
        {
            f32 life = D_00695458[Variables_getNumber(getGameValues(), Octaword_fromText("apefist_life"))];

            self->fighters[0]->setLife(life);
            self->fighters[1]->life = life >? 0.0f;
        }
        ApeFistGameMain_showNames(self, 1);
        for (s32 i = 0; i < 20; i++) {
            self->menu.layers.setState(i, 0);
        }
        self->menu.layers.state[20] = 4;
        self->menu.layers.state[21] = 4;
        self->menu.layers.state[22] = 4;
        self->menu.layers.state[23] = 4;
        self->menu.layers.state[24] = 4;
        ApeFistGameMain_addTask(self, "ApeFistRound", &Obj::Round, 0x10);
        Task_nextStep(step);
        break;
    }
    case 3:
        if (TaskList_find(self, "ApeFistRound")) {
            break;
        }
        delete self->fighters[0];
        delete self->fighters[1];
        self->fighters[0] = 0;
        self->fighters[1] = 0;
        if (self->wins[0] >= self->needed || self->wins[1] >= self->needed) {
            if (self->mode->players == 1) {
                if (self->wins[0] >= self->needed && self->characters[1] == 11) {
                    u8 value = Variables_getNumber(getGameValues(), Octaword_fromText("apefist_clear"));

                    if (IsLocked(value)) {
                        PlayerStatus_addChips(playerStatus, 1000);
                        Unlock("apefist_clear");
                    } else {
                        PlayerStatus_addChips(playerStatus, 1000);
                    }
                    self->shot = 2;
                    self->finished = 1;
                    Task_setStep(step, 13);
                    Task_pushStep(step, 4, 0);
                } else if (self->wins[1] >= self->needed) {
                    self->finished = 1;
                    Task_setStep(step, 13);
                } else {
                    if (self->models[1]) {
                        MonkeyPacks_release(self->loader, self->keys[1]);
                        self->models[1] = 0;
                    }
                    self->wins[0] = 0;
                    self->wins[1] = 0;
                    self->characters[1]++;
                    self->stage = D_006956F0[self->characters[1]];
                    Task_setStep(step, 1);
                    if (self->stage == 4) {
                        self->shot = 1;
                        Task_pushStep(step, 4, 0);
                    }
                }
            } else {
                self->finished = 1;
                Task_setStep(step, 13);
            }
        } else {
            Task_setStep(step, 1);
        }
        break;
    case 4: {
        const char *bgm = "s_28";
        Name name = self->snd->name;

        if (name != Octaword_fromText(bgm)) {
            Load(self->snd, bgm);
        }
        ApeFistGameMain_unloadArena(self, D_00695720[self->shot].field);
        Task_nextStep(step);
        break;
    }
    case 5: {
        ApeFistGameMain_loadArena(self);
        {
            s32 image = spriteLayers_findTexture(3, "menu_back");

            self->sprite = spriteLayers_newSprite(3);
            Sprite_setTexture(self->sprite, image, -1, -1);
        }
        self->sprite->sub.f85 = 4;
        Sprite_setRect(self->sprite, 0.0f, 0.0f, 1.0f, 1.0f);
        {
            Sprite *sprite = self->sprite;

            sprite->sub.color[0] = 0x40000000;
            sprite->sub.color[1] = 0x40000000;
            sprite->sub.color[2] = 0x40000000;
            sprite->sub.color[3] = 0x40000000;
            sprite->sub.f4 &= ~2;
            Sprite_setPriority(sprite, 0, 1);
        }
        ApeFistGameMain_showNames(self, 0);
        for (s32 i = 0; i < 20; i++) {
            self->menu.layers.setState(i, 4);
        }
        self->menu.layers.state[20] = 4;
        self->menu.layers.state[21] = 4;
        self->menu.layers.state[22] = 4;
        self->menu.layers.state[23] = 4;
        self->menu.layers.state[24] = 4;
        self->page = 0;
        SetView(self, D_00695720[self->shot].view[0], D_00695720[self->shot].view[1]);
        {
            /* matching device: read the camera before the vector math. */
            void *camera = D_0064943C;
            v4sf up = __builtin_mips5900_vsub(13, vz, vz, up);
            up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
            v4sf zero = __builtin_mips5900_vsub(15, vz, vz, zero);
            v4sf down = __builtin_mips5900_vsub(15, zero, up, zero);

            SceneCamera_lookAt(camera, (u128)self->eye, (u128)self->target, Vector(down), 0.0f);
        }
        Show(self);
        self->menu.layers.state[25] = 1;
        Start(self->snd);
        Task_nextStep(step);
        if (D_00695720[self->shot].unk4 == 0) {
            Task_pushStep(step, 8, 0);
        } else {
            Task_pushStep(step, 10, 0);
        }
        break;
    }
    case 6:
        if ((s32)MenuKeys_get(&menuKeys[0], 0) == 5 || (s32)MenuKeys_get(&menuKeys[0], 0) == 9) {
            self->page++;
            sound_play(Octaword_fromText("COM3_NSYS_OK"));
            if (D_00695720[self->shot].scenes[self->page]) {
                Show(self);
            } else {
                self->menu.layers.state[25] = -1;
                Task_nextStep(step);
                if (D_00695720[self->shot].unk8 == 0) {
                    Task_pushStep(step, 9, 0);
                } else {
                    Task_pushStep(step, 11, 0);
                }
                if (D_00695720[self->shot].speed >= 0.0f) {
                    MenuMusic_fadeTo(self->snd, 0.0f, D_00695720[self->shot].speed);
                }
            }
        }
        break;
    case 7:
        if (D_00695720[self->shot].field == 0) {
            Load(self->snd, "m_4");
        }
        Sprite_setPriority(self->sprite, 9, 1);
        Drop(self->monitor);
        Task_popStep(step);
        break;
    case 8:
        screenFade_fromBlack(0.25f);
        Task_setStep(step, 12);
        break;
    case 9:
        screenFade_toBlack(0.25f);
        Task_setStep(step, 12);
        break;
    case 10:
        screenFade_fromWhite(0.5f);
        Task_setStep(step, 12);
        break;
    case 11:
        screenFade_toWhite(0.5f);
        Task_setStep(step, 12);
        break;
    case 12:
        if (!screenFade_isBusy()) {
            Task_popStep(step);
        }
        break;
    case 13:
        for (s32 i = 0; i < 2; i++) {
            Drop(self->monitors[i]);
        }
        for (s32 i = 0; i < 2; i++) {
            if (self->models[i]) {
                MonkeyPacks_release(self->loader, self->keys[i]);
            }
            delete self->fighters[i];
        }
        GameLayoutSet_clear(&self->menu);
        GameLayoutSet_clear(&self->arrows);
        if (self->fD44) {
            sceneCollision_deleteAll();
            {
                Name name;
                self->loaded = -1;
                name = D_007020A0;

                SceneManager_remove(getSceneManager(), &name);
            }
            {
                Name name = D_007020C0;

                SceneManager_create(getSceneManager(), &name);
            }
        }
        spriteLayers_delete(2);
        spriteLayers_delete(3);
        spriteLayers_delete(4);
        TaskList_deleteAll(self);
        return;
    }

    GameLayoutSet_update(&self->menu);
    GameLayoutSet_update(&self->arrows);
}
