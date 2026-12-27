/* matching device: omit the divisor guard for the fixed decimal divisors. */
/* The record table of the ape throw. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* Pack four lanes. The zw pair stays a quadword until the final pack. */
static inline u128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack the two low words of the coordinate pair. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the last two scalar lanes before interleaving. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

/* Layout inferred from the step switch, menu slots and two-player score rows. */
struct Step;
struct Name { s128 a, b; };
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
    void stop(s32 slot) { state[slot] = 4; }
    void set(s32 slot, f32 value)
    {
        state[slot] = 0;
        frame[slot] = value;
    }
};
struct Menu {
    s32 head;
    Slots slots;
};
struct Entry { s32 id; u8 pad[24]; };
struct Record { f32 value; u16 pair[2]; };
struct Table { s32 count; u8 lit[5]; u8 pad[3]; Record rows[5]; };
struct Obj {
    u8 pad[0x238];
    Menu menu;
    u8 pad1[0x740 - 0x238 - sizeof(Menu)];
    u128 eye, target;
    s32 names[5][2];
    Obj *ColOf(s32 j) { return (Obj *)((char *)this + j * 4); }
    Obj *RowOf(s32 i) { return (Obj *)((char *)this + i * 8); }
    Table *table;
    Sound *sound;
    s32 timer;
    /* matching device: bind the camera member to its split function name. */
    void Camera(Step *) asm("ApeThrowRecord_runCamera");
};
typedef void (Obj::*Handler)(Step *);
extern "C" {
#ifdef VERSION_SCPS_15096
extern s32 pictureHeight;
#endif
extern Pad menuKeys[];
extern Entry D_00696690[][8];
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
Name Octaword_fromText(const char *) throw();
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
void TextLabel_setScreenPlace(void *, u128);
void TextLabel_setScale(void *, u128);
void TextLabel_setStays(void *, s32);
void TextLabel_setInstant(void *, s32);
void TextLabel_setFadesIn(void *, s32);
int sprintf(char *, const char *, ...);
void *ApeThrowRecord_addTask(Obj *, const char *, Handler, s32);
s32 secondsToFrames(f32);
void TextLabel_fadeTint(void *, f32, f32, f32, f32, f32, s32);
void MenuMusic_fadeTo(Sound *, f32, f32);
u128 simd_Vector_with(u128, s32, f32);
}

typedef long long v2di __attribute__((vector_size(16)));

/* The game's lane store, expanded in place. */
static inline u128 SetLane(u128 v, s32 index, f32 value)
{
    /* matching device: hold the lane mask in t7. */
    register v2di mask asm("$15") = (v2di)(u128)0xFFFFFFFF;
    v2di bits;
    /* matching device: only the low 32 bits of the transferred scalar are defined. */
    asm("pand %0,%1,%2" : "=r"(bits) : "r"(value), "r"(mask));
    /* matching device: rotate the value and the mask into the lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(bits), "+r"(mask) : "r"(16 - index * 4));
    mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
    return (u128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)v, mask), bits);
}

/* A reference to one lane of a vector. */
struct Lane {
    u128 *const vector;
#ifdef VERSION_SCPS_15096
    /* matching device: let the lane index stores move past the height load. */
    s32 index;
#else
    const s32 index;
#endif
    Lane(u128 *v, s32 i) : vector(v), index(i) {}
    operator f32() const
    {
        u128 word;
        /* matching device: the three nops before the shift amount belong to the game's lane helper. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(word) : "r"(index * 4), "r"(*vector));
        f32 value;
        /* matching device: read the low word as a scalar. */
        asm("sll %0,%1,0" : "=r"(value) : "r"(word));
        return value;
    }
    void operator=(f32 value) { u128 &q = *vector; q = simd_Vector_with(q, index, value); }
    void replace(f32 value) { *vector = SetLane(*vector, index, value); }
};

struct Point {
    u128 q;
    Point(f32 x, f32 y) : q(Vec4(x, y, 0.0f, 0.0f)) {}
    Lane operator[](s32 i) { return Lane(&q, i); }
};

extern "C" void ApeThrowRecord_run(Obj *self, Step *step)
{
    switch (Task_getStep(step)) {
    case 0: {
        char text[64];
        ApeThrowRecord_addTask(self, "Camera", &Obj::Camera, 16);
        spriteLayers_create(3, 64, 0);
        GameLayoutSet_load(&self->menu, 1, 3, "/minigame/apethrow/static", "ui", "record");
        self->menu.slots.state[1] = 1;
        for (s32 i = 0; i < 5; ++i) {
            Record *row = &self->table->rows[i];
            s32 base = i * 6 + 2;
            s32 number = i + 1;
            sprintf(text, "and_%d", number);
            GameLayoutSet_takePicture(&self->menu, base, 1, text);
            for (s32 j = 0; j < 2; ++j) {
                sprintf(text, "ape_name%d", D_00696690[j][row->pair[j]].id);
                self->RowOf(i)->ColOf(j)->names[0][0] = text_create("monkeytext", text, Octaword_fromText("default"));
                if (self->table->lit[i])
                    TextLabel_fadeTint(SHandle_h2p(self->RowOf(i)->ColOf(j)->names[0][0]), 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0);
                TextLabel_setScale(SHandle_h2p(self->RowOf(i)->ColOf(j)->names[0][0]), Vec4(0.6f, 0.6f, 1.0f, 1.0f));
                TextLabel_setStays(SHandle_h2p(self->RowOf(i)->ColOf(j)->names[0][0]), 1);
                TextLabel_setInstant(SHandle_h2p(self->RowOf(i)->ColOf(j)->names[0][0]), 1);
                TextLabel_setFadesIn(SHandle_h2p(self->RowOf(i)->ColOf(j)->names[0][0]), 0);
            }
            s32 points = (s32)(row->value * 100.0f);
            f32 digits[5];
            digits[0] = points / 10000;
            points %= 10000;
            digits[1] = points / 1000;
            points %= 1000;
            digits[2] = points / 100;
            points %= 100;
            digits[3] = points / 10;
            digits[4] = points % 10;
            ++base;
            bool visible = false;
            for (s32 j = 0; j < 5; ++j) {
                s32 slot = base + j;
                sprintf(text, "m%d_%d", number, 5 - j);
                GameLayoutSet_takePicture(&self->menu, slot, 1, text);
                if (digits[j] == 0.0f && j < 2 && !visible)
                    self->menu.slots.stop(slot);
                else {
                    self->menu.slots.set(slot, digits[j]);
                    visible = true;
                }
            }
        }
        GameLayoutSet_load(&self->menu, 0, 3, "/minigame/apethrow/static", "ui", "ui_botan01");
        self->menu.slots.state[0] = 1;
        self->eye = Vec4(-639.9236f, 6.0f, 292.30127f, 0.0f);
        self->target = Vec4(-573.6074f, 31.621994f, 254.29938f, 0.0f);
        self->timer = secondsToFrames(5.0f);
        Sound *s = self->sound;
        if (!s->playing) {
            const char *bgm = "s_0";
            if ((u8)SHandle_isAlive(s->handle)) {
                bgm_stop(s->handle, 0);
                bgm_unload(s->handle);
                s->name = Octaword_fromText("");
            }
            s->playing = false;
            s->flag = false;
            s->name = Octaword_fromText(bgm);
            s->handle = bgm_load(bgm, true);
            s->volume = 1.0f;
            Sound *t = self->sound;
            bgm_play(t->handle);
            bgm_setVolume(t->handle, t->volume);
            t->playing = true;
        }
        Task_nextStep(step);
        Task_pushStep(step, 2, 0);
        break;
    }
    case 1:
        if (MenuKeys_get(menuKeys, 0) == 5 || self->timer <= 0) {
            if (self->timer > 0)
                sound_play(Octaword_fromText("COM3_NSYS_OK"));
            f32 time = 0.25f;
            MenuMusic_fadeTo(self->sound, 0.0f, time);
            Task_setStep(step, 5);
            self->menu.slots.state[0] = -1;
            Task_pushStep(step, 3, 0);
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
        for (s32 i = 0; i < 5; ++i) {
            if ((u8)SHandle_isAlive(self->names[i][0]))
                CTask_kill(SHandle_h2p(self->names[i][0]));
            if ((u8)SHandle_isAlive(self->names[i][1]))
                CTask_kill(SHandle_h2p(self->names[i][1]));
        }
        GameLayoutSet_clear(&self->menu);
        spriteLayers_delete(3);
        TaskList_deleteAll(self);
        return;
    }
    Menu *menu = &self->menu;
    GameLayoutSet_update(menu);
    for (s32 i = 0; i < 5; ++i) {
        Item *item = GameLayoutSet_getSprite(menu, i * 6 + 2, 0);
        if (item) {
            Point p(item->x, item->y);
            p[0].replace(p[0] - 0.28125f);
#ifdef VERSION_SCPS_15096
            p[1] = p[1] + 4.0f / pictureHeight;
#else
            p[1] = p[1] + 0.008928571f;
#endif
            TextLabel_setScreenPlace(SHandle_h2p(self->names[i][0]), p.q);
            p = Point(item->x, item->y);
            p[0] = p[0] + 0.078125f;
#ifdef VERSION_SCPS_15096
            p[1] = p[1] + 4.0f / pictureHeight;
#else
            p[1] = p[1] + 0.008928571f;
#endif
            TextLabel_setScreenPlace(SHandle_h2p(self->names[i][1]), p.q);
        }
    }
}
