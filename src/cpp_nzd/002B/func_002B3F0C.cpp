#include "common.h"

struct Group;

extern "C" {
void func_0038D9CC(Group *, s32);
void func_0038EBB8(Group *, f32, f32);
s32 func_0038E4BC(Group *, const char *);
void func_0038DAC8(Group *, s32, u32);
void func_0038DC78(Group *, s32, u8, f32);
extern char D_006F7030[], D_006F7020[], D_006F74F0[], D_006F74F8[], D_006F7018[], D_006F7010[];
}

/* Inferred from the named button layers and their frame counters. */
struct ButtonHint {
    Group *group;
    s32 remaining, phase;
    u8 active;
    s32 mode;
    f32 step, value;

    void hide(const char *name) {
        s32 id = func_0038E4BC(group, name);
        func_0038DAC8(group, id, 8);
    }

    void setLayer(const char *name, f32 value) {
        s32 id = func_0038E4BC(group, name);
        func_0038DC78(group, id, 0, value);
    }

    void showOne(const char *hidden, const char *blinking, const char *button) {
        hide(D_006F7030);
        hide(D_006F7020);
        hide(hidden);
        if (remaining <= 30 || remaining % 14 >= 10)
            hide(blinking);
        setLayer(button, 0.5f);
    }

    void showBoth() {
        hide(D_006F74F8);
        hide(D_006F74F0);
        setLayer(D_006F7010, 0.5f);
        setLayer(D_006F7018, 1.0f);
    }
};

/* matching device: the frame remainders use -mno-check-zero-division. */
extern "C" void func_002B3F0C(ButtonHint *p)
{
    if (!p->active)
        return;

    func_0038D9CC(p->group, 8);
    func_0038EBB8(p->group, -p->value, p->step + 0.001f);
    if (p->mode == 0) {
        p->showOne(D_006F74F0, D_006F74F8, D_006F7018);
    } else if (p->mode == 1) {
        p->showOne(D_006F74F8, D_006F74F0, D_006F7010);
    } else if (p->mode == 2) {
        p->showBoth();
        if (p->phase % 24 >= 20)
            p->hide(D_006F7018);
        p->value *= 0.56f;
        if (++p->phase >= 24)
            p->phase -= 24;
        return;
    } else if (p->mode == 3) {
        p->showBoth();
        p->value *= 1.86f;
        if (p->value >= 0.3f) {
            p->value = 0.3f;
            p->active = 0;
        }
        return;
    }

    if (p->remaining <= 30) {
        p->step *= 1.64f;
        if (p->step >= 0.2f)
            p->step = 0.2f;
    }
    if (p->remaining-- <= 0)
        p->active = 0;
}
