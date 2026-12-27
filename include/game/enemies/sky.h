#ifndef GAME_ENEMIES_SKY_H
#define GAME_ENEMIES_SKY_H

/*
 * The flying enemy (settings row zak_sky_nrm). EnemyEntity_create makes it for the type "base". SkyEnemy is its process: all the
 * data of the enemy, and what it does in each state. The states and events are in sky_states.h.
 *
 *   Idle        goes to a point near it, chosen at random, circles there and watches for the player.
 *   Encounter   has seen the player: stops, turns to the player and plays the motion FIND.
 *   Approach    follows the player, until the player is near enough or until it has followed for long enough. Either way it
 *               attacks then.
 *   Impulse     the attack: stays where it is and plays the motion ATTACK. The motion says when the attack hits (event IMPACT).
 *   Escape      turns round and goes to a point behind it, then Idle again.
 *   Provoke     came to the edge of the mesh of ways in Approach: jeers at the player, then Escape.
 *   Damage      was hit: is thrown back, then Approach.
 *   Destruction was hit for the last time: flies away as a piece of debris and leaves items behind.
 *   Ghost       only the wind-up key of its back is still falling. When that is over too, the entity ends.
 *   Appearance  jumps to a landing point. No code sends the event for it; the same goes for Ambush and Leave, which do nothing.
 *
 * In spite of its name it does not leave the ground: all its movements are level, and update puts it on the ground wherever that is less than 10
 * above or below it. Only the name of its settings says "sky".
 */

#include "game/enemies/action.h"
#include "game/enemies/clut_animation.h"
#include "game/enemies/enemy_interface.h"
#include "game/enemies/enemy_matrix.h"
#include "game/enemies/navigation_sensors.h"
#include "game/enemies/navigation_walkers.h"
#include "game/enemies/puppet.h"
#include "game/enemies/settings.h"
#include "game/enemies/sky_states.h"
#include "game/enemies/zenmai.h"
#include "game/entity.h"

extern "C" void EnemyDebris_destruct(EnemyDebris *self) throw();       /* deletes the pieces */

struct PlayerPart;              /* what the player answers to query("player"): game/entity/parts.h */

/* The sequences of an enemy: a table of the disc (columns animation_exdb and clutanim_exdb of the profile), in the order of
 * EnemyMotion or EnemyColors. Several enemies share one table. */
template <class Clip> struct EnemySequences {
    virtual ~EnemySequences();
    u8 unknown_04[0x38 - 0x04];
    const Clip **sequences;             /* 0x38 */
    s32 count;                          /* 0x3C */

    const Clip *get(s32 number) const { return number < count ? sequences[number] : 0; } /* 0: it does not have this one */
};

/* The names of the motions, from the list D_006AA900. */
enum EnemyMotion {
    MOTION_INIT = 0,
    MOTION_DORMANT = 1,
    MOTION_IDLE = 2,
    MOTION_WALK = 3,
    MOTION_RUN = 4,
    MOTION_FIND = 5,
    MOTION_APPROACH = 6,
    MOTION_ATTACK = 7,
    MOTION_ATTACK_SP = 8,
    MOTION_ESCAPE = 9,
    MOTION_KNOCKBACK = 10,
    MOTION_HITSTOP = 11,
    MOTION_DAMAGE = 12,
    MOTION_DIE = 13,
    MOTION_DAMAGE_WP = 14,
    MOTION_SEARCH = 15,
    MOTION_APPEARANCE = 16,
    MOTION_LEAVE = 17,
    MOTION_JUMP = 18,
    MOTION_JUMP_Q = 19,
    MOTION_JUMP_L = 20,
    MOTION_JUMP_R = 21,
    MOTION_PROVOKE = 22,
    MOTION_LOOK = 23,
    MOTION_TUMBLE = 24,
    MOTION_DANCE = 25,
    MOTION_FINISH = 26,
    MOTION_SPIN = 27
};

/* The same for the changes of colors, from D_006AA978. */
enum EnemyColors {
    COLORS_BLINK = 0,
    COLORS_OFF = 1,
    COLORS_ZENMAI = 2,
    COLORS_LIGHT = 3
};

/* The last eight hits. A blow can reach an enemy several times (each of its shapes, several frames): it counts once. */
struct HitHistory {
    enum { SIZE = 8 };

    Hit entries[SIZE];
    s32 next;                           /* 0x280: the place of the next one */
};                                      /* 0x290 */

/* The debris of an enemy that has some as a member. */
struct OwnDebris : EnemyDebris {
    ~OwnDebris() throw() { EnemyDebris_destruct(this); }
};

/* A node of the model that turns: the drill of an enemy that has one. Its functions are in the file of the flame thrower. */
struct EnemyDrill {
    Puppet *puppet;                     /* 0: this enemy has none */
    s32 node;
    bool shown;                         /* 0x08 */
    bool still;                         /* 0x09: is drawn without the turning */
    f32 size;                           /* 0x0C: 0 to 1 */
    f32 growth;                         /* 0x10: of the size, for each second */
    f32 angle;                          /* 0x14: radians */
    f32 speed;                          /* 0x18: radians for each second */
};                                      /* 0x1C */

/* A node of the model that is shown or hidden: a fist. */
struct EnemyPunch {
    Puppet *puppet;                     /* 0: this enemy has none */
    s32 node;
    bool shown;                         /* 0x08 */
    bool still;                         /* 0x09: is not changed any more */
};                                      /* 0x0C */

namespace enemy {

struct SkyEnemyMachine;         /* the machine of this enemy together with its process: at the end */

/* What a state wants to happen when an action is over. */
struct SkyContinuation {
    virtual void run(ActionMachine *action, SkyEnemyMachine *machine) = 0;
};

/* The listeners of the actions of the enemy. Each hands on to what the present state has set, if anything. They are all the same;
 * the game has a class for each action. */
struct SkyActionEnd : ActionListener {
    SkyEnemyMachine *machine;      /* 0x04 */
    SkyContinuation *next;              /* 0x08: or 0 */
};

struct SkyMoveEnd : SkyActionEnd { virtual void onComplete(ActionMachine *action); };
struct SkyJumpEnd : SkyActionEnd { virtual void onComplete(ActionMachine *action); };
struct SkySpinEnd : SkyActionEnd { virtual void onComplete(ActionMachine *action); };
struct SkyAnimEnd : SkyActionEnd { virtual void onComplete(ActionMachine *action); };
struct SkyFlashEnd : SkyActionEnd { virtual void onComplete(ActionMachine *action); };
struct SkyVibrationEnd : SkyActionEnd { virtual void onComplete(ActionMachine *action); };
struct SkyKnockbackEnd : SkyActionEnd { virtual void onComplete(ActionMachine *action); };
struct SkyTimerEnd : SkyActionEnd { virtual void onComplete(ActionMachine *action); };

/* Tells the action Move where to go: always to SkyEnemy::target. */
struct SkyMoveGuide : MoveGuide {
    SkyEnemyMachine *machine;

    virtual simd::Vector getTarget(Move *move);
};

/* Carries out the commands in the motions: weapons and the parts of the model that move. */
struct SkyCommands : SignalHandler {
    SkyEnemyMachine *machine;

    virtual void onSignal(Anim *action, s32 count, const char **words);
};

/* The enemy comes to the edge of the mesh of ways. */
struct SkyWallListener : NavFlyerListener {
    SkyEnemyMachine *machine;

    virtual void onBlocked(NavFlyer *flyer, const simd::Vector *wanted, s32 count, s32 walls);
};

/* In Idle: the player is seen. */
struct SkyPlayerSeen : SightListener {
    SkyEnemyMachine *machine;

    virtual void onSeen(SightSensor *sensor);
};

/* In Approach: the player is near enough for an attack. */
struct SkyPlayerInReach : SightListener {
    SkyEnemyMachine *machine;

    virtual void onSeen(SightSensor *sensor);
};

/* What the entity answers to query("enemy"). */
struct SkyEnemyPart : EnemyInterface {
    SkyEnemyMachine *machine;

    virtual s32 getReturnCode() { return 0; }
    virtual const simd::Octaword *getType();
    virtual void setOptions(s32 count, const EnemyOption *options);
    virtual void setGenerator(void *generator);
    virtual void setListener(void *listener);
    virtual void *getListener();
    virtual void attack(s32 kind) {}
    virtual void start();
    virtual void remove(bool kill);
    virtual void hold(bool held) {}
    virtual bool isHeld() { return false; }
    virtual Puppet *getPuppet() { return 0; }
    virtual const simd::Octaword *getPlace();
    virtual void encounter() {}
    virtual void *getMembers(s32 *count);
    virtual s32 getMemberCount();
};

/* What the entity answers to query("monkey_hanger"). No monkey can hang from this enemy: the functions do nothing. */
struct SkyMonkeyPart {
    virtual void attach(void *monkey);
    virtual void detach();
    virtual void getPlace(EnemyMatrix *out);

    SkyEnemyMachine *machine;
};

struct SkyEnemy : zak_sky_nrm::Process {
    Entity *entity;                     /* 0x04 */
    SkyEnemyPart enemyPart;             /* 0x08 */
    OwnDebris debris;                   /* 0x10: what flies off when it is destroyed; also the answer to query("finishblow") */
    SkyMonkeyPart monkeyPart;           /* 0x18 */
    void *listener;                     /* 0x20: only kept for whoever asks for it */
    GeneratorInterface *generator;      /* 0x24: or 0 */
    PlayerPart *playerPart;             /* 0x28: what the player answers to query("player") */
    s32 logDepth;                       /* 0x2C: how many events are being handled, for the log */
    EnemyProfile *profile;              /* 0x30 */
    Puppet *puppet;                     /* 0x34 */
    s32 centerMark;                     /* 0x38: the number of the mark "mark_center" of the model */
    EnemyMatrix center;                 /* 0x40: this mark in the world, in the last preDraw */
    simd::Vector scale;                 /* 0x80: its size, before the growth with the distance */
    EnemySequences<AnimClip> *motions;  /* 0x90 */
    EnemySequences<ClutClip> *colors;   /* 0x94 */
    u8 unknown_98[0xA0 - 0x98];
    /* The next ones can be asked for (SkyEnemyPart), but this enemy takes no options, and nothing here writes them. */
    simd::Octaword type;                /* 0xA0 */
    simd::Octaword place;               /* 0xC0: the part of the stage where it stands */
    u8 unknown_E0[0x120 - 0xE0];
    simd::Octaword leaderName;          /* 0x120: probably: the default enemy has an option for a leader */
    u8 unknown_140[0x14C - 0x140];
    s32 unknown_14C, unknown_150;       /* 0 */
    s32 memberCount;                    /* 0x154: 0 */
    void *members;                      /* 0x158: 0 */
    s32 listedMemberCount;              /* 0x15C: 0 */
    HitHistory hits;                    /* 0x160 */
    Hit lastHit;                        /* 0x3F0 */
    NavFlyer flyer;                     /* 0x440: keeps it on the mesh of ways */
    SkyWallListener wallListener;       /* 0x4B0 */

    /* The actions: each with its listener and its machine (action.h). */
    Move move;                          /* 0x4C0 */
    SkyMoveEnd moveEnd;                 /* 0x530 */
    SkyMoveGuide moveGuide;             /* 0x53C */
    ActionMachine moveMachine;          /* 0x544 */
    Jump jump;                          /* 0x550 */
    SkyJumpEnd jumpEnd;                 /* 0x578 */
    ActionMachine jumpMachine;          /* 0x584 */
    Spin spin;                          /* 0x590: never started */
    SkySpinEnd spinEnd;                 /* 0x620 */
    ActionMachine spinMachine;          /* 0x62C */
    Anim anim;                          /* 0x638 */
    SkyAnimEnd animEnd;                 /* 0x664 */
    SkyCommands commands;               /* 0x670 */
    ActionMachine animMachine;          /* 0x678 */
    Flash flash;                        /* 0x684 */
    SkyFlashEnd flashEnd;               /* 0x69C */
    ActionMachine flashMachine;         /* 0x6A8 */
    Vibration vibration;                /* 0x6C0: never started */
    SkyVibrationEnd vibrationEnd;       /* 0x6F0 */
    ActionMachine vibrationMachine;     /* 0x6FC */
    Knockback knockback;                /* 0x710 */
    SkyKnockbackEnd knockbackEnd;       /* 0x760 */
    ActionMachine knockbackMachine;     /* 0x76C */
    Timer timer;                        /* 0x778: never started */
    SkyTimerEnd timerEnd;               /* 0x78C */
    ActionMachine timerMachine;         /* 0x798 */
    ActionTracer *actionLog[2];         /* 0x7A4: the tracer of these machines: its table of functions and &logDepth */

    SightSensor sight;                  /* 0x7AC: looks for the player in Idle and in Approach */
    SkyPlayerSeen playerSeen;           /* 0x7D4 */
    SkyPlayerInReach playerInReach;     /* 0x7DC */
    EntityHandle player;                /* 0x7E4: from the first frame on */
    EntityHandle leader;                /* 0x7EC: see leaderName; nothing reads it */
    simd::Vector target;                /* 0x800: where move goes */
    simd::Vector landingPoint;          /* 0x810: for Appearance; nothing here writes it */
    s32 unknown_820;                    /* 0x820: set to 0 at the start of an attack */
    f32 energy;                         /* 0x824: 10000 at the start; the column "life" of the profile is not read */
    bool alive;                         /* 0x828: false: the entity ends */
    bool looksNext;                     /* 0x829: the next Idle plays the motion LOOK first */

    Zenmai key;                         /* 0x830: the wind-up key on its back */
    ClutAnimation keyColors;            /* 0x900: the key glows with the beating of its spinner */
    ClutAnimation eyeColors;            /* 0x958: the texture clutanim_texture of the profile blinks */
    EnemyDrill drills[2];               /* 0x9B0 */
    EnemyPunch punches[1];              /* 0x9E8 */
    u8 unknown_9F4[0xBC0 - 0x9F4];      /* more parts of this kind, which the constructor switches off; no function here has them */
    s16 smoke[2];                       /* 0xBC0: a running effect: the smoke behind a fast enemy */

    SkyEnemy(zak_sky_nrm::Machine *machine) throw();
    virtual ~SkyEnemy() throw();

    /* The calls of the entity (create.cpp). */
    void initialize(Entity *entity, const simd::Octaword &name, const simd::Octaword &type, const simd::Vector &position,
                    const simd::Vector &direction, const simd::Vector &scale) throw();
    void findLeader() throw();
    s32 onHit(zak_sky_nrm::Machine *machine, Entity *source, s32 shape, const Hit *hit) throw();
    void onTouch(zak_sky_nrm::Machine *machine, Entity *other, s32 otherShape, s32 shape, const u128 &point) throw();
    bool getMatrix(zak_sky_nrm::Machine *machine, s32 unused, u128 point, Matrix *out) throw();
    void *query(u128 part) throw();

    /* The functions of the states. */
    virtual s32 updateApproach(zak_sky_nrm::Machine *machine);
    virtual s32 updateDamage(zak_sky_nrm::Machine *machine);
    virtual s32 updateDestruction(zak_sky_nrm::Machine *machine);
    virtual s32 updateEscape(zak_sky_nrm::Machine *machine);
    virtual s32 updateGhost(zak_sky_nrm::Machine *machine);
    virtual s32 updateIdle(zak_sky_nrm::Machine *machine);
    virtual s32 updateImpulse(zak_sky_nrm::Machine *machine);
    virtual const char *getName() { return "Base"; }
    virtual s32 enterAppearance(zak_sky_nrm::Machine *machine);
    virtual s32 enterApproach(zak_sky_nrm::Machine *machine);
    virtual s32 enterDamage(zak_sky_nrm::Machine *machine);
    virtual s32 enterDestruction(zak_sky_nrm::Machine *machine);
    virtual s32 enterEncounter(zak_sky_nrm::Machine *machine);
    virtual s32 enterEscape(zak_sky_nrm::Machine *machine);
    virtual s32 enterGhost(zak_sky_nrm::Machine *machine);
    virtual s32 enterIdle(zak_sky_nrm::Machine *machine);
    virtual s32 enterImpulse(zak_sky_nrm::Machine *machine);
    virtual s32 start(zak_sky_nrm::Machine *machine);
    virtual s32 interact(zak_sky_nrm::Machine *machine);
    virtual s32 enterLeave(zak_sky_nrm::Machine *machine);
    virtual s32 enterProvoke(zak_sky_nrm::Machine *machine);
    virtual s32 update(zak_sky_nrm::Machine *machine);
    virtual s32 preDraw(zak_sky_nrm::Machine *machine);
};                                      /* 0xBD0 */

/* What the entity has as one member: the state machine, the process that it moves, and the tracer that writes its log. The parts of the
 * process only know the machine and find the process in it. */
struct SkyEnemyMachine : zak_sky_nrm::Machine {
    u8 pad0C[0x10 - 0xC];
    SkyEnemy self __attribute__((aligned(16))); /* 0x10 */
    zak_sky_nrm::LogTracer log;                 /* 0xBE0 */

    SkyEnemyMachine() throw();
    s32 onHit(Entity *source, const s32 &shape, const Hit *hit) { return self.onHit(this, source, shape, hit); }
    void onTouch(Entity *other, s32 otherShape, s32 shape, const u128 &point) { self.onTouch(this, other, otherShape, shape, point); }
    void interact() { process->interact(this); }
    void update() { process->update(this); }
    void preDraw() { process->preDraw(this); }
};

} // namespace enemy

extern "C" {
/* Where the enemy looks for the player: the nearest of the points at which one aims. */
simd::Vector SkyEnemy_getPlayerPoint(enemy::SkyEnemy *self);
/* Jumps to a point. height: how high above the straight way. */
void SkyEnemy_jumpTo(enemy::SkyEnemy *self, const simd::Vector *destination, f32 height);
/* Looks for the triangle of the mesh of ways below the enemy; from then on it does not leave the mesh. */
void SkyEnemy_enterMesh(enemy::SkyEnemy *self);
}

#endif
