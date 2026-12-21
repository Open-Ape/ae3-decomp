#include "quadword_pair.h"

namespace {
/* Partial layouts inferred from the gadget selection and slot updates. */
struct Task {
    void (*callback)();
    bool initialized;
};
struct Controller {
    u32 held, pressed;
};
struct Panel {
    s32 status[10];
    u8 pad[0xC8 - 0x28];
    bool moving;
    s32 index;
};
struct Loadout {
    u8 pad[0x60];
    s32 slots[4];
    s32 active;
};
struct Config {
    u8 pad[0xC];
    Loadout loadout;
};

struct Player {
    virtual void slot0();
    virtual void slot4();
    virtual void slot8();
    virtual void slotC();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void refresh();
};
struct Manager {
    virtual void slot0();
    virtual void slot4();
    virtual Player *find(u128);
};
}

extern "C" {
Manager *func_00221644();
void func_0028419C();
void func_0029DAF0();
void func_0029DD88();
s32 func_00362178(const QuadwordPair &);
void func_0038BE60(Task *, void (*)());
f32 func_0038BEB0(Task *, f32, f32, f32);
void func_00536990(void *, u8);
void func_00536AF0(void *, u8);
void func_00536D48(void *, const char *);
void func_00536F1C(void *, u8);
void func_00537CAC(void *, f32);
void func_005399F8(Panel *, f32, f32);
void func_00539F7C(Panel *);
void func_0053A288(void *, f32);
void func_0053A400(void *, u32, u8);
void func_0053A520(void *, f32);

extern Controller D_006496F8;
extern Config D_00649910;
extern Task D_006925C8;
extern void *D_006925DC, *D_006925E0, *D_006925E4, *D_006925EC;
extern Panel *D_00692600;
extern void *D_00692604, *D_00692608;
extern QuadwordPair D_006F3100, D_006F3120, D_006F3140, D_006F3160;
extern u128 D_006F3180;
extern const char D_006F3190[], D_006F31A0[], D_006F31B0[], D_006F31C0[];
extern const char D_006F31D0[], D_006F31E0[], D_006F31F0[];
extern f32 D_0073FE70, D_0073FE74;
extern s32 D_0073FE88;
}

/* matching device: index from the configuration base in the fallback and scan. */
static inline s32 &slotAt(Config *config, s32 index)
{
    return *(s32 *)((u8 *)config + (index << 2) + 0x6C);
}

/* matching device: keep the recomputed loadout in t5 for the last two swaps. */
static inline Loadout *swapBase(Loadout *view, s32 slot)
{
    register Loadout *base asm("t5") = view;
    asm("" : : "r"(base), "r"(slot));
    return base;
}

static inline bool pressed(Controller *pad, u32 mask)
{
    return (pad->pressed & mask) != 0;
}

static inline bool available(s32 index)
{
    /* The menu tests the status even when the moving sentinel is -1. */
    return *(s32 *)(index * 4 + (u32)D_00692600) == 2;
}

/* matching device: inline the swap to reuse the controller address across calls. */
static inline __attribute__((always_inline)) void assignGadget(Controller *pad, s32 gadget)
{
    Config *config = &D_00649910;
    s32 slot = 2;
    if (pressed(pad, 0x100))
        slot = 2;
    else if (pressed(pad, 0x40))
        slot = 3;
    else if (pressed(pad, 0x200))
        slot = 0;
    else if (pressed(pad, 0x80))
        slot = 1;

    if (gadget >= 10)
        gadget -= 10;
    Loadout *items = &config->loadout;
    s32 current = items->slots[config->loadout.active];
    s32 old = items->slots[slot];
    Loadout *view;
    if (slot != 0 && gadget == config->loadout.slots[0]) {
        config->loadout.slots[0] = old;
        items->slots[slot] = gadget;
    } else if (slot != 1 && gadget == config->loadout.slots[1]) {
        config->loadout.slots[1] = old;
        items->slots[slot] = gadget;
    } else if (slot != 3 && ({
        /* matching device: recompute the loadout for the final two slots. */
        asm("" : "+r"(config) : "r"(slot));
        view = &config->loadout;
        gadget == config->loadout.slots[3];
    })) {
        view = swapBase(view, slot);
        config->loadout.slots[3] = old;
        view->slots[slot] = gadget;
    } else if (slot != 2 && (view = &config->loadout, gadget == config->loadout.slots[2])) {
        view = swapBase(view, slot);
        config->loadout.slots[2] = old;
        view->slots[slot] = gadget;
    } else {
        slotAt(config, slot) = gadget;
    }
    /* matching device: -fno-strength-reduce keeps the scaled index. Keep the active ID in a3. */
    asm("" : : "r"(current));
    for (s32 i = 0; i < 4; ++i) {
        if (current == slotAt(config, i)) {
            config->loadout.active = i;
        }
    }
}

extern "C" void func_0029DF8C()
{
    Task *task = &D_006925C8;
    if (!task->initialized) {
        D_0073FE88 = -1;
        task->initialized = true;
    }
    /* matching device: keep the task address in s2 through the fade calls. */
    asm("" : : "r"(task));
    func_0028419C();
    func_00536990(D_006925DC, 0);
    func_00536F1C(D_006925E4, 1);
    func_00536AF0(D_006925E0, 1);
    func_0053A520(D_00692608, D_0073FE70);
    func_0053A288(D_00692604, D_0073FE74);
    func_005399F8(D_00692600, D_0073FE70, D_0073FE70);
    func_00537CAC(D_006925EC, D_0073FE70);
    D_0073FE70 = func_0038BEB0(task, D_0073FE70, 0.08f, 1.0f);
    func_00539F7C(D_00692600);

    s32 choice = D_00692600->moving ? -1 : D_00692600->index;
    if (D_0073FE88 != choice) {
        if (available(choice)) {
            switch (choice) {
            case 1: func_00536D48(D_006925E4, D_006F3190); break;
            case 2: func_00536D48(D_006925E4, D_006F31A0); break;
            case 3: func_00536D48(D_006925E4, D_006F31B0); break;
            case 4: func_00536D48(D_006925E4, D_006F31C0); break;
            case 5: func_00536D48(D_006925E4, D_006F31D0); break;
            case 6: func_00536D48(D_006925E4, D_006F31E0); break;
            case 0:
            case 7:
            case 8:
            case 9: func_00536D48(D_006925E4, D_006F31F0); break;
            }
        }
        if (available(choice))
            func_0053A400(D_00692608, choice, 0);
    }
    D_0073FE88 = choice;
    Controller *pad = &D_006496F8;
    /* matching device: form the controller address before the moving check. */
    asm("" : "+r"(pad));
    if (choice == -1)
        return;

    QuadwordPair key;
    if (pressed(pad, 2)) {
        key = D_006F3100;
        func_00362178(key);
        func_0038BE60(&D_006925C8, func_0029DD88);
    } else if (pressed(pad, 1)) {
        key = D_006F3120;
        func_00362178(key);
        key = D_006F3140;
        func_00362178(key);
        func_0038BE60(&D_006925C8, func_0029DAF0);
    } else if ((pressed(pad, 0x100) | pressed(pad, 0x40) | pressed(pad, 0x200) | pressed(pad, 0x80)) && available(choice)) {
        key = D_006F3160;
        func_00362178(key);
        assignGadget(pad, choice + 1);
        func_00221644()->find(D_006F3180)->refresh();
    }
}
