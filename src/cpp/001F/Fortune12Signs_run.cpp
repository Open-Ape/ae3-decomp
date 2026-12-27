#include "common.h"

struct Step;
struct Name {
    s128 a, b;
};
struct Pair {
    s32 a, b;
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
    u8 pad0[0x23C];
    u8 f23C[0x2C0 - 0x23C];
    s32 f2C0[32];
    s32 f340[96];
    f32 f4C0[(0x74C - 0x4C0) / 4];
    Src *f74C;
    void *f750;
    s32 f754;
    u8 pad758[0x7D8 - 0x758];
    Date f7D8;
    u8 pad7F4[0x88C - 0x7F4];
    s32 f88C;
    s32 f890;
    s32 f894;
    s32 f898;
    s32 f89C;
    void *f8A0;
    void BackGround(Step *) __asm__("Fortune12Signs_runBackGround");
    void SelectSigns(Step *) __asm__("Fortune12Signs_runSelectSigns");
};
typedef void (Obj::*Handler)(Step *);
extern "C" {
extern f32 game_pictureTime;
u32 Task_getStep(Step *);
void Task_setStep(Step *, s32);
void Task_nextStep(Step *);
void Task_popStep(Step *);
s32 TaskList_find(Obj *, const char *);
void TaskList_deleteAll(Obj *);
s32 screenFade_isBusy(void);
void screenFade_toBlack(f32);
void screenFade_fromBlack(f32);
bool spriteLayers_create(s32, s32, s32);
void spriteLayers_delete(s32);
void GameLayoutSet_load(void *, s32, s32, const char *, const char *, const char *);
void GameLayoutSet_takePicture(void *, s32, s32, const char *);
void GameLayoutSet_clear(void *);
void GameLayoutSet_update(void *);
void *Fortune12Signs_addTask(void *, const char *, Handler, s32);
s32 FortuneReading_getStarSign(Src *, Date *);
void *getGlobalValues(void);
void Variables_setNumber(void *, const Name &, s32);
Name Octaword_fromText(const char *) throw();
s32 SHandle_isAlive(void *);
void *SHandle_h2p(void *);
void CTask_kill(void *);
void MonkeyPacks_release(void *, s32);
Ent *MonkeyPacks_getModel(void *, s32);
s32 Animator_advance(Node *, s32, s32, f32);
void Animator_updateSimulations(Node *);
void Fortune12Signs_run(Obj *self, Step *step);
}

/* Main sequence of the fortune by star sign: loads the layouts, starts background and sign selection and cleans up;
 * also animates the shown monkey. */
void Fortune12Signs_run(Obj *self, Step *step)
{
    switch (Task_getStep(step)) {
    case 0: {
        s32 none = -1;
        screenFade_toBlack(0.0f);
        spriteLayers_create(3, 0x20, 0x20);
        GameLayoutSet_load(self->f23C, 0, 3, "/fortune", "fortune", "ui_yesno");
        GameLayoutSet_load(self->f23C, 1, 3, "/fortune", "fortune", "ura_navi_mes");
        self->f340[1] |= 0x10;
        GameLayoutSet_takePicture(self->f23C, 5, 1, "cancelName");
        self->f2C0[5] = 0;
        self->f340[5] = 2;
        self->f4C0[5] = 0.0f;
        GameLayoutSet_takePicture(self->f23C, 6, 1, "decideName");
        self->f340[6] = 2;
        self->f4C0[6] = 0.0f;
        GameLayoutSet_takePicture(self->f23C, 7, 1, "decideName");
        self->f4C0[7] = 0.0f;
        self->f340[7] = 8;
        GameLayoutSet_takePicture(self->f23C, 8, 1, "decideBase");
        self->f340[8] = 8;
        GameLayoutSet_takePicture(self->f23C, 9, 1, "buttonCross");
        self->f340[9] = 8;
        GameLayoutSet_takePicture(self->f23C, 10, 1, "buttonCircle");
        self->f340[10] = 8;
        GameLayoutSet_load(self->f23C, 11, 3, "/fortune", "fortune", "hukidashi_r");
        self->f2C0[11] = 4;
        self->f88C = none;
        self->f890 = none;
        self->f894 = none;
        self->f898 = none;
        Fortune12Signs_addTask(self, "BackGround", &Obj::BackGround, 0x10);
        {
            Src *src = self->f74C;
            self->f7D8 = src->f1C;
            self->f754 = FortuneReading_getStarSign(src, &src->f1C);
        }
        {
            void *t = getGlobalValues();
            const Name &n = Octaword_fromText("fortune_12signs");
            register void *table asm("$4") = t; /* matching device: register pin */
            s32 one = 1;

            /* matching device: opaque constant read after the pin; gives retail's a0, a2, a1 argument order */
            __asm__("" : "+r"(one) : "r"(table));
            Variables_setNumber(table, n, one);
        }
        Task_nextStep(step);
        break;
    }
    case 1:
        Fortune12Signs_addTask(self, "SelectSigns", &Obj::SelectSigns, 0x10);
        Task_nextStep(step);
        break;
    case 2:
        if (!TaskList_find(self, "SelectSigns")) {
            Task_setStep(step, 6);
        }
        break;
    case 3:
        screenFade_fromBlack(0.25f);
        Task_setStep(step, 5);
        break;
    case 4:
        screenFade_toBlack(0.25f);
        Task_setStep(step, 5);
        break;
    case 5:
        if (!screenFade_isBusy()) {
            Task_popStep(step);
        }
        break;
    case 6:
        if ((u8)SHandle_isAlive(self->f8A0)) {
            CTask_kill(SHandle_h2p(self->f8A0));
        }
        if (self->f890 >= 0) {
            MonkeyPacks_release(self->f750, self->f890);
        }
        self->f88C = -1;
        self->f890 = -1;
        GameLayoutSet_clear(self->f23C);
        spriteLayers_delete(3);
        spriteLayers_delete(0x21);
        TaskList_deleteAll(self);
        break;
    }
    if (self->f890 >= 0) {
        Node *n = MonkeyPacks_getModel(self->f750, self->f890)->fFC;
        Animator_advance(n, 1, 0, game_pictureTime);
        if (n->f140) {
            Animator_updateSimulations(n);
        }
    }
    GameLayoutSet_update(self->f23C);
}
