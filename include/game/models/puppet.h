#ifndef GAME_MODELS_PUPPET_H
#define GAME_MODELS_PUPPET_H

/*
 * Puppet (original name): a figure that moves. It puts a model with a skeleton into a scene, stands somewhere in the world,
 * looks in some direction and plays motions, alone or as sequences. Players of the mini games, monkeys, enemies, bosses and
 * the figures in the menus are puppets.
 *
 *   Puppet *puppet = new Puppet(entity, position, direction, "ape_nrm_std_b", "");    model and motion by their names
 *   Puppet_play(puppet, clips, 0, true);                or Puppet_setMotion and Puppet_applyMotions for a single motion
 *   once in each frame: Puppet_update (motions, turning), Puppet_preDraw (puts the model where the puppet is),
 *                       Puppet_updateSimulations (nodes that the program moves)
 *   delete puppet                                       takes the model out of the scene
 *
 * Motions run in layers. Layer 0 is the normal one; as soon as a motion is set in layer 1, both are mixed. When the motion of
 * a layer changes, the old one is blended over into the new one.
 *
 * Angles are radians, times are seconds, positions and lengths are units of the stages.
 */

#include "game/types.h"

struct Matrix;              /* game/models/i3d.h */
struct Animator;            /* game/models/animator.h */
struct AnimClip;            /* game/models/animator.h: a line of a sequence: name of a motion, options */
struct MotionEventSlots;    /* game/models/motion_nodes.h */
struct MotionEventFilter;
struct MotionEventReceiver;
struct AnimOptions;         /* game/models/animator.h: the options, read from their text */
struct Entity;
struct Scene;               /* game/models/scene.h */
struct SceneZones;
struct Model;               /* the drawn object in the scene, 0x120 bytes */
struct Puppet;

/* A line of a sequence with its texts in place. AnimClip has pointers to them. */
struct PuppetClip {
    simd::Octaword motion;      /* 0x00 */
    char options[0x20];         /* 0x20: "LABEL:options" */
};                              /* 0x40 */

/* The place in a ring, where the last entry is followed by the first one. 0 while it is in none. */
template <class T> struct PuppetLink {
    T *previous, *next;

    PuppetLink() : previous(0), next(0) {}
    ~PuppetLink() throw();
};

/* All puppets of a group. */
struct PuppetRing {
    Puppet *first;              /* 0x04 */

    PuppetRing() : first(0) {}
    virtual PuppetLink<Puppet> *getLink(Puppet *puppet) throw();    /* 0x00: where the entry has its link */
};

/*
 * All puppets of one scene. It is made with the first puppet of a scene and deleted with the last one. Its counters spread the
 * work: a puppet that is far away gives its motion to the model only every 2nd, 3rd or 4th frame, and the group sees to it that
 * these puppets do not all do so in the same frame.
 */
struct PuppetGroup {
    struct Turns {
        s32 now;                /* counts the frames: 0 to interval - 1 */
        s32 users[4];           /* how many puppets take each turn */

        Turns() : now(0)
        {
            for (s32 i = 0; i < 4; ++i) {
                s32 *all = users;   /* matching device: the address is formed inside of the loop. */
                all[i] = 0;
            }
        }
    };

    PuppetLink<PuppetGroup> link; /* 0x00: in the ring of all groups */
    Scene *scene;               /* 0x08 */
    PuppetRing puppets;         /* 0x0C */
    bool counted;               /* 0x14: the turns have been counted on in this frame */
    Turns every2nd;             /* 0x18: PuppetInterval 1 to 3 */
    Turns every3rd;             /* 0x2C */
    Turns every4th;             /* 0x40 */

    PuppetGroup(Scene *scene);
    ~PuppetGroup() throw();
};                              /* 0x54 */

/* All groups. */
struct PuppetGroupRing {
    PuppetGroup *first;         /* 0x04 */

    PuppetGroupRing() : first(0) {}
    virtual PuppetLink<PuppetGroup> *getLink(PuppetGroup *group) throw();
};

/* How often the model gets a new pose. Puppet_setInterval. */
enum PuppetInterval {
    PUPPET_EVERY_FRAME = 0,
    PUPPET_EVERY_2ND_FRAME = 1,
    PUPPET_EVERY_3RD_FRAME = 2,
    PUPPET_EVERY_4TH_FRAME = 3
};

/* The two motions of a layer, for the functions that take one of them. */
enum PuppetMotion {
    PUPPET_MOTION = 0,          /* the one that plays */
    PUPPET_LAST_MOTION = 1      /* the one before it, while it is blended out */
};

/* The events in a motion that a puppet carries out. */
enum PuppetEvents {
    PUPPET_EVENT_SOUND = 1,     /* "SE" */
    PUPPET_EVENT_EFFECT = 2     /* "EFFECT" */
};

/* What Puppet_endClip does. */
enum PuppetEnd {
    PUPPET_END_STAY = 0,        /* forgets the next clip and the jumps of the present one */
    PUPPET_END_NOW = 1          /* the present clip ends in the next update */
};

enum { PUPPET_LAYERS = 2 };

/* The owner of a puppet can learn what its motions do. It stands in Puppet::listener. */
struct PuppetListener {
    virtual void onMotionSet(Puppet *puppet, s32 layers) throw();   /* 0x00: the model got other motions; bit 0: layer 0, bit 1: layer 1 */
    virtual void onMotionEnd(Puppet *puppet) throw();               /* 0x04: a motion came to its end or began again */
    virtual void onClipEnd(Puppet *puppet) throw();                 /* 0x08: a clip has been played as often or as long as its options say */
    virtual void onSignal(Puppet *puppet, s32 count, char **words) throw(); /* 0x0C: a signal from the options of a clip (sf, sl), split into words */
};

/* A motion that plays, and the sequence from which it comes. A sequence is a list of PuppetClip or of AnimClip. */
struct PuppetLayer {
    struct Playing {
        s32 motion;             /* number of the motion, -1 for none */
        f32 time;               /* how much of it has been played */
    };

    const PuppetClip *clip;     /* 0x00 (0xD8): the clip that plays; 0: no sequence */
    const PuppetClip *nextClip; /* 0x04: begins in the next update */
    const AnimClip *clipRef;    /* 0x08: the same two for a sequence of AnimClip */
    const AnimClip *nextClipRef; /* 0x0C */
    AnimOptions *options;       /* 0x10: of the clip that plays; count and time run down */
    const char *newOptions;     /* 0x14: replace them in the next update */
    bool loops;                 /* 0x18: the motion begins again at its end */
    bool lastRuns;              /* 0x19: the last motion goes on while it is blended out */
    bool lastLoops;             /* 0x1A: loops of the last motion */
    f32 attributeRate;          /* 0x1C (0xF4): "rate" of this motion in the table Puppet::attributes, or 1 */
    f32 rate;                   /* 0x20 (0xF8): speed, 1 = as it was made; negative: backwards */
    Playing playing;            /* 0x24 (0xFC) */
    Playing last;               /* 0x2C (0x104): the motion before it */
    f32 blend;                  /* 0x34 (0x10C): share of the last motion: 1 at the change, then down to 0 */
    s32 slot;                   /* 0x38: the first of the two slots of the animator: 0 or 2 */
    f32 blendTime;              /* 0x3C: how long a change takes; 1/12 at the start */
    f32 blendStep;              /* 0x40: the part of blend for each frame */
    bool usesRefs;              /* 0x44: the sequence is one of AnimClip */
    bool stopped;               /* 0x45 (0x11D): Puppet_update leaves this layer alone; a new motion clears it */
    u8 unknown_46, unknown_47;
    bool restarts;              /* 0x48 (0x120): begins anew also if the motion is the same; the animator gets it again */
    bool blends;                /* 0x49 (0x121): false: the next motion begins without blending */

    bool hasClip() const { return (usesRefs != 0 ? (const void *)clipRef : (const void *)clip) != 0; }
    bool hasNextClip() const { return (usesRefs != 0 ? (const void *)nextClipRef : (const void *)nextClip) != 0; }
    /* The same with usesRefs from outside. */
    bool hasClip(s32 refs) const { return (refs ? (const void *)clipRef : (const void *)clip) != 0; }
    bool hasNextClip(s32 refs) const { return (refs ? (const void *)nextClipRef : (const void *)nextClip) != 0; }
};                              /* 0x4C */

struct Puppet {
    /* The sounds and effects of the motions of this puppet that go on. */
    typedef MotionEventSlots EventSlots;

    /* In which zone of the stage it stands. */
    struct Zone {
        s32 zone;               /* -1: in none */
        SceneZones *zones;

        Zone() : zone(-1), zones(0) {}
    };

    PuppetLink<Puppet> link;    /* 0x00: in the ring of its group */
    bool enabled;               /* 0x08: false: neither moved nor drawn; Puppet_disable */
    Entity *owner;              /* 0x0C: the object that has this body, or 0 */
    PuppetListener *listener;   /* 0x10: or 0 */
    PuppetGroup *group;         /* 0x14 */
    Scene *scene;               /* 0x18 */
    Model *model;               /* 0x1C */
    void *attributes;           /* 0x20: ExdbAnimAttribute (tables/anim_attribute): a "rate" for motions by their names, or 0 */
    MotionEventFilter *eventFilter; /* 0x24: can refuse events of the motions, or 0 */
    simd::Vector offset;        /* 0x30: moves the model in its own space, before scale and rotation; w is 1 */
    simd::Vector position;      /* 0x40: in the world */
    simd::Vector direction;     /* 0x50: where it looks: level, of length 1 */
    simd::Vector targetDirection; /* 0x60: where it turns to while turns is set */
    simd::Vector up;            /* 0x70: of length 1; (0, 1, 0) at the start */
    simd::Vector scale;         /* 0x80 */
    bool adaptsInterval;        /* 0x90: the interval follows from the distance to the camera */
    s32 interval;               /* 0x94: PuppetInterval */
    s32 turn;                   /* 0x98: the frame of the interval in which it is its turn, -1 for every frame */
    f32 drawScale;              /* 0x9C: size of the drawn model only; nothing else depends on it */
    bool shown;                 /* 0xA0: Puppet_show */
    bool placesModel;           /* 0xA1: Puppet_preDraw gives the model the place of the puppet. false: Puppet_setMatrix does */
    bool isSolid;               /* 0xA2: Puppet_preDraw enters what Puppet_addCollision added */
    s32 shapeMask;              /* 0xA4: which kinds of its shapes Puppet_preDraw enters for hit tests; -1: all */
    s32 firstShape;             /* 0xA8: the number of the first shape, as Entity::onHit gets it */
    bool hasShadow;             /* 0xAC */
    bool shadowAtMark;          /* 0xAD: the shadow is under shadowMark; false: under the position */
    f32 shadowSize;             /* 0xB0: 6 at the start */
    f32 shadowHeight;           /* 0xB4: 20 at the start; probably how far down it reaches */
    s32 shadowMark;             /* 0xB8: Puppet_setShadowMark; -1 for none */
    bool playsEvents;           /* 0xBC: the motion of layer 0 makes its sounds and effects */
    s32 events;                 /* 0xC0: PuppetEvents */
    EventSlots *eventSlots;     /* 0xC4 */
    f32 turnSpeed;              /* 0xC8: for each second; a quarter circle at the start */
    bool turns;                 /* 0xCC: turns towards targetDirection */
    Zone *zone;                 /* 0xD0 */
    s32 zoneState;              /* 0xD4: of the zone in which it stands: 0: not in use now, nothing in it is drawn; 2: also in no zone */
    PuppetLayer layers[PUPPET_LAYERS]; /* 0xD8, 0x124 */
    s32 layerCount;             /* 0x170: 2 after the first motion of layer 1 */
    bool unknown_174;           /* 0x174: set with a new motion and at the end of a blend; nothing here reads it */
    bool onScreen;              /* 0x175: the camera or a small screen can see it (last Puppet_preDraw) */
    bool rests;                 /* 0x176: while it is not visible it is not drawn, and its nodes are not worked out */

    /* scene: the name of the scene, "default" without one. direction: level, length 1. model: the type of the model.
     * farModel: a simpler type for distances from 200 on, may be empty. motion: may be empty. */
    Puppet(Entity *owner, simd::Vector position, simd::Vector direction, const simd::Octaword &model,
           const simd::Octaword &motion);
    Puppet(Entity *owner, const simd::Octaword &scene, simd::Vector position, simd::Vector direction,
           const simd::Octaword &model, const simd::Octaword &motion);
    Puppet(Entity *owner, simd::Vector position, simd::Vector direction, const simd::Octaword &model,
           const simd::Octaword &farModel, const simd::Octaword &motion);
    Puppet(Entity *owner, const simd::Octaword &scene, simd::Vector position, simd::Vector direction,
           const simd::Octaword &model, const simd::Octaword &farModel, const simd::Octaword &motion);
    ~Puppet();
};                              /* 0x180 */

/* Where the functions below have a parameter `layer` it is 0 or 1; other numbers have no effect. Names are simd::Octaword. */
extern "C" {
/* --- Making and removing. The constructors as plain functions; they take the memory of `new Puppet`. --- */
void Puppet_construct(Puppet *self, Entity *owner, simd::Vector position, simd::Vector direction, const simd::Octaword *model,
                      const simd::Octaword *motion);
void Puppet_constructInScene(Puppet *self, Entity *owner, const simd::Octaword *scene, simd::Vector position,
                             simd::Vector direction, const simd::Octaword *model, const simd::Octaword *motion);
void Puppet_constructWithFar(Puppet *self, Entity *owner, simd::Vector position, simd::Vector direction,
                             const simd::Octaword *model, const simd::Octaword *farModel, const simd::Octaword *motion);
void Puppet_destruct_base(Puppet *self);
void Puppet_destruct(Puppet *self);
/* Neither moved nor drawn from now on, but still there. */
void Puppet_disable(Puppet *self);

/* --- Once in each frame --- */
/* Moves the motions on, gives them to the model and turns the puppet. */
void Puppet_update(Puppet *self);
/* Puts the model where the puppet is, finds out whether it can be seen, and enters its shapes and its shadow. */
void Puppet_preDraw(Puppet *self);
/* After Puppet_preDraw: the nodes that the program moves (hair, wings). */
void Puppet_updateSimulations(Puppet *self);
/* These two do nothing. */
void Puppet_draw(Puppet *self);
void Puppet_interact(Puppet *self);

/* --- Place --- */
void Puppet_setPosition(Puppet *self, const simd::Vector *position);
/* The height is left out and the length becomes 1. Nothing happens if it points straight up or down. */
void Puppet_setDirection(Puppet *self, simd::Vector direction);
/* The angle around the y axis: direction = (sin, 0, cos). */
void Puppet_setAngle(Puppet *self, f32 angle);
f32 Puppet_getAngle(Puppet *self);
/* Turns there in the next frames, with turnSpeed. */
void Puppet_turnTo(Puppet *self, simd::Vector direction);
void Puppet_turnToAngle(Puppet *self, f32 angle);
void Puppet_setUp(Puppet *self, simd::Vector up);
/* keepsPlace: changes the position so that the model does not move. */
void Puppet_setOffset(Puppet *self, const simd::Vector *offset, bool keepsPlace);
/* Puts the model somewhere, whatever the position says; for puppets without placesModel or after Puppet_preDraw. The offset
 * still counts. */
s32 Puppet_setMatrix(Puppet *self, const Matrix *matrix);
/* Where the model stands, without the offset. The matrix is good until the next call for any puppet. */
Matrix *Puppet_getMatrix(Puppet *self);

/* --- Drawing --- */
void Puppet_show(Puppet *self, s32 shown);
s32 Puppet_isShown(Puppet *self);
/* Whether the camera could see it in the last Puppet_preDraw. checksZone: and whether its zone is one that can be seen. */
u8 Puppet_isOnScreen(Puppet *self, s32 checksZone);
/* checksScene: whether the scene draws models with its mask; checksShown: whether the model is shown. false for neither. */
s32 Puppet_isDrawn(Puppet *self, u8 checksScene, u8 checksShown);
/* The distances between which a level of detail is drawn. */
void Puppet_setDetailRange(Puppet *self, s32 level, f32 nearest, f32 farthest);
/* Whether it is left out when the camera does not see it. */
void Puppet_setCulling(Puppet *self, s32 culls);
s32 Puppet_hasCulling(Puppet *self);
/* Mixes the light on the model with a color. share: 0 only the light, 1 only the color. */
void Puppet_setTint(Puppet *self, simd::Vector color, f32 share);
void Puppet_clearTint(Puppet *self);
/* The same with the finished picture of the model, as in fog. Not in the photo mode for the developers. */
void Puppet_setFog(Puppet *self, simd::Vector color, f32 density);
void Puppet_clearFog(Puppet *self);
/* It is drawn with another place in the table of render contexts renderContexts: before or behind other things. */
void Puppet_setContext(Puppet *self, s32 context);
s32 Puppet_hasContext(Puppet *self);
s32 Puppet_getContext(Puppet *self);
void Puppet_clearContext(Puppet *self);
/* A part of the model by the name of its mesh ("pink1_headShape"). */
void Puppet_showShape(Puppet *self, const simd::Octaword *shape, s32 shown);
/* Another model that moves with this one: weapons, clothes. The names are those of models. */
s32 Puppet_attachModel(Puppet *self, const simd::Octaword *model);
s32 Puppet_detachModel(Puppet *self, const simd::Octaword *model);
s32 Puppet_showAttached(Puppet *self, const simd::Octaword *model, s32 shown);
/* Exchanges a texture. Returns 0 if one of the names is unknown. */
s32 Puppet_replaceTexture(Puppet *self, const simd::Octaword *texture, const simd::Octaword *other);
/* The same, but only for this level of detail and coarser ones. */
s32 Puppet_replaceTextureFrom(Puppet *self, const simd::Octaword *texture, const simd::Octaword *other, s32 level);
s32 Puppet_replaceTextureNumber(Puppet *self, s32 texture, s32 other);
s32 Puppet_replaceMaterialTexture(Puppet *self, const simd::Octaword *texture, const simd::Octaword *other,
                                  const simd::Octaword *material);
void Puppet_restoreTextures(Puppet *self);

/* --- Motions --- */
/* Begins a motion. force: also if it plays already. Returns 1 if it begins; then call Puppet_applyMotions to see it at once. */
s32 Puppet_setMotion(Puppet *self, const simd::Octaword *motion, u8 force, u32 layer, f32 time);
/* Gives the motions, times and shares of all layers to the model. Puppet_update does it. */
void Puppet_applyMotions(Puppet *self);
/* The name of the motion that plays, empty for none. */
const simd::Octaword *Puppet_getMotionName(Puppet *self, s32 layer);
/* motion: PuppetMotion. */
f32 Puppet_getMotionLength(Puppet *self, s32 motion, s32 layer);
/* Moves the time on. At the end the motion begins again or stops there; returns 1 then. */
s32 Puppet_advanceMotion(Puppet *self, u8 loops, s32 motion, s32 layer, f32 seconds);
void Puppet_setRate(Puppet *self, u32 layer, f32 rate);
/* Plays a sequence from this clip on. now: 0: begins in the next Puppet_update. */
void Puppet_play(Puppet *self, const AnimClip *clip, u32 layer, s32 now);
void Puppet_playClip(Puppet *self, const PuppetClip *clip, u32 layer, s32 now);
/* The same; the motion begins anew if it plays already. */
void Puppet_replay(Puppet *self, const AnimClip *clip, u32 layer, s32 now);
void Puppet_replayClip(Puppet *self, const PuppetClip *clip, u32 layer, s32 now);
/* Other options for the clip that plays, for example to end it. */
void Puppet_setOptions(Puppet *self, const char *options, u32 layer, u8 now);
/* end: PuppetEnd. */
void Puppet_endClip(Puppet *self, s32 end, u32 layer);
/* Calls the receiver for the events in the motion of layer 0 between now and the next frame. */
void Puppet_visitEvents(Puppet *self, MotionEventReceiver *receiver);
/* Room for so many sounds and effects that go on at once. Does nothing if there is room already. */
void Puppet_reserveSounds(Puppet *self, u32 count);
void Puppet_reserveEffects(Puppet *self, u32 count);
void Puppet_setInterval(Puppet *self, s32 interval);

/* --- Skeleton. A node has a number and a name. --- */
Animator *Puppet_getAnimator(Puppet *self);
s32 Puppet_getNodeCount(Puppet *self);
/* The third argument has no effect. -1 if there is no such node. */
s32 Puppet_findNode(Puppet *self, const simd::Octaword *node, s32 unused);
/* The matrices of all nodes, to be read or changed: in the space of the parent and in that of the model. */
Matrix *Puppet_getLocalMatrices(Puppet *self);
Matrix *Puppet_getNodeMatrices(Puppet *self);
/* After changes in them. The second one does nothing. */
void Puppet_onLocalMatricesChanged(Puppet *self);
void Puppet_onNodeMatricesChanged(Puppet *self);
/* A node in the world. */
Matrix Puppet_getNodeMatrix(Puppet *self, s32 node);
Matrix Puppet_getNodeMatrixByName(Puppet *self, const simd::Octaword *node);
/* Finds the nodes that the program is to move ("prg_...") and makes their simulations. Returns how many. */
s32 Puppet_createSimulations(Puppet *self);

/* --- Marks and shapes: points and bodies on the skeleton, from the files of the stage --- */
/* Adds all of a set: marks, shapes and the box around the model ("ape_mark_default"). */
void Puppet_addShapes(Puppet *self, const simd::Octaword *set);
s32 Puppet_getShapeCount(Puppet *self);
const simd::Octaword *Puppet_getShapeName(Puppet *self, s32 shape);
/* Adds what others bump into ("ape_nrm_head_b"). */
void Puppet_addCollision(Puppet *self, const simd::Octaword *set);
void *Puppet_getMarks(Puppet *self);
s32 Puppet_findMark(Puppet *self, const simd::Octaword *mark);
/* The matrix of a mark in the world. For a puppet that rests and cannot be seen it is the one of the model. 0 if there is no such
 * mark. */
s32 Puppet_getMarkMatrix(Puppet *self, s32 mark, Matrix *out);
s32 Puppet_getMarkMatrixByName(Puppet *self, const simd::Octaword *mark, Matrix *out);
/* The same as results. */
Matrix Puppet_markMatrix(Puppet *self, s32 mark);
Matrix Puppet_markMatrixByName(Puppet *self, const simd::Octaword &mark);
/* The shadow is to be under this mark. Returns 1 if there is one. shadowAtMark switches it on. */
u32 Puppet_setShadowMark(Puppet *self, const simd::Octaword *mark);
}

#endif
