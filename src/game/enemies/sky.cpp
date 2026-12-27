/*
 * The flying enemy (zak_sky_nrm): what it does in each state. The header tells the whole story of it.
 */
#include "game/enemies/sky.h"
#include "game/enemies/ground.h"
#include "game/enemies/matrix_functions.h"
#include "name_compare.h"

using simd::Octaword;
using simd::Vector;

/* Texts of 16 and 32 characters. As constants they are names that are known when the game is compiled. */
union Name16 {
    char text[16];
    u128 name;
};
union Name32 {
    char text[32];
    Octaword name;
};

/* A long name of its own. matching device: with a constructor the compiler builds it where it belongs, without a copy in between. */
typedef int Words __attribute__((vector_size(16)));
struct Name {
    Words lo, hi;

    Name() {}
    Name(const Octaword &other) { lo = (const Words &)other.lo; hi = (const Words &)other.hi; }
    Name(const Name &other) { lo = other.lo; hi = other.hi; }
    bool operator==(const Name &other) const { return sameName((u128)lo, (u128)other.lo) && sameName((u128)hi, (u128)other.hi); }
};

/* A place or a direction that is handed on by its address. matching device: the constructor keeps the order on the stack. */
struct Point : Vector {
    Point(const Vector &other) { quad = other.quad; }
};

#define NAME16(text) (((const Name16){text}).name)
/* matching device: each long name in a small function of its own, so that it is copied from memory in one piece. */
#define NAME_32(function, characters) \
    static inline const Octaword &function() \
    { \
        static const Name32 constant = {characters}; \
        return constant.name; \
    }

#define RADIANS(degrees) ((degrees) * 0.017453291f)

/* What a search for objects near a point found. */
struct FoundObject {
    Entity *object;
    s32 shape;
};
struct FoundObjects {
    FoundObject *entries;
    s32 count, unknown_08, unknown_0C;
};

/* A piece of debris: here only how far it is. */
struct Debris {
    enum { OVER = 4 };

    u8 pad00[0x4C];
    s32 state;                          /* 0x4C */
};

/* An event in a motion, as it stands in the file of the motion: a name and arguments with names. */
struct MotionEvent {
    u128 name;
    u8 unknown_10[8];
    s32 argumentCount;                  /* 0x18 */
};
struct MotionArgument {
    u128 name;
    Octaword value;
};

/* Gets the events of a motion one by one. */
struct MotionEventReceiver {
    virtual void unknown_00();
    virtual void unknown_04();
    virtual void onEvent(const MotionEvent *event, const MotionArgument *arguments) = 0;
};

struct NavGraph;
struct RandomNumbers;
struct NumbersByName;

extern "C" {
extern NavGraph *navGraph_enemies;            /* the mesh of ways for the enemies (nav_enemy.nav) */
extern RandomNumbers gameRandom;
extern u8 preference_enemy_debug, preference_hideAll;       /* the developers' picture of the senses is switched on; not at the moment */
extern s64 D_006A2F28;                  /* the number of the next blow */

void *_Znwj(u32);
void _ZdlPv(void *);
s32 strcmp(const char *, const char *);
s32 atoi(const char *);
f32 atoff(const char *);
Name Octaword_fromText(const char *text) throw();
f32 Random_nextFloat(RandomNumbers *);     /* 0 to 1 */

/* The tables of the enemies. The first one gives its first row for a type that it does not know. */
EnemyProfile *enemy_System_findProfileOrDefault(const Octaword *type);
EnemyImpact *enemy_System_findImpact(const Octaword *name, s32);
EnemySequences<AnimClip> *enemy_System_acquireAnimSequences(const Octaword *table, u8);
EnemySequences<ClutClip> *enemy_System_acquireClutSequences(const Octaword *table);
void enemy_System_releaseAnimSequences(EnemySequences<AnimClip> *);     /* give them back */
void enemy_System_releaseClutSequences(EnemySequences<ClutClip> *);
void *enemy_System_getAnimAttributeTable();                              /* the speeds of motions, for Puppet::attributes */

/* Other objects. */
Entity *entities_find(const Octaword *name);
s32 isPlayer(Entity *);
Vector entity_getNearestTargetPoint(Entity *self, Vector from);    /* the nearest of its points target0 to target5 */
void FoundObjects_constructInSphere(FoundObjects *out, u128 center, f32 radius, Entity *without, u8 kinds);
void EntityHitList_destruct(FoundObjects *self);             /* its destructor */
s32 boss_HitHistory_isNew(const HitHistory *self, const Hit *hit);  /* 0: this blow is among them */
NumbersByName *getAreaValues();                     /* numbers that stay when the stage is loaded again */
void Variables_setNumber(NumbersByName *, const Octaword &name, s32 number);
void dropItems(const Vector *position, s32, s32 table, s32);    /* items fall down there: from the table "table_<number>" */
s32 sound_playAt(const Octaword *sound, u128 position, s32, s32, s32, s32, s32, f32 volume);

/* The puppet. */
void Puppet_construct(Puppet *self, Entity *owner, Vector position, Vector direction, const Octaword *model, const Name *motion); /* constructor */
void Puppet_destruct(Puppet *self);                   /* destructor */
void Puppet_addShapes(Puppet *, const Octaword *shapes);   /* gets the shapes for hits of this name ... */
void Puppet_addCollision(Puppet *, const Octaword *shapes);   /* ... and those for collisions */
void Puppet_setCulling(Puppet *, s32 culls);            /* whether it is left out when the camera does not see it */
void Puppet_setDetailRange(Puppet *, s32 level, f32 nearest, f32 farthest);     /* the distances for a level of detail */
void Puppet_reserveSounds(Puppet *, u32 count);            /* room for so many sounds and effects of the motions */
void Puppet_reserveEffects(Puppet *, u32 count);
void Puppet_play(Puppet *, const AnimClip *clip, u32 layer, u8 now);  /* plays a motion */
void Puppet_setOptions(Puppet *, const Octaword *options, u32 layer, u8 now);   /* other options for the motion that plays */
void Puppet_visitEvents(Puppet *, MotionEventReceiver *);    /* hands on the events of this frame */
void Puppet_setPosition(Puppet *, const Vector *position);
void Puppet_setDirection(Puppet *, Floats direction);
void Puppet_turnTo(Puppet *, Floats direction);     /* turns there in the next frames */
void Puppet_show(Puppet *, s32 shown);
u8 Puppet_isOnScreen(Puppet *, s32 checksZone);         /* whether the camera sees it */
s32 Puppet_replaceTextureNumber(Puppet *, s32 texture, s32 other);    /* exchanges a texture */
EnemyMatrix *Puppet_getMatrix(Puppet *);               /* where the model stands */
void Puppet_setMatrix(Puppet *, const EnemyMatrix *);  /* puts it somewhere */
EnemyMatrix Puppet_markMatrixByName(Puppet *, const Name &mark) throw();  /* a mark or a node in the world */
EnemyMatrix Puppet_getNodeMatrixByName(Puppet *, const Name &node) throw();
s32 Puppet_findMark(Puppet *, const Octaword *mark);  /* the number of a mark, -1: there is none */
s32 Puppet_getMarkMatrix(Puppet *, s32 mark, EnemyMatrix *out);
s32 Puppet_getMarkMatrixByName(Puppet *, const Octaword *mark, EnemyMatrix *out);    /* 0: there is no such mark */
void Puppet_update(Puppet *);                       /* one frame of the motions */
void Puppet_onLocalMatricesChanged(Puppet *);                       /* works out all nodes from the motion */
void Puppet_preDraw(Puppet *);                       /* before the drawing */
f32 getEnemyScale();                                /* enemies grow with the distance to the camera: by this factor */

/* The parts of the enemy. */
void ClutAnimation_setClip(ClutAnimation *self, const ClutClip *clip);
void ClutAnimation_update(ClutAnimation *self);
void Zenmai_initialize(Zenmai *self, Puppet *puppet, const char *node, s32 axis, EnemyDebris *debris);
void Zenmai_preDraw(Zenmai *self);                   /* preDraw */
void Zenmai_update(Zenmai *self);                   /* update */
void Zenmai_show(Zenmai *self, s32 shown);
void Zenmai_showBody(Zenmai *self, s32 shown);        /* false: only the key of the enemy is drawn */
void Zenmai_setDirection(Zenmai *self, f32 direction);
void Zenmai_fallOff(Zenmai *self);                   /* the key falls off */
u128 Zenmai_getPosition(Zenmai *self);                   /* its place in the world */
void Pulse_start(KeySpinner *self);               /* starts it */
void enemy_Drill_initialize(EnemyDrill *self, Puppet *, const char *node);
void enemy_Drill_preDraw(EnemyDrill *self);               /* preDraw */
void enemy_Drill_update(EnemyDrill *self);               /* update */
void enemy_Drill_show(EnemyDrill *self, s32 shown, u8 full);
void enemy_Drill_setExpansionRate(EnemyDrill *self, f32 growth);
void enemy_Drill_setRotationSpeed(EnemyDrill *self, f32 speed);
void enemy_Punch_initialize(EnemyPunch *self, Puppet *, const char *node);
void enemy_Punch_preDraw(EnemyPunch *self);               /* preDraw */
void enemy_Punch_update(EnemyPunch *self);               /* update: does nothing */
void enemy_Punch_show(EnemyPunch *self, s32 shown);
void EnemyDebris_addPiece(EnemyDebris *self, s32 piece, s32 kind, u128 position, u128 direction, u128 pivot);
void Debris_launch(Debris *self, u128 direction, u128, f32 delay, f32 strength);    /* throws it away */
void Debris_update(Debris *self);                   /* one frame */
EnemyMatrix Debris_getMatrix(Debris *self) throw();    /* where it is */
s32 enemyEffect_playWithMatrix(s16 *effect, const Octaword *name, const EnemyMatrix *matrix, s32);   /* starts an effect */
s32 enemyEffect_updateMatrix(s16 *effect, const EnemyMatrix *matrix);  /* moves it; two frames without this and it ends */

/* The senses and the ways. */
void SightSensor_update(SightSensor *self, const Vector *position, const Vector *direction, const Vector *target);
NavTriangle *NavGraph_findTriangle(NavGraph *, Vector point);   /* the triangle below or above a point */
Vector NavTriangle_getCentre(NavTriangle *);                    /* its middle */
void NavFlyer_start(NavFlyer *self, NavTriangle *triangle, const Vector *position);
Vector NavFlyer_move(NavFlyer *self, const Vector *wanted);
void nav_drawPlane(const Vector *plane, const Vector *position, const Vector &color, u8, f32 size);     /* draws a wall */
f32 Vector_getW(Floats v);                            /* w */

/* What the commands of the motions create: the name of the new object, its kind as a text, where, in which direction or where to. */
void *ThrownStone_create(const Name &name, const char *kind, u128 position, u128 landing, Entity *owner);
void *Bullet_create(const Name &name, const char *kind, u128 position, u128 direction, Entity *owner);
void *ReturnBullet_create(const Name &name, const char *kind, u128 position, u128 direction, Entity *owner, Entity *target);
void *Missile_create(const Name &name, const char *kind, u128 position, u128 direction, Entity *target, Entity *owner);
void *ShockWave_create(const Name &name, const char *kind, u128 position, Entity *owner);
}

/* Octaword_fromText for a name that is there already. */
static inline void setName(Octaword *name, const char *text)
{
    ((void (*)(Octaword *, const char *))Octaword_fromText)(name, text);
}

/* Filled in when the program starts (skyEnemy_initStatics). Other files of the enemies have the same four; this one only uses skyEnemy_endOptions. */
static Octaword skyEnemy_centerMark, skyEnemy_explosionEffect;
static Octaword skyEnemy_endOptions, skyEnemy_dizzyOptions;   /* options of a motion: go on at once with the clip "END" or "DIZZY" */

extern "C" inline const Octaword *enemy_getCenterMarkName();

/* ---- From a shared header: most files of the enemies have copies of these. ---- */

extern "C" {

/* The point moved up or down to the ground, if there is ground at most 10 above or below it. */
s128 skyEnemy_findGround(const s128 *point)
{
    return groundNear(point, 10.0f);
}

/* Moves the figure of the enemy to the ground at its place. */
void skyEnemy_putOnGround(Puppet *puppet)
{
    s128 point = puppet->position.quad;
    s128 ground = skyEnemy_findGround(&point);
    Puppet_setPosition(puppet, (const Vector *)&ground);
}

/* As the function above, for ground at most this height above or below the point. Nobody calls this copy. */
s128 skyEnemy_findGroundWithin(const s128 *point, f32 height)
{
    return groundNear(point, height);
}

/* Plays a sound at a place. Returns its number. */
s32 skyEnemy_playSound(const Octaword *sound, u128 position, f32 volume)
{
    return sound_playAt(sound, position, 64, 64, 0, 0, 0, volume);
}

}

/* Makes an object at a given place. */
inline void *operator new(__SIZE_TYPE__, void *place) { return place; }

namespace enemy {

using namespace zak_sky_nrm;

/* ---- Beginning and end ---- */

/* The members do the rest: the debris, the handles, the changes of colors. */
SkyEnemy::~SkyEnemy() throw()
{
    Puppet *figure = puppet;
    if (figure) {
        Puppet_destruct(figure);
        _ZdlPv(figure);
    }
    if (motions)
        enemy_System_releaseAnimSequences(motions);
    if (colors)
        enemy_System_releaseClutSequences(colors);
}

NAME_32(colorsTable, "clutanim_zak_gnd_nrm")

/* Called right after the constructor. Reads the settings, makes the figure and gives it to all actions. The motion INIT begins at once: its
 * signals tell which weapons and moving parts the model has (SkyCommands). */
void SkyEnemy::initialize(Entity *newEntity, const Octaword &, const Octaword &typeName, const Vector &position, const Vector &direction,
                          const Vector &newScale) throw()
{
    entity = newEntity;
    profile = enemy_System_findProfileOrDefault(&typeName);
    scale = newScale;
    motions = enemy_System_acquireAnimSequences(&profile->animation_exdb, 1);
    {
        Octaword table = colorsTable();
        colors = enemy_System_acquireClutSequences(&table);
    }
    Puppet *figure = (Puppet *)_Znwj(sizeof(Puppet));
    Name noMotion = Octaword_fromText(0);
    Puppet_construct(figure, newEntity, position, direction, &profile->model_exdb, &noMotion);
    figure->scale = newScale;
    puppet = figure;
    figure->stopped = false;
    figure->playsEvents = true;
    Puppet_addShapes(figure, &profile->mark_sensor);
    if (profile->wall_collision)
        Puppet_addCollision(puppet, &profile->model_exdb);
    Puppet_setCulling(puppet, 1);
    Puppet_setDetailRange(puppet, 0, 0.0f, 1000.0f);
    puppet->attributes = enemy_System_getAnimAttributeTable();
    puppet->hasShadow = true;
    Puppet_reserveSounds(puppet, 2);
    Puppet_reserveEffects(puppet, 2);
    puppet->adaptsInterval = true;
    s32 mark = Puppet_findMark(puppet, enemy_getCenterMarkName());
    centerMark = mark < 0 ? 0 : mark;

    Puppet *mover = puppet;
    mover->listener = &anim.signals;
    move.puppet = mover;
    jump.puppet = mover;
    spin.puppet = mover;
    anim.puppet = mover;
    flash.puppet = mover;
    vibration.puppet = mover;
    knockback.puppet = mover;
    Puppet_play(puppet, motions->get(MOTION_INIT), 0, 1);

    keyColors.initialize("meka_zenmai_o", false, true);
    ClutAnimation_setClip(&keyColors, colors->get(COLORS_ZENMAI) + 2);      /* begins with the third line */
    eyeColors.initialize((const char *)&profile->clutanim_texture, false, false);
    ClutAnimation_setClip(&eyeColors, colors->get(COLORS_BLINK));
    energy = 10000.0f;
    looksNext = false;
}

/* In the first frame, when the other objects of the stage are there: looks for the object with the name leaderName. */
void SkyEnemy::findLeader() throw()
{
    /* matching device: two copies of `this`, one for each half of the name. */
    SkyEnemy *self = this;
    asm("" : "+r"(self));
    SkyEnemy *owner = this;
    EntityHandle *handle = &leader;
    Words zeros = __builtin_mips5900_pceqw((Words)leaderName.lo, (Words)(s128)0);
    s32 halfEmpty;
    /* matching device: emptyName for the first half in one piece; the pointer passes through it unchanged. */
    asm("ppach %0,$0,%2\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(halfEmpty), "+r"(owner) : "r"(zeros));
    const Octaword *name = &owner->leaderName;
    s32 empty = halfEmpty && emptyName(self->leaderName.hi);
    if (!(u8)empty)
        EntityHandle_assign(handle, entities_find(name));
}

/* ---- What happens to it from outside ---- */

NAME_32(weakPointSound, "COM3_Hit_WeakPoint")
NAME_32(hitSound, "COM3_Hit_Critical")

/* Whether a name begins with these letters. matching device: the comparison of the letters step by step. */
static inline s32 beginsWith(s128 name, s128 start)
{
    register s128 key asm("t7") = start;
    m2c_ee_v2di mask;
    m2c_ee_v2di value = (m2c_ee_v2di)name;
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(key));
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(mask));
    asm("pand %0,%0,%1" : "+r"(value) : "r"(mask));
    asm("pceqw %0,%1,%0" : "+r"(key) : "r"(value));
    s32 result;
    asm("ppach %0,$0,%1\n\tnor %0,%0,$0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(key));
    return result;
}

/* Another object hits it. A hit from behind (it goes in the direction in which the enemy looks) costs weak_damage of the profile more.
 * With the last hit the enemy becomes a piece of debris; if that hit came from behind, its key falls off separately. If the player hit it,
 * the pieces are not thrown here: probably the player's attack does it, through query("finishblow"). At the end the event damage or
 * destruction. Returns 0 for a blow that has counted already, otherwise 1. */
s32 SkyEnemy::onHit(Machine *machine, Entity *source, s32, const Hit *hit) throw()
{
    HitHistory *history = &hits;
    if (!boss_HitHistory_isNew(history, hit))
        return 0;
    s32 present = hits.next;
    s32 place = history->next;
    hits.next = present == HitHistory::SIZE - 1 ? 0 : present + 1;
    history->entries[place] = *hit;
    /* Other enemies do it no harm. */
    if (source && beginsWith(source->name.lo, NAME16("enemy")))
        return 1;

    u128 towards = hit->direction;
    bool weak = false;
    lastHit = *hit;
    energy -= lastHit.power;
    f32 fromBehind = firstLane(dotLanes((Floats)puppet->direction.quad, normalizeCopy((Floats)towards)));
    if (fromBehind > 0.0f) {
        energy -= profile->weak_damage;
        weak = true;
    }
    u128 position = puppet->position;
    Octaword sound;
    if (weak)
        sound = weakPointSound();
    else
        sound = hitSound();
    skyEnemy_playSound(&sound, position, 1.0f);

    if (energy <= 0.0f) {
        u128 middle = center.row[3];
        u128 pivot = subtractQuads(middle, Puppet_getMatrix(puppet)->row[3]);
        u128 direction = puppet->direction;
        u128 foot = Puppet_getMatrix(puppet)->row[3];
        EnemyDebris_addPiece(&debris, EnemyDebris::BODY, fromBehind > 0.0f, foot, direction, pivot);
        if (!isPlayer(source)) {
            Debris *body = debris.pieces[EnemyDebris::BODY];
            if (body) {
                u128 foot = Puppet_getMatrix(puppet)->row[3];
                Debris_launch(body, lastHit.direction, foot, 0.1f, 1.0f);
            }
        }
        if (fromBehind >= 0.0f && !debris.pieces[EnemyDebris::KEY]) {
            /* When the key is gone, items fall down at its place. */
            struct KeyGone : ZenmaiListener {
                virtual void onGone(Zenmai *key)
                {
                    Vector place;
                    place = Zenmai_getPosition(key);
                    dropItems(&place, 0, 100, 0);
                }
            };
            /* matching device: `static KeyGone keyGone;` written out, so that the mark is set before the object is made. */
            static s8 isMade __attribute__((aligned(8)));
            static u32 keyGone __attribute__((aligned(8)));
            if (!isMade) {
                isMade = 1;
                new (&keyGone) KeyGone;
            }
            key.listener = (ZenmaiListener *)&keyGone;
            Zenmai_fallOff(&key);
            if (!isPlayer(source)) {
                Debris *piece = debris.pieces[EnemyDebris::KEY];
                if (piece) {
                    u128 foot = Puppet_getMatrix(puppet)->row[3];
                    Debris_launch(piece, lastHit.direction, foot, 0.1f, 1.0f);
                }
            }
        }
    }
    machine->dispatch(energy > 0.0f ? EVENT_DAMAGE : EVENT_DESTRUCTION);
    return 1;
}

/* Another object touches it: nothing. */
void SkyEnemy::onTouch(Machine *, Entity *, s32, s32, const u128 &) throw()
{
}

/* The only point that others can ask for is "target0", at which one aims: the middle of the body. */
bool SkyEnemy::getMatrix(Machine *, s32, u128 point, Matrix *out) throw()
{
    if (sameName(point, NAME16("target0"))) {
        *(EnemyMatrix *)out = center;
        return true;
    }
    return false;
}

/* The parts that others can ask for. */
void *SkyEnemy::query(u128 part) throw()
{
    static const Name16 enemyName = {"enemy"};
    if (sameName(part, enemyName.name))
        return &enemyPart;
    if (sameName(part, NAME16("finishblow")))
        return &debris;
    return nameDifference(part, NAME16("monkey_hanger")) == 0 ? &monkeyPart : 0;
}

/* ---- The part "enemy" ---- */

/* The name of the type, for whoever counts or looks for enemies. Nothing in this file writes it. */
const Octaword *SkyEnemyPart::getType()
{
    return &machine->self.type;
}

/* Nobody calls this one and SkyEnemyPart_returnZeroAfterSetGenerator. Probably they are functions of the part that are not virtual. */
extern "C" s32 SkyEnemyPart_returnZeroAfterGetType()
{
    return 0;
}

/* Who made the enemy; it is told when the enemy is taken away (remove). */
void SkyEnemyPart::setGenerator(void *generator)
{
    machine->self.generator = (GeneratorInterface *)generator;
}

/* This second unused routine probably belongs to the sky enemy part and also returns zero. */
extern "C" s32 SkyEnemyPart_returnZeroAfterSetGenerator()
{
    return 0;
}

/* The name of the part of the stage where the enemy is. Nothing in this file writes it. */
const Octaword *SkyEnemyPart::getPlace()
{
    return &machine->self.place;
}

/* The other enemies of its group and their number: always none. */
void *SkyEnemyPart::getMembers(s32 *count)
{
    s32 listed = machine->self.listedMemberCount;
    void *members = machine->self.members;
    *count = listed;
    return members;
}

s32 SkyEnemyPart::getMemberCount()
{
    return machine->self.memberCount;
}

/* The listener is only kept: this enemy never calls it. */
void SkyEnemyPart::setListener(void *listener)
{
    machine->self.listener = listener;
}

void *SkyEnemyPart::getListener()
{
    return machine->self.listener;
}

/* This enemy has no options. */
void SkyEnemyPart::setOptions(s32, const EnemyOption *)
{
}

/* Called once when the enemy is in its place: from now on it stays on the mesh of ways. */
void SkyEnemyPart::start()
{
    SkyEnemy_enterMesh(&machine->self);
    machine->dispatch(EVENT_IDLE);
}

/* Takes the enemy out of the stage: it can no longer be seen and does not come back when the stage is loaded again. kill: the entity ends
 * as well. */
void SkyEnemyPart::remove(bool kill)
{
    Puppet_show(machine->self.puppet, 0);
    Variables_setNumber(getAreaValues(), machine->self.entity->name, 1);
    GeneratorInterface *generator = machine->self.generator;
    if (generator)
        generator->removeOne();
    if (kill)
        machine->self.alive = false;
}

/* ---- What it notices ---- */

/* In Idle: it stops and goes over to Encounter. */
void SkyPlayerSeen::onSeen(SightSensor *)
{
    enemy_ActionMachine_dispatch(&machine->self.moveMachine, ACTION_CANCEL);
    machine->dispatch(EVENT_ENCOUNTER);
}

/* In Approach: it stops and attacks. */
void SkyPlayerInReach::onSeen(SightSensor *)
{
    enemy_ActionMachine_dispatch(&machine->self.moveMachine, ACTION_CANCEL);
    machine->dispatch(EVENT_IMPULSE);
}

static inline bool isInSet(u32 set, s32 number) { return set >> number & 1; }
static inline const Vector *wallOf(const NavFlyer *flyer, s32 number) { return &flyer->planes[number]; }

/* The enemy cannot go on because the mesh of ways ends there. In Approach it gives up and jeers at the player. In Idle it turns back to the
 * middle of the triangle where it is, in Escape it stops fleeing; both at a single wall only if its target is behind this wall. */
void SkyWallListener::onBlocked(NavFlyer *flyer, const Vector *wanted, s32 count, s32 walls)
{
    s32 wall = -1;
    for (s32 i = 0; i < 3; i++) {
        if (isInSet(walls, i)) {
            wall = i;
            break;
        }
    }
    NavTriangle *triangle = flyer->triangle;
    switch (machine->state->getId()) {
    case STATE_APPROACH:
        machine->dispatch(EVENT_PROVOKE);
        break;
    case STATE_IDLE:
        if (count == 0 || count == 2) {
            machine->self.target = NavTriangle_getCentre(triangle);
        } else {
            s128 plane = wallOf(flyer, wall)->quad;
            if (firstLane(dotLanes((Floats)plane, machine->self.target)) + getW(plane) < 0.0f)
                machine->self.target = NavTriangle_getCentre(triangle);
        }
        break;
    case STATE_ESCAPE:
        if (count == 0 || count == 2) {
            machine->dispatch(EVENT_IDLE);
        } else {
            Vector color;
            color = makeVector(1.0f, 0.0f, 0.0f, 0.5f);
            nav_drawPlane(wallOf(flyer, wall), wanted, color, 1, 10.0f);
            Vector plane = *wallOf(flyer, wall);
            if (firstLane(dotLanes(plane, machine->self.target)) + Vector_getW(plane) < 0.0f)
                machine->dispatch(EVENT_IDLE);
        }
        break;
    }
}

}

extern "C" Vector SkyEnemy_getPlayerPoint(enemy::SkyEnemy *self)
{
    Puppet *puppet = self->puppet;
    return entity_getNearestTargetPoint(self->player.object, puppet->position);
}

namespace enemy {

/* ---- The commands in the motions ---- */

NAME_32(zenmaiCommand, "Zenmai")
NAME_32(drillCommand, "Drill")
NAME_32(punchCommand, "Punch")
NAME_32(stoneCommand, "Stone")
NAME_32(stoneName, "enemy_stone")
NAME_32(bulletCommand, "Bullet")
NAME_32(bulletName, "enemy_bullet")
NAME_32(returnBulletCommand, "Rbullet")
NAME_32(returnBulletName, "returnbullet")
NAME_32(missileCommand, "Missile")
NAME_32(missileName, "enemy_missile")
NAME_32(shockWaveCommand, "Shockwave")
NAME_32(shockWaveName, "enemy_shockwave")

static inline u128 directionOf(Puppet *puppet) { return puppet->direction; }
static inline Entity *playerOf(SkyEnemyMachine *machine) { return machine->self.player.object; }

/* A signal from the options of a motion, split into words. The first word says what is meant. The sequence INIT sets up what the model has:
 *
 *   Zenmai <number> init <node> <axis>    the key on its back          Zenmai <number> rotate <direction>
 *   Drill <number> init <node>            a drill                      Drill <number> expand|rotate <speed>, disp <0 or 1>
 *   Punch <number> init <node>            a fist                       Punch <number> disp <0 or 1>
 *
 * The others let something fly from a mark or a node of the model, but only while the camera sees the enemy. <kind> is handed on to the
 * new object:
 *
 *   Stone <kind> <mark>       ahead, as far as the player is           Rbullet <kind> <mark>     can be sent back
 *   Bullet <kind> <mark>      straight ahead                           Missile <kind> <mark>     follows the player
 *   Shockwave <kind> <node>   over the ground
 */
void SkyCommands::onSignal(Anim *, s32, const char **words)
{
    Name command = Octaword_fromText(words[0]);
    if (command == Name(zenmaiCommand())) {
        if (strcmp(words[2], "init") == 0) {
            Zenmai_initialize(&machine->self.key, machine->self.puppet, words[3], atoi(words[4]), &machine->self.debris);
        } else if (strcmp(words[2], "rotate") == 0) {
            Zenmai_show(&machine->self.key, 1);
            Zenmai_setDirection(&machine->self.key, atoff(words[3]));
            Pulse_start(&machine->self.key.spinner);
        }
        return;
    }
    if (command == Name(drillCommand())) {
        s32 number = atoi(words[1]);
        if (strcmp(words[2], "init") == 0) {
            enemy_Drill_initialize(&machine->self.drills[number], machine->self.puppet, words[3]);
        } else if (strcmp(words[2], "expand") == 0) {
            enemy_Drill_show(&machine->self.drills[number], 1, 0);
            enemy_Drill_setExpansionRate(&machine->self.drills[number], atoff(words[3]));
        } else if (strcmp(words[2], "rotate") == 0) {
            enemy_Drill_show(&machine->self.drills[number], 1, 0);
            enemy_Drill_setRotationSpeed(&machine->self.drills[number], atoff(words[3]));
        } else if (strcmp(words[2], "disp") == 0) {
            enemy_Drill_show(&machine->self.drills[number], atoi(words[3]) != 0, 0);
        }
        return;
    }
    if (command == Name(punchCommand())) {
        s32 number = atoi(words[1]);
        if (strcmp(words[2], "init") == 0) {
            enemy_Punch_initialize(&machine->self.punches[number], machine->self.puppet, words[3]);
        } else if (strcmp(words[2], "disp") == 0) {
            enemy_Punch_show(&machine->self.punches[number], atoi(words[3]) != 0);
        }
        return;
    }
    if (!Puppet_isOnScreen(machine->self.puppet, 0))
        return;

    if (command == Name(stoneCommand())) {
        EnemyMatrix mark = Puppet_markMatrixByName(machine->self.puppet, Octaword_fromText(words[2]));
        s128 aim = SkyEnemy_getPlayerPoint(&machine->self).quad;
        s128 from = mark.row[3].quad;
        Floats way = subtract((Floats)aim, (Floats)from);
        Floats level = (Floats)withY(way, 0.0f);
        f32 distance = __builtin_sqrtf(firstLane(dotLanes(level, level)));
        f32 height = getY(aim) + 10.0f;
        Floats ahead = machine->self.puppet->direction;
        ahead = ::scale(ahead, distance);
        Floats landing = add((Floats)from, ahead);
        ThrownStone_create(Name(stoneName()), words[1], from, withY(landing, height), machine->self.entity);
        return;
    }
    if (command == Name(bulletCommand())) {
        EnemyMatrix mark = Puppet_markMatrixByName(machine->self.puppet, Octaword_fromText(words[2]));
        const EnemyMatrix *model = Puppet_getMatrix(machine->self.puppet);
        /* The direction (0, 0, 1) of the model in the world. */
        Floats z;
        z = __builtin_mips5900_vsub(11, unitW, unitW, z);
        z = __builtin_mips5900_vaddbc(4, unitW, unitW, 8, z);
        Floats ahead = __builtin_mips5900_vmulbc(15, floats(model->row[0]), z, 1, floats(model->row[0]));
        ahead = __builtin_mips5900_vmaddbc(15, ahead, floats(model->row[1]), z, 2, ahead);
        ahead = __builtin_mips5900_vmaddbc(15, ahead, floats(model->row[2]), z, 4, ahead);
        Bullet_create(Name(bulletName()), words[1], mark.row[3], (u128)ahead, machine->self.entity);
        return;
    }
    if (command == Name(returnBulletCommand())) {
        EnemyMatrix mark = Puppet_markMatrixByName(machine->self.puppet, Octaword_fromText(words[2]));
        ReturnBullet_create(Name(returnBulletName()), words[1], mark.row[3], directionOf(machine->self.puppet),
                                  machine->self.entity, playerOf(machine));
        return;
    }
    if (command == Name(missileCommand())) {
        EnemyMatrix mark = Puppet_markMatrixByName(machine->self.puppet, Octaword_fromText(words[2]));
        Missile_create(Name(missileName()), words[1], mark.row[3], directionOf(machine->self.puppet), playerOf(machine),
                             machine->self.entity);
        return;
    }
    if (command == Name(shockWaveCommand())) {
        EnemyMatrix node = Puppet_getNodeMatrixByName(machine->self.puppet, Octaword_fromText(words[2]));
        ShockWave_create(Name(shockWaveName()), words[1],
                               (u128)withHeight((m2c_ee_v4si)node.row[3].quad, heightOf((m2c_ee_v4si)machine->self.puppet->position.quad)),
                               machine->self.entity);
    }
}

/* ---- The ends of the actions ---- */

/* What all listeners below do: an action is over, and the present state goes on as it has planned. */
static inline void runNext(const SkyActionEnd *end, ActionMachine *action)
{
    if (end->next)
        end->next->run(action, end->machine);
}

void SkyMoveEnd::onComplete(ActionMachine *action) { runNext(this, action); }

/* Asked in each frame of a movement: SkyEnemy::target can change on the way. */
Vector SkyMoveGuide::getTarget(Move *)
{
    return machine->self.target;
}

void SkyJumpEnd::onComplete(ActionMachine *action) { runNext(this, action); }
void SkySpinEnd::onComplete(ActionMachine *action) { runNext(this, action); }
void SkyAnimEnd::onComplete(ActionMachine *action) { runNext(this, action); }
void SkyFlashEnd::onComplete(ActionMachine *action) { runNext(this, action); }
void SkyVibrationEnd::onComplete(ActionMachine *action) { runNext(this, action); }
void SkyKnockbackEnd::onComplete(ActionMachine *action) { runNext(this, action); }
void SkyTimerEnd::onComplete(ActionMachine *action) { runNext(this, action); }

/* ---- The states ---- */

/* The entity calls it once, after initialize: from Dormant to Idle at once. */
s32 SkyEnemy::start(Machine *machine)
{
    machine->dispatch(EVENT_IDLE);
    return 0;
}

}

extern "C" {

void SkyEnemy_jumpTo(enemy::SkyEnemy *self, const Vector *destination, f32 height)
{
    f32 zero = 0;
    s128 target = destination->quad;
    enemy_ActionMachine_dispatch(&self->jumpMachine, enemy::ACTION_CANCEL);
    Puppet *puppet = self->puppet;
    self->jump.puppet = puppet;
    self->jump.begin(0, getY((s128)puppet->position.quad), getY(target), height, 196.0f);

    /* Beside the jump a level movement that takes the same time. */
    Floats way = subtract((Floats)target, self->puppet->position);
    f32 duration = self->jump.duration;
    Floats level = (Floats)withY(way, zero);
    f32 speed = __builtin_sqrtf(firstLane(dotLanes(level, level))) / duration;
    enemy_ActionMachine_dispatch(&self->jumpMachine, enemy::ACTION_REQUEST);
    self->target = (u128)target;
    /* matching device: a variable whose address is taken keeps the last call from becoming a jump. */
    const s128 &kept = target;
    self->move.puppet = self->puppet;
    self->move.turnsPuppet = true;
    self->move.plane = enemy::Move::PLANE_XZ;
    self->move.begin(speed, zero, zero);
    self->move.target = (u128)target;
    self->move.nearDistance = zero;
    self->move.closest = zero;
    self->move.timeLeft = duration;
    self->move.endless = false;
    enemy_ActionMachine_dispatch(&self->moveMachine, enemy::ACTION_REQUEST);
}

void SkyEnemy_enterMesh(enemy::SkyEnemy *self)
{
    Vector position = self->puppet->position;
    NavTriangle *triangle = NavGraph_findTriangle(navGraph_enemies, position);
    if (triangle) {
        self->flyer.listener = &self->wallListener;
        NavFlyer_start(&self->flyer, triangle, &position);
    }
}

}

namespace enemy {

/* Which motion the action plays when it starts. */
static inline void setMotion(Anim &anim, const AnimClip *clip)
{
    anim.clipRef = clip;
    anim.layer = 0;
    anim.now = false;
    anim.usesRefs = true;
}

/* Appearance: jumps to landingPoint and is idle from then on. */
s32 SkyEnemy::enterAppearance(Machine *)
{
    struct Landed : SkyContinuation {
        virtual void run(ActionMachine *, SkyEnemyMachine *machine)
        {
            SkyEnemy_enterMesh(&machine->self);
            machine->dispatch(EVENT_IDLE);
        }
    };
    static Landed landed;
    s128 found = skyEnemy_findGround((const s128 *)&landingPoint);
    Vector ground;
    ground = (u128)found;
    Floats way = subtract((Floats)found, puppet->position);
    f32 height = profile->jump_height;
    jumpEnd.next = &landed;
    moveEnd.next = 0;
    SkyEnemy_jumpTo(this, &ground, __builtin_fabsf(getY(way)) + height);
    Puppet_play(puppet, motions->get(MOTION_JUMP), 0, 0);
    return 0;
}

/* A rotation around the y axis. */
static inline EnemyMatrix rotationY(f32 angle)
{
    EnemyMatrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = m2c_ee_vec4_bits(c, 0.0f, -s, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = position;
    return EnemyMatrix(m);
}

/* A rotation around the x axis. */
static inline EnemyMatrix rotationX(f32 angle)
{
    EnemyMatrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = m2c_ee_vec4_bits(1.0f, 0.0f, 0.0f, 0.0f);
    u128 y = simd_Vector_make(0.0f, c, s, 0.0f);
    u128 z = simd_Vector_make(0.0f, -s, c, 0.0f);
    u128 position = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = position;
    return EnemyMatrix(m);
}

/* matching device: a vector through a general register. */
static inline Floats asFloats(u128 v) { return (Floats)v; }

/* The point p of the space of the matrix m. */
static inline Floats transform(const EnemyMatrix &m, Floats p)
{
    Floats sum = p;
    sum = __builtin_mips5900_vmulbc(15, asFloats(m.row[0].quad), p, 1, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, asFloats(m.row[1].quad), p, 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, asFloats(m.row[2].quad), p, 4, sum);
    return __builtin_mips5900_vmaddbc(15, sum, asFloats(m.row[3].quad), p, 8, sum);
}

/* Idle: watches for the player. Usually it goes to a point walk_stride away, in a direction chosen at random, with the motion WALK, and
 * circles there until it sees the player: this movement does not end by itself. If looksNext is set, it stands still and plays the motion
 * LOOK first; then Idle begins anew. That happens when a wall has cut an Escape short. */
s32 SkyEnemy::enterIdle(Machine *)
{
    struct Again : SkyContinuation {
        virtual void run(ActionMachine *, SkyEnemyMachine *machine) { machine->dispatch(EVENT_IDLE); }
    };
    static Again again;
    const EnemyProfile *settings = profile;
    f32 nearRange = settings->alert_range;
    f32 angle = RADIANS(settings->vis_angle);
    bool needsClearView = settings->wall_collision == 0;
    sight.range = settings->vis_range;
    sight.height = 40.0f;
    sight.needsClearView = needsClearView;
    sight.sees = false;
    sight.angle = angle;
    sight.nearRange = nearRange;
    sight.listener = &playerSeen;
    if (looksNext && motions->get(MOTION_LOOK)) {
        setMotion(anim, motions->get(MOTION_LOOK));
        animEnd.next = &again;
        enemy_ActionMachine_dispatch(&animMachine, ACTION_REQUEST);
        moveEnd.next = 0;
        enemy_ActionMachine_dispatch(&moveMachine, ACTION_CANCEL);
    } else {
        u128 ahead = m2c_ee_vec4_bits(0.0f, 0.0f, settings->walk_stride, 1.0f);
        f32 direction = Random_nextFloat(&gameRandom) * 6.2831855f;
        EnemyMatrix turn = rotationY(direction);
        Floats goal = add(puppet->position, transform(turn, (Floats)ahead));
        s128 point = (s128)goal;
        target = (u128)skyEnemy_findGround(&point);
        const EnemyProfile *settings = profile;
        move.puppet = puppet;
        move.plane = Move::PLANE_XZ;
        move.turnsPuppet = true;
        move.begin(settings->walk_velocity, settings->walk_acceleration, RADIANS(settings->walk_yaw_velocity));
        move.deceleration = profile->walk_deceleration;
        move.endless = true;
        move.timeLeft = 0.0f;
        moveEnd.next = &again;      /* never runs: an endless movement is not completed */
        enemy_ActionMachine_dispatch(&moveMachine, ACTION_REQUEST);
        if (!motions->get(MOTION_WALK))
            setMotion(anim, motions->get(MOTION_IDLE));
        else
            setMotion(anim, motions->get(MOTION_WALK));
        animEnd.next = 0;
        enemy_ActionMachine_dispatch(&animMachine, ACTION_REQUEST);
    }
    looksNext = !looksNext;
    return 0;
}

static inline bool isDebugDrawing()
{
    bool drawing = false;
    if (preference_enemy_debug)
        drawing = preference_hideAll == 0;
    return drawing;
}

/* Looks for the player. The sensor calls SkyPlayerSeen::onSeen. */
s32 SkyEnemy::updateIdle(Machine *)
{
    SightSensor *eyes = &sight;
    sight.drawn = isDebugDrawing();
    sight.drawMode = true;
    Point direction = puppet->direction;
    Point position = puppet->position;
    Point playerPoint = SkyEnemy_getPlayerPoint(this);
    SightSensor_update(eyes, &position, &direction, &playerPoint);
    return 0;
}

/* Encounter: turns to the player, one full turn for each second, and plays the motion FIND. Then it follows the player. */
s32 SkyEnemy::enterEncounter(Machine *)
{
    struct Follow : SkyContinuation {
        virtual void run(ActionMachine *, SkyEnemyMachine *machine)
        {
            machine->dispatch(EVENT_APPROACH);
            machine->self.puppet->turns = false;
        }
    };
    static Follow follow;
    setMotion(anim, motions->get(MOTION_FIND));
    animEnd.next = &follow;
    enemy_ActionMachine_dispatch(&animMachine, ACTION_REQUEST);
    puppet->turnSpeed = 6.2831855f;
    Floats way = SkyEnemy_getPlayerPoint(this);
    Puppet_turnTo(puppet, subtract(way, puppet->position));
    return 0;
}

NAME_32(approachSmoke, "fx_zak_ComRun_m")

/* Approach: follows the player with the motion RUN and leaves smoke behind. It attacks as soon as the player is within attack_range
 * (SkyPlayerInReach), but also when the movement is over: 10 from the player, or after alert_sustain_time seconds. */
s32 SkyEnemy::enterApproach(Machine *)
{
    struct Attack : SkyContinuation {
        virtual void run(ActionMachine *, SkyEnemyMachine *machine) { machine->dispatch(EVENT_IMPULSE); }
    };
    static Attack attack;
    const EnemyProfile *settings = profile;
    sight.listener = &playerInReach;
    f32 angle = RADIANS(settings->vis_angle);
    f32 reach = settings->attack_range;
    bool needsClearView = settings->wall_collision == 0;
    sight.range = reach;
    sight.height = 40.0f;
    sight.nearRange = reach;
    sight.angle = angle;
    sight.needsClearView = needsClearView;
    move.turnsPuppet = true;
    move.puppet = puppet;
    move.plane = Move::PLANE_XZ;
    sight.sees = false;
    move.begin(settings->run_velocity, settings->run_acceleration, RADIANS(settings->run_yaw_velocity));
    const EnemyProfile *times = profile;
    move.deceleration = times->run_deceleration;
    move.closest = 0.0f;
    move.nearDistance = 100.0f;
    move.timeLeft = times->alert_sustain_time;
    move.endless = false;
    moveEnd.next = &attack;
    enemy_ActionMachine_dispatch(&moveMachine, ACTION_REQUEST);
    Puppet_play(puppet, motions->get(MOTION_RUN), 0, 0);
    Octaword effect = approachSmoke();
    enemyEffect_playWithMatrix(smoke, &effect, Puppet_getMatrix(puppet), 1);
    return 0;
}

/* Looks whether the player is within reach (SkyPlayerInReach::onSeen), and makes the ground below the player the target of the movement. The
 * smoke follows the enemy. */
s32 SkyEnemy::updateApproach(Machine *)
{
    SightSensor *eyes = &sight;
    sight.drawn = isDebugDrawing();
    sight.drawMode = true;
    {
        Point direction = puppet->direction;
        Point position = puppet->position;
        Point playerPoint = SkyEnemy_getPlayerPoint(this);
        SightSensor_update(eyes, &position, &direction, &playerPoint);
    }
    Point playerPoint = SkyEnemy_getPlayerPoint(this);
    target = (u128)skyEnemy_findGround((const s128 *)&playerPoint);
    enemyEffect_updateMatrix(smoke, Puppet_getMatrix(puppet));
    return 0;
}

/* Impulse, the attack: stops and plays the motion ATTACK, then flees. The hits come from the events and commands in the motion. */
s32 SkyEnemy::enterImpulse(Machine *)
{
    /* Never runs: the movement has been broken off, and no other one begins in this state. */
    struct EndMotion : SkyContinuation {
        virtual void run(ActionMachine *, SkyEnemyMachine *machine) { Puppet_setOptions(machine->self.puppet, &skyEnemy_endOptions, 0, 0); }
    };
    struct Flee : SkyContinuation {
        virtual void run(ActionMachine *, SkyEnemyMachine *machine) { machine->dispatch(EVENT_ESCAPE); }
    };
    static EndMotion endMotion;
    static Flee flee;
    moveEnd.next = 0;
    enemy_ActionMachine_dispatch(&moveMachine, ACTION_CANCEL);
    moveEnd.next = &endMotion;
    setMotion(anim, motions->get(MOTION_ATTACK));
    animEnd.next = &flee;
    enemy_ActionMachine_dispatch(&animMachine, ACTION_REQUEST);
    unknown_820 = 0;
    return 0;
}

/* The motion does everything. */
s32 SkyEnemy::updateImpulse(Machine *)
{
    return 0;
}

NAME_32(escapeSmoke, "fx_zak_ComRun_m")

/* Escape: turns round and goes to the point that is attack_escape_range behind it, with the motion RUN. There the motion goes on to its clip
 * "END", and after that the enemy is idle again. */
s32 SkyEnemy::enterEscape(Machine *)
{
    struct EndMotion : SkyContinuation {
        virtual void run(ActionMachine *, SkyEnemyMachine *machine) { Puppet_setOptions(machine->self.puppet, &skyEnemy_endOptions, 0, 0); }
    };
    struct Rest : SkyContinuation {
        virtual void run(ActionMachine *, SkyEnemyMachine *machine)
        {
            machine->self.looksNext = false;
            machine->dispatch(EVENT_IDLE);
        }
    };
    static EndMotion endMotion;
    static Rest rest;
    Octaword effect;
    Floats from = Puppet_getMatrix(puppet)->row[3];
    Vector behind;
    behind = subtract(from, ::scale(puppet->direction, profile->attack_escape_range));
    target = (u128)skyEnemy_findGround((const s128 *)&behind);
    const EnemyProfile *settings = profile;
    move.puppet = puppet;
    f32 turnSpeed = RADIANS(settings->run_yaw_velocity);
    move.turnsPuppet = true;
    move.plane = Move::PLANE_XZ;
    move.begin(settings->run_velocity, settings->run_acceleration, turnSpeed);
    move.deceleration = profile->run_deceleration;
    move.timeLeft = 0.0f;
    move.endless = false;
    moveEnd.next = &endMotion;
    enemy_ActionMachine_dispatch(&moveMachine, ACTION_REQUEST);
    setMotion(anim, motions->get(MOTION_RUN));
    animEnd.next = &rest;
    enemy_ActionMachine_dispatch(&animMachine, ACTION_REQUEST);
    flyer.blocked = false;      /* so that the listener hears of a wall that it knows already */
    effect = escapeSmoke();
    /* matching device: the copy of the name is complete before the next call. */
    asm volatile("" : : : "memory");
    enemyEffect_playWithMatrix(smoke, &effect, Puppet_getMatrix(puppet), 1);
    return 0;
}

/* The smoke follows the enemy. */
s32 SkyEnemy::updateEscape(Machine *)
{
    enemyEffect_updateMatrix(smoke, Puppet_getMatrix(puppet));
    return 0;
}

/* Provoke: plays the motion PROVOKE, then flees; at once if it has no such motion. */
s32 SkyEnemy::enterProvoke(Machine *machine)
{
    struct Flee : SkyContinuation {
        virtual void run(ActionMachine *, SkyEnemyMachine *machine) { machine->dispatch(EVENT_ESCAPE); }
    };
    static Flee flee;
    if (motions->get(MOTION_PROVOKE) == 0) {
        machine->dispatch(EVENT_ESCAPE);
        return 0;
    }
    setMotion(anim, motions->get(MOTION_PROVOKE));
    animEnd.next = &flee;
    enemy_ActionMachine_dispatch(&animMachine, ACTION_REQUEST);
    return 0;
}

NAME_32(damageSmoke, "fx_zak_ComRun_m")

/* Damage: everything else stops. The enemy turns to where the hit came from and is thrown back, flashing, with the motion KNOCKBACK. Then it
 * follows the player. */
s32 SkyEnemy::enterDamage(Machine *)
{
    struct Follow : SkyContinuation {
        virtual void run(ActionMachine *, SkyEnemyMachine *machine) { machine->dispatch(EVENT_APPROACH); }
    };
    static Follow follow;
    timerEnd.next = 0;
    enemy_ActionMachine_dispatch(&timerMachine, ACTION_CANCEL);
    moveEnd.next = 0;
    enemy_ActionMachine_dispatch(&moveMachine, ACTION_CANCEL);
    animEnd.next = 0;
    enemy_ActionMachine_dispatch(&animMachine, ACTION_CANCEL);
    setMotion(anim, motions->get(MOTION_KNOCKBACK));
    animEnd.next = 0;
    enemy_ActionMachine_dispatch(&animMachine, ACTION_REQUEST);
    flashEnd.next = 0;
    flash.begin(0.5f);
    enemy_ActionMachine_dispatch(&flashMachine, ACTION_REQUEST);

    Vector tilt;
    Vector direction;
    Floats away = normalizeCopy(lastHit.direction);
    direction.quad = (u128)away;
    Puppet_setDirection(puppet, negate(away));
    EnemyMatrix lean = rotationX(0.7853982f);
    tilt = transform(lean, upVector());
    knockback.begin(&direction, &tilt, 300.0f, 2000.0f, 0.1f, 6.2831855f, 0.0f, 0.0f);
    knockbackEnd.next = &follow;
    enemy_ActionMachine_dispatch(&knockbackMachine, ACTION_REQUEST);
    Octaword effect = damageSmoke();
    enemyEffect_playWithMatrix(smoke, &effect, Puppet_getMatrix(puppet), 1);
    return 0;
}

/* The smoke follows the enemy. */
s32 SkyEnemy::updateDamage(Machine *)
{
    enemyEffect_updateMatrix(smoke, Puppet_getMatrix(puppet));
    return 0;
}

/* Nothing sends the event "leave". */
s32 SkyEnemy::enterLeave(Machine *)
{
    return 0;
}

/* Destruction: from now on the model is where the debris is (preDraw), also when the camera does not see it. */
s32 SkyEnemy::enterDestruction(Machine *)
{
    Puppet *figure = puppet;
    figure->placesModel = false;
    figure->rests = false;
    Puppet_setCulling(figure, 0);
    return 0;
}

/* Moves the debris. When it is over, items fall down 10 above its place, from the table pd_table of the profile, and it is noted that this
 * enemy is destroyed, so that it does not come back when the stage is loaded again. */
s32 SkyEnemy::updateDestruction(Machine *machine)
{
    Debris *body = debris.pieces[EnemyDebris::BODY];
    if (body) {
        Debris_update(body);
        if (body->state == Debris::OVER) {
            Floats above = add(center.row[3], (Floats)makeVector(0.0f, 10.0f, 0.0f, 1.0f));
            s32 table = profile->pd_table;
            Vector place;
            place = above;
            dropItems(&place, 0, table, 0);
            Variables_setNumber(getAreaValues(), entity->name, 1);
            machine->dispatch(EVENT_GHOST);
        }
    }
    return 0;
}

/* Ghost: of the enemy only the falling key is drawn. */
s32 SkyEnemy::enterGhost(Machine *)
{
    puppet->hasShadow = false;
    Zenmai_showBody(&key, 0);
    return 0;
}

/* Ends the entity as soon as the key is gone, at once if it never fell off. */
s32 SkyEnemy::updateGhost(Machine *)
{
    if (key.isGone) {
        Puppet_show(puppet, 0);
        alive = false;
    }
    return 0;
}

/* ---- The passes, in every state ---- */

/* A matrix that makes everything larger or smaller. */
static inline EnemyMatrix sizeMatrix(u128 factors)
{
    EnemyMatrix m;
    setDiagonal(m, (Floats)factors);
    return EnemyMatrix(m);
}

/* Puts the model where the puppet or the debris is, gives it the new colors and moves the parts that the program moves. Remembers where the
 * middle of the body is. */
s32 SkyEnemy::preDraw(Machine *)
{
    /* matching device: the first call from single variables. */
    s32 current = keyColors.current;
    s32 source = keyColors.source;
    Puppet *drawn = puppet;
    const ClutSlot *slots = keyColors.slots;
    Puppet_replaceTextureNumber(drawn, source, slots[current].texture);
    slots = eyeColors.slots;
    Puppet_replaceTextureNumber(puppet, eyeColors.source, slots[eyeColors.current].texture);

    Puppet *figure = puppet;
    s128 size = scale.quad;
    f32 growth = getEnemyScale();
    Debris *body = debris.pieces[EnemyDebris::BODY];
    figure->scale = ::scale((Floats)size, growth);
    if (body) {
        EnemyMatrix place = Debris_getMatrix(body) * sizeMatrix(puppet->scale);
        Puppet_setMatrix(puppet, &place);
    }
    Zenmai_preDraw(&key);
    for (s32 i = 0; i < 2; ++i)
        enemy_Drill_preDraw(&drills[i]);
    enemy_Punch_preDraw(&punches[0]);
    if (!debris.pieces[EnemyDebris::KEY])
        Puppet_onLocalMatricesChanged(puppet);
    Puppet_preDraw(puppet);
    Puppet_getMarkMatrix(puppet, centerMark, &center);
    if (debris.pieces[EnemyDebris::BODY])
        Puppet_setPosition(puppet, &center.row[3]);
    return 0;
}

/* Entity::onHit as a plain function. */
typedef s32 (*OnHit)(Entity *self, Entity *source, s32 shape, const Hit *hit);

/* Lets the events in the present motion take effect. There is one: IMPACT, the moment when an attack hits. */
s32 SkyEnemy::interact(Machine *)
{
    struct Impacts : MotionEventReceiver {
        SkyEnemy *enemy;

        /* IMPACT with NAME (a row of enemyimpact.exdb) and MARK (a mark of the model): hits everything around the mark, within the
         * radius of the row. The hits go away from the enemy. */
        virtual void onEvent(const MotionEvent *event, const MotionArgument *arguments)
        {
            if (differentName(event->name, NAME16("IMPACT")))
                return;
            static u128 names[2] = {NAME16("NAME"), NAME16("MARK")};
            s32 found = 0;
            const Octaword *impactName = 0;
            const Octaword *mark = 0;
            s32 count = event->argumentCount;
            for (s32 i = 0; i < count; ++i) {
                for (s32 j = 0; j < 2; ++j) {
                    /* matching device: the place in the list before its beginning. */
                    const MotionArgument *argument = (const MotionArgument *)(i * sizeof(MotionArgument) + (u32)arguments);
                    if (sameName(names[j], argument->name)) {
                        s32 bit = 1 << j;
                        if (found & bit)
                            continue;
                        found |= bit;
                        switch (j) {
                        case 0: impactName = &argument->value; break;
                        case 1: mark = &argument->value; break;
                        }
                        break;
                    }
                }
            }
            if ((found & 3) != 3)
                return;
            EnemyMatrix place;
            if (!Puppet_getMarkMatrixByName(enemy->puppet, mark, &place))
                return;
            EnemyImpact *impact = enemy_System_findImpact(impactName, 1);
            FoundObjects near;
            FoundObjects_constructInSphere(&near, place.row[3], impact->radius, enemy->entity, 4);
            Hit hit;
            hit.direction = (u128)0;
            hit.position = (u128)0;
            hit.power = impact->damage;
            static const Name16 kind = {"enemy"};
            hit.kind = kind.name;
            s64 serial = D_006A2F28++;
            *(volatile s64 *)&hit.serial = serial;     /* matching device: volatile, so that it is stored last */
            for (s32 i = 0; i < near.count; ++i) {
                FoundObject *entry = (FoundObject *)(i * sizeof(FoundObject) + (u32)near.entries);
                /* matching device: object->onHit(enemy->entity, entry->shape, &hit) in single steps with fixed registers. */
                register Entity *object asm("a0") = entry->object;
                Floats away = normalize(subtract(object->position, enemy->puppet->position));
                const OnHit *functions = *(const OnHit **)object;
                asm("" : "+r"(functions));
                Entity *source = enemy->entity;
                asm("" : "+r"(source));
                const Hit *blow = &hit;
                register OnHit strike asm("v0") = functions[6];
                s32 shape = entry->shape;
                hit.direction = away;
                strike(object, source, shape, blow);
            }
            EntityHitList_destruct(&near);
        }
    };
    Puppet *figure = puppet;
    if (figure->zoneState) {
        Impacts impacts;
        impacts.enemy = this;
        Puppet_visitEvents(figure, &impacts);
    }
    return 0;
}

/* The number of the state. matching device: machine->state->getId(), with the pointer read from two addresses. */
typedef s32 (*GetId)(ActionState *self);
static inline s32 getStateId(ActionMachine *machine, ActionState *const &state)
{
    return (*(const GetId **)machine->state)[2](state);
}

/* Moves everything on by one frame: first the state, then the actions, then keeps the enemy on the mesh of ways and on the ground, unless it
 * has been destroyed. Nothing moves while its part of the stage is not in use. */
s32 SkyEnemy::update(Machine *machine)
{
    if (puppet->zoneState) {
        machine->state->update(machine, machine->process);
        ActionMachine *jumping = &jumpMachine;
        animMachine.action->update(&animMachine);
        moveMachine.action->update(&moveMachine);
        jumping->action->update(jumping);
        spinMachine.action->update(&spinMachine);
        flashMachine.action->update(&flashMachine);
        vibrationMachine.action->update(&vibrationMachine);
        knockbackMachine.action->update(&knockbackMachine);
        timerMachine.action->update(&timerMachine);
        if (machine->state->getId() != STATE_DESTRUCTION) {
            Vector wanted = puppet->position;
            Vector allowed = NavFlyer_move(&flyer, &wanted);
            Puppet_setPosition(puppet, &allowed);
        }
        if (getStateId(jumping, jumpMachine.state) == ACTION_IDLE && machine->state->getId() != STATE_DESTRUCTION)
            skyEnemy_putOnGround(puppet);
        Zenmai *zenmai = &key;      /* matching device: its address before the next call */
        Puppet_update(puppet);
        keyColors.share = key.spinner.pulse;
        ClutAnimation_update(&keyColors);
        ClutAnimation_update(&eyeColors);
        Zenmai_update(zenmai);
        for (s32 i = 0; i < 2; ++i)
            enemy_Drill_update(&drills[i]);
        enemy_Punch_update(&punches[0]);
    }
    return 0;
}

} // namespace enemy

extern "C" {

/* Makes the names at the beginning of the file. The compiler made this function and the next one, which runs before main, from four
 * variables that begin with Octaword_fromText. */
void skyEnemy_initStatics(s32 construct, s32 priority)
{
    if (((priority ^ 0xFFFF) | (construct ^ 1)) == 0) {
        setName(&skyEnemy_centerMark, "mark_center");
        setName(&skyEnemy_explosionEffect, "fx_zak_PigExp_m");
        setName(&skyEnemy_endOptions, "t0jf_END:");
        setName(&skyEnemy_dizzyOptions, "t0jf_DIZZY:");
    }
}

void skyEnemy_runInitStatics()
{
    skyEnemy_initStatics(1, 0xFFFF);
}

}

/* The name of the mark in the middle of a model. matching device: behind its use, so that it stays a function of its own. */
NAME_32(markName, "mark_center")
extern "C" inline const Octaword *enemy_getCenterMarkName()
{
    static Octaword name = markName();
    return &name;
}
