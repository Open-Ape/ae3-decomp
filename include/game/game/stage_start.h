#ifndef GAME_GAME_STAGE_START_H
#define GAME_GAME_STAGE_START_H

/*
 * The screen before a stage: the player floats in front of the camera, and a panel says what is to be done, how many monkeys
 * are to be caught ("norma"), which boss waits, or which time is to be beaten. While it is seen, the files of the stage are read.
 * After a button, or after eight seconds, the player warps away and the scene of the stage follows (createStageScene).
 *
 * The scene is made of a list of processes, like the field. What is seen goes through steps (StepRunner in window.h):
 *
 *   stageStart_moveCameraIn -> stageStart_waitForButton -> stageStart_warp -> stageStart_beginEnd -> stageStart_waitForEnd ->
 *   stageStart_finish
 *
 * C++ only.
 */

#include "game/game/play_status.h"
#include "game/game/scene.h"
#include "game/screen/window.h"

struct Actor;

/* What the panel is about. It follows from the name of the stage. */
enum StageStartTitle {
    TITLE_NORMAL = 0,               /* number of monkeys that are still to be caught */
    TITLE_BOSS_WHITE = 1,           /* "boss1" */
    TITLE_BOSS_BLUE = 2,
    TITLE_BOSS_YELLOW = 3,
    TITLE_BOSS_PINK = 4,
    TITLE_BOSS_RED = 5,             /* "boss5" */
    TITLE_BOSS_TOMO = 6,            /* "boss6" */
    TITLE_SPECTER = 7,              /* "specter...", and the stages "tomo" and "space" while they are the newest ones */
    TITLE_SPECTER_2 = 8             /* the same panel; nothing sets it */
};

/* The medals of the time attack, as the pictures and the times are numbered. */
enum TimeAttackMedal {
    MEDAL_GOLD = 0,
    MEDAL_SILVER = 1,
    MEDAL_BRONZE = 2,
    MEDAL_NONE = 3
};

/* The model of the player. */
struct StageStartPlayer {
    Actor *actor;                   /* 0x00 */
    simd::Vector unusedPlace;       /* 0x10: from here on nothing is known to be read, except the two angles by those who count them */
    f32 angle1, angle2;             /* 0x20: grow in every frame and go round from pi to -pi */
    bool unknown_28;
    f32 unknown_2C;
    simd::Vector unusedMatrix[4];   /* 0x30 */
    s32 unknown_70;
    f32 unknown_74, unknown_78;

    StageStartPlayer();
    ~StageStartPlayer();
};                                  /* 0x80 */

struct StageStartCamera {
    simd::Vector place;             /* 0x00 */
    simd::Vector target;            /* 0x10: where it looks */
    f32 unknown_20, unknown_24;     /* only set */

    StageStartCamera();
    ~StageStartCamera() {}
};                                  /* 0x30 */

/*
 * The panels. Each is a group of layouts (window.h) with a motion of their own; frames[i] is the present frame of layouts[i]. The
 * first layout is the title that comes in. It plays once while `appears` is true. Then the second one, the title that stays,
 * takes its place and plays again and again, as the others do from the beginning.
 *
 * When the player warps away, `disappears` is set: the first layout plays backwards at double speed, and the panel fades out.
 */

/* "Catch n monkeys". Shown in the newest stage, in one where no monkey has been caught yet, in the survival game and in the time attack. */
struct NormaPanel {
    Layout *layouts[4];             /* 0x00: title that comes in, title, number to catch, monkeys caught and all */
    f32 lastFrames[4];              /* 0x10 */
    f32 frames[4];                  /* 0x20 */
    s32 numberRounds;               /* 0x30: how often the motion of the number begins again before it stands still */
    bool appears, disappears;       /* 0x34 */
    f32 opacity;                    /* 0x38: 0 to 1, of the numbers */
    bool rollSoundPlays;            /* 0x3C */
    bool finishSoundPlayed;         /* 0x3D */
    s32 rollSound;                  /* 0x40: handle */

    NormaPanel();
    ~NormaPanel();
};                                  /* 0x44 */

/* An earlier stage, where some monkeys are caught already: "cleared" and how many. */
struct ClearedPanel {
    Layout *layouts[4];             /* 0x00: title that comes in, title, an addition, monkeys caught and all */
    f32 lastFrames[4];              /* 0x10 */
    f32 frames[4];                  /* 0x20 */
    bool appears, disappears;       /* 0x30 */
    f32 opacity;                    /* 0x34 */

    ClearedPanel();
    ~ClearedPanel();
};                                  /* 0x38 */

struct SpecterPanel {
    Layout *layouts[5];             /* 0x00: title that comes in, title, frame, face, an addition */
    f32 lastFrames[5];              /* 0x14 */
    f32 frames[5];                  /* 0x28 */
    bool appears, disappears;       /* 0x3C */
    f32 opacity;                    /* 0x40 */

    SpecterPanel();
    ~SpecterPanel();
};                                  /* 0x44 */

/* The boss of the stage "boss6", which the game calls "tomo". */
struct TomoPanel {
    Layout *layouts[4];             /* 0x00: title that comes in, title, frame, face */
    f32 lastFrames[4];              /* 0x10 */
    f32 frames[4];                  /* 0x20 */
    bool appears, disappears;       /* 0x30 */
    f32 opacity;                    /* 0x34 */

    TomoPanel();
    ~TomoPanel();
};                                  /* 0x38 */

/* The five monkeys with a color. stageStart_title says which one. */
struct BossPanel {
    Layout *layouts[4];             /* 0x00: title that comes in, title, an addition; the fourth is not used */
    f32 lastFrames[4];              /* 0x10 */
    f32 frames[4];                  /* 0x20 */
    bool appears, disappears;       /* 0x30 */
    f32 opacity;                    /* 0x34 */

    BossPanel();
    ~BossPanel();
};                                  /* 0x38 */

/* A panel of one layout that plays again and again: the survival game, beside one of the others. */
struct SinglePanel {
    Layout *layout;                 /* 0x00 */
    s32 unknown_04;
    f32 lastFrame;                  /* 0x08 */
    f32 frame;                      /* 0x0C */

    ~SinglePanel();
};                                  /* 0x10 */

/* The time attack (best time and next goal, beside one of the others), and the making of a film (alone). */
struct FadingPanel : SinglePanel {
    bool active;                    /* 0x10: time attack: it appears. Film: the player has warped away, the words "press start" fade out */
    bool disappears;                /* 0x11 */
    f32 opacity;                    /* 0x14 */
};                                  /* 0x18 */

/* The first process of the scene: opens the sections of the time measurement, empties the collision world and draws the models. */
struct StageStartFrameBegin : SceneProcess {
    virtual ~StageStartFrameBegin() {}
    virtual void begin();
    virtual void end();
    virtual void update();
    virtual void draw();
    virtual void interact();
    virtual void step();
};

/* Everything that this file shows: the present step runs while the scene is drawn. */
struct StageStartMenu : SceneProcess {
    virtual ~StageStartMenu() {}
    virtual void update();
    virtual void draw();
    virtual void step();
};

/* The last process: builds the collision world, draws the shadows and closes the sections. */
struct StageStartFrameEnd : SceneProcess {
    virtual ~StageStartFrameEnd() {}
    virtual void update();
    virtual void draw();
    virtual void interact();
    virtual void step();
};

struct StageStartScene : Scene {
    simd::Octaword area;            /* 0x10: where the stage begins */
    GameMode mode;                  /* 0x30: for the stage */
    s32 unknown_34;
    ProcessList processes;          /* 0x38 */
    StageStartFrameBegin frameBegin;    /* 0x3C */
    StageStartMenu menu;            /* 0x40 */
    StageStartFrameEnd frameEnd;    /* 0x44 */

    StageStartScene(const simd::Octaword &firstArea, s32 gameMode);
    virtual void begin();
    virtual s32 end();
    virtual Scene *update();
    virtual ~StageStartScene() {}
};                                  /* 0x50 */

extern "C" {
/* The scene for a stage: its name (or that of its first area) and a GameMode. */
Scene *createStageStartScene(const simd::Octaword *area, s32 mode);

/* The steps. Each is called once per frame until it names the next one. */
void stageStart_moveCameraIn();
void stageStart_waitForButton();
void stageStart_warp();
void stageStart_beginEnd();
void stageStart_waitForEnd();
void stageStart_finish();
/* What all steps show. warp: 0.0 the player is there, 1.0 he is gone. */
void stageStart_show(f32 warp);

/* Begins a motion of an actor in one of his two slots, unless it runs already. applies: also hands it to the skeleton at once.
 * startTime: where the motion begins. The monkeys use it as well (PathSequencePlayer_start, PathSequencePlayer_update). */
void Actor_startMotion(Actor *self, const simd::Octaword &motion, s32 slot, u8 applies, f32 startTime);
void Actor_setMotionMode(Actor *self, u8 mode, u32 slot);

void StageStartPlayer_construct(StageStartPlayer *self) throw();
void StageStartPlayer_update(StageStartPlayer *self, f32 warp);
void StageStartCamera_construct(StageStartCamera *self) throw();

/* draw shows the layouts in this frame, step goes on by one frame. */
void NormaPanel_construct(NormaPanel *self) throw();
void NormaPanel_destruct(NormaPanel *self) throw();
void NormaPanel_reset(NormaPanel *self);
void NormaPanel_draw(NormaPanel *self);
void NormaPanel_step(NormaPanel *self);
void ClearedPanel_construct(ClearedPanel *self) throw();
void ClearedPanel_destruct(ClearedPanel *self) throw();
void ClearedPanel_draw(ClearedPanel *self);
void ClearedPanel_step(ClearedPanel *self);
void SpecterPanel_construct(SpecterPanel *self) throw();
void SpecterPanel_destruct(SpecterPanel *self) throw();
void SpecterPanel_draw(SpecterPanel *self);
void SpecterPanel_step(SpecterPanel *self);
void TomoPanel_construct(TomoPanel *self) throw();
void TomoPanel_destruct(TomoPanel *self) throw();
void TomoPanel_draw(TomoPanel *self);
void TomoPanel_step(TomoPanel *self);
void BossPanel_construct(BossPanel *self) throw();
void BossPanel_destruct(BossPanel *self) throw();
void BossPanel_draw(BossPanel *self);
void BossPanel_step(BossPanel *self);
void TimeAttackPanel_draw(FadingPanel *self);
void FreePlayPanel_draw(FadingPanel *self);

/* What the screen is made of. All of it is made by StageStartScene::begin; of the panels only those that are needed. */
extern StepRunner stageStart_steps;
extern StageStartPlayer *stageStart_player;
extern StageStartCamera *stageStart_camera;
extern NormaPanel *stageStart_normaPanel;
extern ClearedPanel *stageStart_clearedPanel;
extern SpecterPanel *stageStart_specterPanel;
extern TomoPanel *stageStart_tomoPanel;
extern BossPanel *stageStart_bossPanel;
extern FadingPanel *stageStart_timeAttackPanel;
extern FadingPanel *stageStart_freePlayPanel;
extern SinglePanel *stageStart_survivalPanel;
extern s32 stageStart_music;            /* handle of the stream */

extern simd::Octaword stageStart_area;  /* only written */
extern s32 stageStart_norma;            /* monkeys that are still to be caught: the caught ones are taken off already (stage_countMonkeysToCatch).
                                         * Time attack: StageInfo::trialNorma, all of them */
extern s32 stageStart_monkeyCount;      /* monkeys of the stage */
extern s32 stageStart_caughtCount;      /* how many of them are caught */
extern s32 stageStart_bestTime;         /* of the time attack, hundredths of a second; 0: none yet */
extern s32 stageStart_bestMedal;        /* TimeAttackMedal */
extern s32 stageStart_goalTime;         /* the time for the next better medal; for gold, if that is reached */
extern s32 stageStart_goalMedal;
extern s32 stageStart_mode;             /* GameMode */
extern s32 stageStart_title;            /* StageStartTitle */
extern bool stageStart_showsNorma;      /* TITLE_NORMAL: NormaPanel, otherwise ClearedPanel */
extern bool stageStart_hasEnded;        /* the last step was taken: the scene of the stage follows */
}

#endif
