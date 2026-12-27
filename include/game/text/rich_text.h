#ifndef GAME_TEXT_RICH_TEXT_H
#define GAME_TEXT_RICH_TEXT_H

/*
 * The tree of tasks under which everything that has to do with texts lives: labels, letters, files with texts, and the
 * sounds as well. A task is updated and drawn in each step together with all tasks below it. It has a name, so that it can
 * be found by a path such as "RichDocument/StaticData/...", and a handle, which stays valid when the task is gone.
 *
 *   tasks_create      at the start of the text system (TextSystem_onInit): makes the root
 *   tasks_update      in each step (TextSystem_beforeFrame)
 *   tasks_draw        in each step (TextSystem_afterFrame), then tasks_deleteDead
 *   tasks_destroy     at the end (TextSystem_onExit)
 *
 * The life of a task: CTask_AddTask puts it below another one and calls onAdded; its first update calls begin; CTask_kill
 * marks it and all below it; at the end of the step tasks_deleteDead calls end and deletes it.
 *
 * Below that are the elements of a formatted text (CRichTextElement), a box that collects them (CBox) and three kinds of
 * windows. The windows and the box are what is left of a test: nothing in the game makes one.
 *
 * "CTask", "CRichTextElement", "CBox" and "CCaptionWin" are original names.
 */

#include "game/text/library.h"
#include "game/text/command.h"

/* The number of an object in a table (docs/game/files.tsv, "handle"). SHandle_none gives the one that means none. */
typedef s32 TaskHandle;

struct CTask;

/* What only the functions of CTask itself know. */
struct TaskInfo {
    List<TaskHandle> *children;     /* 0x00: 0 until the first one is added */
    String name;                    /* 0x04: "noname_%d" at first */
    String subname;                 /* 0x08: what it is, for the list of tasks */
    CTask *task;                    /* 0x0C: whose it is */
};                                  /* 0x10 */

struct CTask {
    u8 hasBegun;                    /* 0x04: begin has been called */
    u8 isDead;                      /* 0x05: it is deleted at the end of the step, and no longer found by its name */
    bool isPermanent;               /* 0x06: CTask_kill does not mark it */
    bool isPaused;                  /* 0x07: it and those below it are neither updated nor drawn */
    TaskInfo *info;                 /* 0x08 */
    TaskHandle handle;              /* 0x0C: none until it is added */
    TaskHandle parent;              /* 0x10 */

    virtual ~CTask();
    virtual void onAdded();         /* 0x08: CTask_AddTask has put it into the tree */
    virtual void begin() = 0;       /* 0x0C: in front of the first update */
    virtual void update() = 0;      /* 0x10 */
    virtual void draw() = 0;        /* 0x14 */
    virtual void end() = 0;         /* 0x18: just before it is deleted */
    virtual void onKill();          /* 0x1C */
    virtual void beforeUpdate();    /* 0x20 */
    virtual void afterUpdate();     /* 0x24: the tasks below it come after this */
    virtual void beforeDraw();      /* 0x28 */
    virtual void afterDraw();       /* 0x2C */
};                                  /* 0x14 */

struct DeadTasks {
    List<CTask *> tasks;
    s32 steps;                      /* since the start; stands here because there is one object of both */
};

/* The root of the tree, "Root". */
struct CRootTask : CTask {
    DeadTasks *dead;                /* 0x14 */
};                                  /* 0x18 */

/* A task that does nothing but hold others: a folder in the path of a name. */
struct CFolderTask : CTask {
};                                  /* 0x14 */

/* One step of a formatted text. command.h has its members and kinds. */
typedef TextCommand CRichTextElement;

/* An element as the data of a document have it. */
struct RichTextData {
    s32 type;
    const char *letters;
    Color color;
    s32 value;
};

struct Area {
    s32 x, y, width, height;
};

/* The base of the three windows. */
struct CWinTask : CTask {
    String unknown_14;
};                                  /* 0x18 */

/* A window all of whose functions are empty. */
struct CEmptyWin : CWinTask {
    Area area;                      /* 0x18: 100 x 100 at first */
};                                  /* 0x28 */

/* The title bar of a window. In the game it does nothing. */
struct CCaptionWin : CWinTask {
    Area area;                      /* 0x18 */
    String unknown_28;              /* probably the title */
};                                  /* 0x2C */

/* An object without members in a window with a title bar. */
struct WindowInput;

/* A window with a title bar. */
struct CTitledWin : CWinTask {
    Area area;                      /* 0x18 */
    WindowInput *input;             /* 0x28 */
    TaskHandle caption;             /* 0x2C: a CCaptionWin */
};                                  /* 0x30 */

/* A box that collects elements of a formatted text. */
struct CBox {
    const void **vtable;
    List<CRichTextElement *> *elements; /* 0x04 */
    s32 unknown_08;                 /* 0x80 */
    bool isActive;                  /* 0x0C */
    s32 x, y, width, height;        /* 0x10 */
    s32 innerX, innerY, innerWidth, innerHeight; /* 0x20: probably the part for the text */
    s32 unknown_30;                 /* the argument of the constructor */
    s32 unknown_34;
    const char *name;               /* 0x38: "CBox::noname" */
};                                  /* 0x3C */

/* What ColoredArea_construct_base sets up: a color and an area. */
struct ColoredArea {
    u8 unknown_00;
    Color color;                    /* grey, 128 of 255 */
    Area area;
};

/* A command of the debug console. "task" lists the tree of tasks. The class belongs to the console (area debug). */
struct RemoteCommand {
    const void **vtable;
    String unknown_04;
    s32 unknown_08[3];
    String name;                    /* 0x14 */
    String unknown_18;
};                                  /* 0x1C */

extern "C" {
extern TaskHandle tasks_rootHandle;
extern CRootTask *tasks_root;
extern s32 tasks_barBrightness;     /* 0 to 255, brighter by 16 in each step: the color of the measured time */
extern s32 tasks_nextNumber;        /* for the name "noname_%d" */

TaskHandle tasks_getRoot();
void tasks_create();
s32 tasks_getSteps();
void tasks_update();
void tasks_draw();
void tasks_deleteDead();
void tasks_destroy();

/* The parent is not used: CTask_AddTask sets it. */
void CTask_construct_base(CTask *self, TaskHandle parent);
void CTask_construct(CTask *self);
void CTask_destruct_base(CTask *self) throw();
TaskHandle CTask_makeHandle(CTask *self);
void CTask_pause(CTask *self);
void CTask_makePermanent(CTask *self);
void CTask_removeChild(CTask *self, CTask *child);
/* Puts a task below this one and returns its handle. */
TaskHandle CTask_AddTask(CTask *self, CTask *task);
String *TaskInfo_setName(TaskInfo *self, String *name);
void CTask_setName(CTask *self, const char *name);
String *CTask_setSubnameString(CTask *self, const String &subname);
const char *CTask_getName(CTask *self);
void CTask_setSubname(CTask *self, const char *subname);
TaskHandle CTask_getFolderString(CTask *self, String *name);
TaskHandle CTask_getFolder(CTask *self, const char *name);
s32 CTask_isNameFree(CTask *self, const char *name);
/* These return the handle that means none if there is no such task. */
TaskHandle CTask_findChildString(CTask *self, const String &name);
TaskHandle CTask_findChild(CTask *self, const char *name);
TaskHandle CTask_findPathString(CTask *self, const String &path);
TaskHandle CTask_findPath(CTask *self, const char *path);
TaskHandle CTask_checkChild(CTask *self, TaskHandle child);
void CTask_killChild(CTask *self, TaskHandle child);
void CTask_callBegin(CTask *self);
void CTask_updateTree(CTask *self);
void CTask_listTree(CTask *self, s32 depth) throw();
u8 CTask_collectDead(CTask *self);
void CTask_drawTree(CTask *self);
void CTask_callEnd(CTask *self);
void CTask_kill(CTask *self);

s32 CRootTask_getSteps(CRootTask *self);
void CRootTask_addDead(CRootTask *self, CTask *task);
void CRootTask_deleteDead(CRootTask *self);

void CRichTextElement_construct(CRichTextElement *self, s32 type);
void CRichTextElement_destruct(CRichTextElement *self);
void CRichTextElement_setColor(CRichTextElement *self, Color color);
/* Copies so many letters; without letters it has none afterwards. */
void CRichTextElement_setLetters(CRichTextElement *self, const char *letters, u32 length);
CRichTextElement *CRichTextElement_create(const RichTextData *data);
void CRichTextElement_onReached(CRichTextElement *self);
}

#endif
