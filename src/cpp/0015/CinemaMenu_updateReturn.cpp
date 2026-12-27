#include "m2c_ee_packed.h"
#include "quadword_pair.h"

namespace MenuSelection {


/* Partial layouts inferred from the selection updates and menu labels. */
struct Entry {
    u8 pad[0x24];
    s32 value;
    u8 pad28[4];
    u8 increasing;
};
struct Controller {
    u8 pad[0x174];
    s32 state;
};

extern "C" {
extern s32 menuKeys, D_00731234;
extern void *windowManager, *D_00731238;
extern char D_006CBDC0[], D_006CC910[], D_006CC920[];
extern QuadwordPair D_006CC7B0, D_006CC7D0, D_006CC7F0, D_006CC810;
extern QuadwordPair D_006CC830, D_006CC850, D_006CC870, D_006CC890;
extern QuadwordPair D_006CC8B0, D_006CC8D0, D_006CC8F0;
Entry *CinemaMenu_getItem(Controller *, s16);
s32 CinemaMenu_isDirectionPressed(Controller *, s32);
s32 sound_play(const QuadwordPair *);
s32 MenuKeys_get(s32 *, s32);
void WindowManager_construct(void *);
s32 WindowManager_open(void *, s32, s32);
void WindowManager_showMessage(void *, s32, char *, char *, QuadwordPair *);
void *WindowManager_getText(void *, s32);
s32 SHandle_isAlive(void *);
void *SHandle_h2p(void *);
void TextLabel_setStepsPerFrame(void *, s32);
void WindowManager_setTextStays(void *, s32, s32);
void WindowManager_close(void *, s32);
void YesNoAnswers_construct(void *);
void YesNoAnswers_destruct(void *);
void YesNoAnswers_load(void *, s32, u8, u8);
void YesNoAnswers_setOffset(void *, s128);
void YesNoAnswers_choose(void *, s32, f32);
void YesNoAnswers_draw(void *);
void YesNoAnswers_update(void *);
s32 YesNoAnswers_isYes(void *);
}

static inline void *manager()
{
    if (!windowManager) {
        void *p = ::operator new(0x1000);
        WindowManager_construct(p);
        windowManager = p;
    }
    return windowManager;
}

/* Reads the buttons while Return is selected: asks whether the data is saved, then leaves to the title screen or the
 * Theater; returns 1 while the question is open. */
extern "C" s32 CinemaMenu_updateReturn(Controller *self)
{
    QuadwordPair key;
    Entry *entry = CinemaMenu_getItem(self, 9);
    void *mgr = manager();
    s32 *input = &menuKeys;
    if (D_00731234 == -1) {
        if (MenuKeys_get(input, 0) == 5) {
            D_00731234 = WindowManager_open(mgr, 4, 6);
            key = D_006CC7B0;
            sound_play(&key);
            if (entry->value == 0) {
                key = D_006CC7D0;
                WindowManager_showMessage(mgr, D_00731234, D_006CBDC0, D_006CC910, &key);
            } else if (entry->value == 1) {
                key = D_006CC7F0;
                WindowManager_showMessage(mgr, D_00731234, D_006CBDC0, D_006CC920, &key);
            }
            if ((u8)SHandle_isAlive(WindowManager_getText(mgr, D_00731234)))
                TextLabel_setStepsPerFrame(SHandle_h2p(WindowManager_getText(mgr, D_00731234)), 1);
            WindowManager_setTextStays(mgr, D_00731234, 1);
            void *p = ::operator new(0x30);
            YesNoAnswers_construct(p);
            D_00731238 = p;
            YesNoAnswers_load(p, 6, 1, 0);
            /* matching device: pack the four position lanes in an EE argument register. */
            YesNoAnswers_setOffset(D_00731238, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
            YesNoAnswers_choose(D_00731238, 1, 1.0f);
        } else if (CinemaMenu_isDirectionPressed(self, 1)) {
            if (entry->value != 1) {
                key = D_006CC810;
                sound_play(&key);
                entry->increasing = 1;
                entry->value++;
            }
        } else if (CinemaMenu_isDirectionPressed(self, 0) && entry->value != 0) {
            key = D_006CC830;
            sound_play(&key);
            entry->increasing = 0;
            entry->value--;
        }
    } else {
        YesNoAnswers_draw(D_00731238);
        YesNoAnswers_update(D_00731238);
        if (MenuKeys_get(input, 0) == 5) {
            WindowManager_close(mgr, D_00731234);
            D_00731234 = -1;
            key = D_006CC850;
            sound_play(&key);
            if (YesNoAnswers_isYes(D_00731238)) {
                if (entry->value == 0) {
                    self->state = 1;
                    key = D_006CC870;
                    sound_play(&key);
                } else if (entry->value == 1) {
                    self->state = 2;
                    key = D_006CC890;
                    sound_play(&key);
                }
            }
            if (D_00731238) {
                void *p = D_00731238;
                YesNoAnswers_destruct(p);
                ::operator delete(p);
            }
        } else if (MenuKeys_get(input, 0) == 6) {
            YesNoAnswers_choose(D_00731238, 1, 0.2f);
            key = D_006CC8B0;
            sound_play(&key);
        } else if (MenuKeys_get(input, 0) == 3) {
            YesNoAnswers_choose(D_00731238, 0, 0.2f);
            key = D_006CC8D0;
            sound_play(&key);
        } else if (MenuKeys_get(input, 0) == 4) {
            YesNoAnswers_choose(D_00731238, 1, 0.2f);
            key = D_006CC8F0;
            sound_play(&key);
        }
    }
    return D_00731234 != -1;
}

} // namespace MenuSelection
