/*
 * The logo of the publisher at the start of the game. In front of it are some small functions for other parts of the game: the
 * names of two objects, and how much of the game is done. isSlingshot is a file of its own in the folder publisher_logo.
 */
#include "game/menus/publisher_logo.h"
#include "game/menus/edition.h"
#include "game/menus/player_status.h"

typedef s32 Words __attribute__((vector_size(16)));
typedef long Halves __attribute__((mode(V2DI)));
typedef simd::Octaword Name;

/* A stage in the list of all stages. */
struct Stage {
    Name name;
    u8 pad20[0x20];
};

struct NamedValues;

extern "C" {
extern const void *PublisherLogoScene_vtable[];
extern const void *Scene_vtable[];        /* the table of GameScene */
extern const void *SecretScene_vtable[];        /* the table of SecretScene */
extern const Name NAME_slingshot, NAME_player_camera;
extern s8 slingshot_nameIsMade, playerCamera_nameIsMade;
extern Name slingshot_name, playerCamera_name;
extern const Name NAME_story_specter1, NAME_story_stage_progress;
extern const Name NAME_progress_zero, NAME_progress_space, NAME_progress_boss, NAME_progress_specter2;
extern const Name NAME_trial_seaside, NAME_trial_specter2;
extern const Name NAME_publisherLogo_sounds;    /* "sce_call" */
extern const Name NAME_publisherLogo_call;      /* "SCE_Call" */
extern const Name NAME_publisherLogo_nextScene; /* "dolby_pl2" */

extern const PlayerStatus playerStatus;
extern Stage *worldInfo_stages;               /* the list of the stages */
extern f32 game_pictureTime;                  /* seconds for each frame */
extern s32 language_current;                  /* the Edition */
extern PadState pads_states[2];

void *_Znwj(u32);
void _ZdlPv(void *);
s32 strcmp(const char *, const char *);

s32 gameProgress_isSecondRound();                    /* "stage_progress" is "round2": the story is finished */
NamedValues *getGameValues();
Name *Variables_getText(Name *result, NamedValues *, const Name *key);
s32 findStageNumber(const Name *stage);   /* its number in the list, or -1 */
s32 stage_countMonkeys(const void *stage, u8 withoutSecret); /* how many monkeys a stage has */
s32 stage_countCaughtMonkeys(const void *stage, u8 withoutSecret); /* how many of them are caught */
s32 simd_matchesPattern(u128 name, u128 start); /* is it the same, but for the zeros in `start`? */
void MonkeyCounts_construct(MonkeyCounts *);
s32 MonkeyCounts_getTotal(MonkeyCounts *, s32 kinds);   /* how many there are */
s32 MonkeyCounts_getCaught(MonkeyCounts *, s32 kinds);   /* how many are caught */
s32 timeAttack_getBestTime(const Stage *);       /* the best time in the time trial, "trial_%s"; 0: none */
s32 timeAttack_getMedal(const Stage *, s32 time);     /* the rank for this time: 0 the best, 3 the worst */

void MemoryManager_pushGroup(const char *name);   /* memory for the scene, and its end */
void MemoryManager_popGroup();
void stageFiles_loadDirectory(const char *path);   /* opens the archive of the scene; closes it */
void stageFiles_free();
void stageFiles_preloadDirectory(const char *path);   /* begins to load the files of a later scene (probably) */
void stageSounds_loadForArea(const Name &);       /* loads sounds */
s32 sound_play(const Name &);        /* plays a sound */
GameScene *MpegDemoScene_create(const Name &scene, s32, s32);
s32 screenFade_isBusy();                    /* the picture fades */
void screenFade_toBlack(f32 seconds);        /* to black */
void screenFade_fromBlack(f32 seconds);        /* back */

bool spriteLayers_create(s32 layer, s32 textures, s32 sprites);
void spriteLayers_delete(s32 layer);
s32 spriteLayers_addTexture(s32 layer, const char *texture);
UiSprite *spriteLayers_newSprite(s32 layer);
void spriteLayers_draw();                   /* draws all layers */
void Sprite_setTexture(UiSprite *, s32 texture, s32, s32);
void Sprite_setPriority(UiSprite *, s32 priority, u8);

s32 PublisherLogo_update(PublisherLogo *self);

/* ---- Two names ------------------------------------------------------------------------------------------------------- */

const Name *slingshot_getName()
{
    if (!slingshot_nameIsMade) {
        slingshot_name = NAME_slingshot;
        slingshot_nameIsMade = true;
    }
    return &slingshot_name;
}

const Name *playerCamera_getName()
{
    if (!playerCamera_nameIsMade) {
        playerCamera_name = NAME_player_camera;
        playerCamera_nameIsMade = true;
    }
    return &playerCamera_name;
}

/* ---- How much of the game is done ------------------------------------------------------------------------------------ */

s32 story_getStageNumber()
{
    Name stage, key;
    s32 isSecondRound = gameProgress_isSecondRound();
    const Name *specter = &NAME_story_specter1;
    Name *result = &stage;

    if (isSecondRound) {
        stage = *specter;
    } else {
        NamedValues *values = getGameValues();
        key = NAME_story_stage_progress;
        Variables_getText(&stage, values, &key);
        result = &stage;
    }
    return findStageNumber(result);
}

/* Does the name of a stage begin with the letters of the other one? */
static inline bool beginsWith(const Name &name, const Name &start)
{
    s128 mask, pattern = start.lo;
    /* matching device: the bytes that are not empty as a mask. */
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(pattern));
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(mask));
    Halves letters = __builtin_mips5900_pand((Halves)name.lo, (Halves)mask);
    Words equal = __builtin_mips5900_pceqw((Words)letters, (Words)pattern);
    s32 same;
    /* matching device: all four words are equal. */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(equal));
    return same && simd_matchesPattern(name.hi, start.hi);
}

/*
 * The points for the stages, from "zero" to "space". In the first round those before the present one are done. In the second
 * round a stage is done when all of its monkeys are caught.
 */
s32 gameProgress_scoreStages()
{
    /* matching device: the counter stays in s5 during the calls. */
    register s32 stages asm("s5") = 0;
    s32 bosses = 0;
    s32 stagesDone = 0;
    s32 bossesDone = 0;
    s32 isSecondRound = gameProgress_isSecondRound();
    Name name = NAME_progress_zero;
    s32 first = findStageNumber(&name);
    name = NAME_progress_space;
    s32 last = findStageNumber(&name);
    s32 current = story_getStageNumber();

    for (s32 i = first; i <= last; ++i) {
        Stage *stage = &worldInfo_stages[i];
        s32 done = i < current;
        if (isSecondRound)
            done = stage_countMonkeys(stage, 1) <= stage_countCaughtMonkeys(stage, 1);
        name = NAME_progress_boss;
        bool isStage = !beginsWith(stage->name, name);
        if (isStage) {
            ++stages;
            if (done)
                ++stagesDone;
        } else {
            bossesDone += done;
            ++bosses;
        }
    }

    s32 score;
    if (!isSecondRound) {
        score = 20 * stagesDone / stages;
        score += 6 * bossesDone / bosses;
    } else {
        score = 10 * stagesDone / stages + 29;
        score += 3 * bossesDone / bosses;
        name = NAME_progress_specter2;
        if (stage_countCaughtMonkeys(&name, 0))
            score += 3;
    }
    return score;
}

/* The points for the monkeys, without those of the passwords and the bosses. */
s32 gameProgress_scoreMonkeys()
{
    MonkeyCounts monkeys;
    MonkeyCounts_construct(&monkeys);
    s32 all = MonkeyCounts_getTotal(&monkeys, MonkeyCounts::NORMAL);
    return MonkeyCounts_getCaught(&monkeys, MonkeyCounts::NORMAL) * 35 / all;
}

/* The points for the time trials: all ten for the best rank in every stage. */
s32 gameProgress_scoreTrials()
{
    s32 score = 0;
    Name name = NAME_trial_seaside;
    s32 first = findStageNumber(&name);
    name = NAME_trial_specter2;
    s32 last = findStageNumber(&name);
    for (s32 i = first; i <= last; ++i) {
        Stage *stage = &worldInfo_stages[i];
        s32 time = timeAttack_getBestTime(stage);
        if (time)
            score += 3 - timeAttack_getMedal(stage, time);
    }
    return (score * 10) / ((last - first + 1) * 3);
}

s32 gameProgress_getItemPercent();

static inline void construct(GameProgress *self)
{
    s32 items = gameProgress_getItemPercent() / 10;
    s32 stages = gameProgress_scoreStages();
    stages += gameProgress_scoreTrials();
    items += gameProgress_scoreMonkeys();
    self->percent = stages + items;

    MonkeyCounts monkeys;
    MonkeyCounts_construct(&monkeys);
    self->monkeys = MonkeyCounts_getCaught(&monkeys, MonkeyCounts::NORMAL | MonkeyCounts::SECRET);
    if (self->percent == 0)
        self->percent = 1;
}

void GameProgress_construct_base(GameProgress *self)
{
    construct(self);
}

void GameProgress_construct(GameProgress *self)
{
    construct(self);
}

/* How many of the items the player has, in percent. Four do not count. */
enum { COUNTED_ITEMS = 255 };

s32 gameProgress_getItemPercent()
{
    const PlayerStatus *player = &playerStatus;
    /* matching device: the counter stays in t2. */
    register s32 count asm("t2") = 0;
    s32 i;

    for (i = 0; i < COLLECTED_ITEMS; ++i) {
        /* matching device: the address is counted from i. */
        if (*((const u8 *)(i + (u32)player) + 0x306))
            ++count;
    }
    if (player->collected[ITEM_RATCHET])
        --count;
    if (player->collected[229])
        --count;
    if (player->collected[ITEM_MGS_THEATER])
        --count;
    if (player->collected[ITEM_MILLIMON])
        --count;
    i = 100;
    i = count * i;
    return i / COUNTED_ITEMS;
}

/* ---- The scene with the logo ----------------------------------------------------------------------------------------- */

PublisherLogoScene *PublisherLogoScene_create()
{
    PublisherLogoScene *self = (PublisherLogoScene *)_Znwj(sizeof(PublisherLogoScene));
    self->logo = 0;
    self->isEntered = false;
    *(const void ***)self = PublisherLogoScene_vtable;
    return self;
}

SecretScene *SecretScene_create(const char *name)
{
    SecretScene *self = (SecretScene *)_Znwj(sizeof(SecretScene));
    SecretScene_construct(self, name);
    return self;
}

static inline void deleteLogo(PublisherLogo *logo)
{
    if (logo) {
        spriteLayers_delete(PublisherLogo::LAYER);
        _ZdlPv(logo);
    }
}

void PublisherLogoScene_destruct(PublisherLogoScene *self)
{
    *(const void ***)self = PublisherLogoScene_vtable;
    deleteLogo(self->logo);
    stageFiles_free();
    MemoryManager_popGroup();
    *(const void ***)self = Scene_vtable;
}

void PublisherLogoScene_delete(PublisherLogoScene *self)
{
    *(const void ***)self = PublisherLogoScene_vtable;
    deleteLogo(self->logo);
    stageFiles_free();
    MemoryManager_popGroup();
    *(const void ***)self = Scene_vtable;
    _ZdlPv(self);
}

/* Makes the layer with one picture in the middle of the screen. */
static inline void showPicture(const char *texture)
{
    spriteLayers_create(PublisherLogo::LAYER, 1, 1);
    UiSprite *sprite = spriteLayers_newSprite(PublisherLogo::LAYER);
    Sprite_setPriority(sprite, 0, 1);
    sprite->flags &= ~2;                /* it stays for more than one frame */
    Sprite_setTexture(sprite, spriteLayers_addTexture(PublisherLogo::LAYER, texture), -1, -1);
    sprite->left = 0.5f;
    sprite->top = 0.5f;
    sprite->anchorX = 0.5f;             /* the middle of the picture is at that place */
    sprite->anchorY = 0.5f;
}

/* Has this disc the warning? Only the Japanese demo disc; all versions compare the number in place here.
   matching device: the Japanese version makes the test in an inline function, the later ones in the condition. */
#ifdef VERSION_SCPS_15096
static inline bool hasWarning() { return language_current == EDITION_JP_DEMO; }
#else
#define hasWarning() (language_current == EDITION_JP_DEMO)
#endif

/* Loads the pictures and the sound, and shows the first picture. The Korean version has no sound here. */
void PublisherLogoScene_begin(PublisherLogoScene *self)
{
#ifndef VERSION_SCPS_15096
    if (language_current != EDITION_KR)
#endif
    {
        Name name = NAME_publisherLogo_sounds;
        stageSounds_loadForArea(name);
    }
    MemoryManager_pushGroup("publogo");
    stageFiles_loadDirectory("/etc/publogo");
    if (hasWarning()) {
        PublisherLogo *logo = new PublisherLogo(true);
        showPicture("publogo_warn");
        self->logo = logo;
    } else {
        PublisherLogo *logo = new PublisherLogo(false);
        showPicture("publogo_scei");
        self->logo = logo;
    }
    stageFiles_preloadDirectory("/etc/charselect");
}

s32 PublisherLogoScene_end(PublisherLogoScene *)
{
    return 2;
}

/* After the warning comes the logo, after the logo the next scene. */
GameScene *PublisherLogoScene_update(PublisherLogoScene *self)
{
    if (!PublisherLogo_update(self->logo)) {
        PublisherLogo *shown = self->logo;
        if (shown->isWarning) {
            deleteLogo(shown);
            PublisherLogo *logo = new PublisherLogo(false);
            showPicture("publogo_scei");
            self->logo = logo;
        } else {
            Name name = NAME_publisherLogo_nextScene;
            return MpegDemoScene_create(name, 0, 0);
        }
    }
    spriteLayers_draw();
    return 0;
}

/* Shows a picture: fades it in, waits, and fades it out. START ends the waiting after 2 seconds. Returns 0 when it is over. */
s32 PublisherLogo_update(PublisherLogo *self)
{
    f32 duration = 6.0f;
    if (!self->isWarning)
        duration = 3.0f;
    if (self->time == 0.0f) {
        screenFade_fromBlack(0.2f);
#ifdef VERSION_SCPS_15096
        if (!self->isWarning) {
#else
        if (!self->isWarning && language_current != EDITION_KR) {
#endif
            Name name = NAME_publisherLogo_call;
            sound_play(name);
        }
    }
    self->time += game_pictureTime;
    if (self->time < 2.0f)
        return 1;
    if (self->time < duration + 0.2f) {
        if (pads_states[0].pressed & PAD_START)
            self->time = duration + 0.2f;
        return 1;
    }
    if (self->time < duration + 0.4f) {
        if (!screenFade_isBusy())
            screenFade_toBlack(0.2f);
        return 1;
    }
    if (self->isWarning) {
        if (self->time < duration + 0.65f)
            return 1;
        return 0;
    }
    return screenFade_isBusy();
}

void SecretScene_construct(SecretScene *self, const char *name)
{
    *(const void ***)self = SecretScene_vtable;
    self->isEntered = false;
    self->screen = 0;
    self->number = -1;
    for (s32 i = 0; secret_names[i] != 0; i++) {
        if (strcmp(secret_names[i], name) == 0) {
            self->number = i;
            return;
        }
    }
}

}
