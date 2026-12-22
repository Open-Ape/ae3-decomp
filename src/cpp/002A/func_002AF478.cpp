#include "common.h"

/* Panel and menu fields are inferred from the timers, the three opacity steps and the selection test. */
struct UiGroup;
struct SelectionPanel {
    UiGroup *group;
    u8 open;
    f32 delay;
    f32 position, limit;
    s32 timer;
    s8 slot[8];
    s8 last;
    f32 alpha[3];
    u8 decided, skip;
};
struct MenuPages {
    s32 busy;
    u8 pad4[0x5C];
    s32 state[4];
    s32 current;
    s32 selected;
    s32 stateAt(s32 page) const { return state[page]; }
};
struct SelectionMenu {
    u8 pad0[0xC];
    MenuPages pages;
};
struct Mode;
struct ModeMethods { s32 (*kind)(Mode *); };
struct Mode { ModeMethods *vt; };
struct Actor;
struct ActorMethods { u8 pad[8]; Mode *(*mode)(Actor *, s128); };
struct Actor { ActorMethods *vt; };

extern "C" {
extern SelectionMenu D_00649910;
extern const s128 D_006F6F60;
Actor *func_00221644();
s32 func_002A1988();
}

/* The limit arrives as a variable, which keeps it first in max.s. */
static inline f32 atLeast(f32 limit, f32 value) { return limit >? value; }

static inline void shrink(f32 &alpha)
{
    alpha *= 0.86f;
    if (alpha <= 1.0f)
        alpha = 1.0f;
}

static inline void fade(f32 &alpha)
{
    alpha -= 0.08f;
    if (alpha <= 0.2f)
        alpha = 0.2f;
}

static inline s32 isBusy(const MenuPages &pages) { return pages.busy; }

/* Runs one frame of the selection panel: opening delay, slide position, highlight sizes and blink timer. */
extern "C" void func_002AF478(SelectionPanel *p)
{
    SelectionMenu *menu = &D_00649910;
    s32 blocked = 0;
    s32 skip = 0;
    Actor *actor = func_00221644();
    if (actor) {
        Mode *mode = actor->vt->mode(actor, D_006F6F60);
        blocked = mode->vt->kind(mode) == 41;
    }
    if (p->decided) {
        if (p->skip)
            skip = 1;
        else
            blocked = 1;
    }
    if (!(func_002A1988() | blocked) && !isBusy(menu->pages) && (menu->pages.stateAt(menu->pages.current) == 5 || skip)) {
        p->open = 0;
        p->delay = 240.0f;
    } else if (p->delay >= 240.0f) {
        p->open = 1;
    } else {
        p->open = 0;
        p->delay += 1.0f;
    }

    s32 last = p->last;
    s32 selected = menu->pages.selected;
    if (last != selected) {
        p->timer = 1;
        if (selected == 0)
            p->alpha[0] = 2.0f;
        else if (selected == 1)
            p->alpha[1] = 2.0f;
        else if (selected == 2)
            p->alpha[2] = 2.0f;
    }
    p->last = selected;

    f32 position = p->position;
    if (p->open)
        position = position >= p->limit ? p->limit : position + 1.0f;
    else
        position = position <= 0.0f ? 0.0f : position - 1.0f;
    p->position = position;

    /* matching device: keep the position store ahead of the next flag load. */
    asm("" : : "m"(p->position));
    s32 decided = p->decided;
    /* matching device: hide the byte range, so the second test masks the value again. */
    asm("" : "+r"(decided));
    if (decided) {
        shrink(p->alpha[0]);
        p->alpha[1] = atLeast(1.0f, p->alpha[1] * 0.86f);
        shrink(p->alpha[2]);
    } else if (menu->pages.selected == 0) {
        shrink(p->alpha[0]);
        fade(p->alpha[1]);
        fade(p->alpha[2]);
    } else if (menu->pages.selected == 1) {
        shrink(p->alpha[1]);
        fade(p->alpha[0]);
        fade(p->alpha[2]);
    } else if (menu->pages.selected == 2) {
        shrink(p->alpha[2]);
        fade(p->alpha[0]);
        p->alpha[1] = atLeast(0.2f, p->alpha[1] - 0.08f);
    }
    if (p->timer++ >= 180)
        p->timer = 0;
    if ((u8)decided)
        p->timer = 1;
    p->decided = 0;
}
