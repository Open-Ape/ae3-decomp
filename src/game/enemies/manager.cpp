/*
 * The manager of enemies: creates enemies at points of the stage while the player plays. The header explains it.
 */
#include "game/enemies/manager.h"
#include "game/enemies/puppet.h"
#include "name_compare.h"

using simd::Floats;
using simd::Octaword;

typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* x, y and z are 0, w is 1. */
register Floats vuUnitW asm("vf0");

/* Texts of 16 and 32 characters. As constants they are names that are known when the game is compiled. */
union Name16 {
    char text[16];
    u128 name;
};
union Name32 {
    char text[32];
    Octaword name;
};

#define NAME16(text) (((const Name16){text}).name)
/* matching device: each long name in a small function of its own, so that it is copied from memory in one piece. */
#define NAME_32(function, characters) \
    static inline const Octaword &function() \
    { \
        static const Name32 constant = {characters}; \
        return constant.name; \
    }

/* The name of every enemy that a manager creates. */
NAME_32(enemyName, "enemy_noname")
/* Under this name the values of the stage hold where the next enemy lands. The enemy reads it when it starts. */
NAME_32(landingPointName, "enemy_landing_point")
/* The options of a manager. */
NAME_32(optionEnemy, "ENEMY")
NAME_32(optionTag, "TAG")
NAME_32(optionGenParam, "GEN_PARAM")
NAME_32(optionTrapName, "TRAP_NAME")

/* What a line through the stage hits first. */
struct LineHit {
    u128 point;
    u8 unknown_10[0x1C];
    u8 found;
};

struct SceneCamera;
struct StagePointTable;
struct NameTable;

extern "C" {
extern f32 game_pictureTime;                  /* seconds per frame */
extern SceneCamera *D_0064943C;         /* the camera of the player's view */
extern StagePointTable *stagePlaceholders;     /* all points of the stage */
extern u8 gameRandom[];                 /* the random numbers of the game */

char *strcpy(char *, const char *);
s32 strcmp(const char *, const char *);
s32 snprintf(char *, u32, const char *, ...);
Octaword *Octaword_fromText(Octaword *out, const char *text);
u128 quadword_fromText(const char *text);                       /* a text as a name of 16 characters */
s32 enemy_splitWords(char *line, char **words, s32 limit);     /* cuts a line into words; returns their number */
s32 textList_findPrefix(const char *const *names, const char *text); /* the place of a text in a list; -1: it is not there */

f32 Random_float(void *random, f32 low, f32 high);
f32 fastCos(f32 radians);
f32 fastSin(f32 radians);

GeneratorProfile *generatorProfile_find(const Octaword *name);      /* a row of genprof.exdb */
NameTable *getStageValues();                                 /* values with names that belong to the stage */
void Variables_setText(NameTable *, const Octaword &name, const Octaword &value);

/* The points of the stage whose names begin with a tag: how many there are, and a list of them. sorted: by the number behind
 * the tag. */
s32 enemy_System_countPlaces(const u128 *tag);
s32 enemy_System_collectPlaces(const u128 *tag, StagePoint **out, u8 sorted);
StagePoint *PlaceholderTable_find(StagePointTable *, const Octaword &name);

Entity *getPlayer();
Entity *entities_find(const Octaword *name);
Entity *enemy_next(Entity *previous);                    /* the next one of all enemies; 0 begins and ends */
Entity *EnemyEntity_create(const Octaword &name, const Octaword &type, s32, Floats position, Floats direction, Floats scale);

bool SceneCamera_isVisible(SceneCamera *, Floats sphere, f32 *depth); /* whether the camera sees a sphere; its radius is w */
void LineHit_construct(LineHit *out, Floats from, Floats to, s32 kinds, s32, s32);
void Puppet_setPosition(Puppet *, const u128 *position);         /* sets its position */
void Puppet_show(void *puppet, s32 visible);
s32 sound_playAt(void *sound, u128 position, s32, s32, s32, s32, s32, f32 volume);

/* the light of a warp */
void WarpEffect_initialize(WarpEffect *, const u128 *position);     /* places it and switches it off */
void WarpEffect_open(WarpEffect *, f32 openTime);             /* opens it, or keeps it open for longer */
void WarpEffect_preDraw(WarpEffect *);                           /* gives its effects their place and size */
void WarpEffect_update(WarpEffect *);                           /* lets its time pass */
}

/* ---- From a shared header: most files of the enemies have copies of these. The manager does not use them. ---- */

static inline f32 yOf(Words v)
{
    f32 y;
    /* matching device: moves y to a float register. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w(v)));
    return y;
}

/* The point with another height. */
static inline Words withHeight(Words point, f32 y)
{
    Words xy;
    /* matching device: puts the bits of y behind x. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(point));
    return (Words)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Pair)point, (Pair)point), (Pair)xy);
}

static inline Words groundNear(const Words *point, f32 height)
{
    Floats up, offset, from, to;
    LineHit hit;

    /* (0, 1, 0, 0) from the constant (0, 0, 0, 1) */
    up = __builtin_mips5900_vsub(13, vuUnitW, vuUnitW, up);
    up = __builtin_mips5900_vaddbc(2, vuUnitW, vuUnitW, 8, up);
    offset = __builtin_mips5900_vmulf(15, up, height, up);
    to = __builtin_mips5900_vsub(15, (Floats)*point, offset, offset);
    from = __builtin_mips5900_vadd(15, (Floats)*point, offset, offset);
    LineHit_construct(&hit, from, to, 0, 0, 0);
    if (hit.found)
        return withHeight(*point, yOf((Words)hit.point));
    return *point;
}

extern "C" {

/* The point moved up or down to the ground, if there is ground at most 10 above or below it. */
Words enemyManager_findGround(const Words *point)
{
    return groundNear(point, 10.0f);
}

/* Moves the figure of an enemy to the ground at its place. */
void enemyManager_putOnGround(Puppet *puppet)
{
    Words point = (Words)puppet->position.quad;
    Words ground = enemyManager_findGround(&point);
    Puppet_setPosition(puppet, (const u128 *)&ground);
}

/* As enemyManager_findGround, for ground at most this height above or below the point. */
Words enemyManager_findGroundWithin(const Words *point, f32 height)
{
    return groundNear(point, height);
}

/* Plays a sound at a place. Returns its number. */
s32 enemyManager_playSound(void *sound, u128 position, f32 volume)
{
    return sound_playAt(sound, position, 64, 64, 0, 0, 0, volume);
}

}

/* ---- The manager ---- */

/* The part of an enemy that a manager uses. */
static inline EnemyPart *enemyPartOf(Entity *entity)
{
    static const Name16 name = {"enemy"};
    return (EnemyPart *)entity->query(name.name);
}

static inline s32 isEmpty(const u128 &part)
{
    return emptyName(part);
}

/* Whether both halves of a long name are empty. */
static inline bool areEmpty(const u128 &lo, const u128 &hi)
{
    return isEmpty(lo) && isEmpty(hi);
}

EnemyManager::~EnemyManager()
{
    delete[] pointPauses;
    delete[] points;
    delete[] pointWarps;
}

/* Called right after the constructor. The limit of eight enemies holds for a manager without a profile. */
void EnemyManager::initialize(Entity *owner)
{
    entity = owner;
    livingMaximum = 8;
}

/* What the entity answers to query. */
void *EnemyManager::query(u128 part)
{
    if (nameDifference(part, NAME16("enemy_manager")) != 0)
        return 0;
    return &interface;
}

/* Moves the lights of the warps. */
void EnemyManager::preDraw()
{
    WarpEffect_preDraw(&requestWarp);
    for (s32 i = 0; i < pointCount; ++i)
        WarpEffect_preDraw(&pointWarps[i]);
}

void EnemyManager::interact()
{
}

static inline Floats squareSum(Floats v)
{
    Floats sum = __builtin_mips5900_vmul(15, v, v, v);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    return __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
}

static inline f32 squareDistance(Floats point, Floats origin)
{
    Floats sum = squareSum(__builtin_mips5900_vsub(15, point, origin, point));
    f32 square;
    /* matching device: moves x of the result to a float register. */
    asm("sll %0,%1,0" : "=r"(square) : "r"(sum));
    return square;
}

/* The direction of a vector without its height, with the length 1. */
static inline Floats horizontalDirection(Floats v)
{
    Words xy;
    /* matching device: puts a zero in the place of y. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    Floats flat = (Floats)__builtin_mips5900_pcpyld(zw, (Pair)xy);
    Floats sum = squareSum(flat);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, sum, 1));
    return __builtin_mips5900_vmulf(15, flat, inverse, sum);
}

/* A point as a sphere with the radius 0. */
static inline Floats asSphere(Floats point)
{
    Words zw;
    /* matching device: puts a zero in the place of w. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(point));
    zw = __builtin_mips5900_prot3w(zw);
    return (Floats)__builtin_mips5900_pcpyld((Pair)zw, (Pair)point);
}

static inline Words packFloats(f32 x, f32 y)
{
    Words pair;
    /* matching device: packs the bits of two floats. */
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(y), "r"(x));
    return pair;
}

/* Whether the camera does not see a point. depth gets its distance from the camera, which nobody needs here. */
static inline bool isHidden(Floats point)
{
    f32 depth;
    return !SceneCamera_isVisible(D_0064943C, asSphere(point), &depth);
}

/* Whether the camera sees a point and it is nearer than the best one so far. The distances are squares. */
static inline bool isNearerAndVisible(Floats point, f32 distance, f32 nearest)
{
    f32 depth;
    return SceneCamera_isVisible(D_0064943C, asSphere(point), &depth) && distance < nearest && distance < 800.0f * 800.0f;
}

/*
 * Creates the next enemy when it is time. The entity calls it in each frame.
 *
 * With a profile: the manager chooses the nearest point that the camera sees and that is less than 800 away from the player.
 * It keeps to this point until its timer has run out and, if the profile wants it, the light of the warp is open there.
 * Without a profile: it creates an enemy at the nearest point between 80 and 800 away from the player, if the camera sees
 * that point; then the point has a pause of 5 seconds. Such an enemy is invisible at first.
 *
 * The line "GEN_TARGET name" of a point names another point, at which a thrown enemy lands.
 */
void EnemyManager::update()
{
    Octaword targetName;
    s32 living = countEnemies();
    if (living < livingBefore) {
        f32 &destination = pause;
        destination = profile ? profile->lottery_cycle : 0.0f;
    }
    livingBefore = living;
    WarpEffect_update(&requestWarp);
    for (s32 i = 0; i < pointCount; ++i) {
        WarpEffect_update(&pointWarps[i]);
        pointPauses[i] -= game_pictureTime;
        if (pointPauses[i] < 0.0f)
            pointPauses[i] = 0.0f;
    }
    if (!enabled || (trigger && !trigger->on) || living >= livingMaximum)
        return;
    pause -= game_pictureTime;
    if (pause > 0.0f)
        return;

    s32 index = -1;
    Floats playerPosition = getPlayer()->position;
    if (profile) {
        if (chosenPoint < 0) {
            f32 nearest = 6.8056469e38f;    /* the greatest number of this processor */
            for (s32 i = 0; i < pointCount; ++i) {
                if (pointPauses[i] > 0.0f)
                    continue;
                Floats point = points[i]->position;
                f32 distance = squareDistance(point, playerPosition);
                if (isNearerAndVisible(point, distance, nearest)) {
                    nearest = distance;
                    chosenPoint = i;
                }
            }
        }
        if (chosenPoint < 0)
            return;
        index = chosenPoint;
        timer -= game_pictureTime;
        if (timer > 0.0f)
            return;
        if (profile->warp_flag) {
            WarpEffect *warp = pointCount ? &pointWarps[index] : &requestWarp;
            WarpEffect_open(warp, 1.0f);
            if (warp->state != WARP_OPEN)
                return;
        }
        timer = cycle;
        if (!profile->endless_flag && createdCount)
            return;
        chosenPoint = -1;
    } else {
        f32 nearest = 6.8056469e38f;
        for (s32 i = 0; i < pointCount; ++i) {
            if (pointPauses[i] > 0.0f)
                continue;
            f32 distance = squareDistance(points[i]->position, playerPosition);
            if (distance < nearest && distance > 80.0f * 80.0f && distance < 800.0f * 800.0f) {
                nearest = distance;
                index = i;
            }
        }
        if (index < 0)
            return;
        Floats point = points[index]->position;
        if (isHidden(point))
            return;
        pointPauses[index] = 5.0f;
    }

    if (areEmpty(enemyType.lo, enemyType.hi))
        return;
    if (pointCount) {
        place = points[index]->position;
        for (s32 i = 0; i < points[index]->lineCount; ++i) {
            Name32 line;
            char *words[8];
            strcpy(line.text, points[index]->lines[i]);
            if (!line.text[0] || enemy_splitWords(line.text, words, 8) < 2 || strcmp(words[0], "GEN_TARGET") != 0)
                continue;
            Octaword name;
            Octaword_fromText(&name, words[1]);
            simd::Vector landing = PlaceholderTable_find(stagePlaceholders, name)->position;
            if (profile) {
                /* A random place on the circle around the target. The first random number is not used: it was probably meant
                 * to be the radius. */
                f32 greatest = profile->drop_range;
                Random_float(gameRandom, 0.0f, greatest);
                f32 radius = profile->drop_range;
                f32 angle = Random_float(gameRandom, 0.0f, 6.2831855f);
                f32 x = fastCos(angle);
                f32 z = fastSin(angle);
                Floats direction = (Floats)__builtin_mips5900_ppacw(packFloats(z, 0.0f), packFloats(x, 0.0f));
                Floats offset = __builtin_mips5900_vmulf(15, direction, radius, direction);
                landing = __builtin_mips5900_vadd(15, landing, offset, offset);
            }
            target = landing;
            Octaword_fromText(&name, words[1]);
            targetName = name;
            break;
        }
    }

    Words xy = packFloats(1.0f, 1.0f);
    Words zw = packFloats(1.0f, 0.0f);
    Floats scale = (Floats)__builtin_mips5900_ppacw(zw, xy);
    Floats position = (Floats)place;
    /* The enemy looks at the player. */
    Floats direction = horizontalDirection(__builtin_mips5900_vsub(15, playerPosition, position, playerPosition));
    Entity *created = EnemyEntity_create(Octaword(enemyName()), enemyType, 0, position, direction, scale);
    EnemyPart *enemy = enemyPartOf(created);
    enemy->setListener(&interface);
    switch (entrance) {
    case ENTRANCE_PLACED:
        break;
    case ENTRANCE_MOTION:
        static const char *motion[] = {"appearance_type", "animseq"};
        enemy->setOptions(2, motion);
        break;
    case ENTRANCE_THROWN: {
        static const char *jump[] = {"appearance_type", "jump"};
        enemy->setOptions(2, jump);
        const char *fitHeight[] = {"FIT_HEIGHT", 0};
        f32 range = profile ? profile->landing_range : 0.0f;
        Name32 number;
        snprintf(number.text, sizeof(number.text), "%f", range);
        fitHeight[1] = number.text;
        enemy->setOptions(2, fitHeight);
        NameTable *values = getStageValues();
        Octaword key = landingPointName();
        Octaword value;
        value.lo = target;
        value.hi = 0;
        Variables_setText(values, key, value);
        if (pointCount) {
            /* targetName was never set if the point has no line GEN_TARGET. */
            const char *option[] = {"TARGET", 0};
            option[1] = (const char *)&targetName;
            enemy->setOptions(2, option);
        }
        break;
    }
    }
    enemy->start();
    if (!profile)
        Puppet_show(enemy->model(), 0);
    ++createdCount;
}

/* How many of the living enemies come from this manager. */
s32 EnemyManager::countEnemies()
{
    s32 count = 0;
    Entity *enemy = 0;
    while ((enemy = enemy_next(enemy)) != 0) {
        if (enemyPartOf(enemy)->getListener() == &interface)
            count++;
    }
    return count;
}

/* ---- What other objects can do with it ---- */

static inline bool sameOctaword(const Octaword &a, const Octaword &b)
{
    return sameName(a.lo, b.lo) && sameName(a.hi, b.hi);
}

/*
 * Sets an option: its name and its value. enemy_EnemySpawner_take calls it for each line that the stage has for the manager.
 *   ENEMY      the type of the enemies ("zak_gnd_nrm")
 *   TAG        the enemies appear at the points whose names begin with this
 *   GEN_PARAM  a row of the table genprof.exdb; it sets the type of the enemies, too
 *   TRAP_NAME  the switch that must be on
 */
void EnemyManagerInterface::setOptions(s32 count, const char *const *option)
{
    Octaword name, first, second;
    if (!count)
        return;
    Octaword_fromText(&name, option[0]);
    first = optionEnemy();
    if (sameOctaword(name, first)) {
        EnemyManager *self = manager;
        Octaword_fromText(&second, option[1]);
        self->enemyType = second;
        return;
    }
    second = optionTag();
    if (sameOctaword(name, second)) {
        manager->pointTag = quadword_fromText(option[1]);
        return;
    }
    second = optionGenParam();
    if (sameOctaword(name, second)) {
        EnemyManager *self = manager;
        Octaword_fromText(&first, option[1]);
        self->profile = generatorProfile_find(&first);
        manager->enemyType = manager->profile->generation_enemy;
        return;
    }
    second = optionTrapName();
    if (sameOctaword(name, second)) {
        EnemyManager *self = manager;
        Octaword_fromText(&first, option[1]);
        self->triggerName = first;
    }
}

/* Called once when all options are set: looks for the points and the switch and takes over what the profile says. */
void EnemyManagerInterface::start()
{
    EnemyManager *self = manager;
    s32 &count = self->pointCount;
    count = isEmpty(self->pointTag) ? 0 : enemy_System_countPlaces(&self->pointTag);
    if (manager->pointCount) {
        manager->points = new StagePoint *[manager->pointCount];
        manager->pointPauses = new f32[manager->pointCount];
        WarpEffect *&warps = manager->pointWarps;
        warps = new WarpEffect[manager->pointCount];
        for (s32 i = 0; i < manager->pointCount; ++i)
            manager->pointPauses[i] = 0;
        enemy_System_collectPlaces(&manager->pointTag, manager->points, 0);
    } else {
        manager->points = 0;
        manager->pointPauses = 0;
        manager->pointWarps = 0;
    }
    manager->livingBefore = 0;
    if (manager->profile) {
        /* in the order of EnemyEntrance */
        static const char *entrances[] = {"置", "演", "投", 0};
        manager->entrance = textList_findPrefix(entrances, (const char *)&manager->profile->generation_type);
        manager->livingMaximum = manager->profile->enemy_max;
        manager->cycle = manager->profile->generation_cycle;
    } else {
        manager->entrance = ENTRANCE_MOTION;
        manager->cycle = 0.0f;
    }
    if (!areEmpty(manager->triggerName.lo, manager->triggerName.hi)) {
        Entity *found = entities_find(&manager->triggerName);
        if (found)
            manager->trigger = (TriggerPart *)found->query(NAME16("Trigger"));
    }
    manager->timer = 0;
    for (s32 i = 0; i < manager->pointCount; ++i) {
        u128 position = manager->points[i]->position;
        WarpEffect_initialize(&manager->pointWarps[i], &position);
    }
    manager->pause = 0;
}

/* Lets the manager create enemies, or stops it. */
void EnemyManagerInterface::setEnabled(s32 on)
{
    manager->enabled = on;
}

/*
 * Asks for an enemy as soon as possible. Made for a manager without points, which creates enemies only on request: the enemy
 * starts at place and, if the profile says so, is thrown to target. A manager with points takes its first point in place of
 * place, and one without a profile does nothing. Returns 0 if the manager is stopped or has enough enemies. The camera enemy
 * zak_kiz_cam calls it when it sees the player.
 */
s32 EnemyManagerInterface::requestEnemy(const u128 *place, const u128 *target)
{
    EnemyManager *self = manager;
    if (!self->enabled || self->livingBefore >= self->livingMaximum)
        return 0;
    self->place = *place;
    self->chosenPoint = 0;
    self->pause = 0;
    self->target = *target;
    self->timer = 0;
    WarpEffect_initialize(&self->requestWarp, place);
    return 1;
}

/* Empty, and no caller is known. */
void EnemyManagerInterface::virtual_10()
{
}

/* ---- Names of joints and other parts of models, from a shared header. The manager does not use them. ---- */

extern "C" {
extern Octaword enemyManager_jointHead, enemyManager_jointBody, enemyManager_markCenter, enemyManager_markFlegL;
extern Octaword enemyManager_markFlegR, enemyManager_markHlm, enemyManager_markLgun, enemyManager_markRgun;
extern Octaword enemyManager_sensorZenmai, enemyManager_fxBs2Exp1;

/* Fills them at the start of the game. */
void enemyManager_initStatics(s32 construct, s32 priority)
{
    if (((priority ^ 0xFFFF) | (construct ^ 1)) == 0) {
        Octaword_fromText(&enemyManager_jointHead, "jnt_head");
        Octaword_fromText(&enemyManager_jointBody, "jnt_body");
        Octaword_fromText(&enemyManager_markCenter, "mark_center");
        Octaword_fromText(&enemyManager_markFlegL, "mark_FlegL");
        Octaword_fromText(&enemyManager_markFlegR, "mark_FlegR");
        Octaword_fromText(&enemyManager_markHlm, "mark_hlm");
        Octaword_fromText(&enemyManager_markLgun, "mark_Lgun");
        Octaword_fromText(&enemyManager_markRgun, "mark_Rgun");
        Octaword_fromText(&enemyManager_sensorZenmai, "sensor_zenmai");
        Octaword_fromText(&enemyManager_fxBs2Exp1, "fx_bs2_exp1_m");
    }
}

void enemyManager_runInitStatics()
{
    enemyManager_initStatics(1, 0xFFFF);
}
}
