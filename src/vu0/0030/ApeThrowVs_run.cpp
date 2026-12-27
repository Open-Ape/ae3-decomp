/* The versus screen of the two-player ape throw: both pairs with their names, meters and actors. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* Pack four lanes. Both pairs stay quadwords until the final pack. */
static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack the two low words of the coordinate pair. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the last two scalar lanes before interleaving. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Vec {
    s128 q;
    Vec(f32 x, f32 y, f32 z, f32 w) : q(Vec4(x, y, z, w)) {}
};

/* Layout inferred from the step switch, the menu slots and the actor calls. */
struct Step;
/* A constant name without constructors, so that it is read as read-only data. */
struct Key { s128 a, b; };
struct Name {
    /* matching device: the characters share storage with two quadwords, so a name copy may alias any other object. */
    union {
        char text[32];
        struct { s128 a, b; };
        Key key;
    };
    Name() {}
    Name(const Name &o) : a(o.a), b(o.b) {}
};
struct Pad { u8 data[16]; };
struct Item { u8 pad[16]; f32 x, y; };
struct Sound {
    u8 pad[16];
    Name name;
    s32 handle;
    bool playing;
    f32 volume;
    u8 pad3C[8];
    bool flag;
};
struct Slots {
    u8 pad[0x80];
    s32 state[32];
    u8 pad100[0x180];
    f32 frame[32];
    u8 pad300[0x80];
    f32 end[32];
    void set(s32 slot, f32 value)
    {
        state[slot] = 0;
        frame[slot] = value;
    }
    void play(s32 slot, f32 last)
    {
        state[slot] = 2;
        end[slot] = last;
    }
};
struct Menu {
    s32 head;
    Slots slots;
};
extern "C" {
s32 SHandle_isAlive(s32);
void *SHandle_h2p(s32);
void CTask_kill(void *);
}
/* A handle to one line of on-screen text. */
struct Label {
    s32 id;
    void set(s32 value) { id = value; }
    void *text() { return SHandle_h2p(id); }
    void release()
    {
        if ((u8)SHandle_isAlive(id))
            CTask_kill(SHandle_h2p(id));
    }
};
struct Entry { s32 id; u8 pad[24]; };
struct Team { s32 count; u16 id[2][2]; };
struct Actor {
    u8 pad[0x80];
    s128 scale;
    u8 pad90[0x38];
    f32 height;
};
struct Obj {
    u8 pad[0x238];
    Menu menu;
    u8 pad1[0x740 - 0x238 - sizeof(Menu)];
    Actor *actor[2][2];
    s32 slot[2][2];
    u8 pad760[32];
    s128 eye, target;
    s32 pad7A0;
    Label names[2][2];
    void *models;
    Team *team;
    Sound *sound;
    /* matching device: bind the camera member to its split function name. */
    void Camera(Step *) asm("ApeThrowVs_runCamera");
};
typedef void (Obj::*Handler)(Step *);
extern "C" {
extern Pad menuKeys[];
extern Entry D_00696690[][8];
#ifdef VERSION_SCPS_15096
extern s32 pictureHeight;
#endif
s32 Task_getStep(Step *);
void Task_pushStep(Step *, s32, s32);
void Task_setStep(Step *, s32);
void Task_nextStep(Step *);
void Task_popStep(Step *);
void TaskList_deleteAll(Obj *);
void screenFade_toBlack(f32);
void screenFade_fromBlack(f32);
s32 screenFade_isBusy();
bool spriteLayers_create(s32, s32, s32);
void spriteLayers_delete(s32);
void GameLayoutSet_load(Menu *, s32, s32, const char *, const char *, const char *);
void GameLayoutSet_takePicture(Menu *, s32, s32, const char *);
void GameLayoutSet_clear(Menu *);
void GameLayoutSet_update(Menu *);
Item *GameLayoutSet_getSprite(Menu *, s32, s32);
/* matching device: the matched definition returns the name by value; here the caller names its storage. */
void Octaword_fromText(Name *, const char *) throw();
/* matching device: the same function by value, for names that are built in place. */
Name MakeName(const char *) throw() asm("Octaword_fromText");
s32 sound_play(const Name &);
s32 bgm_load(const char *, bool);
void bgm_play(s32);
/* matching device: the matched definition types the handle as a pointer. */
void bgm_setVolume(s32, f32);
void bgm_stop(s32, u8);
void bgm_unload(s32);
s32 SHandle_isAlive(s32);
void *SHandle_h2p(s32);
void CTask_kill(void *);
s32 MenuKeys_get(Pad *, s32);
/* matching device: the matched definition takes the name by value; it is passed by address either way. */
s32 text_create(const char *, const char *, const Name &);
void TextLabel_setScreenPlace(void *, s128);
void TextLabel_setScale(void *, s128);
void TextLabel_setStays(void *, s32);
void TextLabel_setInstant(void *, s32);
void TextLabel_setFadesIn(void *, s32);
int sprintf(char *, const char *, ...);
extern f32 D_00696C60[];
void MonkeyPacks_open(void *, s32, s32);
s32 MonkeyPacks_request(void *, s32);
s32 MonkeyPacks_isLoaded(void *, s32, u8);
Actor *MonkeyPacks_createPuppet(void *, s32, const Name &);
void Puppet_addShapes(Actor *, const Name &);
void Puppet_setPosition(Actor *, const Vec &);
void Puppet_setAngle(Actor *, f32);
s32 Puppet_setMotion(Actor *, const Name &, u8, u32, f32);
void Puppet_applyMotions(Actor *);
f32 Puppet_getMotionLength(Actor *, s32, s32);
void Puppet_createSimulations(Actor *);
/* matching device: the matched definition names only its first argument; the callers pass two names. */
s32 Puppet_replaceTexture(Actor *, const Name &, const Name &);
void Puppet_preDraw(Actor *);
void Puppet_draw(Actor *);
void Puppet_update(Actor *);
void Puppet_updateSimulations(Actor *);
s32 sound_playUnfiltered(const Name &);
void *ApeThrowVs_addTask(Obj *, const char *, Handler, s32);
}

/* The names of the mark and the two motions, as 32-byte constants. */
extern "C" {
extern const Key D_00704650, D_00704670, D_00704690;
}

/* The lanes of two vectors added in the vector unit. */
typedef float v4sf __attribute__((vector_size(16)));
static inline s128 Add(s128 a, s128 b)
{
    v4sf va = (v4sf)a;
    return (s128)__builtin_mips5900_vadd(15, va, (v4sf)b, va);
}

extern "C" void ApeThrowVs_run(Obj *self, Step *step)
{
    Name aux;
    switch (Task_getStep(step)) {
    case 0: {
        Sound *s = self->sound;
        const char *bgm = "m_3";
        bool on = true;
        if ((u8)SHandle_isAlive(s->handle)) {
            bgm_stop(s->handle, 0);
            bgm_unload(s->handle);
            Octaword_fromText(&aux, "");
            s->name = aux;
        }
        s->playing = false;
        s->flag = false;
        Octaword_fromText(&aux, bgm);
        s->name = aux;
        s->handle = bgm_load(bgm, true);
        s->volume = 1.0f;
        Sound *t = self->sound;
        bgm_play(t->handle);
        bgm_setVolume(t->handle, t->volume);
        t->playing = on;
        self->eye = Vec4(-600.0f, 30.0f, 0.0f, 0.0f);
        self->target = Vec4(-520.0f, 20.0f, 0.0f, 0.0f);
        ApeThrowVs_addTask(self, "Camera", &Obj::Camera, 16);
        spriteLayers_create(3, 64, 0);
        Menu *menu = &self->menu;
        GameLayoutSet_load(menu, 0, 3, "/minigame/apethrow/static", "ui", "ui_botan01");
        self->menu.slots.state[0] = on;
        GameLayoutSet_load(menu, 1, 3, "/minigame/apethrow/static", "ui", "vs");
        self->menu.slots.state[1] = 2;
        const char *labels[2][2] = { { "p1_s", "p1_h" }, { "p2_s", "p2_h" } };
        char text[16];
        Vec offsets[2] = {
#ifdef VERSION_SCPS_15096
            Vec(0.0625f, 25.0f / pictureHeight, 0.0f, 0.0f),
            Vec(0.0625f, 54.0f / pictureHeight, 0.0f, 0.0f),
#else
            Vec(0.0625f, 0.055803567f, 0.0f, 0.0f),
            Vec(0.0625f, 0.1205357f, 0.0f, 0.0f),
#endif
        };
        Name temp;
        for (s32 i = 0; i < 2; ++i) {
            for (s32 j = 0; j < 2; ++j) {
                s32 slot = i * 2 + j + 2;
                GameLayoutSet_takePicture(menu, slot, 1, labels[i][j]);
                self->menu.slots.set(slot, D_00696C60[self->team->id[i][j]]);
                self->names[i][j].release();
                sprintf(text, "ape_name%d", D_00696690[j][self->team->id[i][j]].id);
                Octaword_fromText(&temp, "default");
                self->names[i][j].set(text_create("monkeytext", text, temp));
                TextLabel_setScale(self->names[i][j].text(), Vec4(0.6f, 0.6f, 1.0f, 1.0f));
                TextLabel_setStays(self->names[i][j].text(), 1);
                TextLabel_setInstant(self->names[i][j].text(), 1);
                TextLabel_setFadesIn(self->names[i][j].text(), 0);
                Item *item = GameLayoutSet_getSprite(menu, slot, 0);
                TextLabel_setScreenPlace(self->names[i][j].text(), Add(Vec4(item->x, item->y, 0.0f, 0.0f), offsets[j].q));
            }
        }
        MonkeyPacks_open(self->models, 0, 4);
        Vec positions[2][2] = {
            Vec(-515.0f, 0.0f, -15.0f, 1.0f), Vec(-520.0f, 0.0f, -35.0f, 1.0f),
            Vec(-515.0f, 0.0f, 15.0f, 1.0f), Vec(-520.0f, 0.0f, 35.0f, 1.0f),
        };
        f32 angles[2][2] = { { -0.62831855f, -0.62831855f }, { -2.5132742f, -2.5132742f } };
        Name motions[2][2] = {
            MakeName("ape_mng_tyo1_n"), MakeName("ape_mng_kushin1_n"),
            MakeName("ape_bka_rot_c"), MakeName("ape_mng_kiai1_n"),
        };
        for (s32 i = 0; i < self->team->count; ++i) {
            for (s32 j = 0; j < 2; ++j) {
                self->slot[i][j] = MonkeyPacks_request(self->models, D_00696690[j][self->team->id[i][j]].id);
                MonkeyPacks_isLoaded(self->models, self->slot[i][j], 1);
                Octaword_fromText(&temp, "default");
                self->actor[i][j] = MonkeyPacks_createPuppet(self->models, self->slot[i][j], temp);
                temp.a = D_00704650.a;
                temp.b = D_00704650.b;
                Puppet_addShapes(self->actor[i][j], temp);
                Puppet_setPosition(self->actor[i][j], positions[i][j]);
                Puppet_setAngle(self->actor[i][j], angles[i][j]);
                Actor *actor = self->actor[i][j];
                if (Puppet_setMotion(actor, motions[i][j], 0, 0, 0.0f))
                    Puppet_applyMotions(actor);
                Puppet_getMotionLength(actor, 0, 0);
                Actor *shown = self->actor[i][j];
                shown->scale = Vec4(2.0f, 2.0f, 2.0f, 1.0f);
                shown->height = 20.0f;
                Puppet_createSimulations(shown);
                /* matching device: copy both names whole; the two forms keep retail's order of the constant's address and its loads. */
                temp.key = D_00704670;
                __builtin_memcpy(&aux, &D_00704690, sizeof(aux));
                Puppet_replaceTexture(self->actor[i][j], aux, temp);
            }
        }
        Task_nextStep(step);
        Task_pushStep(step, 2, 0);
        break;
    }
    case 1:
        for (s32 i = 0; i < 2; ++i) {
            if (MenuKeys_get(&menuKeys[i], 0) == 5) {
                Name temp;
                Octaword_fromText(&temp, "COM3_NSYS_OK");
                sound_play(temp);
                self->menu.slots.state[0] = -1;
                Task_setStep(step, 5);
                Task_pushStep(step, 3, 0);
                break;
            }
        }
        break;
    case 2:
        screenFade_fromBlack(0.25f);
        Task_setStep(step, 4);
        break;
    case 3:
        screenFade_toBlack(0.25f);
        Task_setStep(step, 4);
        break;
    case 4:
        if (!screenFade_isBusy())
            Task_popStep(step);
        break;
    case 5:
        for (s32 i = 0; i < 2; ++i) {
            for (s32 j = 0; j < 2; ++j) {
                self->names[i][j].release();
            }
        }
        GameLayoutSet_clear(&self->menu);
        spriteLayers_delete(3);
        TaskList_deleteAll(self);
        break;
    }
    for (s32 i = 0; i < self->team->count; ++i) {
        for (s32 j = 0; j < 2; ++j) {
            if (self->actor[i][j]) {
                Puppet_preDraw(self->actor[i][j]);
                Puppet_draw(self->actor[i][j]);
                Puppet_update(self->actor[i][j]);
                Puppet_updateSimulations(self->actor[i][j]);
            }
        }
    }
    GameLayoutSet_update(&self->menu);
}
