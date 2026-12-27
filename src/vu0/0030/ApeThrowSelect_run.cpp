#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}
// (x, y, 0, 0). The zero half is built first, as in retail.
static inline s128 Vec2(const f32 x, const f32 y)
{
    v4si xy, zw;
    /* matching device: as above, with the operands in the other order. */
    __asm__("ppacw %0,%2,%1" : "=r"(zw) : "r"(0.0f), "r"(0.0f));
    __asm__("ppacw %0,%2,%1" : "=r"(xy) : "r"(x), "r"(y));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}
static inline s128 Add(v4sf a, v4sf b)
{
    v4sf r;
    r = __builtin_mips5900_vadd(15, a, b, r);
    return (s128)r;
}

struct Step;
struct Name {
    s128 a, b;
};
struct Pair {
    s32 x, y;
};
struct Pad {
    u8 pad[0x10];
};
struct Item {
    u8 pad[0x10];
    f32 x;
    f32 y;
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
    s32 getState(s32 i) { return state[i]; }
    void setState(s32 i, s32 v) { state[i] = v; }
    void setFlags(s32 i, s32 v) { flags[i] = v; }
    void addFlags(s32 i, s32 v) { flags[i] |= v; }
    void setTime(s32 i, f32 v) { time[i] = v; }
};
struct Menu {
    s32 key;
    Layers layers;
    s32 pad504;
};
struct Cursor {
    u8 pad[0x1C];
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
/* The number of players and, for each of them, the chosen entry of both pages. */
struct Choice {
    s32 players;
    u16 entry[2][2];
};
/* One entry of a page: the number of the unlock flag and six ratings. */
struct Rating {
    s32 flag;
    f32 value[6];
};
struct Progress {
    u8 pad[0xCC];
    u8 unlocked[1];
};
struct Obj {
    u8 pad0[0x23C];
    Menu menu;
    Menu gauges[2];
    Menu others[2];
    u8 pad1B64[0x1B70 - 0x1B64];
    s128 eye;
    s128 target;
    Cursor cursors[2];
    s32 owned[2][4][2];
    s32 monitors[2][2];
    s32 page;
    s32 ready[2][2];
    f32 phase;
    Choice *choice;
    s32 accepted;
    Snd *snd;
    s32 opened;
    void Camera(Step *) __asm__("ApeThrowSelect_runCamera");
};
typedef void (Obj::*Handler)(Step *);

extern "C" {
#ifdef VERSION_SCPS_15096
extern s32 pictureHeight;
#endif
extern Rating D_00696690[2][8];
extern Progress playerStatus;
extern Pad menuKeys[];
/* matching device: several prototypes below differ from the definitions elsewhere. ApeThrowSelect_addTask takes the name and
   the handler as they are passed here, vectors are s128, flags are s32 or bool, and CursorGrid_getPlace, GameLayoutSet_getSprite and
   SHandle_h2p return typed pointers. Octaword_fromText has throw() so that no exception table is made. */
u32 Task_getStep(Step *);
void Task_pushStep(Step *, s32, s32);
void Task_setStep(Step *, s32);
void Task_nextStep(Step *);
void Task_popStep(Step *);
void TaskList_deleteAll(Obj *);
void *ApeThrowSelect_addTask(Obj *, const char *, Handler, s32);
void CursorGrid_setSize(Cursor *, s32, s32, s32, s32);
void CursorGrid_setPlace(Cursor *, s32, s32);
Pair *CursorGrid_getPlace(Cursor *);
void CursorGrid_setCell(Cursor *, s32, s32, s32);
void CursorGrid_fill(Cursor *, s32);
s32 CursorGrid_update(Cursor *, s32, s32, s32);
bool spriteLayers_create(s32, s32, s32);
void spriteLayers_delete(s32);
void GameLayoutSet_load(Menu *, s32, s32, const char *, const char *, const char *);
void GameLayoutSet_takePicture(Menu *, s32, s32, const char *);
Item *GameLayoutSet_getSprite(Menu *, s32, s32);
void GameLayoutSet_clear(Menu *);
void GameLayoutSet_update(Menu *);
s32 SHandle_isAlive(s32);
void *SHandle_h2p(s32);
void CTask_kill(void *);
void TextLabel_setScreenPlace(void *, s128);
void bgm_stop(s32, s32);
void bgm_unload(s32);
s32 bgm_load(const char *, s32);
void bgm_play(s32);
void bgm_setVolume(s32, f32);
Name Octaword_fromText(const char *) throw();
s32 sound_play(const Name &);
void ApeThrowSelect_showChosenMonkeys(Obj *, s32);
void ApeThrowSelect_updateRatings(Obj *, s32, bool);
void ApeThrowSelect_playPageAnimation(Obj *, s32, s32);
void *MenuKeys_get(Pad *, s32);
void MenuMusic_fadeTo(void *, f32, f32);
void screenFade_fromBlack(f32);
void screenFade_toBlack(f32);
s32 screenFade_isBusy(void);
void ApeThrowSelect_run(Obj *self, Step *step);
}

// Entries are numbered from left to right, two per row.
static inline bool IsOdd(u16 entry)
{
    return entry & 1;
}
static inline bool Same(u16 a, u16 b)
{
    return a == b;
}

// Destroys a monitor. (Taking a pointer keeps the address computation in the loop, as in retail.)
static inline void Drop(s32 *monitor)
{
    if ((u8)SHandle_isAlive(*monitor)) {
        CTask_kill(SHandle_h2p(*monitor));
    }
}

// Fades the music and leaves the menu.
static inline void Leave(Obj *self, Step *step, s32 accepted, f32 time)
{
    Snd *s = self->snd;
    self->accepted = accepted;
    MenuMusic_fadeTo(s, 0.0f, time);
    Task_setStep(step, 8);
    Task_pushStep(step, 6, 0);
}

/* Main sequence of the selection: each player chooses first the monkey that throws, then the monkey used as hammer;
 * going back from the first page leaves the screen. */
void ApeThrowSelect_run(Obj *self, Step *step)
{
    u16 column, row;

    switch (Task_getStep(step)) {
    case 0: {
        ApeThrowSelect_addTask(self, "Camera", &Obj::Camera, 0x10);
        for (s32 i = 0; i < 8; i++) {
            if (playerStatus.unlocked[D_00696690[0][i].flag] || i < 2) {
                self->owned[0][0][i] = 1;
            } else {
                self->owned[0][0][i] = 0;
            }
            if (playerStatus.unlocked[D_00696690[1][i].flag] || i < 2) {
                self->owned[1][0][i] = 1;
            } else {
                self->owned[1][0][i] = 0;
            }
        }
        CursorGrid_setSize(&self->cursors[0], 2, 4, 0, 0);
        CursorGrid_setSize(&self->cursors[1], 2, 4, 0, 0);
        self->phase = 0.0f;
        spriteLayers_create(3, 0x40, 0);
        spriteLayers_create(5, 0x40, 0);
        spriteLayers_create(4, 0x40, 0);
        GameLayoutSet_load(&self->menu, 0, 3, "/minigame/apethrow/static", "ui", "ui_botan02");
        self->menu.layers.time[0] = self->menu.layers.end[0];
        GameLayoutSet_load(&self->menu, 3, 3, "/minigame/apethrow/static", "ui", "cursor");
        self->menu.layers.state[3] = 4;
        GameLayoutSet_takePicture(&self->menu, 4, 3, "cur_1");
        self->menu.layers.state[4] = 4;
        GameLayoutSet_takePicture(&self->menu, 5, 3, "cur_2");
        self->menu.layers.state[5] = 4;
        GameLayoutSet_load(&self->menu, 6, 3, "/minigame/apethrow/static", "ui", "play_hukidashi");
        self->menu.layers.state[6] = 2;
        self->menu.layers.time[6] = 0.0f;
        self->menu.layers.next[6] = 30.0f;
        GameLayoutSet_takePicture(&self->menu, 7, 6, "play_1");
        self->menu.layers.state[7] = 4;
        GameLayoutSet_takePicture(&self->menu, 8, 6, "play1_base");
        self->menu.layers.state[8] = 4;
        GameLayoutSet_takePicture(&self->menu, 9, 6, "play_2");
        self->menu.layers.state[9] = 4;
        GameLayoutSet_takePicture(&self->menu, 10, 6, "play2_base");
        self->menu.layers.state[10] = 4;
        GameLayoutSet_load(&self->menu, 1, 5, "/minigame/apethrow/static", "ui", "sensyu_title");
        self->menu.layers.state[1] = 4;
        self->menu.layers.end[1] = 30.0f;
        GameLayoutSet_load(&self->menu, 2, 4, "/minigame/apethrow/static", "ui", "title_hanma");
        self->menu.layers.state[2] = 4;
        self->menu.layers.end[2] = 30.0f;
        GameLayoutSet_load(&self->gauges[0], 0, 5, "/minigame/apethrow/static", "ui", "pram");
        self->gauges[0].layers.state[0] = 4;
        GameLayoutSet_load(&self->gauges[1], 0, 4, "/minigame/apethrow/static", "ui", "pram_hanma");
        self->gauges[1].layers.state[0] = 4;

        const char *athlete[10] = {
            "sensyu_l1", "|play_1|play_1", "power_1", "balance_1", "stamina_1",
            "sensyu_l2", "|play_2|play_2", "power_2", "balance_2", "stamina_2",
        };
        const char *hammer[10] = {
            "hanma_l1", "|play_1|play_1", "omosa_1", "stamina_1", "konjyou_1",
            "hanma_l2", "|play_2|play_2", "omosa_2", "stamina_2", "konjyou_2",
        };
        for (s32 i = 0; i < 10; i++) {
            GameLayoutSet_takePicture(&self->gauges[0], i + 1, 0, athlete[i]);
            self->gauges[0].layers.setState(i + 1, 4);
            self->gauges[0].layers.setFlags(i + 1, 0);
            GameLayoutSet_takePicture(&self->gauges[1], i + 1, 0, hammer[i]);
            self->gauges[1].layers.setState(i + 1, 4);
            self->gauges[1].layers.setFlags(i + 1, 0);
            if (i == 0 || i == 5) {
                self->gauges[0].layers.setState(i + 1, 4);
                self->gauges[0].layers.addFlags(i + 1, 2);
                self->gauges[0].layers.setTime(i + 1, 30.0f);
                self->gauges[1].layers.setState(i + 1, 4);
                self->gauges[1].layers.addFlags(i + 1, 2);
                self->gauges[1].layers.setTime(i + 1, 30.0f);
            } else if (i == 1 || i == 6) {
                self->gauges[0].layers.setState(i + 1, 4);
                self->gauges[1].layers.setState(i + 1, 4);
            } else {
                self->gauges[0].layers.setState(i + 1, 4);
                self->gauges[0].layers.addFlags(i + 1, 4);
                self->gauges[0].layers.setTime(i + 1, 100.0f);
                self->gauges[1].layers.setState(i + 1, 4);
                self->gauges[1].layers.addFlags(i + 1, 4);
                self->gauges[1].layers.setTime(i + 1, 100.0f);
            }
        }
        GameLayoutSet_load(&self->others[0], 0, 5, "/minigame/apethrow/static", "ui", "sensyu_small");
        self->others[0].layers.state[0] = 4;
        self->others[0].layers.time[0] = 30.0f;
        GameLayoutSet_load(&self->others[1], 0, 4, "/minigame/apethrow/static", "ui", "hanma_small");
        self->others[1].layers.state[0] = 4;

        const char *athletes[8] = {
            "sensyu_1", "sensyu_5", "sensyu_2", "sensyu_6", "sensyu_3", "sensyu_7", "sensyu_4", "sensyu_8",
        };
        const char *hammers[8] = {
            "hanma_1", "hanma_5", "hanma_2", "hanma_6", "hanma_3", "hanma_7", "hanma_4", "hanma_8",
        };
        for (s32 i = 0; i < 8; i++) {
            GameLayoutSet_takePicture(&self->others[0], i + 1, 0, athletes[i]);
            self->others[0].layers.setState(i + 1, 0);
            self->others[0].layers.setFlags(i + 1, 2);
            GameLayoutSet_takePicture(&self->others[1], i + 1, 0, hammers[i]);
            self->others[1].layers.setState(i + 1, 0);
            self->others[1].layers.setFlags(i + 1, 2);
        }
        self->opened = 0;
        self->ready[0][0] = 0;
        self->ready[1][0] = 0;
        if (self->choice->players == 2) {
            self->ready[0][1] = 0;
            self->ready[1][1] = 0;
        } else {
            self->ready[0][1] = 1;
            self->ready[1][1] = 1;
        }
        {
            Snd *s = self->snd;
            const char *bgm = "j_9";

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
            {
                Snd *t = self->snd;

                bgm_play(t->handle);
                bgm_setVolume(t->handle, t->volume);
                t->playing = 1;
            }
        }
        while (0) { /* matching device: block boundary before the call */
        }
        Task_nextStep(step);
        break;
    }
    case 1:
        self->eye = Vec2(-600.0f, 30.0f);
        self->target = Vec2(-520.0f, 20.0f);
        // When both players hold the same entry, the second one moves to the other column.
        if (Same(self->choice->entry[1][0], self->choice->entry[0][0]) && self->choice->players == 2) {
            s32 entry = self->choice->entry[1][0];

            self->choice->entry[1][0] = IsOdd(self->choice->entry[0][0]) ? entry & ~1 : entry | 1;
        }
        {
            u16 entry = self->choice->entry[0][0];

            column = entry & 1;
            row = entry >> 1;
            CursorGrid_setPlace(&self->cursors[0], column, row);
        }
        {
            u16 entry = self->choice->entry[1][0];

            column = entry & 1;
            row = entry >> 1;
            CursorGrid_setPlace(&self->cursors[1], column, row);
        }
        self->page = 0;
        ApeThrowSelect_playPageAnimation(self, 0, 0);
        ApeThrowSelect_showChosenMonkeys(self, self->page);
        ApeThrowSelect_updateRatings(self, self->page, 1);
        self->menu.layers.setState(7, 3);
        self->menu.layers.setTime(7, 0.0f);
        self->menu.layers.setState(8, 3);
        self->menu.layers.setTime(8, 0.0f);
        if (self->choice->players == 2) {
            self->menu.layers.setState(9, 3);
            self->menu.layers.setTime(9, 0.0f);
            self->menu.layers.setState(10, 3);
            self->menu.layers.setTime(10, 0.0f);
        }
        Task_setStep(step, 3);
        if (self->opened == 0) {
            Task_pushStep(step, 5, 0);
            self->opened = 1;
        }
        break;
    case 2:
        self->eye = Vec2(-600.0f, 30.0f);
        self->target = Vec2(-520.0f, 20.0f);
        // When both players hold the same entry, the second one moves to the other column.
        if (Same(self->choice->entry[1][1], self->choice->entry[0][1]) && self->choice->players == 2) {
            s32 entry = self->choice->entry[1][1];

            self->choice->entry[1][1] = IsOdd(self->choice->entry[0][1]) ? entry & ~1 : entry | 1;
        }
        {
            u16 entry = self->choice->entry[0][1];

            column = entry & 1;
            row = entry >> 1;
            CursorGrid_setPlace(&self->cursors[0], column, row);
        }
        {
            u16 entry = self->choice->entry[1][1];

            column = entry & 1;
            row = entry >> 1;
            CursorGrid_setPlace(&self->cursors[1], column, row);
        }
        self->page = 1;
        ApeThrowSelect_playPageAnimation(self, 1, 0);
        ApeThrowSelect_showChosenMonkeys(self, self->page);
        ApeThrowSelect_updateRatings(self, self->page, 1);
        Task_setStep(step, 3);
        break;
    case 3:
        if (self->others[self->page].layers.getState(0) == 0) {
            self->menu.layers.state[4] = 0;
            if (self->choice->players == 2) {
                self->menu.layers.state[5] = 0;
            }
            Task_nextStep(step);
        }
        break;
    case 4: {
        Pair cell;
        bool changed;

        for (s32 i = 0; i < self->choice->players; i++) {
            if (self->choice->players == 2) {
                cell = *CursorGrid_getPlace(&self->cursors[1 - i]);
                CursorGrid_fill(&self->cursors[i], 0);
                CursorGrid_setCell(&self->cursors[i], cell.x, cell.y, -3);
            }
            if (self->ready[self->page][i] == 0) {
                if (CursorGrid_update(&self->cursors[i], i, 2, 0)) {
                    sound_play(Octaword_fromText("COM3_NSYS_Cursor"));
                    ApeThrowSelect_showChosenMonkeys(self, self->page);
                }
            }
            if ((s32)MenuKeys_get(&menuKeys[i], 0) == 6) {
                sound_play(Octaword_fromText("COM3_NSYS_Cansel"));
                (&self->ready[0][0])[self->page * 2 + i]--;
            } else if ((s32)MenuKeys_get(&menuKeys[i], 0) == 5 && self->ready[self->page][i] == 0) {
                cell = *CursorGrid_getPlace(&self->cursors[i]);
                if (self->owned[self->page][cell.y][cell.x]) {
                    sound_play(Octaword_fromText("COM3_NSYS_OK"));
                    self->choice->entry[i][self->page] = cell.x + cell.y * 2;
                    self->ready[self->page][i] = 1;
                } else {
                    sound_play(Octaword_fromText("COM3_NSYS_Invalid"));
                }
            }
        }
        changed = false;
        if (self->ready[self->page][0] < 0 || self->ready[self->page][1] < 0) {
            changed = true;
            if (self->page == 0) {
                Leave(self, step, 0, 0.25f);
            } else {
                if (self->ready[self->page][0] < 0) {
                    self->ready[0][0] = 0;
                    self->ready[1][0] = 0;
                } else {
                    self->ready[0][1] = 0;
                    self->ready[1][1] = 0;
                }
                Task_setStep(step, 1);
            }
        } else if (self->ready[self->page][0] == 1 && self->ready[self->page][1] == 1) {
            changed = true;
            if (self->page == 0) {
                Task_setStep(step, 2);
            } else {
                self->menu.layers.state[0] = -1;
                Leave(self, step, 1, 0.25f);
            }
        }
        if (changed) {
            self->gauges[self->page].layers.setTime(0, 30.0f);
            ApeThrowSelect_playPageAnimation(self, self->page, 1);
            self->menu.layers.state[4] = 4;
            self->menu.layers.state[5] = 4;
        }
        ApeThrowSelect_updateRatings(self, self->page, 0);
        break;
    }
    case 5:
        screenFade_fromBlack(0.25f);
        Task_setStep(step, 7);
        break;
    case 6:
        screenFade_toBlack(0.25f);
        Task_setStep(step, 7);
        break;
    case 7:
        if (!screenFade_isBusy()) {
            Task_popStep(step);
        }
        break;
    case 8:
        for (s32 i = 0; i < 2; i++) {
            for (s32 j = 0; j < 2; j++) {
                Drop(&self->monitors[j][i]);
            }
        }
        GameLayoutSet_clear(&self->menu);
        for (s32 i = 0; i < 2; i++) {
            GameLayoutSet_clear(&self->gauges[i]);
            GameLayoutSet_clear(&self->others[i]);
        }
        spriteLayers_delete(3);
        spriteLayers_delete(5);
        spriteLayers_delete(4);
        TaskList_deleteAll(self);
        return;
    }

    GameLayoutSet_update(&self->menu);
    for (s32 i = 0; i < 2; i++) {
        GameLayoutSet_update(&self->gauges[i]);
        GameLayoutSet_update(&self->others[i]);
    }
#ifdef VERSION_SCPS_15096
    v4si offset = Vec4(16.0f / 512.0f, 156.0f / pictureHeight, 0.0f, 0.0f);
#else
    v4si offset = Vec4(16.0f / 512.0f, 0.34821424f, 0.0f, 0.0f);
#endif
    for (s32 i = 0; i < 2; i++) {
        if ((u8)SHandle_isAlive(self->monitors[0][i])) {
            Item *e = GameLayoutSet_getSprite(&self->gauges[i], 2, 0);
            s128 pos = Add((v4sf)Vec4(e->x, e->y, 0.0f, 0.0f), (v4sf)offset);

            TextLabel_setScreenPlace(SHandle_h2p(self->monitors[0][i]), pos);
        }
        if ((u8)SHandle_isAlive(self->monitors[1][i])) {
            Item *e = GameLayoutSet_getSprite(&self->gauges[i], 7, 0);
            s128 pos = Add((v4sf)Vec4(e->x, e->y, 0.0f, 0.0f), (v4sf)offset);

            TextLabel_setScreenPlace(SHandle_h2p(self->monitors[1][i]), pos);
        }
    }
}
