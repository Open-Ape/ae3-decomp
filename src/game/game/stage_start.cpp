/*
 * The screen before a stage, which says how many monkeys are to be caught, which boss waits or which time is to be beaten.
 * include/game/game/stage_start.h and docs/game/game/stage_start.md explain it.
 */
#include "game/game/stage_start.h"
#include "game/game/field.h"
#include "game/game/line_hit.h"
#include "game/game/world_info.h"
#include "game/screen/menu_keys.h"
#include "game/screen/sprite_layer.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef simd::Octaword Name;
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: the constant (0, 0, 0, 1) in its register. */
register Vec unit asm("vf0");

/* A name that the program holds ready with all its 32 letters. */
union NameConstant {
    char text[32];
    Name name;
};
#define CONSTANT(text) (*({ static const NameConstant constant = {text}; &constant.name; }))

struct DrawLayer;
struct SceneGroup;
struct SceneGroups;
struct LayoutFinder {};             /* finds a layout by its name; it has no members */

struct StageStartEmpty {
    ~StageStartEmpty() {}
};

struct DrawLayers {
    DrawLayer *layers[18];
};

enum {
    LAYER_SHADOWS = 10,             /* of DrawLayers */
    LAYER_PANELS = 15               /* of the sprites */
};

struct Matrix { u128 rows[4]; };

struct Actor {
    u8 unknown_000[0x180];

    Actor(void *scene, u128 position, u128 direction, Name model, const Name &name) throw();
    ~Actor() throw() { destruct(); }
    void destruct() throw() asm("Puppet_destruct");
};

extern "C" {
extern f32 game_pictureRate;                      /* frames in a second */
extern f32 game_pictureTime;                      /* seconds of this frame */
extern s32 language_current;                      /* the version of the game: 0 Japanese, 2 American, 4 to 8 European languages; 1, 3 and
                                             * 9 to 13 are probably their demos (demo_disc.h) */
extern u8 language_isEuropean;                       /* it is a European one (4 to 13) */
extern DrawLayers *renderContexts;
extern void *D_0064943C;                    /* the camera of the picture */
extern void *playerDataBuffer;                    /* the files that stay loaded with a stage */
extern PadInput pads_states[2];              /* what the controllers do in this frame */
extern LayoutFinder *boss_cutinLoader;            /* made by whoever needs it first */

void *_Znwj(u32);
void _ZdlPv(void *);
s32 strcmp(const char *, const char *) throw();
s32 strncmp(const char *, const char *, u32) throw();
Name Octaword_fromText(const char *) throw();

/* one float of a vector, and a matrix */
f32 simd_Vector_get(u128 vector, s32 lane);
u128 simd_Vector_with(u128 vector, s32 lane, f32 value);
void Matrix_construct(void *matrix);           /* the unit matrix */

/* memory and files */
void MemoryManager_pushGroup(const char *name);       /* begins a part of the memory */
void MemoryManager_popGroup();                       /* ends it */
void stageFiles_loadDirectory(const char *folder);     /* loads a folder and waits */
const char *stageFiles_getDirectory();                /* the folder */
void stageFiles_free();
const Name *playerModel_getShortName();
void StaticDataBuffer_load(void *file, const Name *name, s32);
void StaticDataBuffer_removeArchives(void *file);
void stageFiles_preload(const Name *area);       /* begins to read the files of an area while the game goes on */

/* ValueTable::getName, for a result that has its place already */
void ValueTable_getName(Name *result, ValueTable *values, const Name *key) asm("Variables_getText");

/* models with motions */
void Puppet_construct(Actor *self, void *scene, u128 position, u128 direction, const Name &model, const Name &name) throw();
void Puppet_attachModel(Actor *self, const Name &part);  /* puts a part on */
void Puppet_applyMotions(Actor *self);            /* hands its motions to the skeleton */
s32 Puppet_setMotion(Actor *self, const Name &motion, u8 again, s32 slot, f32 startTime);  /* 1: another motion than before */
f32 Puppet_getMotionLength(Actor *self, s32, s32 slot);      /* length of the motion */
Matrix *Puppet_getMatrix(Actor *self);         /* where it stands */
s32 Puppet_setMatrix(Actor *self, const Matrix *place);
void Puppet_preDraw(Actor *self);
void Puppet_draw(Actor *self);
void Puppet_update(Actor *self);
void SceneCamera_lookAt(void *camera, u128 position, u128 target, u128 down, f32);

/* what is drawn, in groups with lights of their own */
SceneGroups *getSceneManager();
void *SceneManager_create(SceneGroups *self, const Name *name);   /* makes a group */
void SceneManager_remove(SceneGroups *self, const Name *name);    /* deletes it */
void SceneManager_draw(SceneGroups *self);                      /* draws all */
SceneGroup *SceneManager_getFirst(SceneGroups *self);               /* the first one */
void Scene_preDraw(SceneGroup *self);
void Scene_update(SceneGroup *self);
void scene_loadFiles(const char *folder);     /* loads the models of a folder */
void sceneCollision_deleteAll();
void shadow_start(s32);                    /* begins the shadows */
void shadow_stop();
void shadow_draw(DrawLayer *layer);       /* draws them */
void stageWalls_build();                       /* builds the tree of the collision world */
SceneProcess *collisionStep_get();              /* the models of the folder */
SceneProcess *effectStep_get();              /* effects */

/* the wipe */
s32 screenFade_isBusy();                        /* it still moves */
void screenFade_toWhite(f32 seconds);            /* closes it in white */
void screenFade_fromLast(f32 seconds);            /* opens it */

/* sounds */
s32 sound_play(const Name &sound);       /* plays it; returns a handle */
void sound_stop(s32 sound, s32);         /* stops it */
s32 bgm_load(const char *music, s32);  /* loads a stream */
void bgm_play(s32 stream);             /* plays it */
void bgm_stop(s32 stream, u8);         /* these three end it */
void bgm_unload(s32 stream);
void bgm_kill(s32 stream);
void bgm_setVolume(s32 stream, f32 volume);
s32 SHandle_isAlive(s32 handle);              /* whether there is still an object with this handle */

/* the player's progress */
s32 gameProgress_isSurvival();                        /* the survival game */
s32 stage_countMonkeysToCatchByName(const StageInfo *stage);  /* monkeys that are still to be caught */
s32 stage_countMonkeys(const StageInfo *stage, u8);      /* monkeys of the stage */
s32 stage_countCaughtMonkeys(const StageInfo *stage, u8);      /* those that are caught */
s32 timeAttack_getBestTime(const StageInfo *stage);  /* best time of the time attack, 0: none */
s32 timeAttack_getMedal(const StageInfo *stage, s32 time);        /* TimeAttackMedal */

/* The first call makes the object, which nothing here uses; true deletes it. */
void *filmEffect_getInstance(s32 end);
void FilmEffect_show(void *, s32, s32, f32);

f32 getFrameScale();                        /* frames of a 60 Hz screen for each frame of the game */

/* layouts (window.h) */
const LayoutFile *LayoutFinder_find(LayoutFinder *self, const char *name, const char *archive, const char *file);
void Layout_visitPictures(Layout *self);           /* asks for each picture of the file, without effect */
void Layout_setFile(Layout *self, const LayoutFile *file);   /* makes the pictures */
void Layout_clear(Layout *self) throw();   /* deletes them */
void Layout_createSprites(Layout *self, s32 layer);
void Layout_setFlags(Layout *self, s32 flags);                /* sets bits of all pictures (PictureFlag) */
void Layout_clearFlags(Layout *self, s32 flags);                /* clears bits of all pictures */
void Layout_clearPictureFlags(Layout *self, s32 picture, u32 flags);   /* clears bits of one picture */
void Layout_setOpacity(Layout *self, f32 opacity, u8 scaled);
void Layout_setPictureOpacity(Layout *self, s32 picture, u8 scaled, f32 opacity);
void Layout_setTextureMode(Layout *self, s32 priority);
void Layout_setPriority(Layout *self, s32 blend);                /* probably: how the colors meet those behind (SpriteBlend) */
s32 Layout_findPictureOrFirst(Layout *self, const char *picture);       /* the number of a picture by its name */
void Layout_setFrame(Layout *self, f32 frame);                /* puts all pictures where the motion has them */
void Layout_setPictureFrame(Layout *self, s32 picture, f32 frame);   /* the same for one picture */
void Layout_setPictureTextureFrame(Layout *self, s32 picture, f32 frame);   /* the part of the texture only: a digit, a medal, a word */
void Layout_insetPictureTexture(Layout *self, s32 picture, f32, f32, f32, f32);

/* The time measurement. All three are empty in the finished game. */
void profiler_beginSection(const char *section, u32 color);
void profiler_endSection(const char *section);
void profiler_beginDrawing(const char *section, DrawLayer *layer, u32 color);

extern StageStartPlayer *stageStart_player;
extern StageStartEmpty *stageStart_empty;   /* nobody uses it */

/* Static variables of the steps. */
extern f32 stageStart_timeToEnd;
extern s8 stageStart_unusedPlaceA_isMade, stageStart_unusedPlaceB_isMade;
extern s8 stageStart_warpEye_isMade, stageStart_warpTarget_isMade;
extern s32 stageStart_warpFrames;           /* since the button */
extern f32 stageStart_warpProgress;         /* 0.0 to 1.0 */
extern f32 stageStart_musicVolume;
extern Vec stageStart_eyeAtWarp, stageStart_targetAtWarp;   /* the camera when the step begins */
extern f32 stageStart_unusedSpeed;          /* grows, but nobody reads it */
extern Vec stageStart_warpEye, stageStart_warpTarget;       /* and where it goes */
extern bool stageStart_wipeIsDue;           /* the wipe has not been closed yet */
extern s32 stageStart_waitedFrames;
extern s8 stageStart_firstEye_isMade, stageStart_nearEye_isMade, stageStart_firstTarget_isMade;
extern f32 stageStart_cameraProgress;       /* 0.0 to 1.0 */
extern Vec stageStart_firstEye, stageStart_nearEye;
extern u128 stageStart_firstTarget;

/* The names of the layouts, in the order of the panel's member `layouts`. */
extern const char *stageStart_normaLayouts[4];
extern const char *stageStart_clearedLayouts[4];
extern const char *stageStart_specterLayouts[5];
extern const char *stageStart_tomoLayouts[4];
extern const char *stageStart_whiteLayouts[3];
extern const char *stageStart_blueLayouts[3];
extern const char *stageStart_yellowLayouts[3];
extern const char *stageStart_pinkLayouts[3];
extern const char *stageStart_redLayouts[3];
}

inline void *operator new(u32, void *place) { return place; }

inline StageStartPlayer::StageStartPlayer() { StageStartPlayer_construct(this); }
inline StageStartPlayer::~StageStartPlayer() { delete actor; }
inline StageStartCamera::StageStartCamera() { StageStartCamera_construct(this); }
inline NormaPanel::NormaPanel() { NormaPanel_construct(this); }
inline NormaPanel::~NormaPanel() { NormaPanel_destruct(this); }
inline ClearedPanel::ClearedPanel() { ClearedPanel_construct(this); }
inline ClearedPanel::~ClearedPanel() { ClearedPanel_destruct(this); }
inline SpecterPanel::SpecterPanel() { SpecterPanel_construct(this); }
inline SpecterPanel::~SpecterPanel() { SpecterPanel_destruct(this); }
inline TomoPanel::TomoPanel() { TomoPanel_construct(this); }
inline TomoPanel::~TomoPanel() { TomoPanel_destruct(this); }
inline BossPanel::BossPanel() { BossPanel_construct(this); }
inline BossPanel::~BossPanel() { BossPanel_destruct(this); }

/* The pictures are deleted twice, by the panel and by the layout itself; the second time there are none left. */
static inline void deleteLayout(Layout *const &place)
{
    Layout_clear(place);
    Layout *layout = place;
    if (layout) {
        Layout_clear(layout);
        _ZdlPv(layout);
    }
}

inline SinglePanel::~SinglePanel() { deleteLayout(layout); }

/* ------------------------------------------------------------------------------------------------------------ what is seen */

/* (0, y, z, 0) */
static inline u128 makePlace(f32 y, f32 z)
{
    Words xy, zw;
    /* matching device: one ppacw joins the low words of two floats without a conversion. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(0.0f));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* (0, -1, 0, 0) */
static inline Vec downwards()
{
    Vec up, down;
    up = __builtin_mips5900_vsub(13, unit, unit, up);
    down = __builtin_mips5900_vsub(15, unit, unit, down);
    up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
    return __builtin_mips5900_vsub(15, down, up, down);
}

static inline void showPlayer(f32 warp)
{
    Vec down = downwards();
    StageStartCamera *camera = stageStart_camera;
    u128 target = camera->target.quad;
    SceneCamera_lookAt(D_0064943C, camera->place.quad, target, (u128)down, 0.0f);
    StageStartPlayer_update(stageStart_player, warp);
    StageStartPlayer *player = stageStart_player;
    Puppet_draw(player->actor);
    Puppet_update(player->actor);
}

/* The next frame of a panel that plays again and again. */
static inline void advance(SinglePanel *panel)
{
    if (panel->lastFrame <= panel->frame)
        panel->frame = 0.0f;
    else
        panel->frame += 1.0f;
}

/* matching device: read by a function, so that the comparisons with 8 and 7 stay two. */
static inline s32 getTitle() { return stageStart_title; }

/* matching device: always inline, as the original has it twice. */
static inline __attribute__((always_inline)) void showTitlePanel(bool timeAttack)
{
    if (getTitle() == TITLE_NORMAL) {
        if (timeAttack || stageStart_showsNorma) {
            NormaPanel_draw(stageStart_normaPanel);
            NormaPanel_step(stageStart_normaPanel);
        } else {
            ClearedPanel_draw(stageStart_clearedPanel);
            ClearedPanel_step(stageStart_clearedPanel);
        }
    } else if (getTitle() == TITLE_SPECTER_2 || getTitle() == TITLE_SPECTER) {
        SpecterPanel_draw(stageStart_specterPanel);
        SpecterPanel_step(stageStart_specterPanel);
    } else if (getTitle() == TITLE_BOSS_TOMO) {
        TomoPanel_draw(stageStart_tomoPanel);
        TomoPanel_step(stageStart_tomoPanel);
    } else {
        BossPanel_draw(stageStart_bossPanel);
        BossPanel_step(stageStart_bossPanel);
    }
}

extern "C" {

void stageStart_show(f32 warp)
{
    showPlayer(warp);
    if (stageStart_mode == GAME_MODE_NORMAL) {
        showTitlePanel(false);
        if (gameProgress_isSurvival()) {
            SinglePanel *panel = stageStart_survivalPanel;
            Layout_setFlags(panel->layout, PICTURE_SHOWN_ONCE);
            Layout_setFrame(panel->layout, panel->frame);
            advance(stageStart_survivalPanel);
        }
    } else if (stageStart_mode == GAME_MODE_TIME_ATTACK) {
        showTitlePanel(true);
        TimeAttackPanel_draw(stageStart_timeAttackPanel);
        advance(stageStart_timeAttackPanel);
    } else if (stageStart_mode == GAME_MODE_FILM) {
        FreePlayPanel_draw(stageStart_freePlayPanel);
        advance(stageStart_freePlayPanel);
    }
}

/* ---------------------------------------------------------------------------------------------------------------- the steps */

/* The scene ends in this frame (StageStartScene::update). The screen is white. */
void stageStart_finish()
{
    stageStart_hasEnded = true;
}

/* About 25 frames more behind the closed wipe. */
void stageStart_waitForEnd()
{
    StepRunner *steps = &stageStart_steps;

    if (!steps->begun) {
        stageStart_timeToEnd = 1.0f;
        steps->begun = true;
    }
    f32 zero = 0.0f;
    if (stageStart_timeToEnd <= zero) {
        StepRunner_change(steps, stageStart_finish);
        stageStart_timeToEnd = zero;
    }
    stageStart_timeToEnd = StepRunner_decrease(steps, stageStart_timeToEnd, 0.04f, zero);
    stageStart_show(zero);
}

static inline StepRunner *beginStep()
{
    if (!stageStart_steps.begun)
        stageStart_steps.begun = true;
    return &stageStart_steps;
}

void stageStart_beginEnd()
{
    StepRunner_change(beginStep(), stageStart_waitForEnd);
    stageStart_show(0.0f);
}

}

/* matching device: the places are copied as 128-bit numbers. */
static inline void copyPlace(Vec &to, const Vec &from) { (u128 &)to = (const u128 &)from; }

/* The point between two others: 0.0 is the first one, 1.0 the second one. */
static inline Vec blendPlaces(const Vec &from, const Vec &to, f32 share)
{
    Vec v;
    v = __builtin_mips5900_vsub(15, to, from, v);
    v = __builtin_mips5900_vmulf(15, v, share, v);
    return __builtin_mips5900_vadd(15, from, v, v);
}

/* Lets a panel fade out, while its title goes back to where it came from. */
template <typename Panel>
static inline void letDisappear(Panel *panel)
{
    if (panel) {
        panel->appears = false;
        panel->disappears = true;
    }
}

/* A name for one call. matching device: written through a union with letters, so that the copy keeps its place among the other
 * stores. */
struct NameCopy : Name {
    union Halves {
        char text[32];
        u128 parts[2];
    };

    NameCopy(const Name &source)
    {
        ((Halves *)this)->parts[0] = source.lo;
        ((Halves *)this)->parts[1] = source.hi;
    }
};

extern "C" {

/*
 * The player warps away. He turns to another motion, the panels go, and after half a second the camera and the player move at an
 * even speed (0.8 percent of the way for each frame of a 60 Hz screen). In the middle of the way the wipe closes and the music becomes quieter. When the wipe is closed the
 * next step follows.
 */
void stageStart_warp()
{
    if (!stageStart_unusedPlaceA_isMade)
        stageStart_unusedPlaceA_isMade = true;
    if (!stageStart_unusedPlaceB_isMade)
        stageStart_unusedPlaceB_isMade = true;
    if (!stageStart_warpEye_isMade) {
        stageStart_warpEye = (Vec)makePlace(38.0f, -300.1f);
        stageStart_warpEye_isMade = true;
    }
    if (!stageStart_warpTarget_isMade) {
        stageStart_warpTarget = (Vec)makePlace(0.0f, -975.1f);
        stageStart_warpTarget_isMade = true;
    }
    if (!stageStart_steps.begun) {
        stageStart_musicVolume = 1.0f;
        stageStart_unusedSpeed = 0.01f;
        stageStart_warpProgress = 0.0f;
        sound_play(NameCopy(CONSTANT("PC_VO_Stage_Select_Tenso2")));
        StageStartCamera *camera = stageStart_camera;
        stageStart_warpFrames = 0;
        copyPlace(stageStart_eyeAtWarp, (const Vec &)camera->place);
        copyPlace(stageStart_targetAtWarp, (const Vec &)camera->target);
        StageStartPlayer *player = stageStart_player;
        playerStatus.character == 0 ? Actor_startMotion(player->actor, NameCopy(CONSTANT("pl_b_nrm_for_s_02")), 0, true, 0.0f)
                                    : Actor_startMotion(player->actor, NameCopy(CONSTANT("pl_g_nrm_for_s_02")), 0, true, 0.0f);
        Actor_setMotionMode(player->actor, 0, 0);
        stageStart_wipeIsDue = true;
        letDisappear(stageStart_normaPanel);
        letDisappear(stageStart_clearedPanel);
        letDisappear(stageStart_specterPanel);
        letDisappear(stageStart_tomoPanel);
        letDisappear(stageStart_bossPanel);
        if (stageStart_timeAttackPanel) {
            stageStart_timeAttackPanel->active = false;
            stageStart_timeAttackPanel->disappears = true;
        }
        if (stageStart_freePlayPanel)
            stageStart_freePlayPanel->active = true;
        stageStart_steps.begun = true;
    }
    Vec eye = blendPlaces(stageStart_eyeAtWarp, stageStart_warpEye, stageStart_warpProgress);
    Vec target = blendPlaces(stageStart_targetAtWarp, stageStart_warpTarget, stageStart_warpProgress);
    stageStart_camera->place.quad = (u128)eye;
    stageStart_camera->target.quad = (u128)target;
    stageStart_show(stageStart_warpProgress);
    if (stageStart_warpFrames == 45) {
        Name sound = CONSTANT("COM2_SYS_Warp_in2");
        sound_play(sound);
    }
    if (++stageStart_warpFrames > 30) {
        if (!stageStart_wipeIsDue && !screenFade_isBusy()) {
            stageStart_warpProgress = 1.0f;
            StepRunner_change(&stageStart_steps, stageStart_beginEnd);
        } else {
            f32 step = (1.0f - stageStart_warpProgress) * 0.24f <? 0.008f;
#ifdef VERSION_SCPS_15096
            stageStart_warpProgress += step;
#else
            stageStart_warpProgress += step * getFrameScale();
#endif
        }
        stageStart_unusedSpeed *= 1.06f;
        if (stageStart_warpProgress >= 0.5f) {
            if (stageStart_wipeIsDue) {
                screenFade_toWhite(0.6f);
                stageStart_wipeIsDue = false;
            }
            stageStart_musicVolume -= game_pictureTime * 1.6666665f;
            /* matching device: a named zero stays the first operand of max.s. */
            f32 silence = 0.0f;
            bgm_setVolume(stageStart_music, silence >? stageStart_musicVolume);
        }
    }
}

/* Goes on after CIRCLE, CROSS or START, or by itself after eight seconds. Only START makes the sound "OK". */
void stageStart_waitForButton()
{
    Name sound;
    StepRunner *steps = &stageStart_steps;
    s32 timeIsOver;

    if (!steps->begun) {
        stageStart_waitedFrames = 0;
        steps->begun = true;
    }
    stageStart_show(0.0f);
    MenuKeys *keys = menuKeys;
    s32 pressed = (MenuKeys_get(keys, KEY_REPEAT_NONE) == MENU_KEY_START) | (MenuKeys_get(keys, KEY_REPEAT_NONE) == MENU_KEY_ACCEPT);
    timeIsOver = game_pictureRate * 8.0f <= (f32)stageStart_waitedFrames++;
    if (pressed | timeIsOver) {
        if (pads_states[0].pressed & PAD_START) {
            sound = CONSTANT("COM3_NSYS_OK");
            sound_play(sound);
        }
        StepRunner_change(steps, stageStart_warp);
    }
}

/* By reference, so that the compiler does not end the function with a jump. */
static inline void changeStep(const Step &next) { StepRunner_change(&stageStart_steps, next); }

/* The first step: the wipe opens and the camera draws back by 66 units, until the player is in the picture. Each frame takes a tenth of the
 * rest, but 0.016 of the way at most. */
void stageStart_moveCameraIn()
{
    if (!stageStart_firstEye_isMade) {
        stageStart_firstEye = (Vec)makePlace(38.0f, 260.2f);
        stageStart_firstEye_isMade = true;
    }
    if (!stageStart_nearEye_isMade) {
        stageStart_nearEye = (Vec)makePlace(38.0f, 326.2f);
        stageStart_nearEye_isMade = true;
    }
    if (!stageStart_firstTarget_isMade) {
        stageStart_firstTarget = makePlace(-240.0f, -975.1f);
        stageStart_firstTarget_isMade = true;
    }
    if (!stageStart_steps.begun) {
        stageStart_cameraProgress = 0.0f;
        screenFade_fromLast(1.0f);
        stageStart_steps.begun = true;
    }
    Vec way = __builtin_mips5900_vsub(15, stageStart_nearEye, stageStart_firstEye, way);
    way = __builtin_mips5900_vmulf(15, way, stageStart_cameraProgress, way);
    Vec eye = __builtin_mips5900_vadd(15, stageStart_firstEye, way, eye);
    if (!(stageStart_cameraProgress >= 0.997999966f)) {
        stageStart_camera->place.quad = (u128)eye;
        stageStart_camera->target.quad = stageStart_firstTarget;
    }
    showPlayer(0.0f);
    stageStart_show(0.0f);
    if (stageStart_cameraProgress >= 0.997999966f) {
        stageStart_cameraProgress = 1.0f;
        changeStep(stageStart_waitForButton);
    } else {
        stageStart_cameraProgress += (1.0f - stageStart_cameraProgress) * 0.1f <? 0.016f;
    }
}

Scene *createStageStartScene(const Name *area, s32 mode)
{
    return new StageStartScene(*area, mode);
}

/* The initialiser of this file, as the compiler makes it: stageStart_steps lives as long as the program. */
void stageStart_initStatics(s32 init, s32 priority)
{
    s32 other = priority ^ 0xFFFF;
    if ((other | (init ^ 1)) == 0) {
        stageStart_music = 0;
        StepRunner_construct(&stageStart_steps);
    }
    if ((other | init) == 0)
        StepRunner_destruct(&stageStart_steps);
}

void stageStart_runInitStatics()
{
    stageStart_initStatics(1, 0xFFFF);
}

void stageStart_destroyStatics()
{
    stageStart_initStatics(0, 0xFFFF);
}

/* --------------------------------------------------------------------------------------------------------------- the player */

void Actor_startMotion(Actor *self, const Name &motion, s32 slot, u8 applies, f32 startTime)
{
    if (Puppet_setMotion(self, motion, false, slot, startTime) != 0) {
        if (applies)
            Puppet_applyMotions(self);
    }
    Puppet_getMotionLength(self, 0, slot);
}

/* The two motions of an actor, as far as this file knows them. */
struct ActorMotions {
    u8 unknown_000[0xD8];
    struct {
        u8 unknown_00[0x18];
        u8 mode;                    /* 0x18 */
        u8 unknown_19[0x4C - 0x19];
    } slots[2];
};

void Actor_setMotionMode(Actor *self, u8 mode, u32 slot)
{
    if (slot < 2)
        ((ActorMotions *)self)->slots[slot].mode = mode;
}

/* One float of a vector. */
struct Lane {
    u128 *vector;
    s32 lane;
};

}

/* Sets one float of a vector. matching device: each use has its own place on the stack. */
static inline void setLane(Lane &place, u128 *vector, s32 lane, f32 value)
{
    place.vector = vector;
    place.lane = lane;
    *vector = simd_Vector_with(*place.vector, place.lane, value);
}

extern "C" {

/* Puts the player at his place. While he warps (0.0 to 1.0) he goes 1000 units into the picture. The two
 * angles go round from pi to -pi; nothing here reads them. */
void StageStartPlayer_update(StageStartPlayer *self, f32 warp)
{
    Matrix place;
    Lane x, y, z;
    Matrix_construct(&place);
    place = *Puppet_getMatrix(self->actor);
    setLane(x, &place.rows[3], 0, -6.0f);
    setLane(y, &place.rows[3], 1, 31.0f);
    setLane(z, &place.rows[3], 2, 296.0f - warp * 1000.0f);
    Puppet_preDraw(self->actor);
    Puppet_setMatrix(self->actor, &place);
    if (self->angle1 >= 3.14f)
        self->angle1 = -3.14f;
    else
        self->angle1 += 0.03f;
    if (self->angle2 >= 3.14f)
        self->angle2 = -3.14f;
    else if (self->angle2 < 0.0f)
        self->angle2 += 0.02f;
    else
        self->angle2 += 0.06f;
}

}

/* --------------------------------------------------------------------------------------------------------------- the panels */

/* Shows a layout in this frame. By reference: the original reads the pointer again after the call. */
static inline void showLayout(Layout *const &layout, const f32 &frame)
{
    Layout_setFlags(layout, PICTURE_SHOWN_ONCE);
    Layout_setFrame(layout, frame);
}

/* Gives one picture the part of its texture that a frame of the motion has: frame n is the digit n, frame 10 a line. A macro, because
 * the original calculates the digit after it has searched the picture. */
#define SET_DIGIT(layout, picture, digit) Layout_setPictureTextureFrame(layout, Layout_findPictureOrFirst(layout, picture), (f32)(digit))

static inline void hidePicture(Layout *const &layout, const char *picture)
{
    Layout_clearPictureFlags(layout, Layout_findPictureOrFirst(layout, picture), PICTURE_SHOWN | PICTURE_SHOWN_ONCE);
}

/* The opacity grows by 8.6 percent or falls by 8.7 percent in each frame. */
template <typename Panel>
static inline void updateOpacity(Panel *self)
{
    if (self->appears) {
        self->opacity = self->opacity * 1.086f;
        if (self->opacity >= 1.0f)
            self->opacity = 1.0f;
    } else if (self->disappears) {
        self->opacity = self->opacity * 0.913f;
        if (self->opacity <= 0.0f)
            self->opacity = 0.0f;
    }
}

/* The layout ui_norma_ape: the head of a monkey, and "caught / all". A tens digit of 0 is not shown.
 * matching device: a macro, so that it is not a call and its texts keep their place among the constants. */
#define SHOW_MONKEY_COUNT(self) \
    Layout_setFlags(self->layouts[3], PICTURE_SHOWN_ONCE); \
    Layout_setPictureFrame(self->layouts[3], Layout_findPictureOrFirst(self->layouts[3], "jnt_Saru|ss_saru1:saru"), self->frames[3]); \
    hidePicture(self->layouts[3], "num_f_0"); \
    hidePicture(self->layouts[3], "num_r_0"); \
    hidePicture(self->layouts[3], "specter"); \
    if (stageStart_caughtCount / 10 == 0) \
        hidePicture(self->layouts[3], "num_f_1"); \
    else \
        SET_DIGIT(self->layouts[3], "num_f_1", stageStart_caughtCount / 10); \
    SET_DIGIT(self->layouts[3], "num_f_2", stageStart_caughtCount % 10); \
    if (stageStart_monkeyCount / 10 == 0) { \
        SET_DIGIT(self->layouts[3], "num_r_1", stageStart_monkeyCount % 10); \
        hidePicture(self->layouts[3], "num_r_2"); \
    } else { \
        SET_DIGIT(self->layouts[3], "num_r_1", stageStart_monkeyCount / 10); \
        SET_DIGIT(self->layouts[3], "num_r_2", stageStart_monkeyCount % 10); \
    }

/* The picture "tukamaero" ("catch!") has one text for a single monkey and one for several. Only the languages of the later versions
 * need it. */
static inline void setTitleWord(Layout *const &layout)
{
    if (stageStart_norma >= 2)
        Layout_setPictureTextureFrame(layout, Layout_findPictureOrFirst(layout, "tukamaero"), 0.0f);
    else
        Layout_setPictureTextureFrame(layout, Layout_findPictureOrFirst(layout, "tukamaero"), 1.0f);
}

extern "C" {

void NormaPanel_draw(NormaPanel *self)
{
#ifndef VERSION_SCPS_15096
    s32 isAmerican;
    s32 isAmericanDemo;
#endif

    if ((self->appears | self->disappears) != 0)
        showLayout(self->layouts[0], self->frames[0]);
    if (!self->appears & !self->disappears)
        showLayout(self->layouts[1], self->frames[1]);
    showLayout(self->layouts[2], self->frames[2]);
    if (stageStart_norma / 10 == 0)
        hidePicture(self->layouts[2], "num10");
    else
        SET_DIGIT(self->layouts[2], "num10", stageStart_norma / 10);
    SET_DIGIT(self->layouts[2], "num01", stageStart_norma % 10);
#ifndef VERSION_SCPS_15096
    isAmerican = language_current == 2;
    isAmericanDemo = language_current == 3;
    if (isAmerican | isAmericanDemo | language_isEuropean) {
        setTitleWord(self->layouts[0]);
        setTitleWord(self->layouts[1]);
    }
#endif
    SHOW_MONKEY_COUNT(self)
    updateOpacity(self);
    Layout_setOpacity(self->layouts[2], self->opacity, false);
    Layout_setOpacity(self->layouts[3], self->opacity, false);
}

}

/* One frame of the first layout: forwards while the panel appears, backwards at double speed while it disappears. */
template <typename Panel>
static inline void stepTitle(Panel *self)
{
    if (self->appears) {
        if (self->lastFrames[0] <= self->frames[0]) {
            self->frames[0] = self->lastFrames[0];
            self->appears = false;
        } else {
            self->frames[0] += 1.0f;
        }
    } else if (self->disappears) {
        if (self->frames[0] <= 2.0f)
            self->frames[0] = 0.0f;
        else
            self->frames[0] -= 2.0f;
    }
}

/* One frame of a layout that plays again and again. */
template <typename Panel>
static inline void stepLoop(Panel *self, s32 i)
{
    if (self->lastFrames[i] <= self->frames[i])
        self->frames[i] = 0.0f;
    else
        self->frames[i] += 1.0f;
}

extern "C" {

/* As the other panels, with two sounds: one while the number rolls, from frame 60 of the title on, and one when it has stopped. */
void NormaPanel_step(NormaPanel *self)
{
    Name sound;

    if (self->appears) {
        if ((s32)self->frames[0] >= 60 && !self->rollSoundPlays) {
            sound = CONSTANT("COM3_TextRoll_LP");
            self->rollSound = sound_play(sound);
            self->rollSoundPlays = true;
        }
        f32 last = self->lastFrames[0];
        f32 frame = self->frames[0];
        if (last <= frame) {
            self->frames[0] = last;
            self->appears = false;
        } else {
            self->frames[0] = frame + 1.0f;
        }
    } else if (self->disappears) {
        if (self->rollSoundPlays) {
            sound_stop(self->rollSound, 1);
            self->rollSoundPlays = false;
        }
        if (self->frames[0] <= 2.0f)
            self->frames[0] = 0.0f;
        else
            self->frames[0] = self->frames[0] - 2.0f;
    }
    if (!self->appears & !self->disappears) {
        if (self->rollSoundPlays) {
            sound_stop(self->rollSound, 1);
            self->rollSoundPlays = false;
        }
        if (self->frames[1] >= 8.0f && !self->finishSoundPlayed) {
            sound = CONSTANT("COM3_TextRoll_finish");
            sound_play(sound);
            self->finishSoundPlayed = true;
        }
        stepLoop(self, 1);
    }
    if (self->lastFrames[2] <= self->frames[2]) {
        if (self->numberRounds > 0) {
            self->frames[2] = 0.0f;
            self->numberRounds--;
        } else {
            self->frames[2] = self->lastFrames[2];
        }
    } else {
        self->frames[2] = self->frames[2] + 1.0f;
    }
    stepLoop(self, 3);
}

/* The layout ui_norma_cleared_add is only seen when all monkeys of this stage are caught and "round2" is the newest stage. */
void ClearedPanel_draw(ClearedPanel *self)
{
    Name progress, result, key;

    if ((self->appears | self->disappears) != 0)
        showLayout(self->layouts[0], self->frames[0]);
    if (!self->appears & !self->disappears)
        showLayout(self->layouts[1], self->frames[1]);
    if (stageStart_norma == 0) {
        ValueTable *values = getGameValues();
        key = CONSTANT("stage_progress");
        ValueTable_getName(&result, values, &key);
        progress = result;
        if (strcmp((const char *)&progress, "round2") == 0)
            showLayout(self->layouts[2], self->frames[2]);
    }
    SHOW_MONKEY_COUNT(self)
    updateOpacity(self);
    Layout_setOpacity(self->layouts[2], self->opacity, false);
    Layout_setOpacity(self->layouts[3], self->opacity, false);
}

void ClearedPanel_step(ClearedPanel *self)
{
    stepTitle(self);
    if (!self->appears & !self->disappears)
        stepLoop(self, 1);
    stepLoop(self, 2);
    stepLoop(self, 3);
}

void SpecterPanel_draw(SpecterPanel *self)
{
    if ((self->appears | self->disappears) != 0)
        showLayout(self->layouts[0], self->frames[0]);
    if (!self->appears & !self->disappears)
        showLayout(self->layouts[1], self->frames[1]);
    showLayout(self->layouts[2], self->frames[2]);
    showLayout(self->layouts[3], self->frames[3]);
    showLayout(self->layouts[4], self->frames[4]);
    updateOpacity(self);
    Layout_setOpacity(self->layouts[2], self->opacity, false);
    Layout_setOpacity(self->layouts[3], self->opacity, false);
    Layout_setOpacity(self->layouts[4], self->opacity, false);
    Layout_setPictureTextureFrame(self->layouts[0], Layout_findPictureOrFirst(self->layouts[0], "s_title2"), 0.0f);
    Layout_setPictureTextureFrame(self->layouts[1], Layout_findPictureOrFirst(self->layouts[1], "s_title2"), 0.0f);
}

void SpecterPanel_step(SpecterPanel *self)
{
    stepTitle(self);
    if (!self->appears & !self->disappears)
        stepLoop(self, 1);
    stepLoop(self, 2);
    stepLoop(self, 3);
    stepLoop(self, 4);
}

void TomoPanel_draw(TomoPanel *self)
{
    if ((self->appears | self->disappears) != 0)
        showLayout(self->layouts[0], self->frames[0]);
    if (!self->appears & !self->disappears)
        showLayout(self->layouts[1], self->frames[1]);
    showLayout(self->layouts[2], self->frames[2]);
    showLayout(self->layouts[3], self->frames[3]);
    updateOpacity(self);
    Layout_setOpacity(self->layouts[2], self->opacity, false);
    Layout_setOpacity(self->layouts[3], self->opacity, false);
}

void TomoPanel_step(TomoPanel *self)
{
    stepTitle(self);
    if (!self->appears & !self->disappears)
        stepLoop(self, 1);
    stepLoop(self, 2);
    stepLoop(self, 3);
}

void BossPanel_draw(BossPanel *self)
{
    if ((self->appears | self->disappears) != 0)
        showLayout(self->layouts[0], self->frames[0]);
    if (!self->appears & !self->disappears)
        showLayout(self->layouts[1], self->frames[1]);
    showLayout(self->layouts[2], self->frames[2]);
    updateOpacity(self);
    Layout_setOpacity(self->layouts[2], self->opacity, false);
}

void BossPanel_step(BossPanel *self)
{
    stepTitle(self);
    if (!self->appears & !self->disappears)
        stepLoop(self, 1);
    stepLoop(self, 2);
}

/* The best time with its medal, and the goal with its medal (the next better one, or gold again), as minutes, seconds and tenths. Without a medal the best time is
 * five lines, even if there is one. The times are hundredths of a second. */
void TimeAttackPanel_draw(FadingPanel *self)
{
    showLayout(self->layout, self->frame);
    if (stageStart_bestMedal < MEDAL_NONE) {
        SET_DIGIT(self->layout, "bestcupicon", stageStart_bestMedal);
        SET_DIGIT(self->layout, "bestcupnum4", (stageStart_bestTime % 100) / 10);
        SET_DIGIT(self->layout, "bestcupnum3", ((stageStart_bestTime / 100) % 60) % 10);
        SET_DIGIT(self->layout, "bestcupnum2", ((stageStart_bestTime / 100) % 60) / 10);
        SET_DIGIT(self->layout, "bestcupnum1", ((stageStart_bestTime / 6000) % 60) % 10);
        SET_DIGIT(self->layout, "bestcupnum0", ((stageStart_bestTime / 6000) % 60) / 10);
    } else {
        hidePicture(self->layout, "bestcupicon");
        Layout_setPictureTextureFrame(self->layout, Layout_findPictureOrFirst(self->layout, "bestcupnum0"), 10.0f);
        Layout_setPictureTextureFrame(self->layout, Layout_findPictureOrFirst(self->layout, "bestcupnum1"), 10.0f);
        Layout_setPictureTextureFrame(self->layout, Layout_findPictureOrFirst(self->layout, "bestcupnum2"), 10.0f);
        Layout_setPictureTextureFrame(self->layout, Layout_findPictureOrFirst(self->layout, "bestcupnum3"), 10.0f);
        Layout_setPictureTextureFrame(self->layout, Layout_findPictureOrFirst(self->layout, "bestcupnum4"), 10.0f);
    }
    SET_DIGIT(self->layout, "cupicon", stageStart_goalMedal);
    SET_DIGIT(self->layout, "cupnum4", (stageStart_goalTime % 100) / 10);
    SET_DIGIT(self->layout, "cupnum3", ((stageStart_goalTime / 100) % 60) % 10);
    SET_DIGIT(self->layout, "cupnum2", ((stageStart_goalTime / 100) % 60) / 10);
    SET_DIGIT(self->layout, "cupnum1", ((stageStart_goalTime / 6000) % 60) % 10);
    SET_DIGIT(self->layout, "cupnum0", ((stageStart_goalTime / 6000) % 60) / 10);
    if (self->active) {
        self->opacity = self->opacity * 1.086f;
        if (self->opacity >= 1.0f)
            self->opacity = 1.0f;
    } else if (self->disappears) {
        self->opacity = self->opacity * 0.913f;
        if (self->opacity <= 0.0f)
            self->opacity = 0.0f;
    }
    Layout_setOpacity(self->layout, self->opacity, false);
    Layout_setPictureOpacity(self->layout, Layout_findPictureOrFirst(self->layout, "timeattacktitle"), false, 1.0f);
}

/* After the button the words "press start" fade out. */
void FreePlayPanel_draw(FadingPanel *self)
{
    showLayout(self->layout, self->frame);
    if (self->active) {
        Layout_setPictureOpacity(self->layout, Layout_findPictureOrFirst(self->layout, "ui_title_start:pressStart"), false, self->opacity);
        f32 opacity = self->opacity * 0.86f;
        self->opacity = opacity;
        if (opacity <= 0.0f)
            self->opacity = 0.0f;
    }
}

}

/* ------------------------------------------------------------------------------------------------------------ the processes */

void StageStartFrameBegin::begin()
{
    profiler_beginSection("fieldProc", 0x80000080);
    profiler_beginDrawing("fieldProc", renderContexts->layers[LAYER_SHADOWS], 0x80000080);
}

void StageStartFrameBegin::update()
{
    profiler_beginSection("update", 0x80000080);
    collisionWorld_clear();
}

void StageStartFrameBegin::draw()
{
    profiler_beginSection("draw", 0x80000080);
    SceneManager_draw(getSceneManager());
}

void StageStartFrameBegin::interact()
{
    profiler_beginSection("interact", 0x80000080);
}

void StageStartFrameBegin::step()
{
    profiler_beginSection("step", 0x80000080);
}

void StageStartFrameBegin::end()
{
    profiler_endSection("fieldProc");
}

void StageStartMenu::update() {}

/* The steps work here, not in step(): they place the camera and the layouts, and the sprites are drawn right behind them. */
void StageStartMenu::draw()
{
    StepRunner_run(&stageStart_steps);
    spriteLayers_draw();
}

void StageStartMenu::step() {}

void StageStartFrameEnd::update()
{
    stageWalls_build();
    profiler_endSection("update");
}

void StageStartFrameEnd::draw()
{
    shadow_draw(renderContexts->layers[LAYER_SHADOWS]);
    profiler_endSection("draw");
}

void StageStartFrameEnd::interact()
{
    profiler_endSection("interact");
}

void StageStartFrameEnd::step()
{
    profiler_endSection("step");
}

/* --------------------------------------------------------------------------------------------------------------- the scene */

static inline bool isNamed(const Name &a, const Name &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

/* The title by the name of the stage. matching device: always inline, as the original has it twice. */
static inline __attribute__((always_inline)) void chooseTitle(const char *stage)
{
    if (!strncmp(stage, "boss1", 5))
        stageStart_title = TITLE_BOSS_WHITE;
    else if (!strncmp(stage, "boss2", 5))
        stageStart_title = TITLE_BOSS_BLUE;
    else if (!strncmp(stage, "boss3", 5))
        stageStart_title = TITLE_BOSS_YELLOW;
    else if (!strncmp(stage, "boss4", 5))
        stageStart_title = TITLE_BOSS_PINK;
    else if (!strncmp(stage, "boss5", 5))
        stageStart_title = TITLE_BOSS_RED;
    else if (!strncmp(stage, "boss6", 5))
        stageStart_title = TITLE_BOSS_TOMO;
    else if (!strncmp(stage, "specter", 7))
        stageStart_title = TITLE_SPECTER;
    else
        stageStart_title = TITLE_NORMAL;
}

/* Makes the panel for the title. A normal stage shows the number that is still to be caught if it is the newest stage, or if no monkey of it has been
 * caught, and always in the time attack and the survival game; otherwise it is done already ("cleared"). */
static inline __attribute__((always_inline)) void makeTitlePanel(bool timeAttack, StageInfo *stage, Name *progress)
{
    if (stageStart_title == TITLE_NORMAL) {
        if (timeAttack) {
            stageStart_normaPanel = new NormaPanel;
        } else {
            if (gameProgress_isSurvival()) {
                stageStart_showsNorma = true;
            } else {
                /* matching device: use the stage address directly as the second argument. */
                register const char *name asm("a1") = (const char *)stage;
                if (!strcmp((const char *)progress, name) || !stageStart_caughtCount)
                    stageStart_showsNorma = true;
                else
                    stageStart_showsNorma = false;
            }
            if (stageStart_showsNorma)
                stageStart_normaPanel = new NormaPanel;
            else
                stageStart_clearedPanel = new ClearedPanel;
        }
    } else if (stageStart_title == TITLE_SPECTER_2) {
        /* matching device: two cases, so that the comparisons with 8 and 7 stay two. */
        stageStart_specterPanel = new SpecterPanel;
    } else if (stageStart_title == TITLE_SPECTER) {
        stageStart_specterPanel = new SpecterPanel;
    } else if (stageStart_title == TITLE_BOSS_TOMO) {
        stageStart_tomoPanel = new TomoPanel;
    } else {
        stageStart_bossPanel = new BossPanel;
    }
}

/* Loads the layout of a panel that has only one. matching device: always inline, as the original has it three times. */
static inline __attribute__((always_inline)) void loadSingle(SinglePanel *panel, const char *name)
{
    Layout *layout = new Layout;
    panel->layout = layout;
    if (!boss_cutinLoader)
        boss_cutinLoader = new LayoutFinder;
    LayoutFinder *finder = boss_cutinLoader;
    Layout_setFile(layout, LayoutFinder_find(finder, name, "/etc/norma", "ui_norma"));
    Layout_createSprites(layout, LAYER_PANELS);
    Layout_clearFlags(panel->layout, PICTURE_SHOWN | PICTURE_SHOWN_ONCE);
    Layout_setTextureMode(panel->layout, 5);
    Layout_visitPictures(panel->layout);
    panel->lastFrame = panel->layout->file->length - 1.0f;
    panel->frame = 0.0f;
}

/*
 * Notes in the table of the game which stage is entered, loads the pictures, finds out what the panels have to say and makes them,
 * starts the music, and begins to read the files of the stage.
 *
 * Values: "stage_last_entered" and "next_stage_choice" get the name of the stage. When it is the newest stage,
 * "stage_progress_entered" gets it too. "round2" counts as "specter2" there.
 */
void StageStartScene::begin()
{
    /* matching device: the name's address comes from a second copy of the pointer. */
    StageStartScene *input = this;
    StageStartScene *self = this;
    Name *areaName = &input->area;
    Name current, lookup, key, query;
    MemoryManager_pushGroup("Norma");
    /* matching device: the table stays in s1 while the area is searched. */
    register ValueTable *values asm("s1") = getGameValues();
    StageInfo *entered = findArea(areaName)->stage;
    current = CONSTANT("stage_last_entered");
    values->setName(current, entered->name);
    lookup = CONSTANT("stage_progress");
    ValueTable_getName(&current, values, &lookup);
    if (isNamed(current, lookup = CONSTANT("round2"))) {
        key = CONSTANT("specter2");
        current = key;
    }
    if (isNamed(entered->name, current)) {
        key = CONSTANT("stage_progress_entered");
        values->setName(key, current);
    }
    key = CONSTANT("next_stage_choice");
    values->setName(key, entered->name);
    key = CONSTANT("default");
    SceneManager_create(getSceneManager(), &key);
    stageFiles_loadDirectory("/etc/norma");
    void *stageFile = playerDataBuffer;
    StaticDataBuffer_load(stageFile, playerModel_getShortName(), 0);
    collisionWorld_create(false);
    scene_loadFiles(stageFiles_getDirectory());
    shadow_start(0);
    ProcessList_add(&self->processes, &self->frameBegin);
    ProcessList_add(&self->processes, collisionStep_get());
    ProcessList_add(&self->processes, &self->menu);
    ProcessList_add(&self->processes, effectStep_get());
    ProcessList_add(&self->processes, &self->frameEnd);
    spriteLayers_create(LAYER_BG, 16, 32);
    spriteLayers_create(LAYER_PANELS, 16, 32);
    StepRunner_start(&stageStart_steps, stageStart_moveCameraIn);
    stageStart_area = self->area;
    stageStart_hasEnded = false;
    filmEffect_getInstance(false);
    FilmEffect_show(filmEffect_getInstance(false), 0, 1, 0.4f);

    StageInfo *stage = findArea(areaName)->stage;
    stageStart_norma = stage_countMonkeysToCatchByName(stage);
    stageStart_monkeyCount = stage_countMonkeys(stage, 0);
    stageStart_caughtCount = stage_countCaughtMonkeys(stage, 0);
    stageStart_bestMedal = MEDAL_NONE;
    stageStart_bestTime = 0;
    stageStart_goalTime = 1500;
    stageStart_goalMedal = MEDAL_BRONZE;
    stageStart_mode = self->mode;
    const char *stageName = (const char *)stage;
    switch (stageStart_mode) {
    case GAME_MODE_NORMAL:
        chooseTitle(stageName);
        values = getGameValues();
        query = CONSTANT("stage_progress");
        ValueTable_getName(&lookup, values, &query);
        key = lookup;
        /* Two stages in which Specter waits only as long as they are the newest ones. */
        if ((!strcmp((const char *)&key, "tomo")) & (!strcmp(stageName, "tomo")))
            stageStart_title = TITLE_SPECTER;
        if ((!strcmp((const char *)&key, "space")) & (!strcmp(stageName, "space")))
            stageStart_title = TITLE_SPECTER;
        break;
    case GAME_MODE_TIME_ATTACK:
        stageStart_title = TITLE_NORMAL;
        chooseTitle(stageName);
        stageStart_bestTime = timeAttack_getBestTime(stage);
        if (stageStart_bestTime == 0)
            stageStart_bestMedal = MEDAL_NONE;
        else
            stageStart_bestMedal = timeAttack_getMedal(stage, stageStart_bestTime);
        stageStart_norma = findArea(areaName)->stage->trialNorma;
        stageStart_goalMedal = (stageStart_bestMedal - 1) >? 0;
        stageStart_goalTime = (&findArea(areaName)->stage->trialGold)[stageStart_goalMedal];
        break;
    case GAME_MODE_FILM:
        stageStart_title = TITLE_NORMAL;
        break;
    }

    stageStart_empty = new StageStartEmpty;
    stageStart_player = new StageStartPlayer;
    stageStart_camera = new StageStartCamera;
    stageStart_normaPanel = 0;
    stageStart_clearedPanel = 0;
    stageStart_specterPanel = 0;
    stageStart_tomoPanel = 0;
    stageStart_bossPanel = 0;
    stageStart_timeAttackPanel = 0;
    stageStart_freePlayPanel = 0;
    stageStart_survivalPanel = 0;

    if (stageStart_mode == GAME_MODE_NORMAL) {
        makeTitlePanel(false, stage, &key);
        if (gameProgress_isSurvival()) {
            SinglePanel *panel = new SinglePanel;
            loadSingle(panel, "ui_norma_survival");
            stageStart_survivalPanel = panel;
        }
    } else if (stageStart_mode == GAME_MODE_TIME_ATTACK) {
        makeTitlePanel(true, stage, &key);
        FadingPanel *panel = new FadingPanel;
        loadSingle(panel, "ui_norma_tatck");
        s32 picture = Layout_findPictureOrFirst(panel->layout, "timeattacktitle");
        Layout_insetPictureTexture(panel->layout, picture, 0.0f, 1.0f, 0.0f, 0.0f);
        panel->frame = 0.0f;
        panel->active = true;
        panel->disappears = false;
        panel->opacity = 0.001f;
        stageStart_timeAttackPanel = panel;
    } else if (stageStart_mode == GAME_MODE_FILM) {
        FadingPanel *panel = new FadingPanel;
        loadSingle(panel, "ui_norma_freeplay");
        panel->active = false;
        panel->opacity = 1.0f;
        stageStart_freePlayPanel = panel;
    }
    stageStart_music = bgm_load("j_2", 1);
    bgm_play(stageStart_music);
    stageFiles_preload(&self->area);
}

/* Deletes everything and the music. The files that stageFiles_preload has begun to read stay for the next scene. */
s32 StageStartScene::end()
{
    filmEffect_getInstance(true);
    delete stageStart_empty;
    delete stageStart_player;
    delete stageStart_camera;
    delete stageStart_normaPanel;
    delete stageStart_clearedPanel;
    delete stageStart_specterPanel;
    delete stageStart_tomoPanel;
    delete stageStart_bossPanel;
    delete stageStart_timeAttackPanel;
    delete stageStart_freePlayPanel;
    delete stageStart_survivalPanel;
    if ((u8)SHandle_isAlive(stageStart_music)) {
        bgm_stop(stageStart_music, 0);
        bgm_unload(stageStart_music);
        bgm_kill(stageStart_music);
    }
    spriteLayers_delete(LAYER_BG);
    spriteLayers_delete(LAYER_PANELS);
    StepRunner_stop(&stageStart_steps);
    sceneCollision_deleteAll();
    shadow_stop();
    collisionWorld_delete();
    StaticDataBuffer_removeArchives(playerDataBuffer);
    stageFiles_free();
    Name group = CONSTANT("default");
    SceneManager_remove(getSceneManager(), &group);
    MemoryManager_popGroup();
    return SCENE_END_NEXT_FRAME;
}

/* The six passes of the processes. After the last step the scene of the stage follows. */
Scene *StageStartScene::update()
{
    ProcessList *list = &processes;
    ProcessList_begin(list);
    ProcessList_update(list);
    ProcessList_draw(list);
    ProcessList_interact(list);
    ProcessList_step(list);
    ProcessList_end(list);
    if (stageStart_hasEnded) {
        stageStart_hasEnded = false;
        return createStageScene(&area, mode);
    }
    Scene_preDraw(SceneManager_getFirst(getSceneManager()));
    Scene_update(SceneManager_getFirst(getSceneManager()));
    return 0;
}

/* ------------------------------------------------------------------------------------------------- constructors, destructors */

inline StageStartScene::StageStartScene(const Name &firstArea, s32 gameMode) : area(firstArea), mode((GameMode)gameMode) {}

inline Actor::Actor(void *scene, u128 position, u128 direction, Name model, const Name &name) throw()
{
    Puppet_construct(this, scene, position, direction, model, name);
}

/* matching device: one ppacw joins the low words of two floats without a conversion. */
static inline u128 pair(f32 high, f32 low)
{
    u128 lanes;
    __asm__("ppacw %0,%1,%2" : "=r"(lanes) : "r"(high), "r"(low));
    return lanes;
}

static inline u128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy = pair(y, x);
    u128 zw = pair(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* (0, 0, -1, 0) */
static inline u128 backwards()
{
    /* matching device: v and zero start unset; the masks together write every lane. */
    Vec v, zero;
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    v = __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
    zero = __builtin_mips5900_vsub(15, unit, unit, zero);
    return (u128)__builtin_mips5900_vsub(15, zero, v, zero);
}

static inline Name toName(const char *text) { return Octaword_fromText(text); }

static inline Actor *createActor(const Name &model)
{
    return new Actor(0, makeVector(0.0f, 0.0f, 0.0f, 1.0f), backwards(), model, toName(""));
}

static inline void startMotion(Actor *actor, const Name &source)
{
    NameCopy motion = source;
    if (Puppet_setMotion(actor, motion, false, 0, 1.0f))
        Puppet_applyMotions(actor);
    Puppet_getMotionLength(actor, 0, 0);
}

/* One float of a vector, which can be set and read. */
struct VectorLane {
    u128 *vector;
    s32 lane;

    VectorLane(simd::Vector &v, s32 i) : vector(&v.quad), lane(i) {}
    f32 get() const { return simd_Vector_get(*vector, lane); }
    const VectorLane &operator=(f32 value) const
    {
        u128 *v = vector;
        *v = simd_Vector_with(*v, lane, value);
        return *this;
    }
    const VectorLane &operator=(const VectorLane &other) const { return *this = other.get(); }
};

extern "C" {

/* Makes the boy or the girl, who floats from the beginning (motion ..._for_s_01). */
void StageStartPlayer_construct(StageStartPlayer *self) throw()
{
    Matrix_construct(self->unusedMatrix);
    if (!playerStatus.character) {
        static const NameConstant boy = {"pl_b_nrm"}, boyMotion = {"pl_b_nrm_for_s_01"};
        Actor *actor = createActor(boy.name);
        self->actor = actor;
        startMotion(actor, boyMotion.name);
    } else {
        static const NameConstant girl = {"pl_g_nrm"}, girlSkirt = {"pl_g_nrm_skirt"},
                                  girlMotion = {"pl_g_nrm_for_s_01"};
        Actor *actor = createActor(girl.name);
        self->actor = actor;
        {
            Name part = girlSkirt.name;
            Puppet_attachModel(self->actor, part);
        }
        startMotion(self->actor, girlMotion.name);
    }
    VectorLane(self->unusedPlace, 0) = VectorLane(self->unusedPlace, 1) = VectorLane(self->unusedPlace, 2) = 0.0f;
    self->angle1 = 0.0f;
    self->angle2 = 0.0f;
    self->unknown_2C = 0.0f;
    self->unknown_74 = 0.0f;
    self->unknown_78 = 0.01f;
    self->unknown_28 = false;
    self->unknown_70 = 0;
}


}

/* The one object that finds layouts by name in a directory; it is made at the first call. */
static inline LayoutFinder *getLayoutFinder()
{
    if (!boss_cutinLoader)
        boss_cutinLoader = new LayoutFinder;
    return boss_cutinLoader;
}

/* Loads one layout of a panel from the file ui_norma. It is hidden until it is shown.
 * matching device: a macro, and the distance is added before the address of the panel. */
#define LOAD_LAYOUT(self, i, names) \
    u32 distance = i * 4; \
    Layout **place = (Layout **)(distance + (u32)self); \
    Layout *layout = new Layout; \
    *place = layout; \
    Layout_setFile(layout, LayoutFinder_find(getLayoutFinder(), names[i], "/etc/norma", "ui_norma")); \
    Layout_createSprites(layout, LAYER_PANELS); \
    Layout_clearFlags(*place, PICTURE_SHOWN | PICTURE_SHOWN_ONCE); \
    Layout_setTextureMode(*place, 5); \
    Layout_visitPictures(*place); \
    self->lastFrames[i] = (*place)->file->length - 1.0f; \
    self->frames[i] = 0.0f;

extern "C" {

void NormaPanel_construct(NormaPanel *self) throw()
{
    self->rollSound = 0;
    for (s32 i = 0; i < 4; ++i) {
        LOAD_LAYOUT(self, i, stageStart_normaLayouts)
        Layout_visitPictures(*place);
    }
    Layout_insetPictureTexture(self->layouts[3], Layout_findPictureOrFirst(self->layouts[3], "jnt_Saru|ss_saru1:saru"), 0.0f, 1.0f, 0.0f, 0.0f);
    self->numberRounds = 6;
    NormaPanel_reset(self);
}

void NormaPanel_destruct(NormaPanel *self) throw()
{
    for (s32 i = 0; i < 4; i++)
        deleteLayout(self->layouts[i]);
}

/* The motions begin anew. The first opacity is not 0, because it grows by a factor. */
void NormaPanel_reset(NormaPanel *self)
{
    for (s32 i = 0; i < 4; i++)
        self->frames[i] = 0.0f;
    self->finishSoundPlayed = false;
    self->appears = true;
    self->disappears = false;
    self->rollSoundPlays = false;
    self->opacity = 0.001f;
}

void ClearedPanel_construct(ClearedPanel *self) throw()
{
    for (s32 i = 0; i < 4; ++i) {
        LOAD_LAYOUT(self, i, stageStart_clearedLayouts)
    }
    for (s32 i = 0; i < 4; ++i)
        self->frames[i] = 0.0f;
    self->appears = true;
    self->disappears = false;
    self->opacity = 0.001f;
}

void ClearedPanel_destruct(ClearedPanel *self) throw()
{
    for (s32 i = 0; i < 4; i++)
        deleteLayout(self->layouts[i]);
}

void SpecterPanel_destruct(SpecterPanel *self) throw()
{
    for (s32 i = 0; i < 5; i++)
        deleteLayout(self->layouts[i]);
}

void TomoPanel_construct(TomoPanel *self) throw()
{
    for (s32 i = 0; i < 4; ++i) {
        LOAD_LAYOUT(self, i, stageStart_tomoLayouts)
    }
    for (s32 i = 0; i < 4; ++i)
        self->frames[i] = 0.0f;
    self->appears = true;
    self->disappears = false;
    self->opacity = 0.001f;
}

void TomoPanel_destruct(TomoPanel *self) throw()
{
    for (s32 i = 0; i < 4; i++)
        deleteLayout(self->layouts[i]);
}

}

/* matching device: a macro, so that the compiler does not join the five calls. */
#define LOAD_PICTURES(place, name) { \
    Layout *layout = place; \
    if (boss_cutinLoader == 0) \
    boss_cutinLoader = new LayoutFinder; \
    LayoutFinder *finder = boss_cutinLoader; \
    Layout_setFile(layout, LayoutFinder_find(finder, name, "/etc/norma", "ui_norma")); \
    Layout_createSprites(layout, LAYER_PANELS); }

extern "C" {

void BossPanel_construct(BossPanel *self) throw()
{
    for (s32 i = 0; i < 3; i++) {
        self->layouts[i] = new Layout;
        switch (stageStart_title) {
        case TITLE_BOSS_WHITE:
            LOAD_PICTURES(self->layouts[i], stageStart_whiteLayouts[i]);
            break;
        case TITLE_BOSS_BLUE:
            LOAD_PICTURES(self->layouts[i], stageStart_blueLayouts[i]);
            break;
        case TITLE_BOSS_YELLOW:
            LOAD_PICTURES(self->layouts[i], stageStart_yellowLayouts[i]);
            break;
        case TITLE_BOSS_PINK:
            LOAD_PICTURES(self->layouts[i], stageStart_pinkLayouts[i]);
            break;
        case TITLE_BOSS_RED:
            LOAD_PICTURES(self->layouts[i], stageStart_redLayouts[i]);
            break;
        }
        Layout_clearFlags(self->layouts[i], PICTURE_SHOWN | PICTURE_SHOWN_ONCE);
        Layout_setTextureMode(self->layouts[i], 5);
        Layout_visitPictures(self->layouts[i]);
        self->lastFrames[i] = self->layouts[i]->file->length - 1.0f;
        self->frames[i] = 0.0f;
    }
    for (s32 i = 0; i < 3; i++)
        self->frames[i] = 0.0f;
    self->appears = true;
    self->disappears = false;
    self->opacity = 0.001f;
}

void BossPanel_destruct(BossPanel *self) throw()
{
    for (s32 i = 0; i < 3; i++)
        deleteLayout(self->layouts[i]);
}

}
