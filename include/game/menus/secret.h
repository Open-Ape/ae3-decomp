#ifndef GAME_MENUS_SECRET_H
#define GAME_MENUS_SECRET_H

/*
 * The scene of the secrets: full pictures with a text that reward the player, such as after the first round of the story or
 * after survival mode. A demo disc ends with this scene too. C++ only.
 *
 * SecretScene_create (publisher_logo.h) gets the name of a secret. Its archive is "/etc/secret/NAME.pck". One of three screens
 * shows it, and each screen has one task that the scene runs in every frame, until the task deletes itself:
 *
 *   SecretScreen    a picture and a text, for the rewards; stays until a button is pressed
 *   TrialEnding     the end of a demo disc: a text, thanks, four screenshots, music
 *   NoticeScreen    the advertisement of a demo disc, a picture that stays as long as its music
 */

#include "game/menus/memory_card.h"     /* GameScene */
#include "game/menus/parts.h"

/* The secrets by their place in secret_names; the texts are the names. */
enum Secret {
    SECRET_ROUND1 = 0,              /* "round1"; "round1b" and "mgs" follow it by themselves */
    SECRET_ROUND1B = 1,
    SECRET_ROUND2 = 2,              /* "round2": from now on the title menu has survival mode */
    SECRET_SURVIVAL = 3,            /* "survival" */
    SECRET_MGS = 4,                 /* "mgs" */
    SECRET_DEMO_END = 5,            /* "demo_end": TrialEnding */
    SECRET_DEMO_AD = 6              /* "demo_ad": NoticeScreen */
};

struct SecretScene : GameScene {
    bool isEntered;                 /* 0x04: SceneSwitch_update sets it after begin */
    s32 number;                     /* 0x08: Secret, or -1 for an unknown name */
    MenuTaskList *screen;           /* 0x0C: one of the three below; null before begin */

    virtual void begin();
    virtual s32 end();
    virtual GameScene *update();
    virtual ~SecretScene();
};

/* sizeof is 0x10. */

/* One picture with a text in a window at the bottom. */
struct SecretScreen : MenuTaskList {
    s32 window;                     /* 0x238: the window with the text, its number in the list windowManager */
    s32 text;                       /* 0x23C: removed at the end, but nothing in this file sets it; 0 */
    s32 number;                     /* 0x240: Secret */

    virtual ~SecretScreen();
    void run(MenuTask *task) asm("SecretScreen_run");
};

/* sizeof is 0x250. */

/* The end of a demo disc: a text; then the picture "secret_demo_thank", which sways up and down, and four screenshots, one after
 * the other. */
struct TrialEnding : MenuTaskList {
    enum { SCREENSHOTS = 4 };

    f32 time;                       /* 0x238: seconds that are left for the text or the screenshot */
    s32 music;                      /* 0x23C: handle of "s_0" */
    f32 volume;                     /* 0x240: of the music, 1 to 0 */
    s32 number;                     /* 0x244: Secret */
    s32 window;                     /* 0x248: as in SecretScreen */
    UiSprite *screenshots[SCREENSHOTS]; /* 0x24C */
    s32 current;                    /* 0x25C: the screenshot that comes in */
    UiSprite *thanks;               /* 0x260 */
    s32 unknown_264[3];
    f32 angle;                      /* 0x270: of the swaying, radians; half a turn in a second */
    f32 opacity;                    /* 0x274: of the present screenshot, 0 to 1 */
    f32 fadeTime;                   /* 0x278: seconds from 0 to 1 */
    bool isFading;                  /* 0x27C */

    virtual ~TrialEnding();
    void run(MenuTask *task) asm("TrialEnding_run");
};

/* sizeof is 0x280. */

/* One picture with music. The Japanese version writes a text over it. */
struct NoticeScreen : MenuTaskList {
    s32 number;                     /* 0x238: Secret */
    UiSprite *picture;              /* 0x23C */
    s32 unknown_240[4];
    s32 music;                      /* 0x250: number of the stream "thema30s" */
    s32 text;                       /* 0x254: handle; 0 for none */

    virtual ~NoticeScreen();
    void run(MenuTask *task) asm("NoticeScreen_run");
};

/* sizeof is 0x260. */

extern "C" {
extern const char *secret_names[];      /* by Secret, with a null at the end */
extern const char *secret_textKeys[];   /* "secret_01" to "secret_05" */
}

#endif
