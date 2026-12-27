/*
 * Start, one frame, and end of the whole game (see the header). Mostly lists of calls, in an order that matters: a part of the game can
 * only be set up when the parts that it uses are there. The comment beside a declaration says what the function is for; it stands in
 * front of the function that calls it.
 */
#include "game/system/game_setup.h"
#include "game/files/file_control.h"
#include "game/files/file_read.h"
#include "game/files/file_system.h"
#include "game/files/main_data.h"
#include "game/system/main_loop.h"
#include "game/system/preference.h"
#include "game/system/reboot.h"
#include "game/system/region.h"
#include "game/types.h"

/* sceCdInit, sceCdMmode */
enum {
    CD_INIT = 0,
    CD_MEDIA_CD = 1,
    CD_MEDIA_DVD = 2
};

extern const void *FileControl_default_vtable[];

/* The way to all files. The usual one is the only one that the finished game has. */
struct UsualControl : FileControl_default {
    UsualControl()
    {
        vtable = FileControl_default_vtable;
        lastRequest = FILE_REQUEST_NONE;
        iopRing = 0;
        begin = 0;
        transfer = 0;
        allOnDisc = 0;
        used = 0;
    }
    static UsualControl &instance()
    {
        static UsualControl control;
        return control;
    }
    void setAllOnDisc(bool all) { allOnDisc = all; }
};

extern "C" {
extern bool scratchpad_isTaken[4];
extern bool D_00647930;             /* the demo version, which is on a disc with other games, in the folder APEESC3; here always 0, because the
                                       language is never one of the demo languages */
extern void *iop_moduleBuffer;      /* 100 KB in the memory of the second processor, only while its modules are loaded */
extern u8 D_00731250[];             /* room for two handlers of commands from the second processor */
extern const char D_00635270[];     /* path of debug.sdb, a file for the developers: "debug/us/etc/debug.sdb"; debugFiles_setPaths has made it */
extern s32 playerStatus;              /* who plays: 0 the boy, 1 the girl */
extern bool D_00635548;             /* the game stands still in this frame: a pause or slow motion from the menus of the developers */
extern u8 sceneSwitch[];             /* the present scene of the game: title, stage, film ... */
extern void *D_0064943C;            /* the camera of the models */
extern const char *D_0069A1A4;      /* when the program was built: "2005/12/16,17:48:46" */

/* Libraries of the console. */
s32 sceSifInitRpc(s32 mode);
s32 sceSifRebootIop(const char *image);
s32 sceSifSyncIop();
s32 sceSifInitIopHeap();
s32 sceSifInitCmd();
s32 sceSifSetCmdBuffer(void *buffer, s32 count);
void *sceSifAllocSysMemory(s32 type, s32 size, void *address);
s32 sceSifFreeSysMemory(void *memory);
s32 sceSifLoadFileReset();
s32 sceFsReset();
s32 sceCdInit(s32 mode);
s32 sceCdDiskReady(s32 mode);
s32 sceCdMmode(s32 media);
s32 sceCdStandby();
s32 sceCdSync(s32 mode);
s32 sceCdGetError();
s32 sceCdStop();
s32 sceGsResetPath();
s32 sceGsResetGraph(s16 mode, s16 interlace, s16 output, s16 frame);
s32 sceGsSetDefDBuff(void *buffers, s16 format, s16 width, s16 height, s16 depthTest, s16 depthFormat, s16 clear);
s32 sceGsSyncV(s32 mode);
s32 sceGsPutDrawEnv(void *environment);
s32 sceGsSyncPath(s32 mode, u16 timeout);
s32 sceDmaReset(s32 on);
s32 sceVpu0Reset();
void FlushCache(s32 operation);
s32 GetThreadId();
s32 ChangeThreadPriority(s32 thread, s32 priority);
void *_Znwj(u32 bytes);
void _ZdlPv(void *memory);
/* sprintf with the length of `out`. */
s32 snprintf(char *out, s32 size, const char *format, ...);

s32 iopModules_free(const char *folder);  /* empty: the counterpart of iopModules_loadAll */
void iop_start();
void graphics_reset();
void files_setFolders();
void PackDirectory_construct(PackDirectory *self, const char *path);
void PackDirectory_destruct(PackDirectory *self);

void game_loadStaticData();
void game_unloadStaticData();
/* Empty in the finished game. The first one gets three switches; probably they showed the progress of the start. */
void game_doNothingAtStartAndEnd(s32, s32, s32);
void game_doNothingBeforeFiles();
void game_doNothingAfterFilesOpen();
void game_doNothingBeforeRunning();
}

/* Loads a module into the second processor; the arguments follow, 0 behind the last one. */
extern "C" s32 iop_loadModule(const char *name, const char *argument1, const char *argument2, const char *argument3,
                              const char *argument4);

extern "C" {

void *scratchpad_take(s32 part)
{
    scratchpad_isTaken[part] = true;
    return (void *)(0x70000000 + (part << 12));
}

void scratchpad_giveBack(s32 part)
{
    scratchpad_isTaken[part] = false;
}

/* The archive on the disc. */
bool _ZN8CdvdFile10initializeEPKc(CdvdFile *self, const char *path);   /* finds it and reads its index */
s32 CdvdFile_getFileSector(CdvdFile *self, const char *path);    /* the sector of the disc where a file in it begins; 0: not found */
s32 CdvdFile_freeMainMemory(CdvdFile *self);                      /* frees the memory of the index */
void errorReports_setSymbolSector(s32 sector);                         /* empty; it was told where debug.sdb is */

/*
 * Starts the second processor (IOP), which has the disc, the controllers, the memory cards and the sound, and loads its programs into it.
 * CdvdFile reads them from the archive on the disc; it needs none of them. FileControl_default reads all later files, through file.irx.
 */
void iop_start()
{
    char count[0x40];
    s32 data = game_dataSource;
    s32 start;
    s32 discReady = 0;
    bool fromDisc;

    start = game_startSource;
    sceSifInitRpc(0);
    fromDisc = (u32)(data - DATA_FROM_CD) < 4;      /* all except DATA_FROM_NETWORK */
    if (fromDisc) {
        discReady = 1;
        sceCdInit(CD_INIT);
        sceCdDiskReady(0);
    }
    if (start == START_FROM_DISC) {
        /* Newer versions of the modules that the console has in its ROM. */
#ifdef VERSION_SCPS_15096
        while (!sceSifRebootIop("cdrom0:\\IOPRP300.IMG"))
            ;
#else
        while (!sceSifRebootIop(!D_00647930 ? "cdrom0:\\IOPRP300.IMG" : "cdrom0:\\APEESC3\\IOPRP300.IMG"))
            ;
#endif
        while (!sceSifSyncIop())
            ;
        discReady = 0;
        sceSifInitRpc(0);
    }
    sceSifLoadFileReset();
    sceFsReset();
    sceSifInitIopHeap();
    if (start == START_FROM_DISC || start == START_FROM_LOADER) {
        discReady = 1;
        sceCdInit(CD_INIT);
        sceCdDiskReady(0);
        sceCdMmode((data == DATA_FROM_DVD || data == DATA_FROM_HOST_WITH_DVD) ? CD_MEDIA_DVD : CD_MEDIA_CD);
        do {
            while (!sceCdStandby())
                ;
            sceCdSync(0);
        } while (sceCdGetError());
    }
    game_setNoConsoleLink();
    if (fromDisc) {
        CdvdFile *disc = &CdvdFile::instance();
#ifdef VERSION_SCPS_15096
        _ZN8CdvdFile10initializeEPKc(disc, "\\DATA.BIN;1");
#else
        _ZN8CdvdFile10initializeEPKc(disc, !D_00647930 ? "\\DATA.BIN;1" : "\\APEESC3\\DATA.BIN;1");
#endif
        errorReports_setSymbolSector(CdvdFile_getFileSector(disc, D_00635270));
        iop_moduleBuffer = sceSifAllocSysMemory(1, 0x19000, 0);
    } else if (discReady) {
        sceCdStop();
    }
    snprintf(count, 0x40, "%d", 2);
    iop_loadModule("sifcmd.irx", count, 0, 0, 0);       /* commands between the processors */
    sceSifInitCmd();
    sceSifSetCmdBuffer(D_00731250, 2);
#ifdef VERSION_SCPS_15096
    iop_loadModule("file.irx", 0, 0, 0, 0);             /* files, see FileControl_default */
#else
    iop_loadModule("file3.irx", 0, 0, 0, 0);
#endif
    UsualControl::instance().initializeSifCmd(1, 1, 0x2000, 0x80);
    iop_loadModule("sio2man.irx", 0, 0, 0, 0);          /* the sockets of controllers and memory cards */
    iop_loadModule("dbcman.irx", 0, 0, 0, 0);           /* controllers */
    iop_loadModule("sio2d.irx", 0, 0, 0, 0);
    iop_loadModule("ds1o.irx", 0, 0, 0, 0);             /* DualShock; twice in retail, too */
    iop_loadModule("ds1o.irx", 0, 0, 0, 0);
    iop_loadModule("libsd.irx", 0, 0, 0, 0);            /* sound chip */
    iop_loadModule("sg2iopm1.irx", 0, 0, 0, 0);         /* the sound engine Sg2 */
    iop_loadModule("mcman.irx", 0, 0, 0, 0);            /* memory cards */
    iop_loadModule("mcserv.irx", 0, 0, 0, 0);
    if (fromDisc) {
        sceSifFreeSysMemory(iop_moduleBuffer);
        iop_moduleBuffer = 0;
        CdvdFile_freeMainMemory(&CdvdFile::instance());
    }
}

/* Resets the graphics chip and shows an empty picture, for the television system of this version. */
void graphics_reset()
{
    struct {
        u8 display[0x50];
        u8 first[0xF0];
        u8 second[0xF0];
    } buffers;                      /* sceGsDBuff */
    s16 height;

    sceGsResetPath();
    if (preference_use_dtv)
        sceGsResetGraph(0, 0, 0x50, 0);         /* 480 lines, not interlaced */
    else if (!game_tvSystem)
        sceGsResetGraph(0, 1, 2, 0);            /* NTSC */
    else
        sceGsResetGraph(0, 1, 3, 0);            /* PAL */
    height = 448;
    if (game_tvSystem)
        height = 512;
    sceGsSetDefDBuff(&buffers, 0, 512, height, 2, 0x31, 1);
    FlushCache(0);
    sceGsSyncV(0);
    sceGsPutDrawEnv(buffers.first);
    sceGsSyncPath(0, 0);
    sceGsPutDrawEnv(buffers.second);
    sceGsSyncPath(0, 0);
}
}

static inline s32 dataSource()
{
    return game_dataSource;
}

extern "C" {

/* Says where the files of the game are: in the archive on the disc, on the computer of a developer, or on the server of the team. */
void files_setFolders()
{
    FileSystem *files = &FileSystem::instance();

    if (dataSource() == DATA_FROM_CD || dataSource() == DATA_FROM_DVD) {
        UsualControl::instance().setAllOnDisc(true);
        FileSystem_setReadDevice(files, "");
        files->reader = (FileControl *)&UsualControl::instance();
        FileSystem_setReadFolder(files, "");
    } else {
        if (dataSource() != DATA_FROM_NETWORK) {
            if (dataSource() == DATA_FROM_HOST_WITH_CD || dataSource() == DATA_FROM_HOST_WITH_DVD)
                files->discBeside = 1;
            FileSystem_setReadDevice(files, "host0:");
            files->reader = (FileControl *)&UsualControl::instance();
            FileSystem_setWriteDevice(files, "host0:");
            FileSystem_setWriteFolder(files, "/nas/saru3/target/");
            files->writer = (FileControl *)&UsualControl::instance();
        }
        FileSystem_setReadFolder(files, "/nas/saru3/target/");
    }
    FileReader_setLanguage(fileReader(), language_getCode());
}

#ifndef VERSION_SCPS_15096
void program_readArguments(s32 argc, char **argv);  /* is this the demo version? its arguments, from the menu of the disc */
void textSystem_create();                       /* the objects for texts and fonts */
#endif
void textSystem_delete();                       /* deletes them */
void errorReports_setProgramInfo(s32 fromDisc, char *text);   /* both do nothing; their purpose is not known */
void errorReports_onConsoleLink();
void vu0Random_reset();                       /* the seed for the random numbers of the vector unit VU0 */
void screen_create();                       /* the picture: its size and buffers */
void subScreen_create();                       /* the small second picture and the thread that serves it ("init subscreen") */
void memoryCard_initialize();                       /* the library for memory cards */
void pads_open();                       /* controllers */
void remoteConsole_create();                       /* the remote console */
void game_doNothingAfterConsoleSetup();                       /* empty */
void screen_recreate();                       /* screen_create again, now that the preferences are known */
void _ZN10I3dManager10initializeEv();       /* models */
void renderContexts_create(s32 layers);             /* the picture has 19 layers */
void SceneCamera_construct(void *camera);
void *getTexDb();                      /* textures */
void TexDb_initialize(void *textures, s32);
void _ZN7DbgDraw10initializeEv();           /* lines for the developers */
void _ZN11MovieSystem10initializeEv();      /* films */
void profiler_initialize();                       /* empty */

/* Sets up everything that does not need data from the disc, except the modules of the second processor, which it reads. */
#ifdef VERSION_SCPS_15096
void game_startSystems()
#else
void game_startSystems(s32 argc, char **argv)
#endif
{
    char text[256];

#ifndef VERSION_SCPS_15096
    program_readArguments(argc, argv);
#endif
    ChangeThreadPriority(GetThreadId(), 8);
    sceDmaReset(1);
    if (game_startSource != START_FROM_DEBUGGER) {
        const char *source = 0;
        switch (game_startSource) {
        case START_FROM_DEBUGGER:
            source = "dsnet";
            break;
        case START_FROM_DISC:
            source = "cd/dvd";
            break;
        case START_FROM_LOADER:
            source = "elfloader";
            break;
        }
        snprintf(text, 0x100, "%s %s", source, D_0069A1A4);
        errorReports_setProgramInfo(game_startSource == START_FROM_DISC, text);
    }
    sceVpu0Reset();
    vu0Random_reset();
    if (game_buildKind == BUILD_DEVELOPMENT)
        game_doNothingAtStartAndEnd(0, 1, 1);
    else
        game_doNothingAtStartAndEnd(0, 0, 0);
    iopModules_loadAll("bin/irx/3.0/");
    iop_start();
    if (game_startSource != START_FROM_DEBUGGER && game_consoleLink == CONSOLE_LINKED)
        errorReports_onConsoleLink();
    graphics_reset();
    screen_create();
    subScreen_create();
    memoryCard_initialize();
    pads_open();
    if (game_buildKind == BUILD_DEVELOPMENT)
        game_doNothingBeforeFiles();
    files_setFolders();
    FileSystem_cache(fileSystem(), D_00635270);
    game_doNothingAfterFilesOpen();
    iopModules_free("bin/irx/3.0/");
    Preference::initialize();
    remoteConsole_create();
    game_doNothingAfterConsoleSetup();
    if (preference_use_dtv) {
        /* Now it is known that the picture shall be another one. */
        graphics_reset();
        screen_recreate();
        if (game_buildKind == BUILD_DEVELOPMENT)
            game_doNothingAtStartAndEnd(0, 1, 1);
        else
            game_doNothingAtStartAndEnd(0, 0, 0);
    } else {
        screen_recreate();
    }
    _ZN10I3dManager10initializeEv();
    renderContexts_create(0x13);
    void *camera = _Znwj(8);
    SceneCamera_construct(camera);
    D_0064943C = camera;
    TexDb_initialize(getTexDb(), 0);
    _ZN7DbgDraw10initializeEv();
    _ZN11MovieSystem10initializeEv();
#ifndef VERSION_SCPS_15096
    textSystem_create();
#endif
    profiler_initialize();
}

void MovieSystem_finish();                       /* films */
void DbgDraw_terminate();                       /* lines for the developers */
void SceneCamera_destruct(void *camera);
void i3dManager_terminate();                       /* models */
void remoteConsole_finishGlobal();                       /* the remote console */
void memoryCard_finish();                       /* the library for memory cards */
void game_doNothingBeforeReboot();                       /* empty */

/* Ends what game_startSystems has set up. reboot_run starts another program and does not come back; the last line is for the case that it
 * fails. */
void game_endSystems()
{
#ifndef VERSION_SCPS_15096
    textSystem_delete();
#endif
    MovieSystem_finish();
    DbgDraw_terminate();
    void *camera = D_0064943C;
    if (camera != 0) {
        SceneCamera_destruct(camera);
        _ZdlPv(camera);
    }
    i3dManager_terminate();
    remoteConsole_finishGlobal();
    memoryCard_finish();
    game_doNothingBeforeReboot();
    reboot_run();
    program_exit(0);
}

s32 effectHost_get();                        /* bytes for the memory of the effects, by the rate of the pictures */
void effects_initialize(s32 bytes);              /* effects */
void effects_loadPacks(const char *group, const char *folder, const char *name);   /* loads a group of effects */
void scriptFunctions_initialize();                       /* the list of the layouts: pictures and texts of the displays; empty at first */
void textSystem_update();                       /* the texts, once in each frame */
void _ZN8SoundSys4initEv();
void worldInfo_load();                       /* worlds, stages and areas */
void vibration_load();                       /* vibrations */
void damageConfig_load();                       /* what damages whom */
void _ZN5enemy6System16loadAnimSequenceEv();
void configPool_loadGameTables();                       /* the other tables of the game (exdb) */
void fontColors_load();                       /* colours of the fonts */
void letterEffects_create();                       /* how texts move */
void monkeyMap_load();                       /* which monkeys are where */
void pathSequencePlayer_loadSequences();                       /* fixed ways of monkeys */
void playStatus_init();                       /* the state of the game, as at the begin of a new one */
void sound_loadStaticData();                       /* sound effects that are always there */
void genieSongs_loadAll();                       /* memory of the sound chip for music */
void screenFade_create();                       /* fades of the whole picture: to a colour, black bars, a spiral */
void music_create();                       /* which music plays */
void objectCreate_registerScriptFunctions();                       /* functions that the scripts of the stages call */
void flags_create();                       /* two objects behind flags_tables; probably for the scripts, too */
void flags_registerScriptFunctions();                       /* more functions for the scripts */
#ifdef VERSION_SCPS_15096
void demo_initPasswordSet();
void textSystem_create();
#else
void textFiles_add(const simd::Octaword *name, s32, s32);   /* loads a file of texts */
void textFiles_remove(const simd::Octaword *name);             /* frees it */
#endif
extern const simd::Octaword D_006CD270, D_006CD2B0;         /* both "common_txt" */

/* Loads what stays in memory for the whole game. The tables lie in the folder /startup, which is needed only until they are read. */
void game_loadStaticData()
{
    char startup[sizeof(PackDirectory)] __attribute__((aligned(16)));

    staticDataBuffers_create();
    staticFiles_load();
    PackDirectory_construct((PackDirectory *)startup, "/startup");
    scriptFunctions_initialize();
    effects_initialize(effectHost_get());
    effects_loadPacks("/static", "/startup", "static");
#ifdef VERSION_SCPS_15096
    textSystem_create();
#else
    {
        simd::Octaword texts = D_006CD270;
        textFiles_add(&texts, 0, 0);
        textSystem_update();
    }
#endif
    _ZN8SoundSys4initEv();
    worldInfo_load();
    vibration_load();
    damageConfig_load();
    _ZN5enemy6System16loadAnimSequenceEv();
    configPool_loadGameTables();
    fontColors_load();
    letterEffects_create();
    monkeyMap_load();
    pathSequencePlayer_loadSequences();
    PackDirectory_destruct((PackDirectory *)startup);
    playStatus_init();
    if (preference_prefer_female)
        playerStatus = 1;
    if (!preference_disable_se)
        sound_loadStaticData();
    if (!preference_disable_bgm)
        genieSongs_loadAll();
    screenFade_create();
#ifdef VERSION_SCPS_15096
    demo_initPasswordSet();
#endif
    music_create();
    objectCreate_registerScriptFunctions();
    flags_create();
    flags_registerScriptFunctions();
}

void SceneSwitch_finish(void *scene);            /* ends the present scene */
void screenFade_delete();                       /* fades of the whole picture */
void music_delete();                       /* which music plays */
void pathSequencePlayer_unloadSequences();                       /* fixed ways of monkeys */
void monkeyMap_unload();                       /* which monkeys are where */
void configPool_unloadAllTables();                       /* tables of the game */
void enemy_System_unloadAnimSequence();                       /* tables of the enemies */
void damageConfig_unload();                       /* what damages whom */
void vibration_unload();                       /* vibrations */
void worldInfo_unload();                       /* worlds, stages and areas */
void SoundSys_shutDown();                       /* sounds */
void effects_unloadPacks(const char *name);       /* frees a group of effects */
void effects_terminate();                       /* effects */
void scriptFunctions_finish();                       /* pictures and texts of the displays */

/* Ends the present scene and frees what game_loadStaticData has loaded. */
void game_unloadStaticData()
{
    SceneSwitch_finish(sceneSwitch);
    screenFade_delete();
    music_delete();
    pathSequencePlayer_unloadSequences();
    monkeyMap_unload();
    configPool_unloadAllTables();
    enemy_System_unloadAnimSequence();
    damageConfig_unload();
    vibration_unload();
    worldInfo_unload();
    SoundSys_shutDown();
#ifdef VERSION_SCPS_15096
    textSystem_delete();
#else
    {
        simd::Octaword texts = D_006CD2B0;
        textFiles_remove(&texts);
    }
#endif
    effects_unloadPacks("static");
    effects_terminate();
    scriptFunctions_finish();
    staticFiles_free();
    staticDataBuffers_destroy();
}

#ifdef VERSION_SCPS_15096
void game_start()
{
    game_startSystems();
    game_loadStaticData();
    game_doNothingBeforeRunning();
}
#else
void game_start(s32 argc, char **argv)
{
    game_startSystems(argc, argv);
    game_doNothingBeforeRunning();
}
#endif

void game_loadData()
{
    game_loadStaticData();
}

void MovieSystem_update();                       /* the clock for films and demos takes over the present count */
void SceneCamera_update(void *camera);           /* hands the camera to the library for models */
void screen_beginFrame();                       /* the picture begins: where the graphics chip has to draw to */
void drawLists_beginFrame();                       /* the data of a demo that is playing */
void vibration_advance(f32 seconds);            /* vibrations that run */
void vibration_apply();                       /* hands them to the controllers */
void pads_update();                       /* reads the controllers */
void menuKeys_update();                       /* repeats buttons that are held, for menus */
void SceneSwitch_update(void *scene);            /* the present scene: the game itself, a menu, a film ... */
void textSystem_draw();                       /* draws the texts */
void screenFade_update();                       /* moves the fades of the whole picture on */
void screenFade_draw();                       /* draws them */
void SoundSys_update();                       /* sound */

void game_update()
{
    MovieSystem_update();
    SceneCamera_update(D_0064943C);
    screen_beginFrame();
    drawLists_beginFrame();
    textSystem_update();
    vibration_advance(game_pictureTime);
    vibration_apply();
    pads_update();
    menuKeys_update();
    preference_update();
    SceneSwitch_update(sceneSwitch);
    textSystem_draw();
    if (!D_00635548)
        screenFade_update();
    screenFade_draw();
    SoundSys_update();
    FileSystem_update(fileSystem());
    FileReader_update(fileReader());
}

void game_end()
{
    fileSystem()->listener = 0;
    game_doNothingAtStartAndEnd(1, 1, 1);
    game_unloadStaticData();
    game_endSystems();
}

void game_restart()
{
    main_state = MAIN_STARTS;
    game_doNothingAtStartAndEnd(0, 1, 1);
    game_doNothingAfterFilesOpen();
    game_unloadStaticData();
    FileReader *reader = fileReader();
    FileReader_setLanguage(reader, language_getCode());
    game_loadStaticData();
    game_doNothingBeforeRunning();
    main_state = MAIN_RUNS;
}

/* Empty in the finished game. Called early in the start, at a restart and at the end; the first number is 1 only at
 * the end. */
void game_doNothingAtStartAndEnd(s32, s32, s32)
{
}

/* Empty. A development build calls it at the start, after the controllers are open and before the folders of the files
 * are set; the finished game skips it. */
void game_doNothingBeforeFiles()
{
}

/* Empty in the finished game. Called as soon as the file system works at the start, and again at a restart before the
 * static data is loaded anew. */
void game_doNothingAfterFilesOpen()
{
}

/* Empty in the finished game. The last step of a start or restart, directly before the main loop runs. */
void game_doNothingBeforeRunning()
{
}
/* CdvdFile waits by itself; the functions behind the first two do nothing and are always right. */
s32 CdvdFile_getInfo(CdvdFile *disc, s32 *request, const char *path, FileInfo *info);
s32 CdvdFile_readFileToIop(CdvdFile *disc, s32 *request, const char *path, void *target, s32 offset, u32 size);
s32 CdvdFile_wait(CdvdFile *disc, s32 request, s32 block, s32);
s32 CdvdFile_getResult(CdvdFile *disc, s32 request, s32 *result);
s32 CdvdFile_release(CdvdFile *disc, s32 request);
s32 sceSifLoadModuleBuffer(void *module, s32 argumentsSize, const char *arguments);
}

/* matching device: as inline functions these calls get their arguments in the order of retail. */
static inline s32 getInfo(CdvdFile *disc, s32 *request, const char *path, FileInfo *info)
{
    return CdvdFile_getInfo(disc, request, path, info);
}
static inline s32 readFile(CdvdFile *disc, s32 *request, const char *path, void *target, s32 offset, u32 size)
{
    return CdvdFile_readFileToIop(disc, request, path, target, offset, size);
}
static inline s32 wait(CdvdFile *disc, s32 request, s32 block, s32 unused)
{
    return CdvdFile_wait(disc, request, block, unused);
}
static inline s32 getResult(CdvdFile *disc, s32 request, s32 *result) { return CdvdFile_getResult(disc, request, result); }
static inline s32 release(CdvdFile *disc, s32 request) { return CdvdFile_release(disc, request); }

/* Reads a module from the archive on the disc into the memory of the second processor and starts it there. */
extern "C" s32 iop_loadModuleFromDisc(const char *name, s32 argumentsSize, const char *arguments)
{
    char path[0x400];
    FileInfo info;
    s32 number;
    s32 size;

    snprintf(path, 0x400, "%s%s", "bin/irx/3.0/", name);
    CdvdFile *disc = &CdvdFile::instance();
    s32 *request = &number;
    s32 *result = &size;
    getInfo(disc, request, path, &info);
    wait(disc, *request, 1, 0);
    getResult(disc, *request, result);
    release(disc, *request);
    readFile(disc, request, path, iop_moduleBuffer, 0, (info.size + 0x7FF) >> 11 << 11);     /* whole sectors */
    wait(disc, *request, 1, 0);
    getResult(disc, *request, result);
    release(disc, *request);
    return sceSifLoadModuleBuffer(iop_moduleBuffer, argumentsSize, arguments);
}
