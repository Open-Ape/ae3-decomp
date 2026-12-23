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

    void BackGround(Step *) __asm__("func_001FBB3C");
    void InputPersonInfo(Step *) __asm__("func_001FA414");
    void SynastryResult(Step *) __asm__("func_001F876C");
};

typedef void (FortuneSynastry::*Handler)(Step *);

extern "C" {
u32 func_0025B1E0(Step *);
void func_0025B284(Step *, s32);
void func_0025B2AC(Step *);
void func_0025B2E0(Step *);
void **func_0025B758(FortuneSynastry *, const char *);
void func_0025B844(FortuneSynastry *);
s32 func_0026CC60();
void func_0026CCF0(f32);
void func_0026CD6C(f32);
void *func_00271668();
bool func_00288498(s32, s32, s32);
void func_00288530(s32);
void func_0028E758(Menu *, s32, s32, const char *, const char *, const char *);
void func_0028E96C(Menu *, s32, s32, const char *);
void func_0028EA44(Menu *);
void func_0028ED00(Menu *);
Name Octaword_fromText(const char *) throw();
s32 func_003713F8(void *, const Name &);
void func_00371424(void *, const Name &, s32);
void *func_004D10A8(FortuneSynastry *, const char *, Handler, s32);
}

extern "C" void func_001F8334(FortuneSynastry *self, Step *step)
{
    switch (func_0025B1E0(step)) {
    case 0:
        func_0026CCF0(0.0f);
        func_00288498(3, 0x20, 0x20);
        func_0028E758(&self->menu, 0, 3, "/fortune", "fortune", "ui_yesno");
        if ((u8)func_003713F8(func_00271668(), Octaword_fromText("fortune_synastry")) == 1) {
            self->menu.state[0] = 1;
        } else {
            self->menu.state[0] = 0;
            self->menu.time[0] = self->menu.duration[0];
            func_00371424(func_00271668(), Octaword_fromText("fortune_synastry"), 1);
        }
        func_0028E758(&self->menu, 1, 3, "/fortune", "fortune", "maku");
        self->menu.state[1] = 4;
        func_0028E96C(&self->menu, 2, 1, "s_pol");
        self->menu.state[2] = 4;
        func_0028E96C(&self->menu, 3, 1, "maku");
        self->menu.state[3] = 4;
        func_0028E96C(&self->menu, 4, 1, "waku");
        self->menu.state[4] = 4;
        func_0028E96C(&self->menu, 5, 1, "hart_a");
        self->menu.state[5] = 4;
        func_0028E96C(&self->menu, 6, 1, "hart_b");
        self->menu.state[6] = 4;
        func_0028E96C(&self->menu, 7, 1, "hart_c");
        self->menu.state[7] = 4;
        func_0028E96C(&self->menu, 8, 1, "hart_d");
        self->menu.state[8] = 4;
        func_004D10A8(self, "BackGround", &FortuneSynastry::BackGround, 0x10);
        func_0025B2AC(step);
        break;
    case 1:
        func_004D10A8(self, "InputPersonInfo", &FortuneSynastry::InputPersonInfo, 0x10);
        func_0025B2AC(step);
        break;
    case 2:
        if (!func_0025B758(self, "InputPersonInfo")) {
            if (self->confirmed) {
                func_0025B284(step, 4);
            } else {
                func_0025B284(step, 3);
            }
        }
        break;
    case 3:
        func_0025B284(step, 9);
        break;
    case 4:
        func_004D10A8(self, "SynastryResult", &FortuneSynastry::SynastryResult, 0x10);
        func_0025B2AC(step);
        break;
    case 5:
        if (!func_0025B758(self, "SynastryResult")) {
            if (self->confirmed) {
                func_0025B284(step, 9);
            } else {
                self->menu.state[1] = 4;
                self->menu.state[2] = 4;
                self->menu.state[3] = 4;
                self->menu.state[4] = 4;
                self->menu.state[5] = 4;
                self->menu.state[6] = 4;
                self->menu.state[7] = 4;
                self->menu.state[8] = 4;
                func_0025B284(step, 1);
            }
        }
        break;
    case 6:
        func_0026CD6C(0.25f);
        func_0025B284(step, 8);
        break;
    case 7:
        func_0026CCF0(0.25f);
        func_0025B284(step, 8);
        break;
    case 8:
        if (!func_0026CC60()) {
            func_0025B2E0(step);
        }
        break;
    case 9:
        func_0028EA44(&self->menu);
        func_00288530(3);
        func_00288530(0x21);
        func_0025B844(self);
        break;
    }
    func_0028ED00(&self->menu);
}
