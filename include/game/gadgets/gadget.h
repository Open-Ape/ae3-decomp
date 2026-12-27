#ifndef GAME_GADGETS_GADGET_H
#define GAME_GADGETS_GADGET_H

/*
 * Gadget: what the player holds in the hand. The player's clothes make one of each kind when they are put on
 * (NormalCostume_construct_base) and keep them all; one of them is in the hand and is drawn and updated.
 *
 * A gadget knows how it looks and moves. What the player does with it (swing, aim, fly) is a PlayerState, see action.h.
 * The class names ModelHolder and Gadget and the names of the functions are ours.
 */

#include "game/gadgets/action.h"

struct PlayerEntity;

/* The bones of a model, by number. Each one has a matrix relative to its parent and one relative to the model. */
struct Animator {
    u8 unknown_00[0x80];
    Matrix matrix;                  /* 0x80: of the whole model, in the world */
    u8 unknown_C0[0x80];
    void *followers;                /* 0x140: list of bones that move by themselves, probably; 0: none */

    /* A point (w = 1) or a direction (w = 0) of the model, in the world. */
    Vector toWorld(Vector v) const
    {
        Vector r = __builtin_mips5900_vmulbc(15, (Vector)matrix.row[0], v, 1, v);
        r = __builtin_mips5900_vmaddbc(15, r, (Vector)matrix.row[1], v, 2, r);
        r = __builtin_mips5900_vmaddbc(15, r, (Vector)matrix.row[2], v, 4, r);
        return __builtin_mips5900_vmaddbc(15, r, (Vector)matrix.row[3], v, 8, v);
    }
};

struct ModelObject {
    simd::Octaword name;
    u64 views;                      /* 0x20: the views that show it, as bits, probably */
    u8 unknown_28[8];
    bool visible;                   /* 0x30 */
    u8 unknown_31[0xCB];
    Animator *animator;             /* 0xFC */
};

/* A model that belongs to the player, with its place in the world. */
struct GadgetModel {
    GadgetModel();
    ~GadgetModel();

    ModelObject *object;
    void *entries;
    void *colors;                   /* plays series of colors on the model (boss_ColorFlash_start) */
    s32 unknown_0C;
    bool enabled;                   /* 0x10 */
    f32 blinkTime;                  /* 0x14: seconds that are left */
    f32 blinkPeriod;                /* 0x18: frames */
    f32 blinkOn;                    /* 0x1C */
    bool visible;                   /* 0x20 */
    s32 unknown_24;                 /* 0x24: the same number as in the player's own model (ModelNode_setMaterial) */
    f32 shadowSize;                 /* 0x28: probably the shadow: 0 for none */
    f32 shadowDepth;                /* 0x2C: and how far below the model it reaches */
    void *listener;                 /* 0x30 */
};                                  /* 0x34 */

/* The base of everything the player carries that has a model of its own. */
struct ModelHolder {
    GadgetModel *model;                   /* 0x04 */
    void *body;                     /* 0x08: its shape for hits, or 0 */
    void *motion;                   /* 0x0C */
    void *listener;                 /* 0x10 */
    bool unknown_14;
    u8 unknown_15[0x1B];
    struct { s32 a, b; u8 unknown_08[0x0C]; } unknown_30[3];

    /* Without a model of the first name in the files the second one is taken. */
    ModelHolder(const simd::Octaword &name, const simd::Octaword &otherName, s32 entries);
    virtual ~ModelHolder();                 /* 0x00, 0x04 */
    virtual void preDraw() {}               /* 0x08: once per frame before the drawing */
    virtual void interact() {}              /* 0x0C: acts on other objects */
    virtual void update() {}                /* 0x10: once per frame */
    virtual void onVisible(bool visible) {} /* 0x14: the model is shown or hidden (ModelHolder_setShown) */
    virtual void virtual_18() {}            /* 0x18: gives the new body its shape (ModelHolder_addMover) */
};

struct Gadget : ModelHolder {
    PlayerBody *player;             /* 0x6C */
    s32 kind;                       /* 0x70: GadgetKind */
    u8 selected;                    /* 0x74: the one in the hand */
    u8 shown;                       /* 0x75 */
    u8 lost;                        /* 0x76: it lies on the ground, or a monkey has it */
    f32 popSize;                    /* 0x78: is added to the size (1 if shown, else 0): the gadget springs up when it appears */
    f32 popSpeed;                   /* 0x7C: per second */

    /* The constructor of every gadget sets its kind and the rest to 0. */
    Gadget(const simd::Octaword &name, PlayerBody *owner, s32 number)
        : ModelHolder(name, name, 0), player(owner), kind(number), selected(false), shown(false), lost(false),
          popSize(0.0f), popSpeed(0.0f)
    {
    }
    virtual ~Gadget();
    /* The first five are the same for all gadgets. They do nothing while the gadget is lost. */
    virtual void preDraw();                     /* 0x08: puts the model into the hand (attach) and gives it its size */
    virtual void interact();                    /* 0x0C: no caller for a gadget is known */
    virtual void update();                      /* 0x10: once per frame: popSize, then onUpdate */
    virtual void onVisible(bool visible);       /* 0x14 */
    virtual void virtual_18();
    virtual void onSelect();                    /* 0x1C: it is taken into the hand */
    virtual void onDeselect();                  /* 0x20: it is put away */
    virtual void attach();                      /* 0x24: gives the model its matrix; also bends and stretches its bones */
    virtual void onInteract();                  /* 0x28 */
    virtual void onUpdate();                    /* 0x2C */
    virtual void setModelVisible(bool visible); /* 0x30 */

    void select();
    void deselect();
    void pop(bool appears);
};

/* What the radar can find. In every frame the objects of the stage put themselves into a table (transmitters_add); the original
 * calls them transmitters, and the numbers 3 and 5 Transmitter::TYPE_AREA and Transmitter::TYPE_BANANA. Monkeys are only in it
 * until they are caught. */
enum TargetKind {
    TARGET_MONKEY = 1,              /* also one that drives a car */
    TARGET_HIDDEN_MONKEY = 2,       /* one that cannot be caught yet: it sits in a robot, or a generator will make it here */
    TARGET_AREA = 3,                /* the way to another area */
    TARGET_LOST_GADGET = 4,         /* the club or the net that the player has lost */
    TARGET_BANANA = 5               /* a second entry of some ways to another area; the radar does not show it */
};

/* Which gadget can get lost. */
enum { LOST_CLUB = 0, LOST_NET = 1 };

/* A part of a motion: from one frame to another, kept as seconds. */
struct FrameRange {
    f32 from, to;
} __attribute__((aligned(16)));

/* For GadgetHit::options. A wall normally throws the player back (Reflected); with this option it only makes a spark and stops the
 * player for a moment, and the state goes on (GadgetHit_hitBack). */
enum { HIT_IGNORES_WALLS = 1 };

/* A pointer to an entity that is counted in Entity::references. When all entities are deleted (entities_clear) every handle
 * from before becomes invalid; EntityHandle_isValid asks. */
struct EntityHandle {
    Entity *entity;
    s32 generation;                 /* D_00647A60 when the handle was set */

    EntityHandle(Entity *entity);
    ~EntityHandle();
};

/* What a line through the world hits first: a wall, a floor or an object with ground on it. */
struct LineHit {
    u128 point, normal;
    struct MovingGround *owner;     /* 0x20: the object to which it belongs, or 0 for the stage */
    s32 unknown_24;
    s32 index;                      /* 0x28: number of the polygon, for getWallAttribute */
    bool found;                     /* 0x2C */

    LineHit() {}
    LineHit(u128 from, u128 to, s32 ignored, s32 kind, u8 unknown);
};

/* A place in the world with a danger. */
struct Volume {
    u32 kind;                       /* 0 a deep fall, 1 water, 2 hot water, 4 lava (AttrVolSwitchVolumeSource_addVolumes) */
    f32 top;                        /* height of its upper side */
};

/*
 * A look at what something hits, in one frame. A state or an object makes one and puts it into the list D_00697CF8, which runs it
 * once and deletes it without a destructor; so a new one is made in every frame in which something can be hit.
 */
struct HitTest {
    s64 serial;                     /* 0x08: nobody is hit twice with the same one */
    Entity *source;                 /* 0x10: who hits */
    f32 power;                      /* 0x14 */
    f32 seconds;                    /* 0x18: length of this frame */
    s32 flags;                      /* 0x1C */
    s32 hits;                       /* 0x20 */

    HitTest(Entity *source, s64 serial, f32 power, f32 seconds);
    virtual void sweep() = 0;                               /* 0x00: looks for objects and hits them */
    virtual s32 hit(Entity *target, s32 shape) = 0;         /* 0x04 */
    virtual s32 accepts(Entity *target);                    /* 0x08 */
    virtual void hitBack(u128 point, u128 direction, s32);  /* 0x0C: the target cannot be hurt or throws the hit back */
    virtual void update();                                  /* 0x10 */
    virtual void virtual_14();
    virtual void draw();                                    /* 0x18: the shape, for tests */
};

/* What a gadget hits that is swung: everything between two spheres. */
struct GadgetHit : HitTest {
    HitSphere *start, *end;         /* 0x24 */
    PlayerBody *player;             /* 0x2C */
    f32 from, to;                   /* 0x30: works only while the player's motion is between these times, seconds; -1: always */
    u8 options;                     /* 0x38: HIT_IGNORES_WALLS */
    const char *mark;               /* 0x3C: the spheres are put to this bone of the player's model first; 0: they stay */
    u128 point, direction;          /* 0x40: of the last hit */

    GadgetHit(PlayerBody *player, s64 serial, f32 power, const FrameRange *range, HitSphere *start, HitSphere *end);
    virtual void sweep();                               /* looks for enemies, then for walls */
    virtual s32 hit(Entity *target, s32 shape);
    virtual void hitBack(u128 point, u128 normal, s32 surface);     /* a wall */
    virtual void update();
    virtual void draw();
    virtual void onHit(s32 result);                     /* 0x1C: result as from Entity::onHit */
    virtual void virtual_20();
};

/* Everything in a sphere. */
struct SphereHit : HitTest {
    const HitSphere *sphere;        /* 0x24 */
    Entity *owner;                  /* 0x28: is not hit himself; the player is not either */
    bool low;                       /* 0x2C: the hits are of the kind "low" */

    SphereHit(Entity *source, s64 serial, f32 power, f32 seconds, const HitSphere *place)
        : HitTest(source, serial, power, seconds), sphere(place), owner(source), low(true)
    {
    }
    virtual void sweep();
    virtual s32 hit(Entity *target, s32 shape);
    virtual void hitBack(u128 point, u128 direction, s32);
    virtual void draw();
    virtual void onHit(s32 result);                     /* 0x1C: result as from Entity::onHit */
};

/* A texture that moves over a model: water, or the light in a net. */
struct TextureScroll {
    simd::Octaword texture;
    ModelObject *object;            /* 0x20 */
    f32 offset[2];                  /* 0x24: 0 to 1 */
    f32 speed[2];                   /* 0x2C: per frame */
    f32 step[2];                    /* 0x34: the offset changes in steps of this size; 0: evenly */
};

/* What an effect is tied to. */
struct EffectAnchor {
    s32 frames;                     /* the effect ends after so many frames */
    s32 unknown_04;
    const u128 *position;           /* the effect follows this point */
    const u128 *direction, *size;   /* 0x0C: and these, probably */
    const Matrix *matrix;           /* 0x14: the effect moves and turns with this matrix */
};

/* An effect that runs: where it is and how large. */
struct EffectObject {
    Matrix place;
    u128 size;                      /* 0x40 */
};

struct EffectState {
    u8 unknown_00;
    bool unknown_01;
    s16 unknown_02;
    s32 unknown_04;
};

extern "C" {
simd::Octaword Octaword_fromText(const char *text);
/* The name of a gadget's model for the hero who is played: gm_b_net or gm_g_net. */
simd::Octaword gadget_getModelName(const char *kind);
/* A lost gadget: its key in the table of the stage and its name for the radar: drop_net_position. which: LOST_CLUB or LOST_NET. */
simd::Octaword lostGadget_getPositionKey(s32 which);
const simd::Octaword *stage_getAreaName();              /* the name of the present part of the stage */

/* The rest of what is done for a model before it is drawn: its sounds, its shadow. */
/* Loads the model: the first name, else the second one. */
void PlayerBody_putOnJoint(PlayerBody *, GadgetModel *, s32 joint); /* puts a model into the hand of the player */

s32 Animator_findNode(Animator *, const simd::Octaword *bone);  /* number of a bone, -1 without one */
Matrix *Animator_getLocalMtxArray(Animator *);                  /* matrices relative to the parent, by number */
Matrix *Animator_getModelMtxArray(Animator *);                  /* matrices relative to the model */
void Animator_onLocalMtxChanged(Animator *);                     /* the first ones have changed */
void Animator_updateSimulations(Animator *);                     /* moves the followers on by one frame, probably */
s32 Model_createSimulations(ModelObject *);                   /* counts bones of a certain kind (0x0023EA34) */
void TextureScroll_update(TextureScroll *);                /* moves the texture on by one frame */

/* Starts an effect at a place. */
EffectNumber *effects_playAt(EffectNumber *result, const simd::Octaword *effect, u128 position);
void EffectHandle_stop(EffectHandle *, s32 how);        /* ends an effect */
EffectState *EffectHandle_playback(EffectNumber *);
EffectAnchor *EffectHandle_following(EffectNumber *);
s32 EffectHandle_isAlive(const EffectNumber *);            /* the effect still runs */
void EffectHandle_remove(EffectNumber *);                 /* ends an effect at once */
EffectObject *EffectHandle_placement(EffectNumber *);        /* where it is; an object that nobody draws if the effect is over */
/* The same as effects_playAt, with a size for each direction. */
EffectNumber *effects_playScaled(EffectNumber *result, const simd::Octaword *effect, VectorWords position, VectorWords size);

/* The world */
/* What a line hits first: from, to, two filters, unused. */
void LineHit_construct(LineHit *hit, u128 from, u128 to, s32, s32, s32);
Volume *attrVolumes_find(u128 point);                  /* the water, lava, ... at a point, or 0 */
/* An explosion of the table w_explosion.exdb, which hits what is near. */
struct Exploade *Exploade_create(const simd::Octaword &name, const char *explosion, u128 position, u128 up, Entity *source);

void FrameRange_construct(FrameRange *out, f32 from, f32 to);  /* frames into seconds */
/* Shakes the picture: height in units, number of swings, seconds. */
void cameras_shake(f32 height, f32 swings, f32 seconds, f32);
void effects_playFocusLines();                               /* lines that run to the middle of the picture */
void screenGhost_start(f32 seconds, f32 strength);      /* the picture blurs and grows for a moment */
}

/* The same functions as in the player's own headers; GadgetModel is ModelNode there, ModelHolder is PlayerModel. */
Matrix *ModelNode_getMatrix(GadgetModel *) asm("ModelNode_getMatrix");
void ModelNode_load(GadgetModel *, const simd::Octaword *name, const simd::Octaword *otherName, s32 entries) asm("ModelNode_load");
void ModelNode_preDraw(GadgetModel *) asm("ModelNode_preDraw");
void ModelNode_setMaterial(GadgetModel *, s32 number) asm("ModelNode_setMaterial");            /* sets PlayerModel::unknown_24 */
void ModelNode_setMatrix(GadgetModel *, const Matrix *) asm("ModelNode_setMatrix");
void ModelNode_setShown(GadgetModel *, bool visible) asm("ModelNode_setShown");
void ModelHolder_addMover(ModelHolder *) asm("ModelHolder_addMover");                  /* makes a new body and calls virtual_18 */
s32 ModelHolder_isShown(ModelHolder *) asm("ModelHolder_isShown");                   /* is it visible? 0 without a model */
void ModelHolder_setShown(ModelHolder *, bool visible) asm("ModelHolder_setShown");    /* shows or hides the model and calls onVisible */

/* An explosion with the same name in the table and as an object. matching device: a function of its own, because its source is read
 * before the position. */
static inline void startExplosion(const char *name, Entity *source, u128 position, u128 up)
{
    simd::Octaword key = Octaword_fromText(name);
    Exploade_create(key, name, position, up, source);
}

/* matching device: in the sources of the knight the destructor of HitSpheres stays a function; they set this before they include
 * the header. */
#ifndef HIT_SPHERES_ATTRIBUTE
#define HIT_SPHERES_ATTRIBUTE
#endif

/* The four places for spheres of a gadget. */
struct HitSpheres {
    HitSphere *spheres[4];

    HitSpheres(u32 count);
    ~HitSpheres() HIT_SPHERES_ATTRIBUTE;
};

#endif
