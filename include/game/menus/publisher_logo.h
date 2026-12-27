#ifndef GAME_MENUS_PUBLISHER_LOGO_H
#define GAME_MENUS_PUBLISHER_LOGO_H

#include "game/menus/memory_card.h"     /* GameScene */
#include "game/menus/secret.h"          /* SecretScene, whose first functions are in this original file too */

/*
 * The scene with the logo of the publisher at the start of the game. In front of it a Japanese demo disc shows a warning.
 * The memory card check comes before this scene, the scene "dolby_pl2" after it.
 *
 * The original file also has small functions that have nothing to do with the logo: two names of objects, and how much of the
 * game is done, in percent.
 */

/* One picture over the whole screen. It is destroyed with its layer of sprites. */
struct PublisherLogo {
    enum { LAYER = 3 };

    bool isWarning;                 /* 0x00: "publogo_warn", for 6 seconds; otherwise "publogo_scei", for 3 */
    f32 time;                       /* 0x04: seconds */

    PublisherLogo(bool isWarning) : isWarning(isWarning), time(0) {}
};

struct PublisherLogoScene : GameScene {
    bool isEntered;                 /* 0x04: SceneSwitch_update sets it after begin */
    PublisherLogo *logo;            /* 0x08: the present picture */

    virtual void begin();
    virtual s32 end();              /* returns 2, as other scenes do */
    virtual GameScene *update();
    virtual ~PublisherLogoScene();
};

/* sizeof is 0xC. */

/* How much the player has done. The points add up to 100:
 *
 *   10  the items that can be collected, 255 of them
 *   45  the stages. First round: up to 20, and 6 for the bosses. Second round: 29 at once (these 26, and 3 probably for the end
 *       of the story), up to 10 for the stages, 3 for the bosses and 3 for the last monkey, Specter
 *   35  the monkeys
 *   10  the times in the time trials
 */
struct GameProgress {
    s32 percent;                    /* at least 1 */
    s32 monkeys;                    /* caught */
};

/* How many monkeys there are and how many of them are caught; MonkeyCounts_construct counts them. */
struct MonkeyCounts {
    enum { NORMAL = 1, SECRET = 2, BOSSES = 4, SPECTER = 8 };   /* for MonkeyCounts_getTotal and MonkeyCounts_getCaught */

    s32 normal, normalCaught;
    s32 secret, secretCaught;       /* those that a password lets appear (probably) */
    s32 bosses, bossesCaught;
    s32 specterCaught;              /* in the stage "specter2" */
};

extern "C" {
const simd::Octaword *slingshot_getName();      /* the object that makes the shots of the slingshot */
const simd::Octaword *playerCamera_getName();
/* The number of the stage that the story has reached. In the second round, after the story, it is that of "specter1". */
s32 story_getStageNumber();

void GameProgress_construct(GameProgress *self);

PublisherLogoScene *PublisherLogoScene_create();
SecretScene *SecretScene_create(const char *name);
void SecretScene_construct(SecretScene *self, const char *name);
}

#endif
