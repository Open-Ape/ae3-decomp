/*
 * What the field needs before the objects of an area are made, what of it runs in every frame, and how it is taken away again.
 * include/game/game/stage_load.h and docs/game/game/stage_load.md explain the parts.
 */
#include "game/game/stage_load.h"
#include "game/collision/volume_source.h"
#include "game/game/line_hit.h"
#include "game/game/stick_input.h"
#include "game/game/transmitters.h"
#include "game/game/world_info.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef simd::Octaword Name;

struct DrawLayer;
struct FileChunks;
struct SceneGroup;
struct SceneGroups;

/* The graph of the ways for one kind of walkers. The names of the class and of its methods are from the game. */
struct NavGraph {
    void load(const void *data);
    void dispErrNavigation(simd::Vector offset, simd::Vector color);
};

/* An archive in memory: sections, each with a list of entries. */
struct ArchiveReader;
struct ArchiveEntries;

struct ArchiveEntry {
    const char *name;
    s32 unknown_04;
    const void *data;
};

/* How the pictures come to the screen. */
struct ScreenOptions {
    u8 unknown_00;
    s32 framesPerPicture;           /* 0x04: 1: a new picture as often as the game can */
    bool mayDropPictures;           /* 0x08: when the calculation is too slow, only every second picture is drawn for a while */
    bool blends;                    /* 0x09: another mixture (ALPHA register) when the finished picture is copied to the screen */
    s32 unknown_0C;
};

/* Everything is drawn into layers, which are sent one after the other. */
enum DrawLayerNumber {
    LAYER_SHADOWS = 10
};

struct DrawLayers {
    DrawLayer *layers[18];
};

extern "C" {
const char *stageFiles_getDirectory();                            /* the folder of the area */
bool stage_isSnakeGame();                                   /* 1: this is an area of "Mesal Gear Solid" */
const Name *stage_getAreaName();                            /* the name of the current area */
const char *language_getCode();                            /* the language, as a part of the names of files */

/* files that were loaded in one piece */
void *fileReader();                                  /* the owner of the files */
s32 FileReader_listDirectory(void *files, FileChunks *result, const char *folder, const char *kind);   /* the files of a folder */
void FileList_construct(FileChunks *self);                   /* constructor */
void FileList_destruct(FileChunks *self);                   /* destructor */
const void *FileList_findData(FileChunks *self, const char *name);      /* contents of a file */
s32 FileList_findSize(FileChunks *self, const char *name);  /* its size */

void PackageReader_construct(ArchiveReader *self, const void *file);          /* constructor */
void PackageReader_destruct(ArchiveReader *self);                            /* destructor */
void PackageReader_getSection(ArchiveReader *self, const char *section, ArchiveEntries *result);
void PackageSection_construct(ArchiveEntries *self);                           /* constructor */
void PackageSection_destruct(ArchiveEntries *self);                           /* destructor */
s32 PackageSection_getCount(ArchiveEntries *self);                            /* number of entries */
ArchiveEntry *PackageSection_getEntry(ArchiveEntries *self, s32 index);

/* the collision world of line_hit.h: builds its tree, draws its walls (my:show_wall) */
void stageWalls_build();
void stageWalls_draw();

/* the world of the sensors, in which the objects are found that are near a point (FoundObjects_constructInSphere) */
void collision_create();
void collision_destroy();
void collision_clear();                                   /* empties it */
void collision_buildTree();                                   /* builds its tree */
void collision_draw(s32 detailed);                       /* draws it */

/* the world of the volumes: water, lava, places to fall down */
void attrVolumes_create();
void attrVolumes_destroy();
void attrVolumes_addSource(VolumeSource *source);
void attrVolumes_update();                                   /* enters all volumes again if there are new ones */
void attrVolumes_draw();                                   /* draws them */

/* placeholders: places of the area with a name */
void PlaceholderTable_construct(PlaceholderList *self, const void *file);        /* constructor */
void PlaceholderTable_destruct(PlaceholderList *self);                          /* destructor */

/* what is drawn, in groups with lights of their own */
SceneGroups *getSceneManager();
SceneGroup *SceneManager_create(SceneGroups *self, const Name *name);     /* makes a group */
void SceneManager_remove(SceneGroups *self, const Name *name);            /* deletes it */
void SceneManager_draw(SceneGroups *self);                              /* draws all */
void scene_loadFiles(const char *folder);                             /* loads the models of the area */
void sceneCollision_deleteAll();

/* the graphs of the ways */
void navGraphs_create();                                               /* makes the three objects */
void navGraphs_delete();
void navRanges_load(NavGraph *graph, PlaceholderList *placeholders); /* the placeholders "navrange" name parts of it */
void navRanges_delete();
void NavGraph_draw(NavGraph *graph, simd::Vector offset, simd::Vector color);   /* draws one */

/* the sequences of actions of the monkeys */
struct ActionSequences;
void ActionSequences_construct(ActionSequences *self, const void *file);        /* constructor */
void ActionSequences_destruct(ActionSequences *self);                          /* destructor */

/* the list of the monkeys */
struct MonkeyDB;
void MonkeyDB_construct(MonkeyDB *self, const void *file, s32 size, s32 unknown);
void MonkeyDB_destruct(MonkeyDB *self);                                 /* destructor */

/* what the monkeys know about the gadgets that the player has lost */
void stageMonkeys_load();
void stageMonkeys_free();
void droppedGadgets_forget();                                   /* look anew in this frame */
void droppedGadgets_countDown();                                   /* counts the time in which they do not look */

/* no sounds that belong to motions: on, off */
void mgsVoices_enable();
void mgsVoices_disable();
/* the state of "Mesal Gear Solid" */
void mgsStage_begin();
void mgsStage_end();
/* the values of the display, the display: energy, lives, gadgets */
void statusValues_create();
void statusValues_delete();
void stageDisplays_create();
void stageDisplays_delete();
/* live pictures of the monkeys */
void monkeyCamera_create();
void monkeyCamera_delete();
/* the choice of the costume */
void costumeMenu_create();
void costumeMenu_destroy();
/* the transition between two pictures that belongs to the stage */
void screenFade_prepareWipe(const Name *area);
void screenFade_removeBars();
void screenModels_deleteAll();                                   /* deletes the models that menus show */
/* the pause menu */
void pauseMenu_create();
void pauseMenu_destroy();
/* the cameras: their list, the active one */
void cameras_initialize();
void cameras_finalize();
/* the debug menu of the cameras */
void debugCamera_onStageStart();
void debugCamera_onStageEnd();
/* the table of the objects by their names */
void EntityTable_create();
void EntityTable_destroy();
/* These four are empty. */
void weapons_beginStage();
void weapons_endStage();
void enemySystem_onAreaLoad();
void enemySystem_onAreaUnload();

void shadow_start(s32 otherWay);                       /* begins the shadows; two ways to draw them */
void shadow_stop();
void effects_setPaused(s32 waits);                          /* 1: most emitters of particles make nothing */
void effects_removeAll();                                   /* ends all effects */
void sceneUpdate_setRunning(s32 on);                             /* false: lights and weather of the scene stand still */
void sound_setEffectRange(f32 value);                          /* a value that nobody reads */
void stageSounds_ignoreStageName(Name stage);                /* does nothing */
void textFiles_add(Name texts, const void *file, s32 size);  /* loads texts */
void textFiles_remove(const Name *texts);
void screen_setOptions(const ScreenOptions *options);

/* the recorded demos, capture/playdemo/demo%d.rec: a game that is recorded or played again (PlayDemo_start starts one) */
s32 playDemo_isRunning();                                    /* 1 while there is one */
void playDemo_end();                                   /* ends it and closes its file */
void playDemo_captureFrame();                                   /* saves each picture as a file, in one of the four kinds of demos */

void soundFilter_setAllMuted(s32 on);                             /* true: no new sound effect is begun */
void sound_stopAll();                                   /* ends music and sounds */
void sound_stopAllVoices();
void music_update();                                   /* the music goes on */

void spriteLayers_draw();                               /* draws the sprites that are waiting */
void screenModels_draw();                                   /* draws the models that menus show, with a camera of their own */
void shadow_draw(DrawLayer *layer);                   /* draws the shadows */

/* the processes of the field */
SceneProcess *sceneUpdate_getProcess();
SceneProcess *stage_getStates();
SceneProcess *collisionStep_get();
SceneProcess *monkeyCamera_getTask();
SceneProcess *ipicStreams_getTask();
SceneProcess *demoStreams_getTask();
SceneProcess *pauseMenu_getTask();
SceneProcess *costumeMenu_getTask();
SceneProcess *stageDisplays_getTask();
SceneProcess *entities_getProcess();
SceneProcess *mgsStage_getAlertTask();
SceneProcess *cameras_getProcess();
SceneProcess *effectStep_get();
SceneProcess *trapRender_get();

/* The time measurement. All three are empty in the finished game. */
void profiler_beginSection(const char *section, u32 color);     /* opens a section */
void profiler_endSection(const char *section);                /* closes it */
void profiler_beginDrawing(const char *section, DrawLayer *layer, u32 color);

s32 atexit(void (*function)());
s32 sprintf(char *out, const char *format, ...);
s32 strcmp(const char *, const char *);

extern PlaceholderList *stagePlaceholders;
extern ActionSequences *D_00696C80;
extern MonkeyDB *D_0064968C;
extern NavGraph *navGraphs[NAV_COUNT];
extern DrawLayers *renderContexts;

extern u8 language_isEuropean;               /* the version of the game has several languages */

/* Switches for the developers. While game_buildKind is 0 (probably a version for them) SELECT goes through three states
 * (preference_update): each picture by its own switch, some without it, none. The switches with a name are from the file of the preferences (PreferenceReader_onElementEnd). */
extern u8 preference_hideAll;               /* not 0: none of these pictures is drawn */
extern u8 preference_showAll;               /* not 0: some are drawn without their own switch */
extern u8 preference_show_navigation;               /* my:show_navigation */
extern u8 preference_monkey_debug;               /* my:monkey_debug */
extern u8 preference_enemy_debug;               /* my:enemy_debug */
extern u8 preference_trap_debug;               /* my:trap_debug */
extern u8 preference_show_sensor;               /* my:show_sensor */
extern u8 preference_detailed_collision;               /* my:detailed_collision */
extern u8 preference_hide_cockpit;               /* my:hide_cockpit */
extern u8 preference_photo_mode;               /* my:photo_mode */
extern u8 preference_check_navigation;               /* my:check_navigation */

extern PlaceholderVolumes placeholderVolumes;

/* Static objects of area_addProcesses. */
extern s8 fieldFrameBegin_isConstructed, fieldFrameEnd_isConstructed;
extern FieldFrameBegin fieldFrameBegin;
extern FieldFrameEnd fieldFrameEnd;
void FieldFrameBegin_destruct(FieldFrameBegin *self);
void FieldFrameEnd_destruct(FieldFrameEnd *self);
void area_destructFrameBegin();
void area_destructFrameEnd();

extern const Name sceneName_default, sceneName_default_unload;      /* "default" */
extern const Name areaName_toyhouse_d, areaName_tomo_j, areaName_space_a, areaName_space_b, areaName_space_g, areaName_specter2_a;
extern const Name textsName_monkeytext_language, textsName_monkeytext, textsName_monkeytext_unload;    /* "monkeytext" */
}

inline void *operator new(u32, void *place) { return place; }

/* What is drawn together, with its lights. */
struct SceneGroup {
    u8 unknown_00[0x38];
    s32 active;                     /* 0x38 */
};

/* The files of a folder in memory. */
struct FileChunks {
    u128 unknown_00;

    FileChunks() { FileList_construct(this); }
    ~FileChunks() { FileList_destruct(this); }
    const void *find(const char *name) { return FileList_findData(this, name); }
    s32 getSize(const char *name) { return FileList_findSize(this, name); }
};

struct PlaceholderList {
    void *data;

    PlaceholderList(const void *file) { PlaceholderTable_construct(this, file); }
    ~PlaceholderList() { PlaceholderTable_destruct(this); }
};

struct ActionSequences {
    void *data;

    ActionSequences(const void *file) { ActionSequences_construct(this, file); }
    ~ActionSequences() { ActionSequences_destruct(this); }
};

struct MonkeyDB {
    s32 count;
    void *entries;

    MonkeyDB(const void *file, s32 size) { MonkeyDB_construct(this, file, size, 0); }
    ~MonkeyDB() { MonkeyDB_destruct(this); }
};

struct ArchiveReader {
    u8 unknown_00[0x10];

    ArchiveReader(const void *file) { PackageReader_construct(this, file); }
    ~ArchiveReader() { PackageReader_destruct(this); }
};

struct ArchiveEntries {
    void *data;
    s32 current;

    ArchiveEntries() { PackageSection_construct(this); }
    ~ArchiveEntries() { PackageSection_destruct(this); }
    bool isAtEnd() { return current >= PackageSection_getCount(this); }
    ArchiveEntry *getCurrent() { return PackageSection_getEntry(this, current); }
};

/* A temporary name, as the original made it from a text. */
static inline Name copyName(const Name &text) { return text; }

static inline bool isNamed(const Name &name, const Name &text) { return sameName(name.lo, text.lo) && sameName(name.hi, text.hi); }

/* The same for the first of several questions. */
static inline bool isNamedFirst(const Name &name, const Name &text)
{
    u64 difference;
    s32 same;
    /* matching device: nor and sltiu of sameName one by one; the second one waits until both names are stored and comes before
     * the answer 0 in t5. */
    __asm__("nor %0,$0,%1" : "=r"(difference) : "r"(equalWords(name.lo, text.lo)));
    __asm__("sltiu %0,%1,1" : "=r"(same) : "r"(difference), "m"(name), "m"(text) : "t5");
    register bool answer asm("t5") = false;
    if (same) {
        /* matching device: the second answer goes through t7 into t5 and back. */
        register s32 high asm("t7") = sameName(name.hi, text.hi);
        __asm__("sltu %0,$0,%1" : "=r"(answer) : "r"(high));
    }
    register s32 result asm("t7") = (u8)answer;
    return result;
}

template <typename T>
static inline void deleteAndClear(T *&object)
{
    delete object;
    object = 0;
}

extern "C" {

/*
 * Makes everything that an area needs, from the files of its folder: placeholder, navigation, actionseq, monkeydb, monkeytext.
 * Afterwards the objects of the area can be made. Called once when the player enters an area.
 */
void area_load()
{
    FileChunks files;
    FileReader_listDirectory(fileReader(), &files, stageFiles_getDirectory(), "*");

    stickInputs_initialize();
    collisionWorld_create(stage_isSnakeGame());
    collision_create();
    const void *placeholders = files.find("placeholder");
    stagePlaceholders = new PlaceholderList(placeholders);
    attrVolumes_create();
    placeholderVolumes.placeholders = stagePlaceholders;
    placeholderVolumes.added = false;
    attrVolumes_addSource(&placeholderVolumes);
    SceneGroups *groups = getSceneManager();
    Name area;
    area = sceneName_default;
    SceneManager_create(groups, &area)->active = 1;
    scene_loadFiles(stageFiles_getDirectory());
    navGraphs_create();
    navGraphs_load(files.find("navigation"));
    navRanges_load(navGraphs[NAV_MONKEY], stagePlaceholders);
    const void *sequences = files.find("actionseq");
    D_00696C80 = new ActionSequences(sequences);
    weapons_beginStage();
    stageMonkeys_load();
    const void *monkeys = files.find("monkeydb");
    s32 size = files.getSize("monkeydb");
    D_0064968C = new MonkeyDB(monkeys, size);
    enemySystem_onAreaLoad();
    if (stage_isSnakeGame()) {
        mgsVoices_enable();
        mgsStage_begin();
    } else {
        statusValues_create();
        stageDisplays_create();
        monkeyCamera_create();
        costumeMenu_create();
        screenFade_prepareWipe(stage_getAreaName());
    }
    pauseMenu_create();
    cameras_initialize();
    debugCamera_onStageStart();
    EntityTable_create();
    transmitters_create();

    area = *stage_getAreaName();
    shadow_start(isNamedFirst(area, copyName(areaName_toyhouse_d)) || isNamed(area, copyName(areaName_tomo_j)) ||
                  isNamed(area, copyName(areaName_space_a)) || isNamed(area, copyName(areaName_space_b)) ||
                  isNamed(area, copyName(areaName_space_g)) || isNamed(area, copyName(areaName_specter2_a)));
    effects_setPaused(false);
    sceneUpdate_setRunning(true);
    sound_setEffectRange(250.0f);
    stageSounds_ignoreStageName(findArea(stage_getAreaName())->stage->name);

#ifndef VERSION_SCPS_15096
    if (language_isEuropean) {
        Name buffer;
        char *file = (char *)&buffer;
        sprintf(file, "monkeytext_%s", language_getCode());
        textFiles_add(copyName(textsName_monkeytext_language), files.find(file), files.getSize(file));
    } else
#endif
    {
        textFiles_add(copyName(textsName_monkeytext), files.find("monkeytext"), files.getSize("monkeytext"));
    }

    ScreenOptions options;
#ifndef VERSION_SCPS_15096
    /* Without dropped pictures a recorded demo probably runs in the same way each time. */
    bool keepsPictures = preference_photo_mode || playDemo_isRunning();
    options.unknown_00 = 0;
    options.mayDropPictures = !keepsPictures;
    options.framesPerPicture = 1;
#else
    options.unknown_00 = 0;
    options.framesPerPicture = 1;
    options.mayDropPictures = true;
#endif
    options.blends = true;
    options.unknown_0C = 0;
    screen_setOptions(&options);
}

/*
 * Fills the list of the scene with what runs in every frame. Called once, after area_load. The objects come behind the course of
 * the stage, the films and the menus, so in each pass they find these already finished; the cameras follow the objects.
 */
void area_addProcesses(ProcessList *list)
{
    if (!fieldFrameBegin_isConstructed) {
        new (&fieldFrameBegin) FieldFrameBegin;
        fieldFrameBegin_isConstructed = true;
        atexit(area_destructFrameBegin);
    }
    if (!fieldFrameEnd_isConstructed) {
        new (&fieldFrameEnd) FieldFrameEnd;
        fieldFrameEnd_isConstructed = true;
        atexit(area_destructFrameEnd);
    }
    ProcessList_add(list, &fieldFrameBegin);
    ProcessList_add(list, sceneUpdate_getProcess());               /* lights and weather of the scene */
    ProcessList_add(list, stage_getStates());               /* the course of the stage */
    ProcessList_add(list, collisionStep_get());               /* the models of the area */
    ProcessList_add(list, monkeyCamera_getTask());               /* live pictures of the monkeys */
    ProcessList_add(list, ipicStreams_getTask());               /* films */
    ProcessList_add(list, demoStreams_getTask());               /* data of demos, read while they play */
    ProcessList_add(list, pauseMenu_getTask());               /* the pause menu */
    if (!stage_isSnakeGame()) {
        ProcessList_add(list, costumeMenu_getTask());           /* the choice of the costume */
        ProcessList_add(list, stageDisplays_getTask());           /* the display of energy, lives and gadgets */
    }
    ProcessList_add(list, entities_getProcess());               /* all objects (EntityTable) */
    if (stage_isSnakeGame())
        ProcessList_add(list, mgsStage_getAlertTask());           /* "Mesal Gear Solid" */
    ProcessList_add(list, cameras_getProcess());               /* the cameras */
    ProcessList_add(list, effectStep_get());               /* effects */
    ProcessList_add(list, trapRender_get());               /* draws the ropes ("trap render") */
    ProcessList_add(list, &fieldFrameEnd);
}

/* Takes away what area_load has made, roughly the last things first. Called when the player leaves the area; its objects are gone
 * already. */
void area_unload()
{
#ifndef VERSION_SCPS_15096
    playDemo_end();
#endif
    soundFilter_setAllMuted(true);
    ScreenOptions options;
    options.unknown_00 = 0;
    options.framesPerPicture = 1;
    options.mayDropPictures = false;
    options.blends = false;
    options.unknown_0C = 0;
    screen_setOptions(&options);
    Name name;
    name = textsName_monkeytext_unload;
    textFiles_remove(&name);
    shadow_stop();
    effects_removeAll();
    transmitters_destroy();
    EntityTable_destroy();
    debugCamera_onStageEnd();
    cameras_finalize();
    pauseMenu_destroy();
    if (stage_isSnakeGame()) {
        mgsStage_end();
        mgsVoices_disable();
    } else {
        screenFade_removeBars();
        costumeMenu_destroy();
        monkeyCamera_delete();
        stageDisplays_delete();
        screenModels_deleteAll();
        statusValues_delete();
    }
    enemySystem_onAreaUnload();
    deleteAndClear(D_0064968C);
    stageMonkeys_free();
    sound_stopAll();
    sound_stopAllVoices();
    weapons_endStage();
    deleteAndClear(D_00696C80);
    navRanges_delete();
    navGraphs_delete();
    sceneCollision_deleteAll();
    name = sceneName_default_unload;
    SceneManager_remove(getSceneManager(), &name);
    placeholderVolumes.placeholders = 0;
    placeholderVolumes.added = false;
    attrVolumes_destroy();
    deleteAndClear(stagePlaceholders);
    collision_destroy();
    collisionWorld_delete();
    stickInputs_finish();
    soundFilter_setAllMuted(false);
}

/* The initialiser of this file, as the compiler makes it: makes placeholderVolumes before main and ends it with the program. */
void area_initStatics(s32 init, s32 priority)
{
    if (!((priority ^ 0xFFFF) | (init ^ 1)))
        new (&placeholderVolumes) PlaceholderVolumes;
    if (!((priority ^ 0xFFFF) | init))
        placeholderVolumes.PlaceholderVolumes::~PlaceholderVolumes();
}

/* At the end of the program (atexit). */
void area_destructFrameBegin()
{
    FieldFrameBegin_destruct(&fieldFrameBegin);
}

void area_destructFrameEnd()
{
    FieldFrameEnd_destruct(&fieldFrameEnd);
}

void area_runInitStatics()
{
    area_initStatics(1, 0xFFFF);
}

void area_destroyStatics()
{
    area_initStatics(0, 0xFFFF);
}

void navGraphs_load(const void *file)
{
    const char *section = "nav";
    ArchiveReader archive(file);
    ArchiveEntries entries;
    entries.current = 0;
    PackageReader_getSection(&archive, section, &entries);
    for (; !entries.isAtEnd(); entries.current++) {
        NavGraph *graph = navGraphs[navGraph_findNumber(entries.getCurrent()->name)];
        graph->load(entries.getCurrent()->data);
    }
}

}

void FieldFrameBegin::begin()
{
#ifndef VERSION_SCPS_15096
    playDemo_captureFrame();
#endif
    profiler_beginSection("fieldProc", 0x80000080);
    profiler_beginDrawing("fieldProc", renderContexts->layers[LAYER_SHADOWS], 0x80000080);
}

/* Empties the lists in which the objects enter themselves in every frame. */
void FieldFrameBegin::update()
{
    profiler_beginSection("update", 0x80000080);
    collisionWorld_clear();
    collision_clear();
    transmitters_clear();
    music_update();
}

void FieldFrameBegin::draw()
{
    profiler_beginSection("draw", 0x80000080);
    SceneManager_draw(getSceneManager());
}

void FieldFrameBegin::interact()
{
    profiler_beginSection("interact", 0x80000080);
}

void FieldFrameBegin::step()
{
    profiler_beginSection("step", 0x80000080);
    stickInputs_update();
}

void FieldFrameBegin::end()
{
    profiler_endSection("fieldProc");
}

/* All objects have entered themselves: builds the trees for quick searches and opens the lists. */
void FieldFrameEnd::update()
{
    stageWalls_build();
    collision_buildTree();
    transmitters_publish();
    attrVolumes_update();
    droppedGadgets_forget();
    profiler_endSection("update");
}

static inline bool isShown(const u8 &shown) { return shown && !preference_hideAll; }
static inline bool isEitherShown(const u8 &shown, const u8 &all) { return (shown || all) && !preference_hideAll; }

/* matching device: one ppacw joins the low words of two floats without a conversion. */
static inline s128 pair(f32 high, f32 low)
{
    s128 lanes;
    __asm__("ppacw %0,%1,%2" : "=r"(lanes) : "r"(high), "r"(low));
    return lanes;
}

static inline simd::Vector vector(f32 x, f32 y, f32 z, f32 w)
{
    simd::Vector v;
    v.quad = m2c_ee_ppacw(pair(w, z), pair(y, x));
    return v;
}

/* matching device: the color comes first, because retail makes it before the offset. */
static inline void drawGraph(NavGraph *graph, simd::Vector color, simd::Vector offset)
{
    NavGraph_draw(graph, offset, color);
}

static inline void drawErrors(NavGraph *graph, simd::Vector color, simd::Vector offset)
{
    graph->dispErrNavigation(offset, color);
}

/* The text by reference: with a plain parameter the compiler would end draw with a jump. */
static inline void closeSection(const char *const &section)
{
    profiler_endSection(section);
}

/* Draws the sprites and models of display and menus and the shadows, then the pictures for debugging that are switched on. */
void FieldFrameEnd::draw()
{
    if (!preference_hide_cockpit) {
        spriteLayers_draw();
        screenModels_draw();
    }
    shadow_draw(renderContexts->layers[LAYER_SHADOWS]);
    stageWalls_draw();
    if (isEitherShown(preference_show_sensor, preference_showAll))
        collision_draw(isShown(preference_detailed_collision));
    if (isShown(preference_trap_debug))
        attrVolumes_draw();
    if (isShown(preference_show_navigation)) {
        if (isShown(preference_monkey_debug))
            drawGraph(navGraphs[NAV_MONKEY], vector(0.0f, 1.0f, 0.0f, 0.5f), vector(0.0f, 0.0f, 0.0f, 1.0f));
        if (isShown(preference_enemy_debug))
            drawGraph(navGraphs[NAV_ENEMY], vector(0.0f, 1.0f, 0.0f, 0.5f), vector(0.0f, 0.0f, 0.0f, 1.0f));
    }
    if (preference_check_navigation) {
        if (isShown(preference_monkey_debug))
            drawErrors(navGraphs[NAV_MONKEY], vector(1.0f, 0.0f, 0.0f, 0.5f), vector(0.0f, 1.0f, 0.0f, 0.5f));
        if (isShown(preference_enemy_debug))
            drawErrors(navGraphs[NAV_ENEMY], vector(1.0f, 0.0f, 0.0f, 0.5f), vector(0.0f, 1.0f, 0.0f, 0.5f));
    }
    closeSection("draw");
}

void FieldFrameEnd::interact()
{
    profiler_endSection("interact");
}

void FieldFrameEnd::step()
{
    droppedGadgets_countDown();
    profiler_endSection("step");
}

extern "C" s32 navGraph_findNumber(const char *file)
{
    if (!strcmp(file, "nav_monkey.nav"))
        return NAV_MONKEY;
    if (!strcmp(file, "nav_enemy.nav"))
        return NAV_ENEMY;
    strcmp(file, "nav_extra0.nav");
    return NAV_EXTRA0;
}
