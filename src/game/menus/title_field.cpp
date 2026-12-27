/*
 * The scene of the title: opens its files, runs the title frame by frame and says which scene comes next. The title itself,
 * with its menu, is in title.cpp. The file begins with the counters of the play time.
 */
#include "game/menus/title.h"
#include "demo_disc.h"

struct Name : simd::Octaword {
    Name() {}
    Name(const simd::Octaword &o) : simd::Octaword(o) {}
    Name(const Name &o) { lo = o.lo; hi = o.hi; }
    Name &operator=(const Name &o) { lo = o.lo; hi = o.hi; return *this; }
};

/* The names of the measurements get this color in the display of the development version. */
enum { MEASURE_COLOR = 0x80000080 };

struct ScreenBuffers {
    u8 pad00[0x28];
    void *drawList;                 /* 0x28: what the drawing functions write their packets to (probably) */
};

extern "C" {
extern f32 game_pictureRate;              /* frames for each second */
extern s32 stageTime_frames;
extern ScreenBuffers *renderContexts;
extern void *D_0064943C;            /* the camera */
extern s8 D_0072C6C8;               /* the next object is made */
extern void *D_0072C6E0;            /* a list of simple shapes, such as lines */
extern const void *TitleField_vtable[], *TitleFrameBegin_vtable[], *TitleFrameScreen_vtable[], *TitleFrameEnd_vtable[];
extern const void *TitleScreen_vtable[];
extern const void *SceneProcess_vtable[];    /* the table of virtual functions of FramePart */
extern const void *Scene_vtable[];    /* the same of a scene */
extern const simd::Octaword NAME_total_play_time, NAME_total_play_time_set;
extern const simd::Octaword NAME_titleField_scene, NAME_titleField_scene_removed;    /* "default" */
extern const simd::Octaword NAME_titleField_scene01, NAME_titleField_scene01_otherwise;
extern const simd::Octaword NAME_titleScreen_game_initialized, NAME_titleScreen_game_savedata;

void _ZdlPv(void *);

/* named values: see parts.h */
void *getGlobalValues();
void *getGameValues();
s32 Variables_getNumber(void *table, const simd::Octaword &name);
void Variables_setNumber(void *table, const simd::Octaword &name, s32 value);
Name Octaword_fromText(const char *text) throw();

/* measurements of the time a part of the frame takes; empty in the finished game */
void profiler_beginSection(const char *name, u32 color);
void profiler_endSection(const char *name);
void profiler_beginDrawing(const char *name, void *drawList, u32 color);

/* the list of the parts of a scene, and its passes */
void ProcessList_construct(void **list);
void ProcessList_destruct(void **list);
void ProcessList_add(void **list, void *part);
void ProcessList_begin(void **list);    /* beginFrame */
void ProcessList_end(void **list);    /* endFrame */
void ProcessList_update(void **list);    /* update */
void ProcessList_draw(void **list);    /* draw */
void ProcessList_interact(void **list);
void ProcessList_step(void **list);    /* step */

/* the scenes with models: all of them, the present one */
void *getSceneManager();
void *SceneManager_getFirst(void *scenes);
void SceneManager_create(void *scenes, const simd::Octaword &name);   /* makes a scene */
void SceneManager_remove(void *scenes, const simd::Octaword &name);   /* removes it */
void Scene_preDraw(void *scene);
void Scene_update(void *scene);
void SceneManager_draw(void *scenes);

void SceneCamera_setAngle(void *camera, f32 degrees);  /* the angle of view */
void MemoryManager_pushGroup(const char *name);   /* memory for the scene, and its end */
void MemoryManager_popGroup();
void stageFiles_loadDirectory(const char *path);   /* opens the archive of the scene; closes it */
void stageFiles_free();
char *stageFiles_getDirectory();                  /* its path */
void PackDirectory_construct(char *archive, const char *path);    /* opens and closes any other archive */
void PackDirectory_destruct(char *archive);
void scene_loadFiles(void *archive);      /* reads the properties of the models */
void sceneCollision_deleteAll();
void collisionWorld_create(u8 isLarge);         /* the collision; its end */
void collisionWorld_delete();
void collisionWorld_clear();
void stageWalls_build();
void shadow_start(s32);                /* the shadows */
void shadow_stop();
void shadow_draw(void *drawList);
void effects_removeAllAndScreen();                   /* removes all effects */
void effects_removeAll();
void effects_setPaused(s32);
void *collisionStep_get();                  /* a FramePart for the models */
void *effectStep_get();                  /* a FramePart for the effects */
void stickInputs_initialize();                   /* game/stick_input */
void stickInputs_finish();
void stickInputs_update();
void spriteLayers_draw();                   /* draws all layers of sprites */
void DbgDraw_construct(void **shapes);
void DbgDraw_drawAll(void **shapes, void *drawList);
void MonkeyPacks_construct(void *self);
void MonkeyPacks_destruct(void *self);

/* tasks and grids: see parts.h */
s32 Task_getStep(MenuTask *task);
void Task_setStep(MenuTask *task, s32 step);
void Task_nextStep(MenuTask *task);
void TaskList_construct_base(MenuTaskList *list);
void TaskList_destruct_base(MenuTaskList *list);
void TaskList_deleteAll(MenuTaskList *list);
s32 TaskList_update(void *list);
GridCell *CursorGrid_getPlace(MenuGrid *grid);
void TextMenu_setPlaceTo(MenuGrid *grid, const GridCell *cell);
void screenFade_toBlack(f32 seconds);

/* the scenes that follow */
void *MpegDemoScene_create(const simd::Octaword &stage, s32, s32);     /* a stage or a demo by its name */
void *savedGame_continue();              /* the travel station, or the present stage of a survival game */
void *CharacterSelectScene_create();              /* the choice between the boy and the girl */
void gameProgress_beginSurvival();               /* the state of the player for a new game */
void demo_quit();               /* back to the program that started the demo disc */


void stageTime_reset()
{
    stageTime_frames = 0;
}

static inline s32 getValue(void *table, const Name &name)
{
    Name key = name;
    return Variables_getNumber(table, key);
}

static inline void setValue(void *table, const Name &name, s32 value)
{
    Name key = name;
    Variables_setNumber(table, key, value);
}

/* matching device: the smaller of two words as one instruction for packed words. */
static inline s32 packedMin(s32 a, s32 b)
{
    s32 result;
    asm("pminw %0,%1,%2" : "=r"(result) : "r"(a), "r"(b));
    return result;
}

/* matching device: writes the low word straight back to the counter, so that it keeps its register. */
#define CLAMP_MAX(value, limit) asm("sll %0,%1,0" : "=r"(value) : "r"(packedMin(value, limit)))

/* The time of the whole game ends at 400 hours, the time in the stage at one hour. */
void playTime_countFrame()
{
    s32 total = getValue(getGameValues(), (const Name &)NAME_total_play_time) + 1;
    CLAMP_MAX(total, (s32)(game_pictureRate * 1440000.0f));
    setValue(getGameValues(), (const Name &)NAME_total_play_time_set, total);

    s32 frames = stageTime_frames + 1;
    CLAMP_MAX(frames, (s32)(game_pictureRate * 3600.0f));
    stageTime_frames = frames;
}

s32 stageTime_getHundredths()
{
    s32 time;
    asm("sll %0,%1,0" : "=r"(time) : "r"(packedMin((s32)((f32)(stageTime_frames * 100) / game_pictureRate), 359999)));
    return time;
}

TitleField *titleField_create()
{
    TitleField *field = (TitleField *)_Znwj(sizeof(TitleField));
    TitleField_construct(field);
    return field;
}

void TitleField_construct(TitleField *self)
{
    self->isEntered = false;
    self->vtable = TitleField_vtable;
    ProcessList_construct(&self->parts);
    self->begin.vtable = TitleFrameBegin_vtable;
    self->screen.vtable = TitleFrameScreen_vtable;
    self->end.vtable = TitleFrameEnd_vtable;
}

/* ---- The first part of the scene: it opens the measurement of each pass and moves and draws the models ----------------- */

void TitleFrameBegin_delete(FramePart *self)
{
    self->vtable = SceneProcess_vtable;
    _ZdlPv(self);
}

void TitleFrameBegin_destruct(FramePart *self)
{
    self->vtable = SceneProcess_vtable;
}

void TitleFrameBegin_begin(FramePart *)
{
    profiler_beginSection("fieldProc", MEASURE_COLOR);
    profiler_beginDrawing("fieldProc", renderContexts->drawList, MEASURE_COLOR);
}

void TitleFrameBegin_update(FramePart *)
{
    profiler_beginSection("update", MEASURE_COLOR);
    collisionWorld_clear();
    Scene_preDraw(SceneManager_getFirst(getSceneManager()));
}

void TitleFrameBegin_draw(FramePart *)
{
    profiler_beginSection("draw", MEASURE_COLOR);
    SceneManager_draw(getSceneManager());
}

void TitleFrameBegin_step(FramePart *)
{
    profiler_beginSection("step", MEASURE_COLOR);
    Scene_update(SceneManager_getFirst(getSceneManager()));
}

void TitleFrameBegin_end(FramePart *)
{
    profiler_endSection("fieldProc");
}

/* ---- The part for flat pictures ---------------------------------------------------------------------------------------- */

void TitleFrameScreen_delete(FramePart *self)
{
    self->vtable = SceneProcess_vtable;
    _ZdlPv(self);
}

void TitleFrameScreen_destruct(FramePart *self)
{
    self->vtable = SceneProcess_vtable;
}

void TitleFrameScreen_update(FramePart *)
{
}

void TitleFrameScreen_draw(FramePart *)
{
    spriteLayers_draw();
    void *drawList = renderContexts->drawList;
    if (!D_0072C6C8) {
        DbgDraw_construct(&D_0072C6E0);
        D_0072C6C8 = true;
    }
    DbgDraw_drawAll(&D_0072C6E0, drawList);
}

void TitleFrameScreen_step(FramePart *)
{
    stickInputs_update();
}

/* ---- The last part of the scene: collision and shadows; it closes the measurement of each pass ------------------------- */

void TitleFrameEnd_delete(FramePart *self)
{
    self->vtable = SceneProcess_vtable;
    _ZdlPv(self);
}

void TitleFrameEnd_destruct(FramePart *self)
{
    self->vtable = SceneProcess_vtable;
}

void TitleFrameEnd_update(FramePart *)
{
    stageWalls_build();
    profiler_endSection("update");
}

void TitleFrameEnd_draw(FramePart *)
{
    shadow_draw(renderContexts->drawList);
    profiler_endSection("draw");
}

void TitleFrameEnd_step(FramePart *)
{
    profiler_endSection("step");
}

/* ---- The scene --------------------------------------------------------------------------------------------------------- */

typedef void (TitleScreen::*TitleScreenMethod)(MenuTask *);
MenuTask *TitleScreen_addTask(TitleScreen *self, const char *name, TitleScreenMethod method, s32 priority);

/* Opens "/etc/title", makes an empty scene for the models, puts the parts of the frame into their order and starts the
 * task "TitleScreen". */
void TitleField_begin(TitleField *self)
{
    /* matching device: read the camera before the address of the list is formed. */
    void *camera = *(void *volatile *)&D_0064943C;
    void **parts = &self->parts;
    SceneCamera_setAngle(camera, 60.0f);
    MemoryManager_pushGroup("Title");
    stageFiles_loadDirectory("/etc/title");
    collisionWorld_create(false);
    Name scene = NAME_titleField_scene;
    SceneManager_create(getSceneManager(), scene);
    scene_loadFiles(stageFiles_getDirectory());
    shadow_start(0);
    ProcessList_add(parts, &self->begin);
    ProcessList_add(parts, collisionStep_get());
    ProcessList_add(parts, &self->screen);
    ProcessList_add(parts, effectStep_get());
    ProcessList_add(parts, &self->end);
    effects_removeAllAndScreen();
    effects_setPaused(0);
    stickInputs_initialize();

    TitleScreen *screen = (TitleScreen *)_Znwj(sizeof(TitleScreen));
    TaskList_construct_base(screen);
    *(const void ***)screen = TitleScreen_vtable;
    void *files = _Znwj(0xC8);
    MonkeyPacks_construct(files);
    screen->openFiles = files;
    char *archive = (char *)_Znwj(0x40);
    PackDirectory_construct(archive, "/etc/ime");
    screen->inputArchive = archive;
    screen->title = 0;
    TitleScreen_addTask(screen, "TitleScreen", &TitleScreen::run, 16);
    self->titleScreen = screen;
}

s32 TitleField_end(TitleField *self)
{
    if (self->titleScreen)
        delete self->titleScreen;
    stickInputs_finish();
    shadow_stop();
    effects_removeAll();
    sceneCollision_deleteAll();
    Name scene(NAME_titleField_scene_removed);
    SceneManager_remove(getSceneManager(), scene);
    collisionWorld_delete();
    return 1;
}

/*
 * One frame. While the title runs, all passes of the frame. When it has ended, the scene that follows its result.
 *
 * Without input the demos take turns: play01 to play06 (probably recorded play) with "advertise" after each of them but the
 * last. A demo disc shows only play05, play04, demo_scene01 and "advertise".
 */
void *TitleField_update(TitleField *self)
{
    if (!TaskList_update(self->titleScreen)) {
        switch (self->titleScreen->result) {
        case TITLE_NEW_GAME:
            return MpegDemoScene_create(Name(NAME_titleField_scene01), 0, 0);
        case TITLE_CONTINUE:
            return savedGame_continue();
        case TITLE_SURVIVAL:
#ifndef VERSION_SCPS_15096
            if (isDemo()) {
                demo_quit();
                goto demo;
            }
#endif
            gameProgress_beginSurvival();
            return CharacterSelectScene_create();
        case TITLE_DEMO:
#ifndef VERSION_SCPS_15096
    demo:
            if (isDemo()) {
                Name names[] = {
                    Octaword_fromText("play05"), Octaword_fromText("play04"),
                    Octaword_fromText("demo_scene01"), Octaword_fromText("advertise")
                };
                s32 i = title_demoNumber++;
                if (title_demoNumber >= 4)
                    title_demoNumber = 0;
                return MpegDemoScene_create(names[i], 0, 0);
            } else
#endif
            {
                Name names[] = {
                    Octaword_fromText("play01"), Octaword_fromText("advertise"),
                    Octaword_fromText("play02"), Octaword_fromText("advertise"),
                    Octaword_fromText("play03"), Octaword_fromText("advertise"),
                    Octaword_fromText("play04"), Octaword_fromText("advertise"),
                    Octaword_fromText("play05"), Octaword_fromText("advertise"),
                    Octaword_fromText("play06")
                };
                s32 i = title_demoNumber++;
                if (title_demoNumber >= 11)
                    title_demoNumber = 0;
                return MpegDemoScene_create(names[i], 0, 0);
            }
        default:
            return MpegDemoScene_create(Name(NAME_titleField_scene01_otherwise), 0, 0);
        }
    } else {
        void **parts = &self->parts;
        ProcessList_begin(parts);
        ProcessList_update(parts);
        ProcessList_draw(parts);
        ProcessList_interact(parts);
        ProcessList_step(parts);
        ProcessList_end(parts);
        return 0;
    }
}

static inline void destroy(TitleField *self)
{
    self->vtable = TitleField_vtable;
    stageFiles_free();
    MemoryManager_popGroup();
    TitleFrameEnd_destruct(&self->end);
    TitleFrameScreen_destruct(&self->screen);
    TitleFrameBegin_destruct(&self->begin);
    ProcessList_destruct(&self->parts);
    self->vtable = Scene_vtable;
}

void TitleField_destruct(TitleField *self)
{
    destroy(self);
}

void TitleField_delete(TitleField *self)
{
    destroy(self);
    _ZdlPv(self);
}

/* ---- The task that runs the title -------------------------------------------------------------------------------------- */

/* Makes a task that calls a method of this object in every frame. */
MenuTask *TitleScreen_addTask(TitleScreen *self, const char *name, TitleScreenMethod method, s32 priority)
{
    ADD_TASK_BODY(self, name, method, priority);
}

static inline __attribute__((always_inline)) void destroyScreen(TitleScreen *self, bool frees)
{
    *(const void ***)self = TitleScreen_vtable;
    if (self->title)
        delete self->title;
    char *archive = self->inputArchive;
    if (archive) {
        PackDirectory_destruct(archive);
        _ZdlPv(archive);
    }
    void *files = self->openFiles;
    if (files) {
        MonkeyPacks_destruct(files);
        _ZdlPv(files);
    }
    TaskList_destruct_base(self);
    if (frees)
        _ZdlPv(self);
}

void TitleScreen_destruct(TitleScreen *self)
{
    destroyScreen(self, false);
}

void TitleScreen_delete(TitleScreen *self)
{
    destroyScreen(self, true);
}

static inline bool hasFlag(const Name &name, Name &copy)
{
    void *table = getGlobalValues();
    copy = name;
    return (u8)Variables_getNumber(table, copy);
}

#ifdef VERSION_SCPS_15096
/* matching device: with an enum type the test of the number stays behind the store of an int. For this reason this function
   does not use isDemo() of demo_disc.h, which reads the number as an int. */
enum DiscKind { DISC_FULL, DISC_DEMO };
#define IS_DEMO() ((DiscKind &)language_current == DISC_DEMO)
#else
#define IS_DEMO() D_00647930
#endif

enum TitleScreenStep {
    SCREEN_BEGIN,
    SCREEN_CREATE,
    SCREEN_RUN,
    SCREEN_END
};

/* The method of the task "TitleScreen". The menu begins with its second entry, "continue", if one of the values
 * "game_initialized" (a game was begun or loaded) and "game_savedata" (the memory card has one, by its name) is set, otherwise with
 * the first one, "new game". A demo disc always begins with the first one. */
void TitleScreen_run(TitleScreen *self, MenuTask *task)
{
    switch (Task_getStep(task)) {
    case SCREEN_BEGIN: {
        s32 row = 0;
        Name initialized, saved;
        if (hasFlag((const Name &)NAME_titleScreen_game_initialized, initialized)
            || hasFlag((const Name &)NAME_titleScreen_game_savedata, saved))
            row = 1;
        self->chosen.column = 0;
        if (IS_DEMO())
            row = 0;
        self->chosen.row = row;
        screenFade_toBlack(0.0f);
        Task_nextStep(task);
        break;
    }
    case SCREEN_CREATE: {
        Title *title = (Title *)operator new(0xB50);
        Title_construct(title);
        self->title = title;
        TextMenu_setPlaceTo(&title->mainMenu, &self->chosen);
        Task_nextStep(task);
        break;
    }
    case SCREEN_RUN:
        if (TaskList_update(self->title) == 0) {
            Title *title = self->title;
            GridCell *cell = CursorGrid_getPlace(&title->mainMenu);
            self->chosen = *cell;
            s32 result = title->result;
            self->result = result;
            if (result) {
                if (self->title)
                    delete self->title;
                self->title = 0;
                Task_setStep(task, SCREEN_END);
            }
        }
        break;
    case SCREEN_END:
        TaskList_deleteAll(self);
        break;
    }
}

}
