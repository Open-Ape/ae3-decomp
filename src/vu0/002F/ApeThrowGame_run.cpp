#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* matching device: vf0 holds (0, 0, 0, 1). */
register v4sf vz asm("vf0");

static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack pairs of floating-point lanes before combining the vector. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

static inline s128 UnitX()
{
    v4sf v = __builtin_mips5900_vsub(14, vz, vz, v);
    return (s128)__builtin_mips5900_vaddbc(1, vz, vz, 8, v);
}

struct Step;

struct Name {
    v4si a, b;
};

/* Sprite, menu and stage layouts are inferred from the calls and field accesses. */
struct Model {
    u8 pad0[0x80];
    s128 scale;
    u8 pad90[0x11];
    bool fA1;
    u8 padA2[0xC8 - 0xA2];
    f32 fC8;
    u8 padCC[0x180 - 0xCC];
    Model(void *owner, s128 position, s128 direction, const Name &key, const Name &motion);
};

struct Slots {
    s32 group[32];
    s32 state[32];
    s32 flags[32];
    s32 index[32];
    f32 scale[32];
    f32 time[32];
    f32 loop[32];
    f32 end[32];
    s32 a[32];
    s32 b[32];

    void setState(s32 i, s32 value) { state[i] = value; }
    void setFlags(s32 i, s32 value) { flags[i] = value; }
    void setTime(s32 i, f32 value) { time[i] = value; }
    void setLoop(s32 i, f32 value) { loop[i] = value; }
    void setEnd(s32 i, f32 value) { end[i] = value; }
};

struct Menu {
    s32 f0;
    Slots slots;
    s32 f504;

    void load(s32 i, s32 layer, const char *path, const char *bank, const char *name);
    void add(s32 i, s32 parent, const char *name);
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

struct Players {
    s32 count;
    u16 kind[2][2];
};

struct Costume {
    s32 id;
    u8 pad4[0x18];
};

struct Obj {
    u8 pad0[0x23C];
    Menu ui;
    Menu arrows;
    Menu panels[2];
    Players *players;
    u8 pad1660[4];
    void *models;
    s32 turn;
    s32 round;
    f32 times[2][3];
    u8 pad1688[0x16B0 - 0x1688];
    Model *apes[4];
    s32 ids[4];
    u8 pad16D0[0x10];
    Model *left;
    Model *right;
    u8 pad16E8[8];
    Model *indicator;
    s32 winner;
    Snd *bgm;
    void SetId(s32 n, s32 id) { ids[n] = id; }
    void Camera(Step *) __asm__("ApeThrowGame_runCamera");
    void ApeThrow(Step *) __asm__("ApeThrowGame_runThrow");
};
typedef void (Obj::*Handler)(Step *);

extern "C" {
extern const Costume D_00696690[][8];
extern const Name D_00703000, D_00703020, D_00703040, D_00703060, D_00703080, D_007030A0, D_007030C0, D_007030E0,
    D_00703100, D_00703120, D_00703140, D_00703160, D_00703180, D_007031A0, D_007031C0, D_007031E0, D_00703200,
    D_00703220, D_00703240;
int sprintf(char *, const char *, ...);
u32 Task_getStep(Step *);
void Task_setStep(Step *, s32);
void Task_nextStep(Step *);
void Task_popStep(Step *);
void TaskList_deleteAll(Obj *);
void *TaskList_find(Obj *, const char *);
void MonkeyPacks_open(void *, s32, s32);
s32 MonkeyPacks_request(void *, s32);
bool MonkeyPacks_isLoaded(void *, s32, s32);
Model *MonkeyPacks_createPuppet(void *, s32, const Name &);
void screenFade_fromBlack(f32);
void screenFade_toBlack(f32);
s32 screenFade_isBusy(void);
void Puppet_construct(Model *, void *, s128, s128, const Name *, const Name *) throw();
void Puppet_addShapes(Model *, const Name &);
void Puppet_setPosition(Model *, const s128 &);
void Puppet_setAngle(Model *, f32);
void Puppet_attachModel(Model *, const Name &);
void Puppet_replaceTexture(Model *, const Name &, const Name &);
void Puppet_createSimulations(Model *);
void screen_setClearColor(s32, s32, s32, s32);
bool spriteLayers_create(s32, s32, s32);
s32 spriteLayers_addTexture(s32, const char *);
void spriteLayers_delete(s32);
void GameLayoutSet_load(Menu *, s32, s32, const char *, const char *, const char *);
void GameLayoutSet_takePicture(Menu *, s32, s32, const char *);
void GameLayoutSet_clear(Menu *);
void GameLayoutSet_update(Menu *);
void ApeThrowGame_setScore(Obj *, s32, s32, f32);
f32 ApeThrowGame_getScore(Obj *, s32, s32);
Name Octaword_fromText(const char *) throw();
s32 bgm_load(const char *, s32);
void bgm_unload(s32);
void bgm_stop(s32, s32);
s32 sound_playUnfiltered(const Name &);
s32 SHandle_isAlive(s32);
void *ApeThrowGame_addTask(Obj *, const char *, Handler, s32);
void ApeThrowGame_run(Obj *self, Step *step);
}

inline void Menu::load(s32 i, s32 layer, const char *path, const char *bank, const char *name)
{
    GameLayoutSet_load(this, i, layer, path, bank, name);
}

inline void Menu::add(s32 i, s32 parent, const char *name)
{
    GameLayoutSet_takePicture(this, i, parent, name);
}

inline Model::Model(void *owner, s128 position, s128 direction, const Name &key, const Name &motion)
{
    Puppet_construct(this, owner, position, direction, &key, &motion);
}

/* Main task of an Ape Throw match: loads apes, referees and score pictures, lets each player throw three times in turn
 * and determines the winner. */
void ApeThrowGame_run(Obj *self, Step *step)
{
    switch (Task_getStep(step)) {
    case 0: {
        Snd *s = self->bgm;

        if (!s->playing) {
            const char *bgm = "m_3";

            if ((u8)SHandle_isAlive(s->handle)) {
                bgm_stop(s->handle, 0);
                bgm_unload(s->handle);
                s->name = Octaword_fromText("");
            }
            s->playing = 0;
            s->f44 = 0;
            s->name = Octaword_fromText(bgm);
            s->handle = bgm_load(bgm, 1);
            s->volume = 1.0f;
        }
        sound_playUnfiltered(Octaword_fromText("mini01_cheer_mid"));
        ApeThrowGame_addTask(self, "Camera", &Obj::Camera, 0x10);
        MonkeyPacks_open(self->models, 0, 4);
        for (s32 i = 0; i < self->players->count; i++) {
            for (s32 j = 0; j < 2; j++) {
                s32 n = i * 2 + j;

                self->ids[n] = MonkeyPacks_request(self->models, D_00696690[j][self->players->kind[i][j]].id);
                MonkeyPacks_isLoaded(self->models, self->ids[n], 1);
                self->apes[n] = MonkeyPacks_createPuppet(self->models, self->ids[n], Octaword_fromText("default"));
                Puppet_addShapes(self->apes[n], Name(D_00703000));
                Puppet_setPosition(self->apes[n], Vec4(-520.0f, 0.0f, 0.0f, 1.0f));
                self->apes[n]->scale = Vec4(2.0f, 2.0f, 2.0f, 1.0f);
                self->apes[n]->fA1 = false;
                self->apes[n]->fC8 = 20.0f;
                Puppet_createSimulations(self->apes[n]);
                {
                    Name from = D_00703020;
                    Name to = D_00703040;
                    Puppet_replaceTexture(self->apes[n], to, from);
                }
            }
        }

        self->left = new Model(0, Vec4(-490.0f, 0.0f, 50.0f, 1.0f), UnitX(), Octaword_fromText("ape_slm_body_c"),
                               Octaword_fromText("ape_nrm_std_b"));
        Puppet_addShapes(self->left, Name(D_00703060));
        Puppet_attachModel(self->left, Name(D_00703080));
        Puppet_attachModel(self->left, Name(D_007030A0));
        Puppet_attachModel(self->left, Name(D_007030C0));
        Puppet_attachModel(self->left, Name(D_007030E0));
        Puppet_attachModel(self->left, Name(D_00703100));
        self->left->scale = Vec4(2.0f, 2.0f, 2.0f, 1.0f);
        Puppet_setAngle(self->left, -2.3561945f);
        Puppet_createSimulations(self->left);
        {
            Name from = D_00703120;
            Name to = D_00703140;
            Puppet_replaceTexture(self->left, to, from);
        }

        self->right = new Model(0, Vec4(490.0f, 0.0f, -50.0f, 1.0f), UnitX(), Octaword_fromText("ape_slm_body_c"),
                                Octaword_fromText("ape_nrm_std_b"));
        Puppet_addShapes(self->right, Name(D_00703160));
        Puppet_attachModel(self->right, Name(D_00703180));
        Puppet_attachModel(self->right, Name(D_007031A0));
        Puppet_attachModel(self->right, Name(D_007031C0));
        Puppet_attachModel(self->right, Name(D_007031E0));
        Puppet_attachModel(self->right, Name(D_00703200));
        self->right->scale = Vec4(2.0f, 2.0f, 2.0f, 1.0f);
        Puppet_setAngle(self->right, 0.7853982f);
        Puppet_createSimulations(self->right);
        {
            Name from = D_00703220;
            Name to = D_00703240;
            Puppet_replaceTexture(self->right, to, from);
        }

        self->indicator = new Model(0, Vec4(-520.0f, 1.0f, 0.0f, 1.0f), UnitX(),
                                    Octaword_fromText("apethrow_indicator"), Octaword_fromText(""));
        self->indicator->scale = Vec4(2.0f, 2.0f, 2.0f, 1.0f);
        self->indicator->fA1 = false;

        spriteLayers_create(2, 0x40, 0);
        spriteLayers_create(3, 0x40, 1);
        spriteLayers_create(4, 0x40, 0);
        spriteLayers_addTexture(3, "menu_back");
        self->ui.load(0, 3, "/minigame/apethrow/static", "ui", "gauge");
        self->ui.slots.setState(0, 2);
        self->ui.add(1, 0, "black");
        self->ui.add(2, 0, "arm");
        self->ui.add(3, 0, "face");
        self->ui.add(4, 0, "ase");
        self->ui.add(5, 0, "lamp");
        self->ui.add(6, 0, "flash");
        self->ui.slots.setState(6, 4);
        self->ui.slots.setEnd(6, 40.0f);
        self->ui.slots.setState(3, 2);
        self->ui.slots.setTime(3, 30.0f);
        self->ui.slots.setLoop(3, 30.0f);
        self->ui.slots.setEnd(3, 59.0f);
        self->ui.slots.setState(4, 2);
        self->ui.slots.setTime(4, 30.0f);
        self->ui.slots.setLoop(4, 30.0f);
        self->ui.slots.setEnd(4, 59.0f);
        self->ui.slots.setState(5, 2);
        self->ui.slots.setTime(5, 10.0f);
        self->ui.slots.setLoop(5, 10.0f);
        self->ui.slots.setEnd(5, 20.0f);
#ifdef VERSION_SCPS_15096
        self->ui.load(7, 3, "/minigame/apethrow/static", "ui", "score_cursor");
        self->ui.slots.setState(7, 4);
#endif
        self->ui.load(8, 3, "/minigame/apethrow/static", "ui", "time");
        self->ui.slots.setState(8, 2);
        self->ui.add(9, 8, "no4");
        self->ui.slots.setState(9, 0);
        self->ui.slots.setTime(9, 10.0f);
        self->ui.add(10, 8, "no3");
        self->ui.slots.setState(10, 0);
        self->ui.slots.setTime(10, 10.0f);
        self->ui.add(11, 8, "no2");
        self->ui.slots.setState(11, 0);
        self->ui.slots.setTime(11, 10.0f);
        self->ui.add(12, 8, "no1");
        self->ui.slots.setState(12, 0);
        self->ui.slots.setTime(12, 10.0f);
        self->ui.load(13, 3, "/minigame/apethrow/static", "ui", "score_title");
        self->ui.add(14, 13, "s_titile");
        self->ui.slots.setFlags(14, 2);
        self->ui.load(15, 3, "/minigame/apethrow/static", "ui", "timeup");
        self->ui.slots.setState(15, 4);
        self->ui.load(16, 3, "/minigame/apethrow/static", "ui", "kiroku");
        self->ui.add(17, 16, "foul");
#ifdef VERSION_SCPS_15096
        /* matching device: this condition is always false and is removed, but the menu address is formed again after
         * it. The compiler then keeps two copies of that address, as in retail. */
        s32 first = 0, second = 0;
        if (first && second) {
            spriteLayers_delete(1);
        }
#endif
        self->ui.add(18, 16, "m05");
        self->ui.add(19, 16, "m04");
        self->ui.add(20, 16, "m03");
#ifndef VERSION_SCPS_15096
        /* matching device: this condition is always false and is removed, but the menu address is formed again after
         * it. The compiler then keeps two copies of that address, as in retail. */
        s32 first = 0, second = 0;
        if (first && second) {
            spriteLayers_delete(1);
        }
#endif
        self->ui.add(21, 16, "m02");
        self->ui.add(22, 16, "m01");
        self->ui.add(23, 16, "point");
        self->ui.add(24, 16, "metol");
        for (s32 i = 0; i < 9; i++) {
            self->ui.slots.setState(16 + i, 4);
        }
        self->ui.load(27, 2, "/minigame/apethrow/static", "ui", "pose");
        self->ui.slots.flags[27] |= 0x10;
        self->ui.slots.setState(27, 4);
        self->ui.load(28, 2, "/minigame/apethrow/static", "ui", "textbox_l");
        self->ui.slots.setState(28, 4);
        self->ui.load(29, 2, "/minigame/apethrow/static", "ui", "textbox_s");
        self->ui.slots.setState(29, 4);
        self->ui.load(25, 2, "/minigame/apethrow/static", "ui", "ui_botan01");
        self->ui.slots.flags[25] |= 0x10;
        self->ui.slots.setState(25, 4);
        self->ui.load(26, 2, "/minigame/apethrow/static", "ui", "ui_botan02");
        self->ui.slots.flags[26] |= 0x10;
        self->ui.slots.setState(26, 4);
        self->panels[0].load(0, 4, "/minigame/apethrow/static", "ui", "p1_score");
        self->panels[1].load(0, 4, "/minigame/apethrow/static", "ui", "p2_score");
        self->panels[0].slots.setState(0, 1);
        if (self->players->count == 2) {
            self->panels[1].slots.setState(0, 1);
        }
        for (s32 i = 0; i < 2; i++) {
            for (s32 j = 0; j < 3; j++) {
                Name text;
                s32 n;

                for (s32 k = 0; k < 5; k++) {
                    n = j * 8 + k + 1;

                    sprintf((char *)&text, "p%d_%d_%d", i + 1, j + 1, 5 - k);
                    self->panels[i].add(n, 0, (char *)&text);
                    self->panels[i].slots.setState(n, 4);
                    self->panels[i].slots.setFlags(n, 2);
                    self->panels[i].slots.setTime(n, 9.0f);
                }
                n = j * 8 + 6;
                sprintf((char *)&text, "p%d_%d_point", i + 1, j + 1);
                self->panels[i].add(n, 0, (char *)&text);
                self->panels[i].slots.setState(n, 4);
                self->panels[i].slots.setFlags(n, 2);
                n = j * 8 + 7;
                sprintf((char *)&text, "p%d_%d_metol", i + 1, j + 1);
                self->panels[i].add(n, 0, (char *)&text);
                self->panels[i].slots.setState(n, 4);
                self->panels[i].slots.setFlags(n, 2);
                n = j * 8 + 8;
                sprintf((char *)&text, "p%d_%d_bad", i + 1, j + 1);
                self->panels[i].add(n, 0, (char *)&text);
                self->panels[i].slots.setState(n, 4);
                self->panels[i].slots.setFlags(n, 2);
            }
        }
        self->arrows.load(0, 2, "/minigame/apethrow/static", "ui", "ath_arrow");
        self->arrows.slots.setState(0, 2);
        self->arrows.add(1, 0, "arrowLeft2");
        self->arrows.slots.setState(1, 4);
        self->arrows.add(2, 0, "arrowLeft3");
        self->arrows.slots.setState(2, 4);
        self->arrows.add(3, 0, "arrowRight2");
        self->arrows.slots.setState(3, 4);
        self->arrows.add(4, 0, "arrowRight3");
        self->arrows.slots.setState(4, 4);
#ifndef VERSION_SCPS_15096
        self->ui.load(7, 4, "/minigame/apethrow/static", "ui", "score_cursor");
        self->ui.slots.setState(7, 4);
#endif
        screen_setClearColor(0x36, 0x92, 0xFF, 0x80);
        Task_nextStep(step);
        break;
    }
    case 1:
        self->turn = 0;
        self->round = 0;
        for (s32 i = 0; i < 3; i++) {
            ApeThrowGame_setScore(self, 0, i, -2.0f);
            ApeThrowGame_setScore(self, 1, i, -2.0f);
        }
        Task_nextStep(step);
        break;
    case 2:
        ApeThrowGame_addTask(self, "ApeThrow", &Obj::ApeThrow, 0x18);
        Task_nextStep(step);
        break;
    case 3:
        if (!TaskList_find(self, "ApeThrow")) {
            if (self->players->count == 2 && self->turn == 0) {
                self->turn = 1;
                Task_setStep(step, 2);
            } else {
                self->turn = 0;
                if (++self->round < 3) {
                    Task_setStep(step, 2);
                } else {
                    if (ApeThrowGame_getScore(self, 0, -1) < 0.0f && ApeThrowGame_getScore(self, 1, -1) < 0.0f) {
                        self->winner = -1;
                    } else if (ApeThrowGame_getScore(self, 0, -1) == ApeThrowGame_getScore(self, 1, -1)) {
                        self->winner = -1;
                    } else if (ApeThrowGame_getScore(self, 0, -1) > ApeThrowGame_getScore(self, 1, -1)) {
                        self->winner = 0;
                    } else {
                        self->winner = 1;
                    }
                    Task_setStep(step, 7);
                }
            }
        }
        break;
    case 4:
        screenFade_fromBlack(0.25f);
        Task_setStep(step, 6);
        break;
    case 5:
        screenFade_toBlack(0.25f);
        Task_setStep(step, 6);
        break;
    case 6:
        if (!screenFade_isBusy()) {
            Task_popStep(step);
        }
        break;
    case 7:
        screen_setClearColor(0, 0, 0, 0x80);
        GameLayoutSet_clear(&self->ui);
        GameLayoutSet_clear(&self->arrows);
        GameLayoutSet_clear(&self->panels[0]);
        GameLayoutSet_clear(&self->panels[1]);
        spriteLayers_delete(2);
        spriteLayers_delete(3);
        spriteLayers_delete(4);
        spriteLayers_delete(1);
        TaskList_deleteAll(self);
        break;
    }
    GameLayoutSet_update(&self->ui);
    GameLayoutSet_update(&self->arrows);
    GameLayoutSet_update(&self->panels[0]);
    GameLayoutSet_update(&self->panels[1]);
}
