#ifndef GAME_ENTITY_H
#define GAME_ENTITY_H

/*
 * Entity: the base class of every object of the game world (docs/game/classes.md lists the classes).
 *
 * The names Entity, simd::Octaword and simd::Vector are the original ones, from the signature
 *   void enemy::zak_srb_nrm::BaseProcess::initialize(Entity*, const simd::Octaword&, const simd::Octaword&,
 *                                                    const simd::Vector&, const simd::Vector&, const simd::Vector&)
 * whose two Octaword arguments are the name of the object and the name of its type. query is original as well: "Entity [%s]
 * was found, but the query of its SeEntityHolderInterface failed" (OrderAddEntitySe_run). All other names here are ours.
 */

#include "game/types.h"

#ifdef __cplusplus

struct Matrix;

/* What onHit gets. The field names come from the code that fills it (Missile_interact, BreathEntity_onTouch). */
struct Hit {
    simd::Vector direction;
    simd::Vector position;  /* where it hits, or 0 */
    f32 power;
    u128 kind;              /* 16-byte name of what hits */
    s64 serial;             /* the same for all hits of one blow (D_006A2F28 counts them) */
};

/* What the object is, as a bit number: entities_setRunningKinds sets the mask of the kinds that run, all others stop. The
 * meaning of each kind comes from the classes that have it. */
enum EntityKind {
    ENTITY_SYSTEM = 1,  /* cameras, launchers of demos, managers */
    ENTITY_PLAYER = 2,  /* the player, vehicles, what the player's costumes create */
    ENTITY_MONKEY = 3,
    ENTITY_ENEMY = 4,
    ENTITY_GIMMICK = 5, /* everything that belongs to the stage: switches, platforms, cameras of the stage */
    ENTITY_BOSS = 6,
    ENTITY_SHOT = 7,    /* bullets, bombs, traps, shock waves */
    ENTITY_ITEM = 8
};

enum EntityLife {
    ENTITY_NEW = 0,     /* the next pass of preDraw makes it ENTITY_ALIVE */
    ENTITY_ALIVE = 1,
    ENTITY_DEAD = 2     /* Entity_kill called onKill; deleted when nothing refers to it any more */
};

/*
 * The global table (EntityTable_preDraw, _draw, _interact, _update) calls four virtual functions of all objects in each frame,
 * in this order:
 *
 *   preDraw   puts the object where it is now: writes position, gives the model its matrix, enters the shape of the object
 *             for hit tests (collision_addBox, collision_addSphere). Also while the game is paused. A new object gets a second call in
 *             its first pass; one that is created during the pass is called in the same pass.
 *   draw      draws what is no model: beams, markers, and with the debug display switched on (isDebugDisplayOn) names and shapes
 *   interact  mostly acts on other objects: finds the ones near it by their shapes (FoundObjects_constructInSphere), hits them, pushes the
 *             player. MGSRadarEntity draws its radar here. Not while the game or the kind is stopped.
 *   update    moves the object on by one frame: timers, states. Not while the game or the kind is stopped.
 *
 * A class may add more virtual functions behind these.
 */
struct Entity {
    simd::Octaword name;
    simd::Vector position;  /* where other objects see it; preDraw writes it */
    const char *className;  /* the tag of the class: "AntLion" */
    s32 size;               /* sizeof the class */
    s32 kind;               /* EntityKind */
    s32 state;              /* EntityLife */
    bool runsAlways;        /* also while its kind is stopped */
    s32 references;         /* handles that point to it (EntityHandle_construct) */

    Entity(const char *className, s32 size, const simd::Octaword &name, s32 kind);

    /* 0x00, 0x04: the destructor, and the one that also frees the object */
    virtual ~Entity() throw() {}
    /* 0x08: the part of the object with this 16-byte name ("MessagePipe", "SeEntHolder", "enemy_manager"), or 0 */
    virtual void *query(u128 part);
    /* 0x0C: the matrix of a point of the object ("root", "target", ...); false if it has no such point */
    virtual bool getMatrix(u128 point, Matrix *out);
    /* 0x10: called once by Entity_kill, which removes an object: effects end, sounds stop */
    virtual void onKill();
    /* 0x14: another object touches it, for example the player stands on it. An object can have several shapes; shape is
     * the number it gave to the one that is touched (100, 101, ...), otherShape the one of the other object. */
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    /* 0x18: another object hits it at one of its shapes. 0: the hit has no effect, 1: it counts, 2: for example a hit
     * without damage, 3: the target throws the shot back. Some callers accept only 1. */
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();   /* 0x1C */
    virtual void draw();      /* 0x20 */
    virtual void interact();  /* 0x24 */
    virtual void update();    /* 0x28 */
};

/* A class below Entity uses the place after references for its first members: they begin at 0x58, not at sizeof(Entity). */

/*
 * The states of an entity (AimingState, VIdleState, ...): the entity passes its calls on to the current one. EntityState is
 * our name. EntityStateMachine_preDraw calls onFirstPreDraw once and then onPreDraw, EntityStateMachine_update onFirstUpdate once and then onUpdate.
 */
struct EntityState {
    s32 machine;
    bool updated, drawn, left;
    s32 frames;
    f32 time;
    void *owner;
    simd::Octaword name;

    EntityState(simd::Octaword name);

    virtual ~EntityState() throw() {}   /* 0x00, 0x04 */
    virtual void onPreDraw();           /* 0x08 */
    virtual void onFirstPreDraw();      /* 0x0C */
    virtual void onUpdate();            /* 0x10 */
    virtual void onFirstUpdate();       /* 0x14 */
    virtual void onDraw();              /* 0x18 */
    virtual void virtual_1C();          /* 0x1C: after onUpdate if EntityStateMachine_enableExtraStep asked for it; no state has its own */
    virtual void onInteract();          /* 0x20 */
    virtual void onTouch(Entity *other, s32 shape, u128 point); /* 0x24 */
    virtual simd::Octaword virtual_28(); /* 0x28: an empty name; one state has its own */
};

#else /* C */

typedef struct Entity Entity;
struct Matrix;
struct Hit;

/* The virtual functions of Entity; the C++ declaration above says what each does. */
typedef struct EntityMethods {
    void (*destruct)(Entity *self);
    void (*destroy)(Entity *self);      /* the destructor that also frees the object */
    void *(*query)(Entity *self, u128 part);
    _Bool (*getMatrix)(Entity *self, u128 point, struct Matrix *out);
    void (*onKill)(Entity *self);
    void (*onTouch)(Entity *self, Entity *other, s32 otherShape, s32 shape, u128 point);
    s32 (*onHit)(Entity *self, Entity *source, s32 shape, const struct Hit *hit);
    void (*preDraw)(Entity *self);
    void (*draw)(Entity *self);
    void (*interact)(Entity *self);
    void (*update)(Entity *self);
} EntityMethods;

/* The members of Entity, 0x58 bytes. A struct for a derived class begins with ENTITY_FIELDS and goes on at 0x58. */
#define ENTITY_FIELDS \
    const EntityMethods *vtable; \
    u8 pad04[0x0C]; \
    SimdOctaword name; \
    SimdVector position; \
    const char *className; \
    s32 size; \
    s32 kind; \
    s32 state; \
    u8 runsAlways; \
    u8 pad51[3]; \
    s32 references;

struct Entity {
    ENTITY_FIELDS
};

#endif

#endif
