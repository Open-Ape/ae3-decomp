#ifndef GAME_BOSSES_DEBUG_MENU_H
#define GAME_BOSSES_DEBUG_MENU_H

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/boss_base.h"
#include "game/bosses/entity_handle.h"

/*
 * The debug menus of the boss fights: they were left in the game but need the debug functions switched on. Texts are
 * Japanese; the comments translate them.
 *
 * A menu is a list of lines. The lines are objects: a menu keeps clones of the ones that are added, so all are made as
 * temporary objects. The menus themselves belong to the file system/debug_menu_window (game/system/debug_menu_window.h).
 */

inline void *operator new(unsigned int, void *place) throw() { return place; }

/* A line of a menu. The calls come from DebugMenuState_update, which reads the pad. */
struct DebugMenuItem {
    const char *label;      /* 0x04 */

    DebugMenuItem(const char *text) : label(text) {}
    virtual DebugMenuItem *clone() const = 0; /* 0x00 */
    virtual void select();                  /* 0x04: the button to confirm */
    virtual void decrease();                /* 0x08: left; called up to 5000 times in a row, with other buttons or held long */
    virtual void increase();                /* 0x0C: right */
    virtual void whileMarked();             /* 0x10: each frame while the cursor is on it */
    virtual const char *getLabel();         /* 0x14: the left column */
    virtual const char *getValue(char *buffer); /* 0x18: the right column; may write to buffer */
    virtual bool isEnabled();               /* 0x1C: whether it can be chosen (grey if not) */
    virtual ~DebugMenuItem() throw();       /* 0x20, 0x24 */
};

extern "C" {
extern const void *DebugMenuItem_vtable[], *DebugMenuItemFloat_vtable[], *DebugMenuItemTitle_vtable[];
extern const void *boss_DebugItemProgress_vtable[], *boss_DebugItemSpeed_vtable[], *boss_DebugItemSelectState_vtable[];
void DebugMenuItem_destruct_base(DebugMenuItem *self) throw();
void DebugMenuItemTitle_destruct(struct DebugMenuItemTitle *self) throw();
void boss_DebugItemSpeed_destruct(struct boss_DebugItemSpeed *self) throw();
void boss_DebugItemProgress_destruct(struct boss_DebugItemProgress *self) throw();
void boss_DebugItemTime_destruct(struct boss_DebugItemTime *self) throw();
void boss_DebugItemSelectState_destruct(struct boss_DebugItemSelectState *self) throw();

void _ZN14DebugMenuItemsC1Ev(struct DebugMenuBody *self) throw();     /* constructor */
void DebugMenuItems_destruct(struct DebugMenuBody *self) throw();     /* destructor */
void DebugMenuItems_add(struct DebugMenuBody *self, const DebugMenuItem &item) throw(); /* adds a clone */
DebugMenuItem *DebugMenuItems_get(struct DebugMenuBody *self, s32 i) throw();
s32 DebugMenuItems_count(struct DebugMenuBody *self) throw();      /* the number of lines */
}

/*
 * matching device: DebugMenuItem under a second name. All that a destructor of a line does is to set the table of this base
 * class. In the menus the compiler of the game called it for the lines about an object (boss_DebugItem) and inlined it for
 * all others; DebugMenuItem has it as a function, this one as an inline function.
 */
struct DebugMenuPlainItem {
    const char *label;      /* 0x04 */

    DebugMenuPlainItem(const char *text) : label(text) {}
    virtual DebugMenuItem *clone() const = 0;
    virtual void select();
    virtual void decrease();
    virtual void increase();
    virtual void whileMarked();
    virtual const char *getLabel();
    virtual const char *getValue(char *buffer);
    virtual bool isEnabled();
    virtual ~DebugMenuPlainItem() throw() {}
};

/* A menu: std::vector<DebugMenuItem *>. add puts a clone of the line into it. */
struct DebugMenuBody {
    void *items;

    void add(const DebugMenuItem &item) { DebugMenuItems_add(this, item); }
    void add(const DebugMenuPlainItem &item) { DebugMenuItems_add(this, (const DebugMenuItem &)item); }
    s32 size() { return DebugMenuItems_count(this); }
};

/* The same with a constructor, and with constructor and destructor; some functions call these two themselves. */
struct DebugMenuStarted : DebugMenuBody {
    DebugMenuStarted() { _ZN14DebugMenuItemsC1Ev(this); }
};

struct DebugMenu : DebugMenuBody {
    DebugMenu() { _ZN14DebugMenuItemsC1Ev(this); }
    ~DebugMenu() { DebugMenuItems_destruct(this); }
};

/* A line that is only a text. */
struct DebugMenuItemTitle : DebugMenuPlainItem {
    DebugMenuItemTitle(const char *text) : DebugMenuPlainItem(text) {}
    virtual DebugMenuItem *clone() const;
    virtual bool isEnabled();
};

/* Changes a float. */
struct DebugMenuItemFloat : DebugMenuPlainItem {
    f32 *value;             /* 0x08 */
    f32 least, greatest;    /* 0x0C */
    f32 step;               /* 0x14 */

    DebugMenuItemFloat(const char *text, f32 *v, f32 low, f32 high, f32 s)
        : DebugMenuPlainItem(text), value(v), least(low), greatest(high), step(s) {}
    virtual DebugMenuItem *clone() const;
    virtual void decrease();
    virtual void increase();
    virtual const char *getValue(char *buffer);
};

/* "Camera test": opens the menu with the settings of the camera of the player during a fight. */
struct boss_DebugItemCamera : DebugMenuPlainItem {
    boss_DebugItemCamera() : DebugMenuPlainItem("カメラテスト") {}
    virtual DebugMenuItem *clone() const;
    virtual void select();
};

/* "Effect test": opens the menu with the effects that the manager of the boss named. */
struct boss_DebugItemEffects : DebugMenuPlainItem {
    boss_DebugItemEffects() : DebugMenuPlainItem("エフェクトテスト") {}
    virtual DebugMenuItem *clone() const;
    virtual void select();
};

/* Shows one effect in front of the player. */
struct boss_DebugItemEffect : DebugMenuPlainItem {
    boss_DebugItemEffect(const char *effect) : DebugMenuPlainItem(effect) {}
    virtual DebugMenuItem *clone() const;
    virtual void select();
};

/* "Frame control": slow motion. */
struct boss_DebugItemSpeed : DebugMenuPlainItem {
    boss_DebugItemSpeed() : DebugMenuPlainItem("フレーム制御") {}
    virtual DebugMenuItem *clone() const;
    virtual void select();
    virtual void decrease();
    virtual void increase();
    virtual const char *getValue(char *buffer);
};

/* A line about one object. It keeps the name and looks the object up each time, because it may be gone. */
struct boss_DebugItem : DebugMenuItem {
    simd::Octaword name;    /* 0x10 */
    bool enabled;           /* 0x30 */

    boss_DebugItem(const char *text, simd::Octaword object, bool on) : DebugMenuItem(text), name(object), enabled(on) {}
    virtual bool isEnabled();
};

/* An object in the first menu. Its name is the label; "invalid" if it is gone. Opens the menu of the object. */
struct boss_DebugItemTarget : boss_DebugItem {
    boss_DebugItemTarget(simd::Octaword object) : boss_DebugItem("", object, true) {}
    virtual DebugMenuItem *clone() const;
    virtual void select();
    virtual const char *getLabel();
    virtual const char *getValue(char *buffer);
    virtual bool isEnabled();
};

/* The number of the state ("Main") or the step ("Sub") that the object is in. */
struct boss_DebugItemProgress : boss_DebugItem {
    s32 clock;              /* 0x34: boss_Clock */

    boss_DebugItemProgress(simd::Octaword object, s32 which) : boss_DebugItem("", object, false) { clock = which; }
    virtual DebugMenuItem *clone() const;
    virtual const char *getLabel();
    virtual const char *getValue(char *buffer);
    virtual bool isEnabled();
};

/* The time of the state or the step. */
struct boss_DebugItemTime : boss_DebugItem {
    s32 clock;              /* 0x34: boss_Clock */

    boss_DebugItemTime(simd::Octaword object, s32 which) : boss_DebugItem("Time", object, false) { clock = which; }
    virtual DebugMenuItem *clone() const;
    virtual const char *getValue(char *buffer);
};

extern "C" boss_bossBase *entities_find(const simd::Octaword *name) throw();

/* Left and right choose a state by its number, select begins it. */
struct boss_DebugItemSelectState : boss_DebugItem {
    s32 state;              /* 0x34 */

    boss_DebugItemSelectState(simd::Octaword object) : boss_DebugItem("select", object, true)
    {
        state = 0;
        if (entities_find(&name))
            state = entities_find(&name)->bossState;
    }
    virtual DebugMenuItem *clone() const;
    virtual void select();
    virtual void decrease();
    virtual void increase();
    virtual const char *getValue(char *buffer);
};

/* "State menu": opens the menu with the states of the object. */
struct boss_DebugItemStates : boss_DebugItem {
    boss_DebugItemStates(simd::Octaword object) : boss_DebugItem("ステートメニュー", object, true) {}
    virtual DebugMenuItem *clone() const;
    virtual void select();
};

/* Begins a state; the label is its name. */
struct boss_DebugItemState : boss_DebugItem {
    s32 state;              /* 0x34 */

    boss_DebugItemState(simd::Octaword object, const char *text, s32 number) : boss_DebugItem(text, object, true)
    {
        state = number;
    }
    virtual DebugMenuItem *clone() const;
    virtual void select();
};

/* "Motion menu": opens the menu with the motions of the object. */
struct boss_DebugItemMotions : boss_DebugItem {
    boss_DebugItemMotions(simd::Octaword object) : boss_DebugItem("モーションメニュー", object, true) {}
    virtual DebugMenuItem *clone() const;
    virtual void select();
};

/* Plays a motion; the label is its name. */
struct boss_DebugItemMotion : boss_DebugItem {
    boss_DebugItemMotion(simd::Octaword object, const char *text) : boss_DebugItem(text, object, true) {}
    virtual DebugMenuItem *clone() const;
    virtual void select();
    virtual bool isEnabled();
};

/* "Choose motion": left and right choose a motion by its row, select plays it. */
struct boss_DebugItemSelectMotion : boss_DebugItem {
    s32 count;              /* 0x34: number of motions */
    s32 row;                /* 0x38 */

    boss_DebugItemSelectMotion(simd::Octaword object, s32 n) : boss_DebugItem("モーション選択", object, false)
    {
        count = n;
        row = 0;
    }
    virtual DebugMenuItem *clone() const;
    virtual void select();
    virtual void decrease();
    virtual void increase();
    virtual const char *getValue(char *buffer);
};

/* The name of the motion that was started last. */
struct boss_DebugItemCurrentMotion : boss_DebugItem {
    boss_DebugItemCurrentMotion(simd::Octaword object) : boss_DebugItem("motion", object, false) {}
    virtual DebugMenuItem *clone() const;
    virtual const char *getValue(char *buffer);
};

/* The motion in one slot of the animator: its name, */
struct boss_DebugItemSlotMotion : boss_DebugItem {
    s32 slot;               /* 0x34 */
    char text[0x28];        /* 0x38: for getLabel */

    boss_DebugItemSlotMotion(simd::Octaword object, s32 i) : boss_DebugItem("", object, false) { slot = i; }
    virtual DebugMenuItem *clone() const;
    virtual const char *getLabel();
};

/* its time and length in seconds ("time"), */
struct boss_DebugItemSlotTime : boss_DebugItem {
    s32 slot;               /* 0x34 */

    boss_DebugItemSlotTime(simd::Octaword object, s32 i) : boss_DebugItem("時間", object, false) { slot = i; }
    virtual DebugMenuItem *clone() const;
    virtual const char *getValue(char *buffer);
};

/* and its weight. */
struct boss_DebugItemSlotWeight : boss_DebugItem {
    s32 slot;               /* 0x34 */

    boss_DebugItemSlotWeight(simd::Octaword object, s32 i) : boss_DebugItem("Weight", object, false) { slot = i; }
    virtual DebugMenuItem *clone() const;
    virtual const char *getValue(char *buffer);
};

/* "Ambient menu": opens the menu for an ambient light of the model's own. */
struct boss_DebugItemAmbients : boss_DebugItem {
    boss_DebugItemAmbients(simd::Octaword object) : boss_DebugItem("アンビエントメニュー", object, true) {}
    virtual DebugMenuItem *clone() const;
    virtual void select();
};

/* Right gives the model an ambient light of its own, left takes it away. */
struct boss_DebugItemForceAmbient : boss_DebugItem {
    bool on;                /* 0x31 */

    boss_DebugItemForceAmbient(simd::Octaword object) : boss_DebugItem("ForceAmbient", object, true) { on = false; }
    virtual DebugMenuItem *clone() const;
    virtual void decrease();
    virtual void increase();
    virtual const char *getValue(char *buffer);
};

/* One value of that light, 0 to 1 in steps of 0.01. All models share the values (boss_debugAmbient). */
struct boss_DebugItemAmbientValue : boss_DebugItem {
    s32 channel;            /* 0x34: red, green, blue, alpha, power */

    boss_DebugItemAmbientValue(simd::Octaword object, s32 i) : boss_DebugItem("", object, true) { channel = i; }
    virtual DebugMenuItem *clone() const;
    virtual void decrease();
    virtual void increase();
    virtual const char *getLabel();
    virtual const char *getValue(char *buffer);
};

/* "Detail menu": opens a menu that shows all values together. */
struct boss_DebugItemDetails : boss_DebugItem {
    boss_DebugItemDetails(simd::Octaword object) : boss_DebugItem("詳細メニュー", object, true) {}
    virtual DebugMenuItem *clone() const;
    virtual void select();
};

/* "Parameter menu": opens the list of the pages that the object filled (boss_DebugMenus). */
struct boss_DebugItemParameters : boss_DebugItem {
    boss_DebugItemParameters(simd::Octaword object) : boss_DebugItem("パラメータメニュー", object, true) {}
    virtual DebugMenuItem *clone() const;
    virtual void select();
};

/* Opens one page; the label is its title. */
struct boss_DebugItemPage : boss_DebugItem {
    s32 page;               /* 0x34 */

    boss_DebugItemPage(simd::Octaword object, const char *title, s32 i) : boss_DebugItem(title, object, true) { page = i; }
    virtual DebugMenuItem *clone() const;
    virtual void select();
};

/* The destructors of these five lines are inlined in some menus and called in others. */
static inline void destructCalled(DebugMenuItemTitle *item) { DebugMenuItemTitle_destruct(item); }
static inline void destructCalled(boss_DebugItemSpeed *item) { boss_DebugItemSpeed_destruct(item); }
static inline void destructCalled(boss_DebugItemProgress *item) { boss_DebugItemProgress_destruct(item); }
static inline void destructCalled(boss_DebugItemTime *item) { boss_DebugItemTime_destruct(item); }
static inline void destructCalled(boss_DebugItemSelectState *item) { boss_DebugItemSelectState_destruct(item); }

/* matching device: a temporary line whose destructor is a call. */
template <class Item>
struct CalledItem {
    u32 words[sizeof(Item) / 4] __attribute__((aligned(16)));

    CalledItem() { new (words) Item; }
    CalledItem(const char *text) { new (words) Item(text); }
    /* a line about the same object as another one */
    CalledItem(const boss_DebugItem *line) { new (words) Item(line->name); }
    CalledItem(const boss_DebugItem *line, s32 number) { new (words) Item(line->name, number); }
    ~CalledItem() { destructCalled((Item *)words); }
    operator const DebugMenuItem &() const { return *(const DebugMenuItem *)words; }
};

/* ---- the parameter pages of an object: boss_DebugMenus of boss_base.h points to them ---- */

enum { DEBUG_PAGE_COUNT = 8 };

/* A line for a value of an object, on one of its parameter pages. It shows "invalid" once the object is gone. */
struct boss_DebugItemBool : DebugMenuPlainItem {
    EntityHandle owner;     /* 0x08 */
    bool *value;            /* 0x10 */

    boss_DebugItemBool(EntityHandle object, const char *text, bool *v) : DebugMenuPlainItem(text), owner(object), value(v) {}
    virtual DebugMenuItem *clone() const;
    virtual void decrease();
    virtual void increase();
    virtual const char *getValue(char *buffer);
};

struct boss_DebugItemInt : DebugMenuPlainItem {
    EntityHandle owner;     /* 0x08 */
    s32 *value;             /* 0x10 */
    s32 least, greatest;    /* 0x14 */
    s32 step;               /* 0x1C */

    boss_DebugItemInt(EntityHandle object, const char *text, s32 *v, s32 s, s32 low, s32 high)
        : DebugMenuPlainItem(text), owner(object), value(v), least(low), greatest(high), step(s) {}
    virtual DebugMenuItem *clone() const;
    virtual void decrease();
    virtual void increase();
    virtual const char *getValue(char *buffer);
};

struct boss_DebugItemFloat : DebugMenuPlainItem {
    EntityHandle owner;     /* 0x08 */
    f32 *value;             /* 0x10 */
    f32 least, greatest;    /* 0x14 */
    f32 step;               /* 0x1C */

    boss_DebugItemFloat(EntityHandle object, const char *text, f32 *v, f32 s, f32 low, f32 high)
        : DebugMenuPlainItem(text), owner(object), value(v), least(low), greatest(high), step(s) {}
    virtual DebugMenuItem *clone() const;
    virtual void decrease();
    virtual void increase();
    virtual const char *getValue(char *buffer);
};

struct boss_DebugItemVectorElement : DebugMenuPlainItem {
    EntityHandle owner;     /* 0x08 */
    u128 *vector;           /* 0x10 */
    s32 axis;               /* 0x14: 0 to 3 */
    f32 least, greatest;    /* 0x18 */
    f32 step;               /* 0x20 */

    boss_DebugItemVectorElement(EntityHandle object, const char *text, u128 *v, s32 i, f32 s, f32 low, f32 high)
        : DebugMenuPlainItem(text), owner(object), vector(v), axis(i), least(low), greatest(high), step(s) {}
    virtual DebugMenuItem *clone() const;
    virtual void decrease();
    virtual void increase();
    virtual const char *getValue(char *buffer);
};

struct boss_DebugPages {
    DebugMenu menu[DEBUG_PAGE_COUNT];           /* 0x00 */
    const char *title[DEBUG_PAGE_COUNT];        /* 0x20: "name not set" at first */

    boss_DebugPages() throw();
};

extern "C" {
/* the list of all boss objects: the constructor and the destructor of boss_bossBase enter and remove them */
void boss_debugTargets_create(void);
void boss_debugTargets_destroy(void);
void boss_debugTargets_add(boss_bossBase *object);
void boss_debugTargets_remove(boss_bossBase *object);

/* called by the managers of the bosses */
void boss_debugMenu_setEffects(const char **names, s32 count);
void boss_debugMenu_setBossName(const char *name);
void boss_debugMenu_open(void);
void boss_debugMenu_close(void);
void boss_debugMenu_updateSpeed(void);

/* Lines for the values of an object, on one of its pages. They show "invalid" when the object is gone. */
void boss_DebugMenus_construct(boss_DebugMenus *self) throw();
void boss_DebugMenus_destruct(boss_DebugMenus *self);
void boss_DebugMenus_release(boss_DebugMenus *self);
void boss_DebugMenus_addBool(boss_DebugMenus *self, Entity *owner, s32 page, const char *text, bool *value);
void boss_DebugMenus_addInt(boss_DebugMenus *self, Entity *owner, s32 page, const char *text, s32 *value, s32 step,
                            s32 least, s32 greatest);
void boss_DebugMenus_addFloat(boss_DebugMenus *self, f32 step, f32 least, f32 greatest, Entity *owner, s32 page,
                              const char *text, f32 *value);
void boss_DebugMenus_addVectorElement(boss_DebugMenus *self, Entity *owner, s32 page, const char *text, u128 *vector, s32 axis,
                                      s32 step, s32 least, s32 greatest);
void boss_DebugMenus_setTitle(boss_DebugMenus *self, s32 page, const char *title);
const char *boss_DebugMenus_getTitle(boss_DebugMenus *self, s32 page) throw();
s32 boss_DebugMenus_getSize(boss_DebugMenus *self, s32 page) throw();
s32 boss_DebugMenus_getCount(boss_DebugMenus *self) throw();
void boss_DebugMenus_copyPage(boss_DebugMenus *self, s32 page, DebugMenu *menu);
}

#endif
