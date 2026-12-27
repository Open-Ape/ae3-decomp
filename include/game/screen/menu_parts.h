#ifndef GAME_SCREEN_MENU_PARTS_H
#define GAME_SCREEN_MENU_PARTS_H

#include "game/screen/pointer.h"
#include "game/screen/sprite_layer.h"
#include "game/types.h"

/*
 * The building blocks from which the menus, the title and the mini games are made. The classes do not need each other, except that
 * TextMenu and YesNoMenu are CursorGrids:
 *
 *   CursorGrid                   a cursor that the direction buttons move over a grid of cells
 *   TextMenu                     a CursorGrid with a text in each cell and a pointer beside the chosen one
 *   YesNoMenu                    a CursorGrid of two cells for a question
 *   FocusSprite                  a picture that grows, swings and changes its color when it is chosen
 *   MenuMusic                    the music of a menu, which can be faded
 *   Task, TaskList               a function that is called every frame with a step of its own; every menu is a list of them
 */

/* ---------------------------------------------------------------------------------------------------- a cursor on a grid */

/* A cell with 0 or more can be chosen. These cannot: */
enum {
    CELL_STOP = -1,         /* the cursor stays where it was */
    CELL_WRAP = -2,         /* behind the last cell: the cursor goes on at the other end */
    CELL_SKIP = -3          /* the cursor goes over it */
};

/* Column and row. */
struct GridPlace {
    s32 x, y;
};

/* A cursor on a grid of cells, moved by the direction buttons. It draws nothing. */
struct CursorGrid {
    s8 *cells;              /* 0x04: (width + 1) * (height + 1); the last column and row hold CELL_STOP or CELL_WRAP */
    union {
        u32 mirrors;        /* 0x08 */
        struct {
            u32 mirrorsX : 1;   /* left and right are exchanged */
            u32 mirrorsY : 1;
        };
    };
    GridPlace place;        /* 0x0C */
    s32 width, height;      /* 0x14 */

    CursorGrid();
    virtual ~CursorGrid();
};

/* sizeof is 0x1C. */

/* The handle of a text on the screen. */
struct LabelHandle {
    s32 id;

    LabelHandle() : id(0) {}
};

/* A vector that says itself that it needs no first value. */
struct PlainVector : simd::Vector {
    PlainVector() {}
};

template <class T>
struct OwnedArray {
    T *items;

    T &operator[](s32 i) { return items[i]; }
    void allocate(s32 count) { items = new T[count]; }
    void free()
    {
        if (items)
            delete[] items;
        items = 0;
    }
};

/* A menu of texts: one in each cell, and a pointer that slides to the chosen one. */
struct TextMenu : CursorGrid {
    simd::Vector origin;    /* 0x20: added to all places; parts of the screen, 0 to 1 */
    MenuPointer pointer __attribute__((aligned(16)));   /* 0x30 */
    f32 pointerSpeed;       /* 0x90: how much of the rest of its way the pointer goes in each frame, 0 or 1 for all of it */
    simd::Vector pointerOffset; /* 0xA0: from a text to the pointer */
    OwnedArray<LabelHandle> texts;  /* 0xB0 */
    OwnedArray<PlainVector> places; /* 0xB4: places of the texts without the origin */

    TextMenu();
    virtual ~TextMenu();
};

/* A question with two answers: place.x is 0 for yes and 1 for no. */
struct YesNoMenu : CursorGrid {
    simd::Vector origin;    /* 0x20: added to both places */
    YesNoAnswers answers __attribute__((aligned(16)));  /* 0x30 */
    simd::Vector answersPlace;  /* 0x60 */
    simd::Vector questionPlace; /* 0x70 */
    s32 question;           /* 0x80: handle of the label */

    YesNoMenu();
    virtual ~YesNoMenu();
};

/* ------------------------------------------------------------------------------------- a picture that shows it is chosen */

/* The two looks of a FocusSprite, and index of its settings. */
enum {
    FOCUSED = 0,
    UNFOCUSED = 1
};

/* FocusSprite::state. From GROWS and SHRINKS on it goes by itself to the resting state. */
enum FocusState {
    FOCUS_OFF,              /* at rest without the focus */
    FOCUS_GROWS,
    FOCUS_SWINGS_ON,
    FOCUS_ON,               /* at rest with the focus */
    FOCUS_SHRINKS,
    FOCUS_SWINGS_OFF
};

/* A setting of the swing: its value at the start, and what is added on the way. */
enum {
    SWING_START,
    SWING_HALF_TURN,        /* added after half a turn */
    SWING_FULL_TURN         /* added after each full turn */
};

/*
 * A sprite for something that can be chosen. It has two looks, with and without the focus, each with a scale and a color.
 * FocusSprite_changeFocus starts the way to the other look: first the scale and the color move there, then the scale swings around
 * its new value like a spring until the swing has died out.
 */
struct FocusSprite : Sprite {
    s32 isStarted;          /* 0xA4: the speeds for this state have been calculated */
    s32 state;              /* 0xA8 (FocusState) */
    simd::Vector scaleStep; /* 0xB0: change of the scale per frame */
    /* The swing, x and y each for itself. */
    simd::Vector angle;     /* 0xC0: of the sine, in radians */
    simd::Vector angleStep; /* 0xD0: per frame */
    simd::Vector strength;  /* 0xE0: 1 at the start, 0 when it has died out */
    simd::Vector swingTime; /* 0xF0: seconds from strength 1 to 0 */
    simd::Vector turned;    /* 0x100: the angle since the last full turn */
    f32 swingAge;           /* 0x110: seconds */
    simd::Vector color;     /* 0x120: red, green, blue, alpha from 0 to 255 */
    simd::Vector colorStep; /* 0x130: per frame */
    /* The settings, for FOCUSED and UNFOCUSED. */
    simd::Vector scales[2]; /* 0x140 */
    f32 scaleTimes[2];      /* 0x160: seconds */
    simd::Vector lookColors[2]; /* 0x170 */
    f32 colorTimes[2];      /* 0x190: seconds; only the first one is used, for both ways */
    f32 swingLimits[2];     /* 0x198: seconds after which the swing ends in any case, -1 for none */
    PlainVector swingSizes[2];  /* 0x1A0: how far the scale goes beyond its value */
    PlainVector swingSpeeds[2][3];  /* 0x1C0: turns per second */
    PlainVector swingTimes[2][3];   /* 0x220: seconds */
    s32 swingFades[2];      /* 0x280: 0: the swing keeps its strength until its limit */

    FocusSprite();
    virtual ~FocusSprite();
    virtual void update();
};

/* sizeof is 0x290. */

/* ---------------------------------------------------------------------------------------------------- the music of a menu */

struct MenuMusic {
    simd::Octaword name;    /* 0x10: of the stream; empty when nothing is open */
    s32 stream;             /* 0x30: handle from bgm_load */
    b8 isPlaying;           /* 0x34 */
    f32 volume;             /* 0x38: 0 to 1 */
    f32 targetVolume;       /* 0x3C */
    f32 volumeStep;         /* 0x40: per frame */
    b8 isFading;            /* 0x44 */

    MenuMusic();
    virtual ~MenuMusic();
};

/* sizeof is 0x48. */

/* ------------------------------------------------------------------------------------------------------------------ tasks */

struct Task;
struct TaskList;
struct TaskOwner;           /* any class: the object to which a handler belongs, usually the menu */

enum {
    TASK_GROUPS = 32,
    TASK_HANDLERS = 8,
    TASK_STEPS = 8
};

/* A place in a list. */
struct TaskLink {
    TaskLink *previous;     /* 0x00 */
    TaskLink *next;         /* 0x04 */
    TaskList *list;         /* 0x08 */
    Task *task;             /* 0x0C: 0 for the mark of a group */
};

/*
 * A list of tasks in 32 groups, which run in the order of their numbers. It is one chain: a mark for each group, and behind the
 * mark its tasks in the order in which they came. A menu is a class below TaskList: it adds its tasks in the constructor, and its
 * owner calls TaskList_update every frame. When that returns 0, no task is left and the menu has ended.
 */
struct TaskList {
    TaskLink marks[TASK_GROUPS + 1];    /* 0x04: the last one ends group 31 */
    s32 searchesGroup;      /* 0x214: the search ends at the next mark */
    u128 searchedName;      /* 0x220 */
    TaskLink *searchPlace;  /* 0x230: the search goes on behind it. After a find this is the link behind the one found */
    TaskLink *updateNext;   /* 0x234: the next one that TaskList_update looks at */

    TaskList();
    virtual ~TaskList();
};

/* Task::kinds: what a handler is. */
enum TaskHandlerKind {
    HANDLER_NONE = -1,
    HANDLER_FUNCTION = 0,
    HANDLER_METHOD = 2
};

/* Steps with a meaning of their own; all others belong to the handler. */
enum {
    TASK_PAUSED = 0x80000001,   /* the handler is not called */
    TASK_ENDS = 0x80000002      /* the task is deleted. The handler sees this step only if Task_setLastHandler was called */
};

struct TaskHandler {
    union {
        void (TaskOwner::*method)(Task *);
        void (*function)(Task *);
    };
    TaskOwner *owner;       /* 0x08: for a method */
    s32 unknown_0C;
};

/*
 * Something that goes on over many frames, written as a function that is called every frame and switches over Task_getStep:
 *
 *     switch (Task_getStep(task)) {
 *     case 0: ...load...; Task_nextStep(task); Task_pushStep(task, FADE_IN, 0); break;
 *     case 1: ...wait for a button...
 *     case FADE_IN: if (...) Task_popStep(task); break;
 *
 * Steps are kept on a stack: a pushed one runs first, for a number of frames or until it calls Task_popStep, and then the one below
 * goes on. In the same way the task has a stack of handlers, each with steps of its own.
 *
 * Every task is in two lists: that of its owner and the one of all tasks. A task may delete itself or others while a list runs:
 * the destructor moves the places at which the lists are.
 */
struct Task {
    u128 name;              /* 0x10: up to 16 letters, to find it in the list */
    TaskLink all;           /* 0x20: in the list of all tasks */
    TaskLink owner;         /* 0x30: in the list to which it was added */
    s32 handler;            /* 0x40: number of the present handler */
    s32 stepIndex[TASK_HANDLERS];   /* 0x44: top of the stack of steps, for each handler */
    s32 steps[TASK_HANDLERS][TASK_STEPS];   /* 0x64 */
    s32 frames[TASK_HANDLERS][TASK_STEPS];  /* 0x164: how long the step still runs; 0: until it is taken away */
    TaskHandlerKind kinds[TASK_HANDLERS];   /* 0x264 */
    TaskHandler handlers[TASK_HANDLERS];    /* 0x284 */
    s32 unknown_304[8];
    s32 lastHandler;        /* 0x324: the handler that the destructor calls, -1: the present one */
    s32 lastStep;           /* 0x328: with this step; -1: TASK_ENDS. If both are -1 it calls none */

    Task();
    virtual ~Task();
};

/* sizeof is 0x330. */

extern "C" {

/* ---- a cursor on a grid */

/* All cells become 0. wrapsX and wrapsY: the cursor goes from the last column or row to the first. */
void CursorGrid_setSize(CursorGrid *self, s32 width, s32 height, u8 wrapsX, u8 wrapsY);
void CursorGrid_setPlace(CursorGrid *self, s32 x, s32 y);
void CursorGrid_setPlaceTo(CursorGrid *self, const GridPlace *place);
GridPlace *CursorGrid_getPlace(CursorGrid *self);
void CursorGrid_setCell(CursorGrid *self, s32 x, s32 y, s32 value);
s32 CursorGrid_getCell(CursorGrid *self, s32 x, s32 y);
/* Fills all cells but the marks at the edge. */
void CursorGrid_fill(CursorGrid *self, s8 value);
/* Copies the cells of one row and stops behind CELL_STOP or CELL_WRAP. */
void CursorGrid_setRow(CursorGrid *self, s32 row, const s8 *values);
/* The cell of the cursor. */
void CursorGrid_setChosenCell(CursorGrid *self, s32 value);
s32 CursorGrid_getChosenCell(CursorGrid *self);
/* Moves the cursor by the keys of a controller (0 or 1); true if it has moved. repeats: also while a button is held.
 * shoulders: L1, L2, R1 and R2 count as left and right. */
s32 CursorGrid_update(CursorGrid *self, s32 controller, s32 repeats, u8 shoulders);

/* ---- a menu of texts */

/* Makes room for width * height texts, all without a text at first. For a menu that has texts already call TextMenu_clear before:
 * this function looks for the old texts with the new size. */
void TextMenu_setSize(TextMenu *self, s32 width, s32 height, s32 wrapsX, s32 wrapsY);
/* Removes all texts and the pointer. */
void TextMenu_clear(TextMenu *self);
void TextMenu_setPlace(TextMenu *self, s32 x, s32 y);
void TextMenu_setPlaceTo(TextMenu *self, const GridPlace *place);
/* Sends the pointer to the chosen text. */
void TextMenu_placePointer(TextMenu *self);
/* CursorGrid_update; then puts the texts at their places, and moves and draws the pointer. */
s32 TextMenu_update(TextMenu *self, s32 controller, s32 repeats, u8 shoulders);
/* The text of one cell: a key in a text file and the name of a style (font_desc.exdb). A scale of 0 leaves that of the style.
 * Without file or key only the place is set, for the pointer. */
void TextMenu_setText(TextMenu *self, s32 x, s32 y, u128 place, u128 scale, const char *file, const char *key,
                      const simd::Octaword &style);
/* Makes the pointer from the pictures of a bank. speed: see TextMenu::pointerSpeed. */
void TextMenu_createPointer(TextMenu *self, s32 bank, u128 offset, f32 speed);

/* ---- a question */

/* Shows the answers from the pictures of a bank. no: the answer no is chosen at first, else yes. */
void YesNoMenu_open(YesNoMenu *self, s32 bank, u8 no, u128 place);
void YesNoMenu_setQuestion(YesNoMenu *self, u128 place, u128 scale, const char *file, const char *key, const simd::Octaword &style);
/* CursorGrid_update; then puts the question at its place, and moves and draws the answers if draws is true. */
s32 YesNoMenu_update(YesNoMenu *self, s32 controller, s32 repeats, u8 draws, s32 shoulders);
void YesNoMenu_close(YesNoMenu *self);

/* ---- a picture that shows it is chosen. look is FOCUSED or UNFOCUSED. */

void FocusSprite_setScales(FocusSprite *self, u128 focused, u128 unfocused);
void FocusSprite_setColors(FocusSprite *self, u128 focused, u128 unfocused);
void FocusSprite_setScaleTime(FocusSprite *self, s32 look, f32 seconds);
void FocusSprite_setColorTime(FocusSprite *self, s32 look, f32 seconds);
void FocusSprite_setSwingLimit(FocusSprite *self, s32 look, f32 seconds);
void FocusSprite_setSwingSize(FocusSprite *self, s32 look, u128 size);
/* part is SWING_START, SWING_HALF_TURN or SWING_FULL_TURN. */
void FocusSprite_setSwingSpeed(FocusSprite *self, s32 look, s32 part, u128 turnsPerSecond);
void FocusSprite_setSwingTime(FocusSprite *self, s32 look, s32 part, u128 seconds);
void FocusSprite_setSwingFades(FocusSprite *self, s32 look, s32 fades);
/* Takes a look at once. */
void FocusSprite_showFocus(FocusSprite *self, s32 focused);
/* Goes to a look over the next frames. again: also when it rests in that look already, so that it swings once more.
 * While the sprite is on the way, each call begins the way and the swing afresh: call it when the choice changes, not every frame. */
void FocusSprite_changeFocus(FocusSprite *self, s32 focused, s32 again);

/* ---- the music of a menu */

/* Changes the volume in a number of seconds, or at once for 0. */
void MenuMusic_fadeTo(MenuMusic *self, f32 volume, f32 seconds);
/* Every frame, for the fading. */
void MenuMusic_update(MenuMusic *self);

/* ---- tasks */

void Task_setName(Task *self, const char *name);
const u128 *Task_getName(Task *self);
s32 Task_getStep(Task *self);
void Task_setStep(Task *self, s32 step);
void Task_nextStep(Task *self);
/* Puts a step on top for a number of frames, 0: until Task_popStep. */
void Task_pushStep(Task *self, s32 step, s32 frames);
void Task_pushNextStep(Task *self);
void Task_popStep(Task *self);
/* Which handler the destructor calls, and with which step. */
void Task_setLastHandler(Task *self, s32 handler);
void Task_setLastStep(Task *self, s32 step);
/* Begins another handler; the caller fills in handlers, kinds and the first step. */
void Task_pushHandler(Task *self);
void Task_popHandler(Task *self);
void Task_callHandler(Task *self);
/* One frame. The task may be gone afterwards. */
void Task_run(Task *self);
void Task_joinOwner(Task *self, TaskLink *previous, TaskList *list);
void Task_joinAll(Task *self, TaskLink *previous, TaskList *list);
TaskList *Task_getOwner(Task *self);
TaskList *Task_getAll(Task *self);

/* The list of all tasks of the game. Each menu updates its own list; this one only holds them. */
TaskList *getAllTasks();
/* Puts a task at the end of a group (0 to 31) of this list and of the list of all tasks. */
void TaskList_add(TaskList *self, Task *task, s32 group);
/* Run the tasks and return how many there were. */
s32 TaskList_update(TaskList *self);
s32 TaskList_updateGroup(TaskList *self, s32 group);
void TaskList_deleteAll(TaskList *self);
void TaskList_deleteGroup(TaskList *self, s32 group);
/* With a name: not used by the game, and incomplete because of TaskList_findNext. */
void TaskList_deleteNamed(TaskList *self, const char *name);
void TaskList_deleteNamedInGroup(TaskList *self, const char *name, s32 group);
/* The first task with a name, 0 if there is none; TaskList_findNext goes on with the same search.
 * It overlooks the task directly behind the one found, see there; the game uses only TaskList_find. */
Task *TaskList_find(TaskList *self, const char *name);
Task *TaskList_findInGroup(TaskList *self, const char *name, s32 group);
Task *TaskList_findByName(TaskList *self, const u128 *name);
Task *TaskList_findInGroupByName(TaskList *self, const u128 *name, s32 group);
Task *TaskList_findNext(TaskList *self);

/* A name of up to 16 letters from a text; what is longer is cut off. */
u128 *ShortName_fromText(u128 *name, const char *text);

}

/* Makes a task that calls a method of its menu every frame, from step 0 on. The menus do this in their constructors, with a name such
 * as "BackGround" and mostly in group 16. It is a function of a header: ApeFistOption_addTask, ApeFist_addTask and about 40 constructors have
 * copies. */
template <class Menu>
inline Task *createTask(Menu *menu, const char *name, void (Menu::*const &method)(Task *), s32 group)
{
    Task *task = new Task;
    if (task) {
        void (Menu::*copyOfMethod)(Task *) = method;
        s32 handler = task->handler;
        /* matching device: the task moved to the wanted element of handlers. */
        Task *moved = (Task *)((u8 *)task + handler * sizeof(TaskHandler));
        task->kinds[handler] = HANDLER_METHOD;
        moved->handlers[0].owner = (TaskOwner *)menu;
        task->steps[handler][task->stepIndex[handler]] = 0;
        task->frames[handler][task->stepIndex[handler]] = 0;
        moved->handlers[0].method = (void (TaskOwner::*)(Task *))copyOfMethod;
        Task_setName(task, name);
        TaskList_add(menu, task, group);
    }
    return task;
}

#endif
