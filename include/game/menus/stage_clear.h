#ifndef GAME_MENUS_STAGE_CLEAR_H
#define GAME_MENUS_STAGE_CLEAR_H

/*
 * The scene after a stage: Aki tells the player how it went, in the style of a live report on television. It stands in the list
 * of original files under "shop", but shares nothing with the shops: it is a file of its own.
 *
 * There are two versions of it, and each is a chain of steps (UiStep, parts.h) that stageClear_step goes through:
 *
 *   after the story:       stageClear_begin, loadMonkeys, (showNoise), showMonkeys, fadeMusic, closePictures
 *                          shows how many monkeys of the stage are caught. START ends it early.
 *   after a time attack:   stageClear_begin, loadTime, showTime, fadeTimeMusic, closePictures
 *                          shows the time, the medal and, without a medal or with a new record, a comment. It
 *                          cannot be skipped.
 *
 * closePictures sets stageClear_isDone; then StageClearScene_update returns the scene that follows. All variables of the steps
 * are global. The layouts come from the archive /etc/stageclear. C++ only.
 */

#include "game/menus/memory_card.h"
#include "game/menus/parts.h"

/* What stageClear_kind says. */
enum StageClearKind {
    STAGE_CLEAR_MONKEYS = 0,
    STAGE_CLEAR_TIME = 1
};

/* When the player was in the stage; it decides what Aki says and whether the mark for a complete stage is shown. */
enum StageClearOccasion {
    CLEAR_MONKEYS_LEFT = 0,         /* the stage that the story has reached; not all of its monkeys are caught */
    CLEAR_COMPLETE = 1,             /* the same, with all monkeys */
    CLEAR_SECOND_ROUND = 2,         /* the second round has begun. Has other music, and the mark for a complete stage */
    CLEAR_PROLOGUE = 3,             /* the stage "zero". Aki stands in another place */
    CLEAR_AGAIN = 4                 /* the player went back to a stage, or plays in survival mode */
};

/* The place in a time attack. The limits are in the list of the stages. */
enum TimeMedal {
    MEDAL_GOLD = 0,
    MEDAL_SILVER = 1,
    MEDAL_BRONZE = 2,
    MEDAL_NONE = 3
};

/* A layout with its animation. Times are frames. */
struct ClearAnimation {
    UiLayout *layout;
    f32 end;                        /* 0x04: the last frame */
    f32 time;                       /* 0x08 */
};

/* "ui_clear_saru": who was caught. */
struct ClearMonkeyPicture : ClearAnimation {
    s32 picture;                    /* 0x0C: frame of its texture, stageClear_boss */
};

/* "ui_clear_tatck_prize": the medal. It has no animation: its time is the medal. */
struct ClearPrize {
    UiLayout *layout;
};

/* "ui_clear_tatck_result1" to 3: the comment on the time. */
struct ClearCommentPanel : ClearAnimation {
    s32 medal;                      /* 0x0C: TimeMedal */
};

/* "ui_clear_number": how many monkeys are caught, and "ss_clearmark", the mark for a complete stage. */
struct CaughtPanel : ClearAnimation {
    s32 onlyDigit;                  /* 0x0C: number of the part for a number below 10 */
    s32 tens, units;                /* 0x10: the parts for the others */
    UiLayout *mark;                 /* 0x18 */
    f32 markEnd, markTime;          /* 0x1C */
    bool showsMark;                 /* 0x24 */
};

/* sizeof is 0x28. */

/* "ui_clear_tatck_time": minutes, seconds and tenths of a second. The digits run and stop one after the other. */
struct ClearTimePanel : ClearAnimation {
    enum { DIGITS = 5 };

    s32 frames;                     /* 0x0C: since the start */
    s32 parts[DIGITS];              /* 0x10: tenths, seconds, tens of seconds, minutes, tens of minutes */
    s32 digits[DIGITS];             /* 0x24: the same order */
    bool hasStopped[DIGITS];        /* 0x38 */
};

/* sizeof is 0x40. */

/* The last picture of the stage (texture ".disp"), which shrinks to a line and then to a point, as on a television that is
 * switched off. Two sprites in the same place. */
struct ShrinkingPicture {
    UiSprite *back;                 /* 0x00: black (color 0, blended in another way); it stays as large as the screen */
    UiSprite *front;                /* 0x04: the picture */
    s32 texture;                    /* 0x08 */
    /* how far the edges have moved in, parts of the screen: 0 is all of it, 0.5 would be nothing */
    f32 insetX, lastInsetX;         /* 0x0C */
    f32 insetY, lastInsetY;         /* 0x14 */
};

/* sizeof is 0x1C. */

/* A text of up to 31 characters in 32 bytes. */
union ClearName {
    char text[32];
    simd::Octaword name;
    s128 halves[2];
};

/* The picture behind everything: "ui_clear_bg_" with the name of the stage. */
struct StageClearBackground {
    UiSprite *sprite;               /* 0x00 */
    s32 texture;                    /* 0x04 */
    ClearName name;                 /* 0x10: "ui_01" to "ui_28" */
    s32 file;                       /* 0x30: handle */
    char fileName[32];              /* 0x34 */
};

/* sizeof is 0x60; retail takes 0x80 bytes for it. */

struct StageMonkeyCount {
    s32 total;
    s32 caught;
    s32 occasion;                   /* StageClearOccasion; the steps read it as stageClear_occasion */
};

struct StageClearTime {
    s32 hundredths;                 /* of a second */
    s32 medal;                      /* TimeMedal */
};

struct ClearArchive;

/* The scene. sizeof is 0x40. */
struct StageClearScene : GameScene {
    bool isEntered;                 /* 0x04: SceneSwitch_update sets it after begin */
    simd::Octaword stage;           /* 0x10: the stage that was played */
    ClearArchive *archive;          /* 0x30: /etc/stageclear/bg_a, or bg_b after "zero" (not in survival mode) */

    virtual void begin();
    virtual s32 end();
    virtual GameScene *update();
    virtual ~StageClearScene();
};

extern "C" {
StageClearScene *StageClearScene_create(const simd::Octaword *stage);

/* The steps, in the order of the list above. */
void stageClear_begin();
void stageClear_loadMonkeys();
void stageClear_showNoise();
void stageClear_showMonkeys();
void stageClear_fadeMusic();
void stageClear_loadTime();
void stageClear_showTime();
void stageClear_fadeTimeMusic();
void stageClear_closePictures();

void ShrinkingPicture_construct(ShrinkingPicture *self);
void ShrinkingPicture_update(ShrinkingPicture *self);
void CaughtPanel_construct(CaughtPanel *self);
void CaughtPanel_drawNumber(CaughtPanel *self);
void ClearTimePanel_construct(ClearTimePanel *self);
void ClearTimePanel_draw(ClearTimePanel *self);
void ClearCommentPanel_construct(ClearCommentPanel *self, s32 medal);
}

#endif
