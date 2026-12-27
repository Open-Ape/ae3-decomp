#ifndef GAME_MENUS_STAGE_CLEAR_INTERNAL_H
#define GAME_MENUS_STAGE_CLEAR_INTERNAL_H

/* What the sources of the scene after a stage share: its variables, functions of other files, and small helpers. */

#include "demo_disc.h"
#include "game/menus/player_status.h"
#include "game/menus/stage_clear.h"

enum { CLEAR_LAYER = 17 };          /* the layer of sprites */

struct ClearPlace;

/* One of the four numbers of a place: place[1] is y. */
struct ClearLane {
    ClearPlace *const place;
    const s32 index;

    ClearLane(ClearPlace *place_, s32 index_) : place(place_), index(index_) {}
    operator f32() const;
    void operator=(f32 value) const;
};

/* A place or a direction in the world. */
struct ClearPlace {
    u128 quad;

    ClearLane operator[](s32 index) { return ClearLane(this, index); }
};

/* The model of Aki, "npc_aki". Only what the steps use is known. */
struct ClearModel {
    u8 pad00[0x40];
    ClearPlace position;            /* 0x40 */
    u8 pad50[0xAC - 0x50];
    bool unknown_AC;                /* false */
    u8 padAD[0xF0 - 0xAD];
    bool unknown_F0;                /* false when her motion begins */
    u8 padF1[0x180 - 0xF1];
};

struct LayoutLoader { u8 unused; };
struct FileManager;

extern "C" {
extern UiStep stageClear_step;
extern StageMonkeyCount stageClear_monkeys;
extern s32 stageClear_occasion;     /* stageClear_monkeys.occasion */
extern StageClearTime stageClear_time;
extern s32 stageClear_medal;        /* stageClear_time.medal */

/* the pictures; null in the version that does not use them */
extern ShrinkingPicture *stageClear_lastPicture;
extern StageClearBackground *stageClear_background;
extern ClearAnimation *stageClear_noise;        /* "ui_clear_noise": the noise before a television has found the programme */
extern ClearAnimation *stageClear_liveSign;     /* "ui_clear_live" */
extern ClearAnimation *stageClear_title;        /* "ui_clear_title" */
extern ClearMonkeyPicture *stageClear_monkeyPicture;
extern CaughtPanel *stageClear_caughtPanel;
extern ClearAnimation *stageClear_timeTitle;    /* "ui_clear_tatck_title" */
extern ClearPrize *stageClear_prize;
extern ClearTimePanel *stageClear_timePanel;
extern ClearCommentPanel *stageClear_comment;

extern bool stageClear_isDone;
extern s32 stageClear_music;        /* handle; "j_7" in the second round, otherwise "j_6" */
extern s32 stageClear_kind;         /* StageClearKind */
extern s32 stageClear_boss;         /* 1 to 5: the stages boss1 to boss5; 6: specter1 or specter2; otherwise 0, also for boss6 */
extern f32 stageClear_motionLength; /* of Aki's motion; not read */
extern s32 stageClear_voice;        /* handle of the stream with what Aki says */
extern bool stageClear_isRecord;    /* the time is better than the saved one */
extern ClearPlace stageClear_prologueEye, stageClear_prologueTarget; /* the camera after "zero" */
extern ClearPlace stageClear_cameraEye, stageClear_cameraTarget;     /* and after all other stages */
extern ClearModel *stageClear_aki;
extern s32 D_0064943C;              /* the camera of the game */

/* frames since the start of a step */
extern s32 stageClear_closingFrames, stageClear_timeFadeFrames, stageClear_fadeFrames;

/* static variables of the steps, each with a flag that it is made */
extern s8 stageClear_loadTargetMade, stageClear_loadEyeMade, stageClear_noiseSoundMade;
extern ClearPlace stageClear_loadTarget, stageClear_loadEye;
extern s32 stageClear_noiseSound;       /* handle */
extern bool stageClear_noiseSoundPlays;
extern s32 stageClear_noiseFrames;
extern s32 D_0073B740;                  /* only set to 0 */

extern const void *StageClearScene_vtable[];
extern const void *Scene_vtable[];        /* the table of GameScene */
/* made by whoever needs it first. matching device: weak, so that the compiler fills the slot behind a branch with its load */
extern LayoutLoader *boss_cutinLoader __attribute__((weak));

void *_Znwj(u32);
void _ZdlPv(void *);
s32 sprintf(char *, const char *, ...);
f32 atan2f(f32, f32);

GameScene *StageClearScene_createNext(StageClearScene *self);
void StageClearBackground_construct(StageClearBackground *self, const ClearName &stage) throw();
f32 stageClear_angleBetween(f32 x1, f32 z1, f32 x2, f32 z2);

/* steps (parts.h) */
void StepRunner_construct(UiStep *);           /* constructor */
void StepRunner_destruct(UiStep *);           /* destructor */
void StepRunner_run(UiStep *);
void StepRunner_change(UiStep *, void (*)());
void StepRunner_stop(UiStep *);

/* layouts and sprites (parts.h) */
UiLayout::UiLayoutData *LayoutFinder_find(LayoutLoader *, const char *name, const char *path, const char *node);
void Layout_visitPictures(UiLayout *);         /* sets it to the start (probably) */
void Layout_setFile(UiLayout *, UiLayout::UiLayoutData *);
void Layout_clear(UiLayout *);
void Layout_createSprites(UiLayout *, s32 layer);
void Layout_setFlags(UiLayout *, s32 flags);
void Layout_clearFlags(UiLayout *, s32 flags);
void Layout_clearPictureFlags(UiLayout *, s32 part, s32 flags);
void Layout_setTextureMode(UiLayout *, s32 mode);
void Layout_setPriority(UiLayout *, s32 priority);
void Layout_setPicturePriority(UiLayout *, s32 part, s32 priority);
s32 Layout_findPictureOrFirst(UiLayout *, const char *part);
void Layout_setFrame(UiLayout *, f32 time);
void Layout_setPictureFrame(UiLayout *, s32 part, f32 time);     /* all animations of one part */
void Layout_setTextureFrame(UiLayout *, f32 time);               /* the piece of the texture */
void Layout_setPictureTextureFrame(UiLayout *, s32 part, f32 time);     /* the same for one part */
void spriteLayers_create(s32 layer, s32 textures, s32 sprites);
void spriteLayers_delete(s32 layer);
s32 spriteLayers_addTexture(s32 layer, const char *texture);
s32 spriteLayers_findTexture(s32 layer, const char *texture);
UiSprite *spriteLayers_newSprite(s32 layer);
void spriteLayers_draw();                   /* draws all layers of sprites */
void Sprite_setRect(UiSprite *, f32 left, f32 top, f32 right, f32 bottom);
void Sprite_setTexture(UiSprite *, s32 texture, s32, s32);
void Sprite_setPriority(UiSprite *, s32 priority, u8);

u128 simd_Vector_with(u128 vector, s32 lane, f32 value);    /* the vector with one other number */
void SceneCamera_lookAt(s32 camera, u128 eye, u128 target, u128 up, f32);
void SceneCamera_setAngle(s32 camera, f32 degrees);            /* the angle that it sees (probably) */
s32 sound_play(const simd::Octaword *sound);         /* plays a sound by its name; returns a handle */
void sound_stop(s32 sound, s32);                     /* ends it */
LayoutLoader *getLayoutFinder();                          /* getLoader() as a function */

/* fades, music, model, memory, files, scenes */
void screenFade_fromLast(f32 seconds);        /* fades the picture in */
void bgm_setVolume(s32 music, f32 volume);
void bgm_stop(s32 music, s32);
void bgm_unload(s32 music);
void bgm_kill(s32 music);
s32 SHandle_isAlive(s32 handle);          /* is the object still there? */
void Puppet_destruct(ClearModel *);       /* destructor */
void MemoryManager_popGroup();                   /* closes the memory pool of the scene */
void PackDirectory_destruct(ClearArchive *);     /* closes the archive */
void *getTexDb();
void TexDb_remove(void *, const char *texture, s32); /* frees a texture by its name */
FileManager *fileReader();
s32 FileReader_free(FileManager *, const char *path); /* frees a file */
void sceneCollision_deleteAll();
void stageFiles_free();
void *getSceneManager();
void SceneManager_remove(void *, simd::Octaword *name);
void SceneManager_draw(void *);
s32 strcmp(const char *, const char *) throw();
void MemoryManager_pushGroup(const char *pool) throw();                   /* opens a memory pool */
void SceneManager_create(void *, const simd::Octaword &name) throw();
void stageFiles_loadDirectory(const char *folder) throw();
void PackDirectory_construct(void *archive, const char *path) throw();    /* opens an archive */
void scene_loadFiles(ClearArchive *) throw();
void StepRunner_start(UiStep *, void (*)()) throw();               /* the first step */
s32 bgm_load(const char *music, s32) throw();              /* loads music; returns a handle */
void bgm_play(s32 music) throw();                          /* and starts it */
s32 FileReader_getDefaultAllocator(FileManager *);
s32 FileReader_load(FileManager *, const char *path, s32, s32);   /* loads a file; returns a handle */
s32 TexDb_add(void *, const char *texture, s32 file, s32);

/* the state of the game and what the player has done */
extern PlayerStatus playerStatus;
s32 gameProgress_isSurvival() throw();
s32 gameProgress_hasCaughtAllMonkeys();
s32 gameMode_isTimeAttack() throw();
s32 stageTime_getHundredths() throw();
s32 timeAttack_getMedal(const simd::Octaword *stage, s32 hundredths) throw();     /* the medal for this time */
s32 timeAttack_getBestTime(const simd::Octaword *stage) throw();                     /* the best time, or 0 */
void timeAttack_setBestTime(const simd::Octaword *stage, s32 hundredths) throw();    /* sets it */
void StageMonkeyList_construct(struct StageMonkeyList *, const simd::Octaword *stage) throw();
void *getGameValues() throw();          /* the named values that are saved with the game */
void playStatus_endStage();
s32 Variables_getNumber(void *, const simd::Octaword &name) throw();
void Variables_getText(simd::Octaword *result, void *, const simd::Octaword &name);
void Variables_setNumber(void *, const simd::Octaword &name, s32 value) throw();
void Variables_setText(void *, const simd::Octaword &name, const simd::Octaword &value);
void PlayerStatus_setPellets(PlayerStatus *, s32 kind, s32 count);        /* ammunition */

/* scenes */
GameScene *SecretScene_create(const char *);
GameScene *createStageScene(const simd::Octaword *stage, s32);
GameScene *MpegDemoScene_create(const simd::Octaword &stage, s32, s32);
GameScene *createStageStartScene(s32 name, s32);
void strDemo_getForStageClear(simd::Octaword *film, const simd::Octaword *stage);  /* the film after a stage, or an empty name */
GameScene *StrDemoScene_create(simd::Octaword *film, s32);
s32 simd_matchesPattern(u128 name, u128 start); /* is it the same, but for the zeros in `start`? */
}

inline ClearLane::operator f32() const
{
    u128 shifted;
    /* matching device: the bytes are moved with the shift register, whose delay needs the three empty instructions. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(place->quad));
    f32 value;
    /* matching device: the low word is read as a number. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
    return value;
}

inline void ClearLane::operator=(f32 value) const
{
    place->quad = simd_Vector_with(place->quad, index, value);
}

/* A name as a constant; each use makes a constant of its own. */
#define CLEAR_NAME(text) (*({ static const ClearName name = {text}; &name; }))
#define NAME(text) (CLEAR_NAME(text).name)

static inline LayoutLoader *getLoader()
{
    if (!boss_cutinLoader)
        boss_cutinLoader = new LayoutLoader;
    return boss_cutinLoader;
}

static inline UiLayout *newLayout()
{
    UiLayout *layout = (UiLayout *)_Znwj(sizeof(UiLayout));
    layout->data = 0;
    layout->parts = 0;
    layout->partData = 0;
    layout->pad0C[0] = 0;
    layout->pad0C[1] = 0;
    layout->pad0C[2] = 0;
    return layout;
}

/* Loads a layout into `slot`; nothing of it is drawn yet. */
#define LOAD_CLEAR_LAYOUT(slot, name)                                                                       \
    do {                                                                                                    \
        UiLayout *made = newLayout();                                                                       \
        slot = made;                                                                                        \
        Layout_setFile(made, LayoutFinder_find(getLoader(), name, "/etc/stageclear", "ui_stageclear"));          \
        Layout_createSprites(made, CLEAR_LAYER);                                                                   \
        Layout_clearFlags(slot, SPRITE_SHOWN);                                                                  \
        Layout_setTextureMode(slot, 5);                                                                             \
    } while (0)

/* Frees the pictures twice; the second time there are none left. */
static inline void freeLayout(UiLayout *&layout)
{
    Layout_clear(layout);
    UiLayout *freed = layout;
    if (freed) {
        Layout_clear(freed);
        _ZdlPv(freed);
    }
}

template <class T>
static inline void deleteAnimation(T *animation)
{
    if (animation) {
        freeLayout(animation->layout);
        _ZdlPv(animation);
    }
}

/* Draws a layout in this frame. */
static inline void draw(ClearAnimation *animation)
{
    Layout_setFlags(animation->layout, SPRITE_ONCE);
    Layout_setFrame(animation->layout, animation->time);
}

/* The comment comes without a medal or with a new record; a medal without a record shows none. */
static inline void drawComment(ClearCommentPanel *comment)
{
    bool isRecord = stageClear_isRecord;
    if (comment->medal >= MEDAL_NONE || isRecord)
        draw(comment);
}

/* One frame further; at the end it begins again. */
static inline void loop(ClearAnimation *animation)
{
    if (animation->end <= animation->time)
        animation->time = 0.0f;
    else
        animation->time += 1.0f;
}

/* The same, but at the end it stays there. */
static inline void playOnce(ClearAnimation *animation)
{
    animation->time = animation->end <= animation->time ? animation->end : animation->time + 1.0f;
}

/* matching device: the compiler has no pattern for these two instructions. */
static inline f32 maximum(f32 a, f32 b)
{
    f32 result;
    asm("max.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

static inline f32 minimum(f32 a, f32 b)
{
    f32 result;
    asm("min.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

typedef int Words __attribute__((vector_size(16)));

static inline Words packPair(f32 high, f32 low)
{
    Words pair;
    /* matching device: pack two numbers without a way over the stack. */
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(high), "r"(low));
    return pair;
}

static inline u128 pack(f32 x, f32 y, f32 z, f32 w)
{
    Words high = packPair(w, z);
    Words low = packPair(y, x);
    return (u128)__builtin_mips5900_ppacw(high, low);
}

#endif
