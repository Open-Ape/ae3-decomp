#include "common.h"

struct Step;
struct Name {
    s128 a, b;
};
struct Date {
    s32 v[7];
};
struct Src {
    u8 pad0[0x1C];
    Date f1C;
};
struct Node {
    u8 pad0[0x140];
    s32 f140;
};
struct Ent {
    u8 pad0[0xFC];
    Node *fFC;
};
struct Obj {
    u8 pad0[0x238];
    s16 f238[4 * 0x16E];
    u8 fDA8[0x84];
    s32 fE2C[32];
    s32 fEAC[96];
    f32 f102C[64];
    f32 f112C[32];
    f32 f11AC[32];
    f32 f122C[32];
    s32 f12AC;
    s32 f12B0;
    void *f12B4;
    void *f12B8;
    Src *f12BC;
    Date f12C0;
    void *f12DC;
    s32 f12E0;
    u8 f12E4[0x1520 - 0x12E4];
    s32 f1520;
    s32 f1524;
    void BackGround(Step *) __asm__("FortuneToday_runBackGround");
    void SelectBirthday(Step *) __asm__("FortuneToday_runSelectBirthday");
    void TodayResult(Step *) __asm__("FortuneToday_runTodayResult");
};
typedef void (Obj::*Handler)(Step *);
extern "C" {
extern f32 game_pictureTime;
u32 Task_getStep(Step *);
void Task_setStep(Step *, s32);
void Task_nextStep(Step *);
void Task_popStep(Step *);
void **TaskList_find(Obj *, const char *);
void TaskList_deleteAll(Obj *);
s32 screenFade_isBusy(void);
void screenFade_toBlack(f32);
void screenFade_fromBlack(f32);
bool spriteLayers_create(s32, s32, s32);
void spriteLayers_delete(s32);
void GameLayoutSet_load(void *, s32, s32, const char *, const char *, const char *);
void GameLayoutSet_clear(void *);
void GameLayoutSet_update(void *);
void *FortuneToday_addTask(void *, const char *, Handler, s32);
void CursorGrid_setSize(void *, s32, s32, s32, s32);
u32 FortuneDate_getDayNumber(void *);
void *getGlobalValues(void);
Name Octaword_fromText(const char *) throw();
s32 Variables_getNumber(void *, const Name &);
void Variables_setNumber(void *, const Name &, s32);
s32 SHandle_isAlive(void *);
void *SHandle_h2p(void *);
void CTask_kill(void *);
void MonkeyPacks_release(void *, s32);
Ent *MonkeyPacks_getModel(void *, s32);
s32 Animator_advance(Node *, s32, s32, f32);
void Animator_updateSimulations(Node *);
void FortuneToday_run(Obj *self, Step *step);
}

/* Main sequence of the fortune of the day: shuffles the texts for all 366 days by today's date, then starts the
 * calendar and the result. */
void FortuneToday_run(Obj *self, Step *step)
{
    switch (Task_getStep(step)) {
    case 0: {
        s32 i, j, k;
        u32 seed;

        screenFade_toBlack(0.0f);
        spriteLayers_create(0x21, 0x10, 0x20);
        spriteLayers_create(3, 0x20, 0x20);
        GameLayoutSet_load(self->fDA8, 0, 3, "/fortune", "fortune", "ui_yesno");
        if ((u8)Variables_getNumber(getGlobalValues(), Octaword_fromText("fortune_today")) == 1) {
            self->fE2C[0] = 1;
        } else {
            self->fE2C[0] = 0;
            self->f102C[0] = self->f112C[0];
            Variables_setNumber(getGlobalValues(), Octaword_fromText("fortune_today"), 1);
        }
        GameLayoutSet_load(self->fDA8, 1, 3, "/fortune", "fortune", "star_botan");
        self->fE2C[1] = 2;
        self->f11AC[1] = 2.0f;
        self->f122C[1] = 2.0f;
        GameLayoutSet_load(self->fDA8, 2, 3, "/fortune", "fortune", "star_botan_eff_r");
        self->f11AC[2] = 2.0f;
        self->f122C[2] = 2.0f;
        self->f1520 = -1;
        self->f1524 = -1;
        FortuneToday_addTask(self, "BackGround", &Obj::BackGround, 0x10);
        self->f12C0 = self->f12BC->f1C;
        CursorGrid_setSize(self->f12E4, 0xC, 1, 1, 0);
        for (i = 0; i < 0x16E; i++) {
            self->f238[i] = -1;
            self->f238[i + 1 * 0x16E] = -1;
            self->f238[i + 2 * 0x16E] = -1;
            self->f238[i + 3 * 0x16E] = -1;
        }
        seed = FortuneDate_getDayNumber(self->f12B4);
        for (j = 0; j < 0x16E; j++) {
            for (k = 0; k < 4; k++) {
                u32 idx;

                seed *= 5;
                seed += 0xB;
                idx = seed % 0x16E;
                for (;;) {
                    if (*(self->f238 + (k * 0x16E + idx)) == -1) {
                        break;
                    }
                    idx++;
                    if (idx >= 0x16E) {
                        idx = 0;
                    }
                }
                *(self->f238 + (k * 0x16E + idx)) = j;
            }
        }
        Task_nextStep(step);
        break;
    }
    case 1:
        FortuneToday_addTask(self, "SelectBirthday", &Obj::SelectBirthday, 0x10);
        Task_nextStep(step);
        break;
    case 2:
        if (!TaskList_find(self, "SelectBirthday")) {
            if (self->f12B0) {
                Task_setStep(step, 3);
            } else {
                Task_setStep(step, 8);
            }
        }
        break;
    case 3:
        spriteLayers_delete(4);
        FortuneToday_addTask(self, "TodayResult", &Obj::TodayResult, 0x10);
        Task_nextStep(step);
        break;
    case 4:
        if (!TaskList_find(self, "TodayResult")) {
            Task_setStep(step, 1);
        }
        break;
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
        if ((u8)SHandle_isAlive(self->f12DC)) {
            CTask_kill(SHandle_h2p(self->f12DC));
        }
        if (self->f1524 >= 0) {
            MonkeyPacks_release(self->f12B8, self->f1524);
        }
        self->f1520 = -1;
        self->f1524 = -1;
        GameLayoutSet_clear(self->fDA8);
        spriteLayers_delete(3);
        spriteLayers_delete(0x21);
        TaskList_deleteAll(self);
        break;
    }
    if (self->f1524 >= 0) {
        Node *n = MonkeyPacks_getModel(self->f12B8, self->f1524)->fFC;
        Animator_advance(n, 1, 0, game_pictureTime);
        if (n->f140) {
            Animator_updateSimulations(n);
        }
    }
    GameLayoutSet_update(self->fDA8);
}
