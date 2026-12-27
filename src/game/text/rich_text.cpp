/*
 * The tree of tasks and the elements of formatted texts; include/game/text/rich_text.h describes both. First come the root of
 * the tree and the functions for the whole program (tasks_...), then CTask, the class of all tasks, then CRichTextElement,
 * CBox and three windows. The game uses only the tasks and CRichTextElement; nothing makes a box or a window. The inline
 * functions of the file stand at the end.
 *
 * Functions with an address for a name have no callers and stand in no table; most are empty.
 */

#include "game/text/rich_text.h"

/* Frees all nodes but the end. */
template <class T> static inline void clearList(List<T> *self)
{
    ListLink *node = self->head->next;
    while (node != self->head) {
        ListLink *freed = node;
        node = node->next;
        free(freed);
    }
    ListLink *head = self->head;
    head->next = head;
    head->previous = head;
}

/* The first area of a box or a window. */
template <class T> static inline void makeArea(T *self)
{
    self->area.x = 0;
    self->area.y = 0;
    self->area.width = 100;
    self->area.height = 100;
}

extern "C" {
extern const void *CTask_vtable[], *CRootTask_vtable[], *CFolderTask_vtable[];
extern const void *CWinTask_vtable[], *CEmptyWin_vtable[], *CCaptionWin_vtable[], *CTitledWin_vtable[];
extern const void *CBox_vtable;
extern const void *RemoteCommand_vtable[], *TaskCommand_vtable[];

/* handles */
s32 SHandle_none() throw();                    /* the handle that means none */
CTask *SHandle_h2p(TaskHandle) throw();       /* the object with this handle */
s32 SHandle_create(CTask *);                     /* a new handle for an object */
u8 SHandle_isAlive(TaskHandle);                   /* whether there is still an object with this handle */
s32 SHandle_trace(TaskHandle, const char *);    /* an empty check of a handle, with a text for the message */
s32 _ZN7SHandle4killEv(TaskHandle);             /* SHandle::kill: the handle has no object any more */

/* the measurement of the time of a part of the program, on the screen as a bar in this color; empty */
void profiler_beginSection(const char *name, s32 color) throw();
void profiler_endSection(const char *name) throw();

/* the debug console */
void RemoteCommand_construct_base(RemoteCommand *, const String &name) throw(); /* the constructor of a command */
void remoteConsole_addCommand(RemoteCommand *) throw();    /* adds a command */
void remoteConsole_deleteCommands(void *) throw();             /* removes all commands */

/* other files */
void vector_destroyPointers_String(String *first, String *last, s32) throw();   /* the ends of these strings */
void StringVector_free(String *first, s32 count) throw();           /* frees the memory of a vector */

u64 gs_packRgbaq(s32 red, s32 green, s32 blue, s32 alpha, f32 q); /* packs a color */

/* the memory for texts; the name is that of the user */
char *textMemory_allocate(s32 size, const char *name);
void clearBytes(void *memory, s32 size);     /* clears it */
void textMemory_free(void *memory, const char *name); /* gives it back */

#ifdef VERSION_SCPS_15096
void richText_drawArea(s32 x, s32 y, s32 width, s32 height, Color color, s32); /* draws an area */
#endif
/* which of the buttons for menus is pressed, a number or 0; menuKeys is what holds them */
extern u8 menuKeys[];
u32 MenuKeys_get(void *, s32);

/* what the vector of texts in a console command does at its end */
void _ZNSt6vectorISsSaISsEED1Ev(void *) throw();

/* the inline functions at the end of the file */
void TaskHandleList_clear(List<TaskHandle> *);
void TaskHandleList_freeNode(ListLink *node, s32 count);
void RichTextList_clear(List<CRichTextElement *> *);
void RichTextList_construct(List<CRichTextElement *> *, const Allocator &);
void RichTextList_destruct(List<CRichTextElement *> *) throw();
ListNode<CRichTextElement *> *RichTextList_createNode(List<CRichTextElement *> *, CRichTextElement *const &) throw();
void TaskList_clear(List<CTask *> *);
void TaskList_construct(List<CTask *> *, const Allocator &);
void TaskList_destruct(List<CTask *> *) throw();
void TaskInfo_destruct(TaskInfo *) throw();

/* The parts of a path, between the letters "/". */
struct PathParts {
    /* A place in a vector of the library. */
    struct iterator {
        String *part;
        iterator() {}
        explicit iterator(String *const &part) : part(part) {}
        String &operator*() const { return *part; }
        iterator &operator++() { ++part; return *this; }
        String *const &base() const { return part; }
        bool operator!=(const iterator &other) const { return base() != other.base(); }
    };

    String *first, *last, *limit;

    ~PathParts() { vector_destroyPointers_String(first, last, 0); StringVector_free(first, limit - first); }
    iterator begin() { return iterator(first); }
    iterator end() { return iterator(last); }
};
PathParts text_split(String text, s32 separator) throw(); /* splits a text */

/* The time that a block of the program takes. */
struct MeasuredTime {
    const char *name;
    MeasuredTime(const char *name, s32 color) : name(name) { profiler_beginSection(name, color); }
    ~MeasuredTime() { profiler_endSection(name); }
};

static inline CTask *rootTask() { return SHandle_h2p(tasks_getRoot()); }

/* Small helpers for the last call of a function. Their parameter is a reference: it keeps the call from becoming a jump. */
static inline void destroyBase(CTask *const &self) { CTask_destruct_base(self); }

static inline s32 stepsOf(CTask *const &root) { return CRootTask_getSteps((CRootTask *)root); }

static inline void listTreeOf(CTask *const &root) { CTask_listTree(root, 0); }

static inline void deleteDeadOf(CTask *const &root) { CRootTask_deleteDead((CRootTask *)root); }

/* The root. */
void CRootTask_construct_base(CRootTask *self)
{
    CTask_construct_base(self, SHandle_none());
    *(const void ***)self = CRootTask_vtable;
    DeadTasks *dead = (DeadTasks *)_Znwj(sizeof(DeadTasks));
    dead->tasks.construct();
    dead->steps = 0;
    self->dead = dead;
}

void CRootTask_construct(CRootTask *self)
{
    CTask_construct_base(self, SHandle_none());
    *(const void ***)self = CRootTask_vtable;
    DeadTasks *dead = (DeadTasks *)_Znwj(sizeof(DeadTasks));
    TaskList_construct(&dead->tasks, Allocator());
    self->dead = dead;
    dead->steps = 0;
}

s32 CRootTask_getSteps(CRootTask *self)
{
    return self->dead->steps;
}

static inline void clearRoot(CRootTask *self)
{
    *(const void ***)self = CRootTask_vtable;
    remoteConsole_deleteCommands(self);
    DeadTasks *dead = self->dead;
    if (dead) {
        TaskList_destruct(&dead->tasks);
        _ZdlPv(dead);
    }
}

void CRootTask_destruct_base(CRootTask *self)
{
    clearRoot(self);
    destroyBase(self);
}

void CRootTask_destruct(CRootTask *self)
{
    clearRoot(self);
    destroyBase(self);
}

void CRootTask_delete(CRootTask *self)
{
    clearRoot(self);
    CTask_destruct_base(self);
    _ZdlPv(self);
}

void CRootTask_addDead(CRootTask *self, CTask *task)
{
    List<Held<CTask *> > *tasks = (List<Held<CTask *> > *)&self->dead->tasks;
    tasks->insert(tasks->end(), task);
}

/* Ends all tasks that were killed: each one leaves its parent, loses its handle and is deleted. */
void CRootTask_deleteDead(CRootTask *self)
{
    for (List<CTask *>::iterator it = self->dead->tasks.begin(); it != self->dead->tasks.end(); ++it) {
        CTask_callEnd(*it);
        if (SHandle_isAlive((*it)->parent))
            CTask_removeChild(SHandle_h2p((*it)->parent), *it);
        _ZN7SHandle4killEv((*it)->handle);
        delete *it;
    }
    TaskList_clear(&self->dead->tasks);
}

/* The first step: the root gets its name and the debug console the command "task", which lists the tree. */
void CRootTask_begin(CRootTask *self)
{
    CTask_setName(self, "Root");
    CTask_setSubname(self, "IamRoot");
    CTask_makePermanent(self);
    RemoteCommand *command = (RemoteCommand *)_Znwj(sizeof(RemoteCommand));
    {
        LocalStringInPlace name("task");
        RemoteCommand_construct_base(command, name);
    }
    command->vtable = TaskCommand_vtable;
    remoteConsole_addCommand(command);
}

void CRootTask_update(CRootTask *self)
{
    ++self->dead->steps;
}

void CRootTask_draw(CRootTask *)
{
}

void CRootTask_end(CRootTask *)
{
}

TaskHandle tasks_getRoot()
{
    return tasks_rootHandle;
}

TaskHandle CTask_makeHandle(CTask *self)
{
    return self->handle = SHandle_create(self);
}

/* The root is not added to anything, so it gets here what CTask_AddTask gives the others. */
void tasks_create()
{
    CRootTask *root = (CRootTask *)_Znwj(sizeof(CRootTask));
    CRootTask_construct(root);
    tasks_root = root;
    tasks_rootHandle = CTask_makeHandle(root);
    CTask *task = rootTask();
    task->parent = SHandle_none();
    rootTask()->handle = tasks_rootHandle;
}

s32 tasks_getSteps()
{
    return stepsOf(rootTask());
}

void tasks_update()
{
    s32 level = (tasks_barBrightness + 16) & 0xFF;
    tasks_barBrightness = level;
    MeasuredTime time("fnt_regular", (level << 24) + ((level << 8) + (level << 16)) + 0x80);
    CTask_updateTree(rootTask());
}

void tasks_draw()
{
    MeasuredTime time("fnt_draw", (tasks_barBrightness << 24) + 0x80);
    CTask_drawTree(rootTask());
}

/* Called at the end of each step, and by some that have just killed a task and want it gone at once. */
void tasks_deleteDead()
{
    CTask_collectDead(rootTask());
    deleteDeadOf(rootTask());
}

/* CTask_kill leaves the root, which is permanent, so it is deleted here. */
void tasks_destroy()
{
    CTask_kill(rootTask());
    tasks_deleteDead();
    delete tasks_root;
    tasks_root = 0;
}

/* A task without a handle and without a parent. Its first name is "noname_" and a number. */
void CTask_construct_base(CTask *self, TaskHandle)
{
    *(const void ***)self = CTask_vtable;
    TaskInfo *info = (TaskInfo *)_Znwj(sizeof(TaskInfo));
    info->children = 0;
    info->name.makeEmpty();
    string_construct(&info->subname);
    /* matching device: pointers of one type, whose stores keep their order. */
    *(void **)&info->task = self;
    *(void **)&self->info = info;
    *(void **)&info->children = 0;
    self->hasBegun = false;
    self->isDead = false;
    self->parent = SHandle_none();
    self->handle = SHandle_none();
    self->isPermanent = false;
    self->isPaused = false;
    {
        char name[32];
        sprintf(name, "noname_%d", tasks_nextNumber);
        self->info->name.assign(name);
    }
    tasks_nextNumber++;
}

/* The same constructor for a whole object, where the compiler has left more functions of the library as calls. */
void CTask_construct(CTask *self)
{
    *(const void ***)self = CTask_vtable;
    TaskInfo *info = (TaskInfo *)_Znwj(sizeof(TaskInfo));
    info->children = 0;
    ++D_00772900.otherUsers;
    Allocator a;
    string_Alloc_hider_construct(&info->name, D_00772900.letters(), &a);
    allocator_destruct_Char(&a);
    string_construct(&info->subname);
    /* matching device: pointers of one type, whose stores keep their order. */
    *(void **)&info->task = self;
    *(void **)&self->info = info;
    *(void **)&info->children = 0;
    self->hasBegun = false;
    self->isDead = false;
    self->parent = SHandle_none();
    self->handle = SHandle_none();
    self->isPermanent = false;
    self->isPaused = false;
    {
        char name[32];
        sprintf(name, "noname_%d", tasks_nextNumber);
        String *text = &self->info->name;
        string_assignCharsN(text, name, strlen(name));
    }
    tasks_nextNumber++;
}

static inline void clearTask(CTask *self)
{
    *(const void ***)self = CTask_vtable;
    TaskInfo *info = self->info;
    if (info) {
        TaskInfo_destruct(info);
        _ZdlPv(info);
    }
}

/* The same as the last thing that a function does, without a jump to the last call. */
static inline void clearTaskAtEnd(CTask *const &self) { clearTask(self); }

void CTask_destruct_base(CTask *self)
{
    clearTaskAtEnd(self);
}

void CTask_destruct(CTask *self)
{
    clearTaskAtEnd(self);
}

void CTask_delete(CTask *self)
{
    clearTask(self);
    _ZdlPv(self);
}

void CTask_pause(CTask *self)
{
    self->isPaused = true;
}

void CTask_makePermanent(CTask *self)
{
    self->isPermanent = true;
}

void CTask_removeChild(CTask *self, CTask *child)
{
    for (List<TaskHandle>::iterator it = self->info->children->begin(); it != self->info->children->end(); ++it) {
        if (SHandle_h2p(*it) == child) {
            self->info->children->erase(it);
            return;
        }
    }
}

TaskHandle CTask_AddTask(CTask *self, CTask *task)
{
    SHandle_trace(self->handle, "CTask::AddTask");
    if (self->info->children == 0)
        self->info->children = new List<TaskHandle>;
    TaskHandle handle = CTask_makeHandle(task);
    self->info->children->insert(self->info->children->end(), handle);
    task->parent = self->handle;
    task->onAdded();
    /* matching device: the handle stays in memory, as the list wants its address. */
    asm("" : "+m"(handle));
    return handle;
}

/*
 * Two tasks with one parent should not have the same name. If the name is taken, the whole tree is listed (the output is gone),
 * but the task gets the name all the same.
 */
String *TaskInfo_setName(TaskInfo *self, String *name)
{
    if (tasks_getRoot() == self->task->handle) {
        String *const &result = string_assign(&self->name, *name);
        return result;
    }
    if (!CTask_isNameFree(self->task, name->c_str()))
        CTask_listTree(rootTask(), 0);
    String *const &result = string_assign(&self->name, *name);
    return result;
}

void CTask_setName(CTask *self, const char *name)
{
    LocalString text(name);
    TaskInfo_setName(self->info, &(String &)text);
}

String *CTask_setSubnameString(CTask *self, const String &subname)
{
    return string_assign(&self->info->subname, subname);
}

const char *CTask_getName(CTask *self)
{
    return self->info->name.c_str();
}

void CTask_setSubname(CTask *self, const char *subname)
{
    LocalString text(subname);
    CTask_setSubnameString(self, text);
}

/* The task below this one with a name, for the parts of a path. If there is none yet, an empty one is added. */
TaskHandle CTask_getFolderString(CTask *self, String *name)
{
    TaskHandle found = CTask_findChildString(self, *name);
    if (found != SHandle_none())
        return found;
    CFolderTask *folder = (CFolderTask *)_Znwj(sizeof(CFolderTask));
    CTask_construct_base(folder, SHandle_none());
    *(const void ***)folder = CFolderTask_vtable;
    TaskHandle added = CTask_AddTask(self, folder);
    const char *text = name->c_str();
    CTask_setName(SHandle_h2p(added), text);
    return added;
}

TaskHandle CTask_getFolder(CTask *self, const char *name)
{
    LocalString text(name);
    return CTask_getFolderString(self, &(String &)text);
}

/* True if no task beside this one has the name. */
s32 CTask_isNameFree(CTask *self, const char *name)
{
    TaskHandle parent = self->parent;
    SHandle_trace(parent, "");
    LocalString text(name);
    return CTask_findChildString(SHandle_h2p(parent), text) == SHandle_none();
}

TaskHandle CTask_findChildString(CTask *self, const String &name)
{
    List<TaskHandle>::iterator it;
    if (self->info->children != 0) {
        for (it = self->info->children->begin(); it != self->info->children->end(); ++it) {
            if (SHandle_h2p(*it)->info->name == name && !SHandle_h2p(*it)->isDead)
                goto found;
        }
    }
    return SHandle_none();
found:
    return *it;
}

TaskHandle CTask_findChild(CTask *self, const char *name)
{
    LocalString text(name);
    return CTask_findChildString(self, text);
}

/* Goes down the tree along a path such as "RichDocument/StaticData/name", from this task on. */
TaskHandle CTask_findPathString(CTask *self, const String &path)
{
    String copy(path);
    PathParts parts = text_split(copy, '/');
    TaskHandle task = self->handle;
    for (PathParts::iterator it = parts.begin(); it != parts.end(); ++it) {
        task = CTask_findChildString(SHandle_h2p(task), *it);
        if (task == SHandle_none())
            return SHandle_none();
    }
    return task;
}

TaskHandle CTask_findPath(CTask *self, const char *path)
{
    LocalString text(path);
    return CTask_findPathString(self, text);
}

/* The handle itself if it is that of a task directly below this one. */
TaskHandle CTask_checkChild(CTask *self, TaskHandle child)
{
    List<TaskHandle>::iterator it;
    for (it = self->info->children->begin(); it != self->info->children->end(); ++it) {
        if (*it == child)
            return *it;
    }
    return SHandle_none();
}

static inline void killTask(CTask *const &task) { CTask_kill(task); }

void CTask_killChild(CTask *self, TaskHandle child)
{
    TaskHandle task = CTask_checkChild(self, child);
    if (task != SHandle_none())
        killTask(SHandle_h2p(task));
}

void CTask_callBegin(CTask *self)
{
    self->begin();
}

/* One step of a task and then of all below it. A dead one is left out, a paused one gets begin but no update. */
void CTask_updateTree(CTask *self)
{
    if (self->isDead)
        return;
    if (!self->hasBegun) {
        self->hasBegun = true;
        CTask_callBegin(self);
    }
    if (self->isPaused)
        return;
    self->beforeUpdate();
    self->update();
    self->afterUpdate();
    if (self->info->children == 0)
        return;
    for (List<TaskHandle>::iterator it = self->info->children->begin(); it != self->info->children->end(); ++it)
        CTask_updateTree(SHandle_h2p(*it));
}

/*
 * Makes a line for a task and all below it: "[name] subname is (subname)", moved to the right by four spaces for each level.
 * The function that wrote the lines to the debug console is not called any more.
 */
void CTask_listTree(CTask *self, s32 depth) throw()
{
    String line;
    if (depth == 0)
        line = "---------------";
    for (s32 i = 0; i < depth * 4; i++)
        line = line + " ";
    line = line + String("[") + self->info->name + "] subname is (" + self->info->subname + ")";
    if (self->info->children != 0) {
        for (List<TaskHandle>::iterator it = self->info->children->begin(); it != self->info->children->end(); ++it)
            CTask_listTree(SHandle_h2p(*it), depth + 1);
    }
}

/* Hands all killed tasks to the root, which deletes them: those below first. Returns whether this one is dead. */
u8 CTask_collectDead(CTask *self)
{
    if (self->info->children != 0) {
        for (List<TaskHandle>::iterator it = self->info->children->begin(); it != self->info->children->end(); ++it)
            CTask_collectDead(SHandle_h2p(*it));
    }
    if (self->isDead == 1)
        CRootTask_addDead((CRootTask *)rootTask(), self);
    return self->isDead;
}

/* Draws a task and then all below it. A task is not drawn before its first update. */
void CTask_drawTree(CTask *self)
{
    if (!self->hasBegun || self->isPaused)
        return;
    self->beforeDraw();
    self->draw();
    self->afterDraw();
    if (self->info->children) {
        for (List<TaskHandle>::iterator it = self->info->children->begin(); it != self->info->children->end(); ++it)
            CTask_drawTree(SHandle_h2p(*it));
    }
}

void CTask_callEnd(CTask *self)
{
    self->end();
}

/* Marks a task and all below it for deletion at the end of the step. */
void CTask_kill(CTask *self)
{
    if (!self->isPermanent)
        self->isDead = true;
    self->onKill();
    if (self->info->children) {
        for (List<TaskHandle>::iterator it = self->info->children->begin(); it != self->info->children->end(); ++it)
            CTask_kill(SHandle_h2p(*it));
    }
}

/* Around update and draw. */
void CTask_beforeUpdate(CTask *)
{
}

void CTask_afterUpdate(CTask *)
{
}

void CTask_beforeDraw(CTask *)
{
}

void CTask_afterDraw(CTask *)
{
}

/* The object in CTitledWin that was to look after the buttons. */
void WindowInput_update(WindowInput *)
{
}

/* The button that is pressed, as a number of its own; nothing uses the result. */
s32 WindowInput_getButton(WindowInput *)
{
    switch (MenuKeys_get(menuKeys, 0)) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 7;
    case 6:
        return 8;
    default:
        return 0;
    }
}

/* One step of a text: at first white and without letters. */
static inline void constructElement(CRichTextElement *self, s32 type)
{
    ((String *)&self->word)->makeEmpty();
    self->type = type;
    self->letters = 0;
    self->color = gs_packRgbaq(0xFF, 0xFF, 0xFF, 0x80, 1.0f);
    self->value = 10;
}

void CRichTextElement_construct_base(CRichTextElement *self, s32 type)
{
    constructElement(self, type);
}

void CRichTextElement_construct(CRichTextElement *self, s32 type)
{
    constructElement(self, type);
}

void CRichTextElement_setColor(CRichTextElement *self, Color color)
{
    self->color = color;
}

/* Copies the letters. There are zeros behind the copy, so it ends as a text of 8 or of 16 bits for each letter. */
void CRichTextElement_setLetters(CRichTextElement *self, const char *letters, u32 length)
{
    s32 size = length + 8;
    if (letters == 0) {
        self->letters = 0;
        return;
    }
    char *copy = textMemory_allocate(size, "CRichTextElement");
    self->letters = copy;
    clearBytes(copy, size);
    memcpy(self->letters, letters, length);
}

CRichTextElement *CRichTextElement_create(const RichTextData *data)
{
    CRichTextElement *element = (CRichTextElement *)_Znwj(sizeof(CRichTextElement));
    CRichTextElement_construct(element, data->type);
    if (data->letters != 0)
        CRichTextElement_setLetters(element, data->letters, strlen(data->letters));
    else
        CRichTextElement_setLetters(element, 0, 0);
    /* matching device: the value is loaded first, in a register of its own. */
    register s32 value asm("t6") = data->value;
    asm("" : "+r"(value));
    Color color = data->color;
    element->value = value;
    element->color = color;
    return element;
}

/* The label has come to this step of its text and is about to carry it out. */
void CRichTextElement_onReached(CRichTextElement *)
{
}

static inline void clearElement(CRichTextElement *self)
{
    String *word = (String *)&self->word;
    if (self->letters != 0) {
        textMemory_free(self->letters, "no-specified");
        self->letters = 0;
    }
    Allocator a;
    string_Rep_M_dispose(word->memory(), &a);
    allocator_destruct_Char(&a);
    allocator_destruct_base_Char(word);
}

void CRichTextElement_destruct_base(CRichTextElement *self)
{
    clearElement(self);
}

void CRichTextElement_destruct(CRichTextElement *self)
{
    clearElement(self);
}

void ColoredArea_setGrey(ColoredArea *self);

/* The constructor of a class that is not known, twice. Nothing calls it. */
void ColoredArea_construct_base(ColoredArea *self)
{
    self->unknown_00 = 0;
    self->area.x = 0;
    self->area.y = 0;
    self->area.width = 100;
    self->area.height = 100;
    ColoredArea_setGrey(self);
}

/* Makes a grey area of 100 by 100 at 0, 0; nothing calls it. */
void ColoredArea_construct(ColoredArea *self)
{
    self->unknown_00 = 0;
    self->area.x = 0;
    self->area.y = 0;
    self->area.width = 100;
    self->area.height = 100;
    ColoredArea_setGrey(self);
}

/* Does nothing and is not called; probably the destructor of the grey area as the copy for derived classes. */
void ColoredArea_unusedEmptyFirst()
{
}

/* Does nothing and is not called; probably the destructor of the grey area. */
void ColoredArea_unusedEmptySecond()
{
}

/* Gives the area its first color, a middle grey with the alpha 128; part of the constructor. */
/* Makes it grey. */
void ColoredArea_setGrey(ColoredArea *self)
{
    self->color = gs_packRgbaq(128, 128, 128, 128, 1.0f);
}

/* The title bar. All its functions are empty. */
void CCaptionWin_setArea(CTask *, s32 x, s32 y, s32 width, s32 height)
{
}

/* Does nothing and is not called; probably one of the unwritten functions of the title bar of a window. */
void CCaptionWin_unusedEmptyFirst()
{
}

/* Does nothing and is not called; probably one of the unwritten functions of the title bar of a window. */
void CCaptionWin_unusedEmptySecond()
{
}

/* Does nothing and is not called; probably one of the unwritten functions of the title bar of a window. */
void CCaptionWin_unusedEmptyThird()
{
}

void CCaptionWin_begin(CCaptionWin *)
{
}

void CCaptionWin_update(CCaptionWin *)
{
}

void CCaptionWin_draw(CCaptionWin *)
{
}

void CCaptionWin_end(CCaptionWin *)
{
}

/* Does nothing and is not called; probably one of the unwritten functions of the title bar of a window. */
void CCaptionWin_unusedEmptyAfterEnd()
{
}

void CEmptyWin_begin(CEmptyWin *)
{
}

void CEmptyWin_update(CEmptyWin *)
{
}

void CEmptyWin_draw(CEmptyWin *)
{
}

void CEmptyWin_end(CEmptyWin *)
{
}

/* Does nothing and is not called; probably one of the unwritten functions of the plain window. */
void CEmptyWin_unusedEmptyAfterEnd()
{
}

/* matching device: sets the four numbers of an area, 0, 0, 100 and 100, through their addresses and not as members. */
#define CLEAR_AREA(box, member)                                       \
    *(s32 *)((u8 *)(box) + (u32)&((CBox *)0)->member) = 0;          \
    *(s32 *)((u8 *)(box) + (u32)&((CBox *)0)->member + 4) = 0;      \
    *(s32 *)((u8 *)(box) + (u32)&((CBox *)0)->member + 8) = 100;    \
    *(s32 *)((u8 *)(box) + (u32)&((CBox *)0)->member + 12) = 100

/* A box without elements. The compiler has made two copies that differ in the constructor of the list. */
void CBox_construct_base(CBox *self, s32 argument)
{
    self->vtable = &CBox_vtable;
    CLEAR_AREA(self, x);
    CLEAR_AREA(self, innerX);
    self->unknown_30 = 0;
    self->elements = new List<CRichTextElement *>;
    self->name = "CBox::noname";
    RichTextList_clear(self->elements);
    self->unknown_30 = argument;
    self->unknown_08 = 0x80;
    self->unknown_34 = 0;
    self->isActive = false;
}

void CBox_construct(CBox *self, s32 argument)
{
    self->vtable = &CBox_vtable;
    CLEAR_AREA(self, x);
    CLEAR_AREA(self, innerX);
    self->unknown_30 = 0;
    List<CRichTextElement *> *elements = (List<CRichTextElement *> *)_Znwj(sizeof(List<CRichTextElement *>));
    RichTextList_construct(elements, Allocator());
    self->elements = elements;
    self->name = "CBox::noname";
    RichTextList_clear(elements);
    self->unknown_30 = argument;
    self->unknown_08 = 0x80;
    self->unknown_34 = 0;
    self->isActive = false;
}

void CBox_add(CBox *self, CRichTextElement *element)
{
    List<Held<CRichTextElement *> > *elements = (List<Held<CRichTextElement *> > *)self->elements;
    elements->insert(elements->end(), element);
}

typedef ListIterator<CRichTextElement *> ElementPlace;

struct DeleteElement {
    void operator()(CRichTextElement *element) const
    {
        if (element) {
            CRichTextElement_destruct(element);
            _ZdlPv(element);
        }
    }
};

DeleteElement RichTextList_deleteAll(ElementPlace place, ElementPlace end, DeleteElement function);

/* matching device: its call with the two places as addresses, which is how they are passed. As values they get each other's
 * place on the stack. */
#define DELETE_ELEMENTS(first, end) \
    ((void (*)(ElementPlace *, ElementPlace *, s32))RichTextList_deleteAll)(&(first), &(end), 0)

static inline void clearBox(CBox *self)
{
    self->vtable = &CBox_vtable;
    self->isActive = false;
    List<CRichTextElement *> *elements = self->elements;
    if (elements) {
        ListNode<CRichTextElement *> *head = elements->head;
        ElementPlace first((ListNode<CRichTextElement *> *)head->next);
        ElementPlace end(head);
        DELETE_ELEMENTS(first, end);
        RichTextList_destruct(elements);
        _ZdlPv(elements);
    }
}

static inline void clearBoxAtEnd(CBox *const &self) { clearBox(self); }

void CBox_destruct_base(CBox *self)
{
    clearBoxAtEnd(self);
}

void CBox_destruct(CBox *self)
{
    clearBoxAtEnd(self);
}

void CBox_delete(CBox *self)
{
    clearBox(self);
    _ZdlPv(self);
}

static inline CRichTextElement *newElement(s32 type)
{
    CRichTextElement *element = (CRichTextElement *)_Znwj(sizeof(CRichTextElement));
    CRichTextElement_construct(element, type);
    return element;
}

/* Adds a part of a text to the box. */
void CBox_addLetters(CBox *self, const char *letters, u32 length)
{
    CRichTextElement *element = newElement(TEXT_COMMAND_LETTERS);
    CRichTextElement_setLetters(element, letters, length);
    List<CRichTextElement *> *elements = self->elements;
    elements->link(elements->end(), RichTextList_createNode(elements, element));
}

void CBox_activate(CBox *self)
{
    self->isActive = true;
}

void CBox_virtual_00(CBox *)
{
}

void CBox_virtual_04(CBox *)
{
}

/* Does nothing and is not called; probably one of the unwritten functions of the text box. */
void CBox_unusedEmptyFirst()
{
}

/* Does nothing and is not called; probably one of the unwritten functions of the text box. */
void CBox_unusedEmptySecond()
{
}

/* Does nothing and is not called; probably one of the unwritten functions of the text box. */
void CBox_unusedEmptyThird()
{
}

/* Does nothing and is not called; probably one of the unwritten functions of the text box. */
void CBox_unusedEmptyFourth()
{
}

/* Always 0 and not called; probably one of the unwritten functions of the text box. */
s32 CBox_unusedReturnZero()
{
    return 0;
}

/* The common part of the constructors of the windows. */
static inline void constructWinTask(CWinTask *self)
{
    CTask_construct_base(self, SHandle_none());
    *(const void ***)self = CWinTask_vtable;
    string_construct(&self->unknown_14);
}

static inline void constructEmptyWin(CEmptyWin *self)
{
    constructWinTask(self);
    *(const void ***)self = CEmptyWin_vtable;
    makeArea(self);
}

void CEmptyWin_construct_base(CEmptyWin *self)
{
    constructEmptyWin(self);
}

void CEmptyWin_construct(CEmptyWin *self)
{
    constructEmptyWin(self);
}

void CEmptyWin_destruct_base(CEmptyWin *self)
{
    *(const void ***)self = CWinTask_vtable;
    string_destruct(&self->unknown_14);
    destroyBase(self);
}

void CEmptyWin_destruct(CEmptyWin *self)
{
    *(const void ***)self = CWinTask_vtable;
    string_destruct(&self->unknown_14);
    destroyBase(self);
}

void CEmptyWin_delete(CEmptyWin *self)
{
    *(const void ***)self = CWinTask_vtable;
    string_destruct(&self->unknown_14);
    CTask_destruct_base(self);
    _ZdlPv(self);
}

/* Does nothing and is not called; probably one of the unwritten functions of the plain window. */
void CEmptyWin_unusedEmptyAfterDelete()
{
}

/* Does nothing and is not called; probably one of the unwritten functions of the plain window. */
void CEmptyWin_unusedEmptyBeforeZero()
{
}

/* Always 0 and not called; probably one of the unwritten functions of the plain window. */
s32 CEmptyWin_unusedReturnZero()
{
    return 0;
}

/* Gives back three zeros, probably an empty vector as the result of an unwritten function of the plain window; nothing
 * calls it. */
/* An empty vector, probably. */
s32 *CEmptyWin_unusedReturnEmptyVector(s32 *self)
{
    self[0] = 0;
    self[1] = 0;
    self[2] = 0;
    return self;
}

/* Does nothing but make room for one local variable and is not called; probably an unwritten function of the plain
 * window. */
void CEmptyWin_unusedEmptyWithLocal()
{
    /* matching device: something that the function had on the stack. */
    u8 unused[0x10];
}

/* Does nothing and is not called; probably one of the unwritten functions of the plain window. */
void CEmptyWin_unusedEmptyAfterLocal()
{
}

/* Always 0 and not called; probably one of the unwritten functions of the plain window. */
s32 CEmptyWin_unusedReturnZeroFirst()
{
    return 0;
}

/* Always 0 and not called; probably one of the unwritten functions of the plain window. */
s32 CEmptyWin_unusedReturnZeroSecond()
{
    return 0;
}

/* Does nothing and is not called; probably one of the unwritten functions of the plain window. */
void CEmptyWin_unusedEmptyFirst()
{
}

/* Does nothing and is not called; probably one of the unwritten functions of the plain window. */
void CEmptyWin_unusedEmptySecond()
{
}

/* Does nothing and is not called; probably one of the unwritten functions of the plain window. */
void CEmptyWin_unusedEmptyThird()
{
}

/* Does nothing and is not called; probably one of the unwritten functions of the plain window. */
void CEmptyWin_unusedEmptyFourth()
{
}

/* Does nothing and is not called; probably one of the unwritten functions of the plain window. */
void CEmptyWin_unusedEmptyFifth()
{
}

void CEmptyWin_afterUpdate(CEmptyWin *)
{
}

/* Does nothing and is not called; probably one of the unwritten functions of the plain window. */
void CEmptyWin_unusedEmptyBehindAfterUpdate()
{
}

/* Does nothing and is not called; probably one of the unwritten functions of the plain window. */
void CEmptyWin_unusedEmptyBeforeAfterDraw()
{
}

void CEmptyWin_afterDraw(CEmptyWin *)
{
}

/* A window 100 pixels wide and high. It gets its title bar in its first update. */
static inline void constructTitledWin(CTitledWin *self)
{
    CTask_construct_base(self, SHandle_none());
    *(const void ***)self = CWinTask_vtable;
    ++D_00772900.otherUsers;
    Allocator a;
    string_Alloc_hider_construct(&self->unknown_14, D_00772900.letters(), &a);
    allocator_destruct_Char(&a);
    *(const void ***)self = CTitledWin_vtable;
    makeArea(self);
    self->caption = 0;
    self->input = (WindowInput *)_Znwj(1);
}

void CTitledWin_construct_base(CTitledWin *self)
{
    constructTitledWin(self);
}

void CTitledWin_construct(CTitledWin *self)
{
    constructTitledWin(self);
}

static inline void clearTitledWin(CTitledWin *self)
{
    *(const void ***)self = CTitledWin_vtable;
    _ZdlPv(self->input);
    *(const void ***)self = CWinTask_vtable;
    endString(&self->unknown_14);
}

void CTitledWin_destruct_base(CTitledWin *self)
{
    clearTitledWin(self);
    destroyBase(self);
}

void CTitledWin_destruct(CTitledWin *self)
{
    clearTitledWin(self);
    destroyBase(self);
}

void CTitledWin_delete(CTitledWin *self)
{
    clearTitledWin(self);
    CTask_destruct_base(self);
    _ZdlPv(self);
}

static inline void nameTask(CTask *const &task, const char *name) { CTask_setName(task, name); }

void CTitledWin_begin(CTitledWin *self)
{
    CCaptionWin *caption = (CCaptionWin *)_Znwj(sizeof(CCaptionWin));
    constructWinTask(caption);
    *(const void ***)caption = CCaptionWin_vtable;
    makeArea(caption);
    string_construct(&caption->unknown_28);
    self->caption = CTask_AddTask(self, caption);
    nameTask(SHandle_h2p(self->caption), "CCaptionWin");
}

/* Passes the frame on to the input object of the window, which does nothing with it; called once per frame. */
void CTitledWin_updateInput(CTitledWin *self)
{
    WindowInput_update(self->input);
}

static inline void readButtons(WindowInput *const &input) { WindowInput_getButton(input); }

/* Asks which button has been pressed and forgets the answer; probably the unfinished start of the control of windows;
 * nothing calls it. */
/* The handle is only checked. */
void CTitledWin_readButtons(CTitledWin *self, TaskHandle task)
{
    SHandle_trace(task, "");
    WindowInput *input = self->input;
    readButtons(input);
}

/* The title bar lies inside the upper edge: 2 pixels from the border, 18 high. */
void CTitledWin_update(CTitledWin *self)
{
    CCaptionWin_setArea(SHandle_h2p(self->caption), self->area.x + 2, self->area.y + 2, self->area.width - 4, 18);
    CTitledWin_updateInput(self);
}

/* The Japanese version still asks for a grey area that one can look through, but the function that should draw it is empty. */
void CTitledWin_draw(CTitledWin *self)
{
#ifdef VERSION_SCPS_15096
    richText_drawArea(self->area.x, self->area.y, self->area.width, self->area.height,
                     gs_packRgbaq(200, 200, 200, 112, 1.0f), 0);
#endif
}

void CTitledWin_end(CTitledWin *)
{
}

/* The initialiser of the file, as the compiler writes it. */
void tasks_initStatics(s32 begins, s32 priority)
{
    if (((priority ^ 0xFFFF) | (begins ^ 1)) == 0)
        tasks_rootHandle = 0;
}

void tasks_runInitStatics()
{
    tasks_initStatics(1, 0xFFFF);
}

/* The inline functions of the file: first those of the lists of the library, for the three types of values that occur here. */

void TaskList_clear(List<CTask *> *self)
{
    clearList(self);
}

/* std::for_each: deletes the elements from one place up to another one. */
DeleteElement RichTextList_deleteAll(ElementPlace place, ElementPlace end, DeleteElement function)
{
    for (; place != end; ++place)
        function(*place);
    return function;
}

void RichTextList_clear(List<CRichTextElement *> *self)
{
    clearList(self);
}

void CFolderTask_destruct(CFolderTask *self)
{
    *(const void ***)self = CFolderTask_vtable;
    destroyBase(self);
}

void CFolderTask_delete(CFolderTask *self)
{
    *(const void ***)self = CFolderTask_vtable;
    CTask_destruct_base(self);
    _ZdlPv(self);
}

static inline void clearCaptionWin(CCaptionWin *self)
{
    *(const void ***)self = CCaptionWin_vtable;
    Allocator a;
    string_Rep_M_dispose(self->unknown_28.memory(), &a);
    allocator_destruct_Char(&a);
    allocator_destruct_base_Char(&self->unknown_28);
    *(const void ***)self = CWinTask_vtable;
    string_Rep_M_dispose(self->unknown_14.memory(), &a);
    allocator_destruct_Char(&a);
    string_Alloc_hider_destruct(&self->unknown_14);
}

void CCaptionWin_destruct(CCaptionWin *self)
{
    clearCaptionWin(self);
    destroyBase(self);
}

void CCaptionWin_delete(CCaptionWin *self)
{
    clearCaptionWin(self);
    CTask_destruct_base(self);
    _ZdlPv(self);
}

/* The destructor of the console command "task": that of its base class. */
static inline void clearTaskCommand(RemoteCommand *self)
{
    self->vtable = RemoteCommand_vtable;
    string_destruct(&self->unknown_18);
    string_destruct(&self->name);
    _ZNSt6vectorISsSaISsEED1Ev(self->unknown_08);
    endString(&self->unknown_04);
}

static inline void clearTaskCommandAtEnd(RemoteCommand *const &self) { clearTaskCommand(self); }

void TaskCommand_destruct(RemoteCommand *self)
{
    clearTaskCommandAtEnd(self);
}

void TaskCommand_delete(RemoteCommand *self)
{
    clearTaskCommand(self);
    _ZdlPv(self);
}

void CFolderTask_begin(CFolderTask *)
{
}

void CFolderTask_update(CFolderTask *)
{
}

void CFolderTask_draw(CFolderTask *)
{
}

void CFolderTask_end(CFolderTask *)
{
}

void CWinTask_delete(CWinTask *self)
{
    *(const void ***)self = CWinTask_vtable;
    endStringInPlace(&self->unknown_14);
    CTask_destruct_base(self);
    _ZdlPv(self);
}

void CWinTask_destruct(CWinTask *self)
{
    *(const void ***)self = CWinTask_vtable;
    endStringInPlace(&self->unknown_14);
    destroyBase(self);
}

static inline void clearTaskInfo(TaskInfo *self)
{
    if (self->children != 0) {
        TaskHandleList_clear(self->children);
        List<TaskHandle> *children = self->children;
        if (children != 0) {
            TaskHandleList_clear(children);
            TaskHandleList_freeNode(children->head, 1);
            _ZdlPv(children);
        }
    }
    endStringInPlace(&self->subname);
    endStringInPlace(&self->name);
}

static inline void clearTaskInfoAtEnd(TaskInfo *const &self) { clearTaskInfo(self); }

void TaskInfo_destruct(TaskInfo *self)
{
    clearTaskInfoAtEnd(self);
}

/* The console command "task". */
void TaskCommand_run()
{
    listTreeOf(rootTask());
}

void TaskList_construct(List<CTask *> *self, const Allocator &allocator)
{
    self->construct(allocator);
}

void TaskList_destruct(List<CTask *> *self)
{
    TaskList_clear(self);
    free(self->head);
}

void TaskHandleList_freeNode(ListLink *node, s32 count)
{
    if (count != 0)
        free(node);
}

void RichTextList_construct(List<CRichTextElement *> *self, const Allocator &allocator)
{
    self->construct(allocator);
}

void RichTextList_destruct(List<CRichTextElement *> *self)
{
    RichTextList_clear(self);
    free(self->head);
}

ListNode<CRichTextElement *> *RichTextList_createNode(List<CRichTextElement *> *, CRichTextElement *const &value)
{
    ListNode<CRichTextElement *> *node = (ListNode<CRichTextElement *> *)malloc(sizeof(ListNode<CRichTextElement *>));
    if (node == 0)
        node = (ListNode<CRichTextElement *> *)malloc_alloc_oom_malloc(sizeof(ListNode<CRichTextElement *>));
    makeCopy(&node->value, value);
    return node;
}

void TaskHandleList_clear(List<TaskHandle> *self)
{
    ListLink *node = self->head->next;
    while (node != self->head) {
        ListLink *freed = node;
        node = node->next;
        TaskHandleList_freeNode(freed, 1);
    }
    ListLink *head = self->head;
    head->next = head;
    head->previous = head;
}

/* The end of a console command. Other files have the same body with calls in place of what is expanded here. */
static inline void clearRemoteCommand(RemoteCommand *self)
{
    self->vtable = RemoteCommand_vtable;
    endStringInPlace(&self->unknown_18);
    endStringInPlace(&self->name);
    _ZNSt6vectorISsSaISsEED1Ev(self->unknown_08);
    endStringInPlace(&self->unknown_04);
}

static inline void clearRemoteCommandAtEnd(RemoteCommand *const &self) { clearRemoteCommand(self); }

void RemoteCommand_destruct(RemoteCommand *self)
{
    clearRemoteCommandAtEnd(self);
}

void RemoteCommand_delete(RemoteCommand *self)
{
    clearRemoteCommand(self);
    _ZdlPv(self);
}

}
