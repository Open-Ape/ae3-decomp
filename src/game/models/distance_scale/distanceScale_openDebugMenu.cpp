/*
 * The debug menu for the settings of distance_scale.h. It stands by itself because it matches only with -fno-gcse: without
 * it the compiler joins the address of the list for both calls that open the menu.
 */
#include "game/models/distance_scale.h"

/* The debug menu. It belongs to the area debug. */
struct DebugMenuEntries;
struct DebugMenuItem;
struct DebugMenuHandler;

extern "C" {
/* The settings: distances, and factors that stand for the size. */
extern f32 distanceScale_growStart, distanceScale_growEnd, distanceScale_factor;
extern f32 distanceScale_shrinkStart, distanceScale_shrinkEnd;
extern f32 monkeyScale, enemyScale;
extern u8 distanceScale_menuClosed;

extern const char D_006ED658[], D_006ED670[], D_006ED688[], D_006ED698[], D_006ED6B0[], D_006ED6C8[], D_006ED6E0[];
extern const void *DebugMenuItem_vtable[], *DebugMenuItemFloat_vtable[], *DebugMenuAction_vtable[], *DistanceScaleMenuClosed_vtable[];

void _ZN14DebugMenuItemsC1Ev(DebugMenuEntries *) throw();
void DebugMenuItems_destruct(DebugMenuEntries *) throw();
void DebugMenuItems_add(DebugMenuEntries *, const DebugMenuItem &) throw();        /* adds an item */
void *debugMenu_get() throw();                                              /* the debug menu */
s32 DebugMenu_isOpen(void *menu) throw();                                      /* whether it is open */
void DebugMenu_push(void *menu, s32 x, s32 y, s32 width, s32 height, DebugMenuEntries *) throw();  /* another page in it */
s32 DebugMenu_open(void *menu, s32 x, s32 y, s32 width, s32 height, DebugMenuEntries *) throw();   /* opens it */
void DebugMenu_onWindowClose(void *menu, const DebugMenuHandler &onClose) throw();
}

struct DebugMenuEntries {
    void *first;
    DebugMenuEntries() { _ZN14DebugMenuItemsC1Ev(this); }
    ~DebugMenuEntries() { DebugMenuItems_destruct(this); }
};

struct DebugMenuItem {
    const void **functions;
    const char *label;
    DebugMenuItem(const void **functions, const char *label) : functions(functions), label(label) {}
};

struct LabelItem : DebugMenuItem {
    LabelItem(const char *label) : DebugMenuItem(DebugMenuItem_vtable, label) {}
    ~LabelItem() { functions = DebugMenuItem_vtable; }
};

/* A number that the buttons change by one step. */
struct SliderItem : LabelItem {
    f32 *const value;
    f32 min, max, step;
    SliderItem(const char *label, f32 *value, f32 min, f32 max, f32 step) : LabelItem(label), value(value)
    {
        functions = DebugMenuItemFloat_vtable;
        this->min = min;
        this->max = max;
        this->step = step;
    }
};

/* Calls DistanceScaleMenuClosed_call. */
struct DebugMenuHandler {
    const void **functions;
    s32 unused;
    DebugMenuHandler() : functions(DistanceScaleMenuClosed_vtable) {}
    ~DebugMenuHandler() { functions = DebugMenuAction_vtable; }
};

/* matching device: marks the argument register as used up behind the last call. It adds no code; it makes the address of the
 * table of LabelItem live one instruction longer, so that the table of SliderItem gets s0. */
static inline void endOfItems() { asm("" : : : "$4"); }

/* Shows a slider for each setting; the labels are Japanese. Nothing in the
 * game calls it. */
extern "C" void distanceScale_openDebugMenu()
{
    DebugMenuEntries items;
    DebugMenuItems_add(&items, SliderItem(D_006ED658, &distanceScale_growStart, 0.0f, 2000.0f, 10.0f));      /* start of growing */
    DebugMenuItems_add(&items, SliderItem(D_006ED670, &distanceScale_growEnd, 0.0f, 2000.0f, 10.0f));        /* end of growing */
    DebugMenuItems_add(&items, SliderItem(D_006ED688, &distanceScale_factor, 0.0f, 10.0f, 0.02f));           /* factor */
    DebugMenuItems_add(&items, SliderItem(D_006ED698, &distanceScale_shrinkStart, 0.0f, 2000.0f, 10.0f));    /* start of shrinking */
    DebugMenuItems_add(&items, SliderItem(D_006ED6B0, &distanceScale_shrinkEnd, 0.0f, 2000.0f, 10.0f));      /* end of shrinking */
    DebugMenuItems_add(&items, SliderItem(D_006ED6C8, &monkeyScale, 0.0f, 10.0f, 0.02f));                    /* scale of monkeys */
    DebugMenuItems_add(&items, SliderItem(D_006ED6E0, &enemyScale, 0.0f, 10.0f, 0.02f)), endOfItems();       /* scale of zako */
    if (DebugMenu_isOpen(debugMenu_get()))
        DebugMenu_push(debugMenu_get(), 10, 10, 200, 400, &items);
    else
        DebugMenu_open(debugMenu_get(), 10, 10, 200, 400, &items);
    distanceScale_menuClosed = 0;
    DebugMenu_onWindowClose(debugMenu_get(), DebugMenuHandler());
}
