/*
 * The effects as the rest of the game sees them: loads the files, moves and draws the effects in each field, and has a few
 * effects for the whole picture that work without particles. Five functions stand in the folder effect_file.
 */
#include "game/camera/camera.h"
#include "game/effects/effect_file.h"
#include "game/effects/emitter.h"

/* A step of a scene (area cinema): the scene calls update and draw of all its steps. */
struct SceneStep {
    const void *vtable;
};

/* All files of one type in the packs that are loaded. */
struct PackedFiles {
    s32 position;
};

struct PS2Customizer;
struct Images;
struct PackedFileManager;
struct RandomNumbers;

/* The part of the renderer that is used here. */
struct Renderer {
    u8 unknown_00[0x2C];
    void *screenQueue;          /* 0x2C: what is drawn over the whole picture */
    void *lastPictureQueue;     /* 0x30: the queue for the last picture */
};

extern "C" {
int sscanf(const char *text, const char *format, ...);
s32 strcmp(const char *, const char *);
void atexit(void (*function)());
void MemoryManager_free(void *memory);           /* frees memory of the main heap */

/* The manager of images. */
Images *getTexDb();
s32 TexDb_findText(Images *, const char *name);      /* the number of an image, negative if it is not there */
s32 TexDb_add(Images *, const char *name, const char *data, s32);   /* adds one */
void TexDb_giveToRenderer(Images *);                       /* waits for the transfer to the graphics memory */

/* The files in the packs that are loaded; a loop over those of one type. */
PackedFileManager *fileReader() throw();
void FileList_construct(PackedFiles *) throw();
void FileList_destruct(PackedFiles *) throw();
s32 FileReader_listDirectory(PackedFileManager *, PackedFiles *, const char *name, const char *type) throw();
s32 FileList_atEnd(PackedFiles *) throw();           /* 1 if there are no more */
const char *FileList_getData(PackedFiles *) throw();   /* the data of this one */
s32 FileList_next(PackedFiles *) throw();           /* on to the next */

/* The search path: its folders and the folder in front of all of them. */
void SearchPath_clear(SearchPath *);                   /* takes all folders out */
void SearchPath_setBase(SearchPath *, const char *);     /* sets the folder in front */
void SearchPath_add(SearchPath *, const char *);     /* adds a folder */

s32 screen_isPictureDropped();                                /* 1 while the renderer does not draw */
void profiler_beginSection(const char *name, u32 color);    /* begins and ends a bar in the display of the used time */
void profiler_endSection(const char *name);
void drawZoomedPicture(void *queue, s32 alpha, s32 color, f32 scale);   /* draws the last picture, larger or smaller */
f32 Random_float(RandomNumbers *, f32 min, f32 max);
EffectGraphics *GameEffectGraphics_create();                    /* makes the object that draws effects */

extern RandomNumbers gameRandom;            /* the random numbers of the whole game */
extern Renderer *renderContexts;
extern f32 game_pictureRate;                      /* fields per second */
extern f32 game_pictureTime;                      /* seconds per field */
extern const f32 D_006E0328;                /* 60: the normal field of view in degrees */
extern u8 D_00635548;                       /* the game stands still */
extern f32 effects_fieldsPerSecond;

/* The tables of virtual functions of the two classes below, and of the base class of SceneStep. */
extern const void *const PS2Customizer_vtable[];
extern const void *const EffectStep_vtable[];
extern const void *const SceneProcess_vtable[];
extern const char D_006CDCE0[], D_006CDCF0[], D_006CDD08[], D_006CDD10[], D_006CDD18[], D_006CDD20[], D_006CDD28[];
extern const char D_006CDD38[], D_006CDD40[], D_006CDD48[], D_006CDD58[], D_006CDD70[], D_006CDD88[], D_006CDDA8[];
extern const char D_006CDE58[], D_006CDE68[];

void effectStep_destroyAtExit();
void EffectStep_destruct(SceneStep *self);
void screenGhost_update();
void cameraPunch_update();
void screenDarkness_update();
void operator_delete(void *memory);           /* operator delete */

/* The two objects that are made at their first use; the flags say whether that has happened. */
extern PS2Customizer D_00731420;
extern SceneStep D_00731430;
extern s8 D_00731418, D_00731428;

/* The three effects for the whole picture. */
extern f32 screenGhost_timeLeft, screenGhost_duration, screenGhost_strength, screenGhost_scale;
extern u64 screenGhost_color;
extern f32 cameraPunch_timeLeft, cameraPunch_duration, cameraPunch_angle, cameraPunch_way;
extern f32 screenDarkness_timeLeft, screenDarkness_duration, screenDarkness_strength;
}

/* ---- Loading ---- */

/* Reads all descriptions of a file: behind two letters, for each its size as a text, its name and the XML text; an empty size
 * ends the file. */
extern "C" void effects_readPack(s32 group, const char *data)
{
    char name[0x80];
    s32 size;
    const char *text = data + 2;

    for (;;) {
        if (*text == 0)
            break;
        sscanf(text, D_006CDD08, &size);        /* "%d" */
        while (*(const u8 *)text++)
            ;
        name[0] = 0;
        sscanf(text, D_006CDD10, name);         /* "%s" */
        while (*(const u8 *)text++)
            ;
        EffObject *effect = EfxLibrary_add(effects_library, text, size, EFFECTS_STATIC);
        if (effect) {
            effect->group = group;
            effect->name = Octaword_fromText(name);
        }
        text++;
        text += size;
    }
}

/* Reads all textures of a file: for each its name, its size as a text and the picture. Afterwards the effects find them without
 * a folder. */
extern "C" void effects_readTextures(const char *data)
{
    s32 size;
    Images *images = getTexDb();

    while (*data != 0) {
        const char *name = data;
        while (*(const u8 *)data++)
            ;
        sscanf(data, D_006CDD08, &size);        /* "%d" */
        while (*(const u8 *)data++)
            ;
        while (*data == 0)
            data++;
        if (TexDb_findText(images, name) < 0)
            TexDb_add(images, name, data, 0);
        data += size;
    }
    TexDb_giveToRenderer(images);
    SearchPath *folders = EfxLibrary_texturePath(effects_library);
    SearchPath_clear(folders);
    SearchPath_setBase(folders, D_006CDD18);         /* "" */
    SearchPath_add(folders, D_006CDD20);         /* "." */
}

extern "C" s32 effectGroup_ofName(const char *name)
{
    if (strcmp(name, D_006CDCE0) == 0)          /* "static" */
        return EFFECTS_STATIC;
    if (strcmp(name, D_006CDD28) == 0)          /* "costume_nrm" */
        return EFFECTS_COSTUME_NORMAL;
    if (strcmp(name, D_006CDCF0) == 0)          /* "costume" */
        return EFFECTS_COSTUME;
    return EFFECTS_AREA;
}

/* Called when a stage or a minigame begins. */
extern "C" void effects_removeAllAndScreen()
{
    effects_removeAll();
    screenEffects_stop();
}

/* The connection of the effect system to the game, made at the first call. It also tells the effects how long a field is: 1/60
 * second, 1/50 on PAL. PS2Customizer is the original name of the class. */
struct PS2Customizer {
    const void *vtable;
};

extern "C" PS2Customizer *effectHost_get()
{
    if (!D_00731418) {
        f32 fields = game_pictureRate;
        f32 seconds = 1.0f / fields;
        D_00731420.vtable = PS2Customizer_vtable;
        D_00731418 = 1;
        effects_fieldsPerSecond = fields;
        effects_secondsPerField = seconds;
    }
    return &D_00731420;
}

/* The step that a scene adds if it has effects; made at the first call and destroyed at the end of the program. */
extern "C" SceneStep *effectStep_get()
{
    if (D_00731428 == 0) {
        D_00731430.vtable = EffectStep_vtable;
        D_00731428 = 1;
        atexit(effectStep_destroyAtExit);
    }
    return &D_00731430;
}

/* A loop over files; the constructor and the destructor are called by hand. */
struct PackedFileLoop : PackedFiles {
    void begin() { FileList_construct(this); }
    void end() { FileList_destruct(this); }
    s32 atEnd() { return FileList_atEnd(this); }
    const char *data() { return FileList_getData(this); }
    void next() { FileList_next(this); }
};

/* Called for the packs of the whole game ("static"), of a stage and of a costume. */
extern "C" void effects_loadPacks(const char *textures, const char *descriptions, const char *groupName)
{
    PackedFileLoop pictures;
    PackedFileLoop effects;
    s32 group = effectGroup_ofName(groupName);
    PackedFileManager *files = fileReader();

    pictures.begin();
    FileReader_listDirectory(files, &pictures, textures, D_006CDD38);      /* "eft" */
    for (; !pictures.atEnd(); pictures.next())
        effects_readTextures(pictures.data());
    pictures.end();
    effects.begin();
    FileReader_listDirectory(files, &effects, descriptions, D_006CDD40);   /* "eff" */
    for (; !effects.atEnd(); effects.next())
        effects_readPack(group, effects.data());
    effects.end();
}

/* Ends all effects of a group and deletes their descriptions; the textures go with them. */
extern "C" void effects_unloadPacks(const char *groupName)
{
    s32 group = effectGroup_ofName(groupName);
    RunningEffects_removeGroup(effects_slots, group);
    EfxLibrary_removeGroup(effects_library, group);
}

/* Sets the folder for effects_loadFile; the textures lie in "texture/" in it, or in "_common/texture/" up to four folders above.
 * Nothing calls it: left from the time when the effects were single files. */
extern "C" void effects_setFolder(const char *folder)
{
    SearchPath *path = EfxLibrary_effectPath(effects_library);
    SearchPath_clear(path);
    SearchPath_add(path, folder);
    SearchPath *textures = EfxLibrary_texturePath(effects_library);
    SearchPath_clear(textures);
    SearchPath_setBase(textures, folder);
    SearchPath_add(textures, D_006CDD48);
    SearchPath_add(textures, D_006CDD58);
    SearchPath_add(textures, D_006CDD70);
    SearchPath_add(textures, D_006CDD88);
    SearchPath_add(textures, D_006CDDA8);
}

/* Deletes what effects_loadFile has loaded. Nothing calls it. */
extern "C" void effects_unloadFiles()
{
    EfxLibrary_removeGroup(effects_library, EFFECTS_SINGLE);
}

/* ---- Effects for the whole picture ---- */

/* 0 at the times 0 and 1, and 1 in the middle. */
extern "C" f32 pulse_shape(f32 time)
{
    return (time - time * time) * 4.0f;
}

extern "C" void screenEffects_stop()
{
    screenGhost_timeLeft = 0.0f;
    cameraPunch_timeLeft = 0.0f;
    screenDarkness_timeLeft = 0.0f;
}

/* Called in each field in which the game does not stand still (EffectStep_update). */
extern "C" void screenEffects_update()
{
    screenGhost_update();
    cameraPunch_update();
    screenDarkness_update();
}

extern "C" void screenGhost_start(f32 duration, f32 strength)
{
    screenGhost_strength = strength;
    screenGhost_duration = duration;
    screenGhost_timeLeft = duration;
    screenGhost_color = 0x80808080;
    screenGhost_scale = 1.01f;
}

extern "C" void screenGhost_setColor(s64 color)
{
    screenGhost_color = color;
}

extern "C" void screenGhost_setRandomScale(f32 min, f32 max)
{
    screenGhost_scale = Random_float(&gameRandom, min, max);
}

extern "C" void cameraPunch_start(f32 duration, f32 forward, f32 angle)
{
    cameraPunch_duration = duration;
    cameraPunch_way = forward;
    cameraPunch_angle = angle;
    cameraPunch_timeLeft = duration;
}

/* Called in each field: moves the eye and widens the view until the middle of the duration, and then back. At the end both
 * values are the normal ones again. */
extern "C" void cameraPunch_update()
{
    if (cameraPunch_timeLeft != 0.0f) {
        Camera *camera = cameras_getCurrent();
        if (camera != 0) {
            f32 timeLeft = cameraPunch_timeLeft;
            timeLeft -= game_pictureTime;
            /* matching device: the duration is loaded beside the subtraction. */
            asm("" : "+f"(timeLeft) : "f"(cameraPunch_duration));
            timeLeft = timeLeft >? 0.0f;
            cameraPunch_timeLeft = timeLeft;
            f32 shape = pulse_shape(timeLeft / cameraPunch_duration);
            camera->forward = shape * cameraPunch_way;
            camera->fieldOfView = D_006E0328 + cameraPunch_angle * shape;
        }
    }
}

extern "C" void screenDarkness_start(f32 duration, f32 strength)
{
    if (duration != 0.0f) {
        screenDarkness_duration = duration;
        screenDarkness_timeLeft = duration;
        screenDarkness_strength = strength;
    }
}

extern "C" void screenDarkness_startAtPeak(f32 duration, f32 strength)
{
    if (duration != 0.0f) {
        screenDarkness_timeLeft = 0.5f;     /* right only for a duration of 0.5; probably meant was the duration itself */
        screenDarkness_duration = duration + duration;
        screenDarkness_strength = strength;
    }
}

extern "C" void screen_darken(f32 strength)
{
    screen_drawColor(0, 0, 0, (s32)(u64)(strength * 128.0f), BLEND_TAKE_AWAY);
}

/* Called when the player is hurt. */
extern "C" void screen_flashRed()
{
    screen_drawColor(0x80, 0x10, 0x1E, 0x3C, BLEND_ADD_ON);
}

extern "C" void screen_flashWhite()
{
    screen_drawColor(0x80, 0x80, 0x80, 0x20, BLEND_ADD_ON);
}

/* The end of the step that effectStep_get has made. */
extern "C" void effectStep_destroyAtExit()
{
    EffectStep_destruct(&D_00731430);
}

/* ---- Inline functions of the classes ---- */

/* The functions of PS2Customizer (EffectHost in effect_data.h). The third, which gives the memory for the heap of the running
 * effects, is a file of its own: src/cpp/0049/effect_static_buffer.cpp. */
extern "C" EffectGraphics *EffectHost_graphics(PS2Customizer *)
{
    return GameEffectGraphics_create();
}

extern "C" s32 EffectHost_heapSize(PS2Customizer *)
{
    return 0x20000;
}

extern "C" void EffectHost_release(PS2Customizer *, void *block)
{
    MemoryManager_free(block);
}

extern "C" void EffectStep_delete(SceneStep *self)
{
    self->vtable = SceneProcess_vtable;
    operator_delete(self);
}

extern "C" void EffectStep_destruct(SceneStep *self)
{
    self->vtable = SceneProcess_vtable;
}

/* Called in each frame: first the effects in the world, then those that belong to the screen. */
extern "C" void EffectStep_draw(SceneStep *)
{
    if (screen_isPictureDropped() == 0) {
        profiler_beginSection(D_006CDE58, 0x50E0B040);
        RunningEffects_follow(effects_slots);
        RunningEffects_draw(effects_slots, EFFECT_IN_WORLD);
        RunningEffects_draw(effects_slots, EFFECT_ON_SCREEN);
        profiler_endSection(D_006CDE58);
    }
}

/* Called in each field. */
extern "C" void EffectStep_update(SceneStep *)
{
    profiler_beginSection(D_006CDE68, 0x50E0B040);
    if ((D_00635548 ^ 1) != 0) {
        RunningEffects_update(effects_slots);
        screenEffects_update();
    }
    profiler_endSection(D_006CDE68);
}
