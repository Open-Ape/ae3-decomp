/* Main sequence of the synastry fortune menu. The task names, textures and sprites are in the strings;
   the other names are inferred. */
#include "common.h"

struct Step;
struct Name {
    s128 lo, hi;
};

/* The step and time arrays belong to the sprite menu at +0x23C. */
struct Menu {
    u8 pad000[0x84];
    s32 state[128];
    f32 time[64];
    f32 duration[64];
    u8 pad484[0x508 - 0x484];
};

struct FortuneSynastry {
    u8 pad000[0x23C];
    Menu menu;
    s32 confirmed;

    void BackGround(Step *) __asm__("FortuneSynastry_runBackGround");
    void InputPersonInfo(Step *) __asm__("FortuneSynastry_runInputPersonInfo");
    void SynastryResult(Step *) __asm__("FortuneSynastry_runSynastryResult");
};

typedef void (FortuneSynastry::*Handler)(Step *);

extern "C" {
u32 Task_getStep(Step *);
void Task_setStep(Step *, s32);
void Task_nextStep(Step *);
void Task_popStep(Step *);
void **TaskList_find(FortuneSynastry *, const char *);
void TaskList_deleteAll(FortuneSynastry *);
s32 screenFade_isBusy();
void screenFade_toBlack(f32);
void screenFade_fromBlack(f32);
void *getGlobalValues();
bool spriteLayers_create(s32, s32, s32);
void spriteLayers_delete(s32);
void GameLayoutSet_load(Menu *, s32, s32, const char *, const char *, const char *);
void GameLayoutSet_takePicture(Menu *, s32, s32, const char *);
void GameLayoutSet_clear(Menu *);
void GameLayoutSet_update(Menu *);
Name Octaword_fromText(const char *) throw();
s32 Variables_getNumber(void *, const Name &);
void Variables_setNumber(void *, const Name &, s32);
void *FortuneSynastry_addTask(FortuneSynastry *, const char *, Handler, s32);
}

extern "C" void FortuneSynastry_run(FortuneSynastry *self, Step *step)
{
    switch (Task_getStep(step)) {
    case 0:
        screenFade_toBlack(0.0f);
        spriteLayers_create(3, 0x20, 0x20);
        GameLayoutSet_load(&self->menu, 0, 3, "/fortune", "fortune", "ui_yesno");
        if ((u8)Variables_getNumber(getGlobalValues(), Octaword_fromText("fortune_synastry")) == 1) {
            self->menu.state[0] = 1;
        } else {
            self->menu.state[0] = 0;
            self->menu.time[0] = self->menu.duration[0];
            Variables_setNumber(getGlobalValues(), Octaword_fromText("fortune_synastry"), 1);
        }
        GameLayoutSet_load(&self->menu, 1, 3, "/fortune", "fortune", "maku");
        self->menu.state[1] = 4;
        GameLayoutSet_takePicture(&self->menu, 2, 1, "s_pol");
        self->menu.state[2] = 4;
        GameLayoutSet_takePicture(&self->menu, 3, 1, "maku");
        self->menu.state[3] = 4;
        GameLayoutSet_takePicture(&self->menu, 4, 1, "waku");
        self->menu.state[4] = 4;
        GameLayoutSet_takePicture(&self->menu, 5, 1, "hart_a");
        self->menu.state[5] = 4;
        GameLayoutSet_takePicture(&self->menu, 6, 1, "hart_b");
        self->menu.state[6] = 4;
        GameLayoutSet_takePicture(&self->menu, 7, 1, "hart_c");
        self->menu.state[7] = 4;
        GameLayoutSet_takePicture(&self->menu, 8, 1, "hart_d");
        self->menu.state[8] = 4;
        FortuneSynastry_addTask(self, "BackGround", &FortuneSynastry::BackGround, 0x10);
        Task_nextStep(step);
        break;
    case 1:
        FortuneSynastry_addTask(self, "InputPersonInfo", &FortuneSynastry::InputPersonInfo, 0x10);
        Task_nextStep(step);
        break;
    case 2:
        if (!TaskList_find(self, "InputPersonInfo")) {
            if (self->confirmed) {
                Task_setStep(step, 4);
            } else {
                Task_setStep(step, 3);
            }
        }
        break;
    case 3:
        Task_setStep(step, 9);
        break;
    case 4:
        FortuneSynastry_addTask(self, "SynastryResult", &FortuneSynastry::SynastryResult, 0x10);
        Task_nextStep(step);
        break;
    case 5:
        if (!TaskList_find(self, "SynastryResult")) {
            if (self->confirmed) {
                Task_setStep(step, 9);
            } else {
                self->menu.state[1] = 4;
                self->menu.state[2] = 4;
                self->menu.state[3] = 4;
                self->menu.state[4] = 4;
                self->menu.state[5] = 4;
                self->menu.state[6] = 4;
                self->menu.state[7] = 4;
                self->menu.state[8] = 4;
                Task_setStep(step, 1);
            }
        }
        break;
    case 6:
        screenFade_fromBlack(0.25f);
        Task_setStep(step, 8);
        break;
    case 7:
        screenFade_toBlack(0.25f);
        Task_setStep(step, 8);
        break;
    case 8:
        if (!screenFade_isBusy()) {
            Task_popStep(step);
        }
        break;
    case 9:
        GameLayoutSet_clear(&self->menu);
        spriteLayers_delete(3);
        spriteLayers_delete(0x21);
        TaskList_deleteAll(self);
        break;
    }
    GameLayoutSet_update(&self->menu);
}
