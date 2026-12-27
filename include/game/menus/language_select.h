#ifndef GAME_MENUS_LANGUAGE_SELECT_H
#define GAME_MENUS_LANGUAGE_SELECT_H

#include "game/menus/memory_card.h"     /* GameScene, NamedLayout, Pointer */
#include "game/menus/edition.h"

/*
 * The choice of the language, the first scene of the European version, and the picture "loading" that hides a long wait. The
 * same original file has the functions of the demo discs: they read the arguments of the program, start it again after a time
 * without input, and leave it for the program that started it.
 *
 * The Japanese version has neither of the two scenes.
 */

/* Five flags in a row. The choice sets the Edition and with it the folder that the later files are read from. */
struct LanguageSelectScene : GameScene {
    enum { LANGUAGES = 5 };             /* English, French, German, Italian, Spanish */

    bool isEntered;                     /* 0x04: SceneSwitch_update sets it after begin */
    s32 step;                           /* 0x08: 0 before the pictures are loaded, then 1 */
    s32 unknown_0C;                     /* 0 */
    NamedLayout layout;                 /* 0x10: eu_langselect */
    Pointer pointer;                    /* 0x70 */
    s32 language;                       /* 0xD0: the chosen one; at first that of the console */

    virtual void begin();
    virtual s32 end();                  /* returns 2 */
    virtual GameScene *update();
    virtual ~LanguageSelectScene();
};

/* sizeof is 0xE0. */

/*
 * Shows the picture "loading" for 15 frames and then gives way to the next scene. That scene is made before this one and does
 * its long loading while the picture stays on the screen. The name is from the text
 * "virtual ProcessState* <unnamed>::LoadScreenProcessState::onUpdate()"; so the original name of GameScene is ProcessState.
 */
struct LoadScreenProcessState : GameScene {
    enum { FRAMES = 15 };

    bool isEntered;                     /* 0x04: SceneSwitch_update sets it after begin */
    GameScene *next;                    /* 0x08 */
    bool isFirst;                       /* 0x0C: at the start of the game: no fading, and the systems are started afterwards */
    s32 frame;                          /* 0x10 */
    void *unknown_14;                   /* 0; not used */
    void *picture;                      /* 0x18: the unpacked TIM2 picture */
    s32 texture;                        /* 0x1C */

    virtual void begin();
    virtual s32 end();                  /* returns 0 */
    virtual GameScene *update();
    virtual ~LoadScreenProcessState();
};

/* sizeof is 0x20. */

/* How long nobody has touched the controller. A demo disc starts again after three minutes. */
struct IdleTimer {
    f32 seconds;
};

extern "C" {
/* The first scene of the European version. If a demo disc has started again, its language is known and nobody is asked. */
GameScene *languageSelect_createScene();
void LanguageSelectScene_construct(LanguageSelectScene *self);

LoadScreenProcessState *LoadScreen_create(GameScene *next);
LoadScreenProcessState *LoadScreen_createFirst();       /* leads to the first scene of the game */

void NamedLayout_construct(NamedLayout *self);

#ifndef VERSION_SCPS_15096
void program_readArguments(s32 argc, char **argv);
void program_shutDown();                /* before another program starts */
#endif

void demo_preparePlayer();          /* before a new game on a demo disc */
void demo_fillAmmo();
void demo_resetSettings();
void demo_quit();                       /* back to the program that started the demo disc */
void demo_restart();                    /* starts the game again with the same language */

void IdleTimer_construct(IdleTimer *self);
void IdleTimer_update(IdleTimer *self);
}

#endif
