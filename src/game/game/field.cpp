/*
 * The scene of an area of a stage, and the scene "game over". include/game/game/field.h explains both. The screen of the second
 * one (GameOverMenu) is in src/game/game/field/game_over_menu.cpp.
 */
#include "game/game/field.h"
#include "game/game/game_over_menu.h"
#include "game/game/line_hit.h"
#include "game/game/play_status.h"
#include "game/game/stick_input.h"

typedef simd::Octaword Name;

inline void *operator new(u32, void *place) { return place; }

/* A name that the program holds ready with all its 32 letters. */
union NameConstant {
    char text[32];
    Name name;
};

struct DebugDraw;
struct ViewData;
struct SceneGraph;

/* What the drawing works on in this frame. */
struct DrawState {
    u8 unknown_00[0x28];
    s32 packet;                     /* 0x28: given to everything that draws */
};

/* What draws marks and texts for testing. There is one, made when it is needed. */
extern "C" void DbgDraw_construct(DebugDraw *self) throw();     /* constructor */

struct DebugDraw {
    u8 unknown_00[0x10];

    DebugDraw() { DbgDraw_construct(this); }
};

inline DebugDraw &debugDraw()
{
    static DebugDraw draw;
    return draw;
}

/* matching device: the key is copied for the call. */
static inline s32 getNumber(ValueTable *values, Name key) { return values->getNumber(key); }

extern "C" {
void *_Znwj(u32);

extern DrawState *renderContexts;
extern void *playerDataBuffer, *costumeDataBuffer, *rcCarDataBuffer;  /* files that stay loaded: of the stage, of a demonstration, of the player */
extern void *D_006981D0, *D_006981D8;               /* the two readers of the sounds */
extern u8 D_00647930;                               /* not 0: the demonstration version runs */

/* pads */
void *debugConsoles_get();
void *DebugConsoles_getConsole(void *, s32);
void Console_clearMessages(void *);

/* Mesal Gear Solid */
u8 stage_isSnakeGame();                                 /* the area belongs to it */
s32 SoundStream_countHandles();
void mgsStage_stopMusic();
void mgsStage_end();
void mgsStage_begin();

/* sounds, texts, tables, files and memory of an area */
void demo_fillAmmo();
void music_enterArea(const Name *area);
void music_prepare(const Name *area, bool isFirst);
void area_setUp();
void area_clearEntities();
void stage_begin(FieldHandle *handle, const Name *area, s32 entry);   /* the script of the area begins */
void stage_end();
void field_emptyStepAfterFiles(FieldHandle *handle);
void field_emptyStepAtEnd();
void field_emptyStepWithProcesses(ProcessList *processes);
void fontColors_load();
void stageText_load(const Name *area);
void stageText_remove(const Name *area);
void IdleTimer_construct(FieldTimer *self);               /* constructor */
void IdleTimer_update(FieldTimer *self);
void area_load();
void area_addProcesses(ProcessList *processes);
void area_unload();
void stageTime_reset();
void player_giveAllGear();
void configPool_loadGameTables();
void configPool_loadStageTables(const Name *area);
void configPool_unloadStageTables();
void *fileReader();
s32 FileReader_isIdle(void *files);                     /* all files are read */
void StaticDataBuffer_load(void *file, const Name *name, s32);
void StaticDataBuffer_removeArchives(void *file);
void stageFiles_loadDirectory(const char *folder);
void stageFiles_load(const Name *area);
void stageFiles_free();
void stageFiles_freeSetupFiles();
void stageFiles_reload();
void collision_clear();
void *statusValues_get();
void StatusValues_readPlayer(void *display);
const Name *playerModel_getShortName();
const Name *playerCar_getModelName();
void sound_stopAllVoices();
void stageSounds_loadForArea(const Name *music);
s32 SpuCache_isIdle(void *);
s32 SoundBdLoader_isIdle(void *);
f32 fastAtan(f32 tangent);                     /* arc tangent */
void MemoryManager_pushGroup(const char *name);               /* begins a part of the memory */
void MemoryManager_popGroup();                               /* ends it */

/* for "game over" */
void DbgDraw_drawAll(DebugDraw *self, s32 packet);
void profiler_beginSection(const char *section, u32 color); /* opens a section of the time measurement */
void profiler_endSection(const char *section);
void profiler_beginDrawing(const char *section, s32 packet, u32 color);
void effects_removeAll();
void effects_setPaused(s32);
void effects_removeAllAndScreen();
SceneProcess *effectStep_get();
void *stageFiles_getDirectory();
void scene_loadFiles(void *);
SceneProcess *collisionStep_get();
void sceneCollision_deleteAll();
SceneGraph *getSceneManager();
void SceneManager_create(SceneGraph *, const Name *);
void SceneManager_remove(SceneGraph *, const Name *);
void SceneManager_draw(SceneGraph *);
void screen_setShare(s32);
void shadow_start(s32);
void shadow_draw(s32 packet);
void shadow_stop();
void spriteLayers_draw();
void stageWalls_build();
s32 gameProgress_isSurvival();                                /* the survival game */
void demo_resetSettings();
Scene *titleField_create();                             /* the scene of the title */

void FieldScene_restart(FieldScene *self);

void FieldHandle_construct_base(FieldHandle *self, FieldScene *scene)
{
    self->scene = scene;
}

void FieldHandle_construct(FieldHandle *self, FieldScene *scene)
{
    self->scene = scene;
}

void FieldHandle_setNextScene(FieldHandle *self, Scene *scene)
{
    self->scene->nextScene = scene;
}

void FieldHandle_restart(FieldHandle *self)
{
    self->scene->restarts = true;
}

Scene *createStageScene(const Name *area, s32 mode)
{
    void *memory = _Znwj(sizeof(FieldScene));
    struct {
        FieldStart start;
        Name empty;                 /* matching device: a second empty name, which nobody reads */
    } made;
    made.start.area = *area;
    s32 yes = 1;
    made.start.newStage = yes;
    made.start.entry = yes;
    made.start.spawnTag.hi = made.start.spawnTag.lo = made.empty.hi = made.empty.lo = 0;
    made.start.mode = mode;
    return new (memory) FieldScene(made.start);
}

Scene *createStageSceneAt(const Name *area, const Name *spawnTag)
{
    void *memory = _Znwj(sizeof(FieldScene));
    FieldStart start;
    start.area = *area;
    start.spawnTag = *spawnTag;
    start.newStage = true;
    start.entry = ENTRY_AT_TAG;
    start.mode = GAME_MODE_NORMAL;
    return new (memory) FieldScene(start);
}

Scene *createAreaScene(const Name *area, const Name *spawnTag)
{
    void *memory = _Znwj(sizeof(FieldScene));
    FieldStart start;
    start.area = *area;
    start.spawnTag = *spawnTag;
    start.newStage = false;
    start.entry = ENTRY_AT_TAG;
    start.mode = GAME_MODE_NORMAL;
    return new (memory) FieldScene(start);
}

Scene *createAreaSceneAgain(const Name *area)
{
    void *memory = _Znwj(sizeof(FieldScene));
    struct {
        FieldStart start;
        Name empty;
    } made;
    made.start.area = *area;
    made.empty.lo = 0;
    made.empty.hi = 0;
    made.start.spawnTag.lo = 0;
    made.start.spawnTag.hi = 0;
    made.start.newStage = false;
    made.start.entry = ENTRY_SAME_TAG;
    made.start.mode = GAME_MODE_NORMAL;
    return new (memory) FieldScene(made.start);
}

Scene *createGameOverScene()
{
    return new GameOverScene;
}

f32 arcTangent(f32 x, f32 y)
{
    f32 angle;
    if (x == 0.0f) {
        angle = -1.57079632679f;
        if (!(y < 0.0f))
            angle = 1.57079632679f;
    } else {
        angle = fastAtan(y / x);
        if (x < 0.0f)
            angle += (y < 0.0f) ? -3.14159265359f : 3.14159265359f;
    }
    return angle;
}

}

/* What the original had inside the classes. */

FieldScene::FieldScene(const FieldStart &from) : start(from), handle(this)
{
    nextScene = 0;
    framesToEnd = 1;
    restarts = false;
    IdleTimer_construct(&timer);
}

/* Loads everything that the area needs, in this order: the script of the area, music, values, files of the player, tables, objects.
 * For a new stage the backups of the player's state are made as well. */
void FieldScene::begin()
{
    Name name;
    Console_clearMessages(DebugConsoles_getConsole(debugConsoles_get(), 1));
    if (start.newStage)
        music_prepare(&start.area, start.entry != ENTRY_NEW_STAGE);
    else
        music_enterArea(&start.area);
    const Name *area = &start.area;
    name = start.area;
    stageSounds_loadForArea(&name);
    MemoryManager_pushGroup("FieldProc");
    if (start.newStage) {
        playStatus_beginStage(area, start.mode);
        stageTime_reset();
        if (D_00647930)
            demo_fillAmmo();
    } else {
        playStatus_enterArea(area);
    }
    if (start.entry != ENTRY_SAME_TAG) {
        ValueTable *values = getAreaValues();
        static const NameConstant spawnTagKey = {"player_spawn_tag"};
        name = spawnTagKey.name;
        values->setName(name, start.spawnTag);
    }
    FieldHandle *scripts = &handle;
    stage_begin(scripts, area, start.entry);
    if (stage_isSnakeGame()) {
        static const NameConstant snake = {"ape_mgs"};
        void *file = playerDataBuffer;
        name = snake.name;
        StaticDataBuffer_load(file, &name, 0);
    } else {
        void *stageFile = playerDataBuffer;
        StaticDataBuffer_load(stageFile, playerModel_getShortName(), 0);
        void *playerFile = rcCarDataBuffer;
        StaticDataBuffer_load(playerFile, playerCar_getModelName(), 0);
    }
    ProcessList *list = &processes;
    stageFiles_load(area);
    field_emptyStepAfterFiles(scripts);
    field_emptyStepWithProcesses(list);
    configPool_loadStageTables(area);
    area_load();
    area_addProcesses(list);
    area_setUp();
    stageFiles_freeSetupFiles();
    stageText_load(area);
}

/* The six passes of all processes. When the scripts have named the next scene, nothing works any more; the scene waits until
 * all files and sounds are read, and one frame longer. In Mesal Gear Solid it waits for something else first. */
Scene *FieldScene::update()
{
    Scene *next;
    IdleTimer_update(&timer);
    if (nextScene) {
        s32 done;
        if (stage_isSnakeGame() && SoundStream_countHandles() > 0) {
            done = 0;
            mgsStage_stopMusic();
        } else {
            done = 0;
            if (FileReader_isIdle(fileReader()) && SoundBdLoader_isIdle(D_006981D8) && SpuCache_isIdle(D_006981D0) && --framesToEnd < 0)
                done = 1;
        }
        next = 0;
        if ((u8)done)
            next = nextScene;
    } else {
        if (restarts) {
            FieldScene_restart(this);
            restarts = false;
        }
        ProcessList *list = &processes;
        ProcessList_begin(list);
        ProcessList_update(list);
        ProcessList_draw(list);
        ProcessList_interact(list);
        ProcessList_step(list);
        ProcessList_end(list);
        next = 0;
    }
    return next;
}

extern "C" {

/* A new game in the same area, as if the player had just come in. It reads the tables of the whole game again: probably a help
 * for the makers of the game. */
void FieldScene_restart(FieldScene *self)
{
    sound_stopAllVoices();
    const Name *area = &self->start.area;
    stageText_remove(area);
    stageText_load(area);
    area_clearEntities();
    if (stage_isSnakeGame())
        mgsStage_end();
    playStatus_resetGame();
    static const NameConstant modeKey = {"game_mode"};
    playStatus_beginStage(area, getNumber(getStageValues(), modeKey.name));
    if (!stage_isSnakeGame()) {
        player_giveAllGear();
        StatusValues_readPlayer(statusValues_get());
    }
    stageFiles_reload();
    configPool_loadGameTables();
    configPool_loadStageTables(area);
    fontColors_load();
    if (stage_isSnakeGame())
        mgsStage_begin();
    area_setUp();
    stageFiles_freeSetupFiles();
}

}

s32 FieldScene::end()
{
    stageText_remove(&start.area);
    area_clearEntities();
    configPool_unloadStageTables();
    collisionWorld_clear();
    collision_clear();
    ProcessList_clear(&processes);
    area_unload();
    field_emptyStepAtEnd();
    stage_end();
    return SCENE_END_AFTER_DRAWING;
}

FieldScene::~FieldScene()
{
    stageFiles_free();
    StaticDataBuffer_removeArchives(playerDataBuffer);
    StaticDataBuffer_removeArchives(rcCarDataBuffer);
    StaticDataBuffer_removeArchives(costumeDataBuffer);
    MemoryManager_popGroup();
}

GameOverScene::GameOverScene()
{
}

/* The processes of "game over" measure how long the frame takes, as those of the field do. */
void GameOverBegin::begin()
{
    profiler_beginSection("fieldProc", 0x80000080);
    profiler_beginDrawing("fieldProc", renderContexts->packet, 0x80000080);
}

void GameOverBegin::update()
{
    profiler_beginSection("update", 0x80000080);
    collisionWorld_clear();
}

void GameOverBegin::draw()
{
    profiler_beginSection("draw", 0x80000080);
    SceneManager_draw(getSceneManager());
}

void GameOverBegin::step()
{
    profiler_beginSection("step", 0x80000080);
}

void GameOverBegin::end()
{
    profiler_endSection("fieldProc");
}

void GameOverMiddle::update()
{
}

/* The sprites, and the marks for testing. */
void GameOverMiddle::draw()
{
    spriteLayers_draw();
    s32 packet = renderContexts->packet;
    DbgDraw_drawAll(&debugDraw(), packet);
}

void GameOverMiddle::step()
{
    stickInputs_update();
}

void GameOverEnd::update()
{
    stageWalls_build();
    profiler_endSection("update");
}

void GameOverEnd::draw()
{
    shadow_draw(renderContexts->packet);
    profiler_endSection("draw");
}

void GameOverEnd::step()
{
    profiler_endSection("step");
}

/* The player is back at the beginning of the stage, with three lives (not in the survival game), whatever the menu brings. */
void GameOverScene::begin()
{
    ProcessList *list = &processes;
    MemoryManager_pushGroup("gameover");
    playStatus_restoreStageStart();
    if (gameProgress_isSurvival() == 0) {
        playerStatus.energy = 100.0f;
        playerStatus.lives = 3;
    }
    stageFiles_loadDirectory("/etc/gameover");
    collisionWorld_create(false);
    static const NameConstant graphName = {"default"};
    Name name = graphName.name;
    SceneManager_create(getSceneManager(), &name);
    scene_loadFiles(stageFiles_getDirectory());
    shadow_start(0);
    ProcessList_add(list, &beginProcess);
    ProcessList_add(list, collisionStep_get());
    ProcessList_add(list, &middleProcess);
    ProcessList_add(list, effectStep_get());
    ProcessList_add(list, &endProcess);
    effects_removeAllAndScreen();
    effects_setPaused(0);
    screen_setShare(0x80);
    stickInputs_initialize();
    menu = new GameOverMenu;
}

s32 GameOverScene::end()
{
    delete menu;
    stickInputs_finish();
    shadow_stop();
    effects_removeAll();
    sceneCollision_deleteAll();
    static const NameConstant graphName = {"default"};
    Name name = graphName.name;
    SceneManager_remove(getSceneManager(), &name);
    collisionWorld_delete();
    return SCENE_END_AFTER_DRAWING;
}

/* When the menu has ended, the title follows. */
Scene *GameOverScene::update()
{
    stickInputs_update();
    if (TaskList_update(menu) == 0) {
        demo_resetSettings();
        return titleField_create();
    }
    ProcessList_begin(&processes);
    ProcessList_update(&processes);
    ProcessList_draw(&processes);
    ProcessList_interact(&processes);
    ProcessList_step(&processes);
    ProcessList_end(&processes);
    return 0;
}

GameOverScene::~GameOverScene()
{
    stageFiles_free();
    MemoryManager_popGroup();
}

/* matching device: they stand behind the destructor of the scene, which therefore calls them as functions. */
inline GameOverBegin::~GameOverBegin() {}
inline GameOverMiddle::~GameOverMiddle() {}
inline GameOverEnd::~GameOverEnd() {}
