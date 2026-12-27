#ifndef GAME_PLAYER_MODEL_H
#define GAME_PLAYER_MODEL_H

/*
 * A model in the stage with everything that moves in it. The player has one, and each gadget, the genie and the radio-controlled car.
 *
 *     PlayerModel         what the others use; the classes of the gadgets are below this one
 *       ModelNode   the model itself: its motions, joints, color and shadow
 *       chains      hair and clothes: chains of joints that swing
 *       joints      up to three joints that turn towards a point, for example the head
 *
 * A joint is a number; its matrix is either against the joint on which it hangs (the pose) or against the model.
 */

#include "game/player/vectors.h"
#include "game/entity.h"

/* A part of a motion. */
struct MotionPart {
    f32 start, end;                             /* seconds */
    f32 speed;                                  /* 1.0: as it was made */

    MotionPart();                               /* the whole motion */
    MotionPart(f32 speed, f32 start);           /* from this frame to the end */
    MotionPart(f32 speed, f32 start, f32 end);  /* frames */
};

/* A name of a file (a model, a motion, a sound) and what a motion needs to be played (0x0031AF8C). */
struct MotionClip {
    simd::Octaword name;    /* "pl_b_nrm_run_s" */
    MotionPart part;        /* 0x20 */
    s32 number;             /* 0x2C: in the list of all motions, -1: there is none with this name */
};

struct MotionTrack {
    MotionClip clip;
    f32 time;               /* 0x30: seconds */
    f32 speed;
    s32 blendLeft, blendTotal; /* frames */
    s32 once;               /* 0x40: ends instead of beginning again */
    u8 pad44[0x50 - 0x44];
};

/* Plays one motion and blends the next one over it. */
struct MotionPlayer {
    MotionTrack tracks[4];
    MotionPlayer *newest;   /* 0x140: the track that was added last (tracks begins at 0) */
    s32 top;                /* 0x144: its number, -1: none */
    MotionTrack *current;   /* 0x148 */
    s32 unknown_14C;
    bool active;            /* 0x150 */
    bool unknown_151;       /* sparks fly in the pose "Clear" as long as it is set */
    u8 pad152[0x160 - 0x152];
};

/* The motions of a model: the whole body, and over it the arms with the gadget. */
struct ModelMotion {
    s32 model;              /* 0x00: the number of the model */
    void *unknown_04;
    MotionPlayer *layers;   /* 0x08: two of them */
    f32 rate;               /* 0x0C: seconds of a motion per frame; smaller during a hit stop */
    s32 unknown_10;
};                          /* 0x14 */

/* The model as the engine knows it. */
struct SceneModel {
    u8 pad00[0x20];
    u64 flags;              /* 0x20 */
    u8 pad28[0x30 - 0x28];
    bool shown;             /* 0x30 */
    u8 pad31[0x50 - 0x31];
    AxisMatrix matrix;      /* 0x50: where it is */
    u8 pad90[0xFC - 0x90];
    s32 joints;             /* 0xFC: the object that has the joints */
};

/* Whether the model is drawn: always, or blinking for some time. */
struct ModelBlink {
    u8 shown;               /* 0x00: in this frame */
    f32 time;               /* 0x04: seconds that are left */
    f32 period;             /* 0x08: frames from one time to the next */
    f32 length;             /* 0x0C: for so many of them it is drawn */
};

/* Glows and flashes of a model (boss_ColorFlash_start). */
struct ModelColor {
    void *const *methods;
    u8 pad04[0xC];
    u128 color;             /* 0x10 */
    void *unknown_20;       /* not 0: a flash runs, so the model does not blink */
    s32 unknown_24;
    f32 unknown_28, unknown_2C;
    s32 unknown_30, unknown_34;
    SceneModel *model;      /* 0x38 */
    s32 unknown_3C;
};

/* What a model does at the end of preDraw and update. */
struct ModelPoser {
    struct Methods {
        void (*pose)(ModelPoser *);         /* 0x00: after the motions of this frame */
        void (*update)(ModelPoser *);
    } const *methods;
    struct PlayerModel *owner;    /* 0x04 */
};

struct ModelNode {
    SceneModel *model;      /* 0x00: 0 until it is loaded */
    ModelMotion *motion;    /* 0x04 */
    ModelColor *color;      /* 0x08 */
    void *shadowOwner;      /* 0x0C: whose light it takes (SensorSet_submit) */
    ModelBlink blink;       /* 0x10 */
    bool wanted;            /* 0x20: shown, apart from the blinking */
    s32 material;           /* 0x24: another material for all of it, -1: its own */
    f32 shadowWidth;        /* 0x28: 0: no shadow */
    f32 shadowDepth;        /* 0x2C: how far below it the shadow can fall */
    ModelPoser *poser;      /* 0x30 */

    ModelNode();
    ~ModelNode();
};                          /* 0x34 */

/* A chain of joints that swings when the model moves: hair, a shirt, a skirt. It keeps clear of joints of the body. */
struct ChainLink {
    const char *name;           /* the rest of the name of the joint after ChainSetup::prefix */
    s32 parent;                 /* the link that it hangs on, -1: the joint `root` */
    f32 weight;                 /* 1.0: stiff, 0.0: hangs behind */
    f32 lowest, highest;        /* the turn against the parent is multiplied by a random number between these */
    const char *bodyJoint;      /* this one is kept away, 0: none */
    f32 bodyRadius;
};

struct ChainSetup {
    s32 count;
    const ChainLink *links;
    const char *prefix;
    const char *root;
    u128 offset;                /* 0x10: the middle of the body, against the root */
    u128 up;                    /* 0x20 */
    f32 gain;                   /* 0x30: radians for each unit that a link moves */
    f32 stretch;                /* 0x34: how much longer or shorter a link can get */
};

/* One link while the game runs. */
struct ChainJoint {
    u8 started;
    s16 joint;                  /* 0x02 */
    s16 parent;                 /* 0x04 */
    s16 bodyJoint;              /* 0x06: -1: none */
    f32 weight, lowest, highest; /* 0x08 */
    f32 angle;                  /* 0x14: radians */
    f32 length;                 /* 0x18: from the parent */
    f32 bodyRadius;             /* 0x1C */
    AxisMatrix pose;            /* 0x20 */
    AxisMatrix world;           /* 0x60 */
};                              /* 0xA0 */

struct ModelChain;

/* Something to do for each link, given by the maker of the chain; no chain of the player has one. */
struct ChainVisitor {
    void (*const *methods)(ChainVisitor *, ModelChain *, ChainJoint *);
};

struct ModelChains;

struct ModelChain {
    ChainSetup setup;           /* 0x00 */
    ModelChains *owner;         /* 0x40 */
    ChainJoint *links;          /* 0x44 */
    ChainVisitor *visitor;      /* 0x48 */
    bool held;                  /* 0x4C: does not swing: the joints stay as they are in the motion */
    bool shown;                 /* 0x4D: false: the joints get no size */
    s32 root;                   /* 0x50 */
    f32 radiusScale;            /* 0x54: makes the joints of the body thicker (not in the Japanese version) */
    u8 pad58[8];
    Vec center, axis;           /* 0x60: the middle of the body and its up, in this frame */
};                              /* 0x80 */

/* Places for two chains. */
struct ModelChainArray {
    ModelChain *items[2];

    ModelChain *&operator[](s32 i) { return items[i]; }
};

/* The two chains of a model. */
struct ModelChains {
    ModelNode *node;            /* 0x00 */
    bool swings;                /* 0x04: once in each update of the game, also if the picture is drawn more often */
    Vec push;                   /* 0x10: not used by the chains as far as we saw; fades by 7 % */
    ModelChainArray chains;     /* 0x20 */
};                              /* 0x30 */

/* A joint that turns towards PlayerModel::target. */
struct AimedJoint {
    const char *name;           /* 0: this place is free */
    f32 weight;                 /* 0.0 to 1.0: how far it turns, */
    f32 most;                   /* times this one */
    f32 change;                 /* of weight, in each frame */
    f32 height;                 /* the eyes are this far above the joint */

    void clear()
    {
        name = 0;
        weight = 0.0f;
    }
};                              /* 0x14 */

struct PlayerModel {
    ModelNode *node;            /* 0x04 */
    void *mover;                /* 0x08: its own place and speed, for a gadget that flies; 0: it hangs on the player */
    ModelChains *chains;        /* 0x0C */
    ModelPoser *poser;          /* 0x10 */
    bool aims;                  /* 0x14: in this frame */
    Vec target;                 /* 0x20: the point */
    AimedJoint joints[3];       /* 0x30 */

    /* fallback: the name of the motions if there are none with the name of the model */
    PlayerModel(const simd::Octaword &name, const simd::Octaword &fallback, s32 layers);
    virtual ~PlayerModel();                       /* 0x00, 0x04 */
    virtual void preDraw();                 /* 0x08 */
    virtual void interact();                /* 0x0C */
    virtual void update();                  /* 0x10 */
    virtual void setShown(u8 on);           /* 0x14 */
    virtual void startMoving();             /* 0x18: it has got a mover */
};                              /* 0x70 */

extern "C" {
void ModelBlink_update(ModelBlink *self);

void ModelNode_load(ModelNode *self, const simd::Octaword *name, const simd::Octaword *fallback, s32 layers);
void ModelNode_setMatrix(ModelNode *self, const AxisMatrix *matrix);
AxisMatrix *ModelNode_getMatrix(ModelNode *self);
s32 ModelNode_findJoint(ModelNode *self, const char *name);                     /* -1: there is none */
s32 ModelNode_getParentJoint(ModelNode *self, s32 joint);
AxisMatrix *ModelNode_getPose(ModelNode *self);                                 /* all joints, against their parents */
void ModelNode_setJointPose(ModelNode *self, s32 joint, const AxisMatrix *matrix);
AxisMatrix *ModelNode_getJointPose(ModelNode *self, s32 joint);
AxisMatrix *ModelNode_getJoints(ModelNode *self);                               /* all joints, against the model */
void ModelNode_setJoint(ModelNode *self, s32 joint, const AxisMatrix *matrix);
AxisMatrix *ModelNode_getJoint(ModelNode *self, s32 joint);
AxisMatrix ModelNode_getInverseJoint(ModelNode *self, s32 joint);
AxisMatrix ModelNode_getWorldJoint(ModelNode *self, s32 joint);
AxisMatrix ModelNode_getInverseMatrix(ModelNode *self);
void ModelNode_setShown(ModelNode *self, u8 on);
bool ModelNode_isShown(ModelNode *self);
void ModelNode_setMaterial(ModelNode *self, s32 material);
void ModelNode_preDraw(ModelNode *self);
void ModelNode_update(ModelNode *self);

void ModelChain_swing(ModelChain *self);
void ModelChain_apply(ModelChain *self);
void ModelChain_update(ModelChain *self);
void ModelChains_add(ModelChains *self, s32 slot, const ChainSetup &setup, ChainVisitor *visitor);
void ModelChains_apply(ModelChains *self);
void ModelChains_update(ModelChains *self);

void ModelHolder_addMover(PlayerModel *self);
void ModelHolder_removeMover(PlayerModel *self);
void ModelHolder_setShown(void *self, s32 on);
bool ModelHolder_isShown(PlayerModel *self);
void ModelHolder_runPreDraw(PlayerModel *self);
void ModelHolder_runInteract(PlayerModel *self);
void ModelHolder_runUpdate(PlayerModel *self);
void ModelHolder_aimJoints(PlayerModel *self);
void ModelHolder_updateAim(PlayerModel *self);
}

#endif
