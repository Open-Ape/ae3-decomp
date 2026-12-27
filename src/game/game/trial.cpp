/*
 * The time attack: best times, medals, and the end of a stage. The header explains them.
 */
#include "game/game/trial.h"
#include "game/entity/parts.h"
#include "game/game/play_status.h"
#include "game/game/stage_start.h"
#include "game/game/world_info.h"

typedef simd::Octaword Name;

struct ClearTitle;

/* The act for the time attack: the player stops, after 12 frames the title comes, after 3 seconds more the game goes on. */
struct TimeAttackEnd : StageClearAct {
    s32 framesToTitle;              /* 0x04 */
    s32 framesLeft;                 /* 0x08 */

    virtual void begin();
    virtual s32 update();
};

extern "C" {
extern ClearTitle *stageClock;      /* what StageClock_startCountdown shows; made at the first use */
extern const u128 D_006E8B40;       /* "player" */

s32 sprintf(char *target, const char *format, ...);
Name Octaword_fromText(const char *);
s32 secondsToFrames(f32 seconds);     /* the number of frames */
void EntityKinds_constructFromFour(s32 *mask, s32 a, s32 b, s32 c, s32 d);      /* a bit for each of four kinds */
void entities_setRunningKinds(s32 mask);
void screenFade_fromLast(f32 seconds);    /* the music gets silent */
Entity *getPlayer();
void StageClock_construct(ClearTitle *self) throw();       /* constructor */
void StageClock_startCountdown(ClearTitle *self);

Name timeAttack_getKey(const Name *stage);
}

struct ClearTitle {
#ifdef VERSION_SCES_53642
    u8 unknown_00[0x34];
#else
    u8 unknown_00[0x30];
#endif

    ClearTitle() { StageClock_construct(this); }
};

Name timeAttack_getKey(const Name *stage)
{
    char text[32];
    sprintf(text, "trial_%s", stage);
    return Octaword_fromText(text);
}

s32 timeAttack_getBestTime(const Name *stage)
{
    ValueTable *values = getGameValues();
    return values->getNumber(timeAttack_getKey(stage));
}

void timeAttack_setBestTime(const Name *stage, s32 time)
{
    ValueTable *values = getGameValues();
    values->setNumber(timeAttack_getKey(stage), time);
}

s32 timeAttack_getMedal(const Name *stage, s32 time)
{
    const s32 *limits = &findStage(stage)->trialGold;
    for (s32 i = 2; i >= 0; i--) {
        if (limits[i] < time)
            return i + 1;           /* too slow for this one */
    }
    return MEDAL_GOLD;
}

StageClearAct *createTimeAttackEnd()
{
    return new TimeAttackEnd;
}

void TimeAttackEnd::begin()
{
    framesToTitle = 12;
    framesLeft = secondsToFrames(3.0f);
    Entity *player = getPlayer();
    PlayerPart *part = (PlayerPart *)player->query(D_006E8B40);
    part->hold(true, 0);
}

s32 TimeAttackEnd::update()
{
    if (framesToTitle > 0) {
        if (--framesToTitle == 0) {
            s32 kinds;
            EntityKinds_constructFromFour(&kinds, ENTITY_SYSTEM, ENTITY_PLAYER, ENTITY_GIMMICK, ENTITY_ITEM);
            entities_setRunningKinds(kinds);
            screenFade_fromLast(0.3f);
            if (!stageClock)
                stageClock = new ClearTitle;
            StageClock_startCountdown(stageClock);
        }
        return 1;
    }
    if (--framesLeft == 0) {
        entities_setRunningKinds(-1);
        Entity *player = getPlayer();
        PlayerPart *part = (PlayerPart *)player->query(D_006E8B40);
        part->hold(false, 0);
        return 0;
    }
    return 1;
}
