#ifndef GAME_MODELS_ANIMATOR_H
#define GAME_MODELS_ANIMATOR_H

#include "game/models/i3d.h"

/*
 * Moves the nodes of a model. A drawn object makes one Animator when it gets its model and deletes it at its own end.
 *
 *   motions     up to four at once, each in a slot with a time (seconds) and a weight; whoever plays them advances the times
 *   postures    what the motions say at these times, mixed: getPosture
 *   local       the matrix of each node to its parent: Animator_getLocalMtxArray
 *   model       the matrix of each node in the space of the model: Animator_getModelMtxArray. The renderer takes these.
 *
 * Each step is worked out when somebody asks for it and kept until a time, a weight or a motion changes. Other code may ask
 * for the matrices and change them (a turned head, a hidden part); then it says so with Animator_onLocalMtxChanged or
 * Animator_onModelMtxChanged. Such changes last until the step before is worked out again.
 *
 * Nodes with a name that begins with "prg_spring_", "prg_piranha_" or "prg_wing_" are moved by the program and not by the
 * motion: AnimSim.
 */

struct Animator;
struct AnimSim;

/* What of a motion is mixed. */
enum AnimParts {
    ANIM_ROTATION = 1,
    ANIM_POSITION = 2,
    ANIM_SCALE = 4,
    ANIM_ALL = 7
};

/* How one motion is mixed into a posture: its tracks belong to nodes by their names. */
struct AnimLayer {
    /* Where a track goes. */
    struct Target {
        s16 node;           /* -1: the model has no node with this name */
        s16 mixes;          /* 0: the first motion that moves this node, its posture is copied; 1: it is mixed with those before */
    };

    s32 motionId;           /* 0x00: -1 for none */
    f32 time;               /* 0x04: seconds */
    f32 keep;               /* 0x08: the share that stays of the motions before: 1 - weight */
    s32 parts;              /* 0x0C: AnimParts */
    s32 capacity;           /* 0x10: of targets: at least the number of tracks + 1 */
    Target *targets;        /* 0x14 */

    AnimLayer() : motionId(-1), time(0.0f), keep(1.0f), parts(ANIM_ALL), capacity(0), targets(0) {}
    ~AnimLayer();
};

/* Mixes up to four motions into one posture. An Animator makes one when it first gets more than one motion. */
struct AnimBlender {
    Animator *animator;     /* 0x00 */
    s32 layerCount;         /* 0x04 */
    AnimLayer layers[4];    /* 0x08 */
    s32 nodeCount;          /* 0x68 */

    AnimBlender(Animator *animator, s32 firstMotion);
    /* Mixes the first two motions at these times; for each of them, keep is the share that stays of what was before. */
    void getMotion(I3mPosture_s *out, float time0, float time1, float keep, int parts);
    /* Mixes all layers with their own times and shares. parts: POSTURE_ALL. */
    void getMotion(I3mPosture_s *out, int parts);
    void setTimeAndKeep(s32 layer, f32 time, f32 keep)
    {
        layers[layer].time = time;
        layers[layer].keep = keep;
    }
    void setParts(s32 layer, s32 parts) { layers[layer].parts = parts; }
    void mixLayer(s32 index, I3mPosture_s *out, I3mPosture_s *sampled, s32 parts);
};                          /* 0x6C */

/* What Animator::playMode says. */
enum AnimPlayMode {
    PLAY_NOT = 0,           /* the owner advances the times */
    PLAY_LOOP = 1           /* each drawn frame advances the first motion by playStep; it begins again at the end */
    /* every other value: the same, and it stops at the end */
};

struct Animator {
    /* The model of the object at a coarser level of detail: it has fewer nodes, and takes their matrices from the finest. */
    struct LodHndl {
        s32 indexCapacity;  /* 0x00 */
        u16 *nodes;         /* 0x04: for each node of this level the node of the finest one; 0xFFFF: it has none */
        s32 modelMtxCapacity; /* 0x08 */
        Matrix *modelMtx;   /* 0x0C */

        LodHndl() : indexCapacity(0), nodes(0), modelMtxCapacity(0), modelMtx(0) {}
        ~LodHndl();
        void reserveModelMtxArray(int count);
    };

    /* A node of the model. */
    struct Node {
        simd::Octaword name;    /* 0x00 */
        s32 parent;             /* 0x20: negative: none */

        Node(const simd::Octaword &nodeName, s32 parentNode) : name(nodeName), parent(parentNode) {}
        Node &operator=(const Node &other)
        {
            name = other.name;
            parent = other.parent;
            return *this;
        }
    };                          /* 0x30 */

    /* The nodes, those of the model file and those that were added (Animator_addNode). */
    struct NodeSet {
        Animator *animator;     /* 0x00 */
        s32 count;              /* 0x04 */
        s32 capacity;           /* 0x08 */
        bool hasHistory;        /* 0x0C: history holds the matrices of an earlier frame */
        Node *nodes;            /* 0x10 */
        Matrix *localTransform; /* 0x14: the local matrices without a motion; 0 as long as nobody needs them */
        Matrix *history;        /* 0x18: the matrices in the model's space of the last frame; nothing here reads them */

        NodeSet(Animator *owner);
        ~NodeSet();
        void reserve(int capacity);
        /* Fills localTransform from the model file, if that has not been done. */
        void createBasicLocalTransform();
        void createHistory();
        s32 getParent(s32 node) const { return nodes[node].parent; }
    };

    /* A list of nodes that begins with the number of its entries. 0xFFFF stands for no node. */
    struct NodeList {
        s32 capacity;           /* 0x00 */
        u16 *entries;           /* 0x04 */
    };

    /* 1: the arrays of this step are up to date, 0: they have to be worked out. */
    s32 postureReady;           /* 0x00: 2 in a new animator */
    s32 localReady;             /* 0x04 */
    s32 modelReady;             /* 0x08 */

    s32 motionCount;            /* 0x0C: 0: the model stands as it was built */
    s32 motionIds[4];           /* 0x10: -1 for none */
    f32 weights[4];             /* 0x20: 0 to 1: how much of this motion is mixed over those in front of it. [0] is not used. */
    f32 times[4];               /* 0x30: seconds */
    s32 parts[4];               /* 0x40: AnimParts; those of the first motion are always all */

    s32 playMode;               /* 0x50: AnimPlayMode */
    f32 playStep;               /* 0x54: seconds for each frame */
    bool unknown_58;            /* 0x58: only cleared here */
    bool initialized;           /* 0x59: the arrays below are there */

    s32 postureCapacity;        /* 0x5C */
    I3mPosture_s *postures;     /* 0x60: one for each node; only those that a motion moves are set */
    s32 localMtxCapacity;       /* 0x64 */
    Matrix *localMtx;           /* 0x68 */
    s32 modelMtxCapacity;       /* 0x6C */
    Matrix *modelMtx;           /* 0x70 */
    Matrix world;               /* 0x80: where the model stands in the world; other code sets it */
    NodeSet nodeSet;            /* 0xC0 */
    Matrix lastWorld;           /* 0xE0: world in the last frame; the simulated nodes use this one */

    NodeList nodeOfTrack;       /* 0x120: for each track of the only motion the node that it moves */
    NodeList drivenNodes;       /* 0x128: for each node its own number if a motion moves it */

    LodHndl *lods;              /* 0x130: two of them, for the levels 1 and 2 */
    AnimBlender *blender;       /* 0x134: 0 until there is more than one motion */
    void *object;               /* 0x138: the drawn object that owns this */
    I3dModel *model;            /* 0x13C: its finest level */
    AnimSim *simulations;       /* 0x140: a list of the nodes that the program moves */

    Animator(void *object);
    ~Animator();

    void reservePostureArray(int count);
    void reserveLocalMtxArray(int count);
    void reserveModelMtxArray(int count);
    I3mPosture_s *getPosture();
    /* How many nodes the motion does not move. The last two parameters have no effect. */
    int checkAnim(int motionId, int allowed, bool report);
};                              /* 0x150 */

/*
 * Moves one node by a small simulation in place of the motion. The name of the node says which one and with which settings, for
 * example "prg_spring_0_chief" (AnimSim_create). Animator_updateSimulations calls prepare of all, then update of all.
 */
struct AnimSim {
    Animator *animator;         /* 0x04, behind the pointer to the virtual functions */
    AnimSim *next;              /* 0x08: owned: deleted with this one */
    simd::Octaword name;        /* 0x10: of the node */
    s32 node;                   /* 0x30: its number */
    s32 parent;                 /* 0x34: the number of its parent */

    AnimSim(Animator *owner, const simd::Octaword &nodeName) : animator(owner), next(0), name(nodeName) {}
    virtual ~AnimSim();
    virtual void prepare() {}   /* 0x08 */
    virtual void update() {}    /* 0x0C: sets the matrix of the node in Animator_getModelMtxArray */
};

/* The bits of AnimOptions::flags: which options the text has. */
enum AnimOptionFlags {
    ANIM_OPTION_BEGIN = 0x02,       /* b: a sequence begins here */
    ANIM_OPTION_END = 0x04,         /* e: it ends here; the next motion is the first one of the sequence */
    ANIM_OPTION_LOOPS = 0x08,       /* l<number>: play it so many times. Without l and t: once. */
    ANIM_OPTION_TIME = 0x10,        /* t<seconds>: play it for this time */
    ANIM_OPTION_SIGNAL = 0x20,      /* sf<text>:, sl<text>: tell the listener this text at its start (sf) or its end (sl) */
    ANIM_OPTION_JUMP_FORWARD = 0x40, /* jf<label>: go on at the next motion with this label */
    ANIM_OPTION_JUMP_BACK = 0x80,   /* jb<label>: the same, searched backwards */
    ANIM_OPTION_POSITION = 0x100,   /* p<seconds>: begin at this time of the motion */
    ANIM_OPTION_RATE = 0x200,       /* r<number>: speed, 1 = as it was made */
    ANIM_OPTION_I = 0x400           /* i0: begin without a blend from the motion before (Puppet_setMotion) */
};

/* The options of one motion in a sequence, read from a text such as "WALK:bl2r1.5" (AnimOptions_parse). */
struct AnimOptions {
    s32 flags;                  /* 0x00: AnimOptionFlags */
    const char *startSignal;    /* 0x04: texts end with ':' or the end of the option text */
    const char *endSignal;      /* 0x08 */
    const char *jumpLabel;      /* 0x0C */
    s32 loops;                  /* 0x10 */
    f32 time;                   /* 0x14: seconds */
    f32 position;               /* 0x18: seconds */
    f32 rate;                   /* 0x1C: 1 without the option */
    f32 unknown_20;             /* 0x20: the number behind i; only 0 is asked for */
};

/* One line of a table of sequences: a motion and how it is played. */
struct AnimClip {
    const char *motion;         /* 0x00 */
    const char *options;        /* 0x04: "LABEL:options" */
};

/*
 * The sequences of motions of an enemy: finds in the table "<enemy>.exdb" where the sequence for each of its states
 * ("IDLE", "WALK", ...) begins. The manager of the enemies' resources makes one for each kind of enemy.
 */
struct AnimSequences {
    simd::Octaword name;        /* 0x10, behind the pointer to the virtual functions */
    const AnimClip *clips;      /* 0x30 */
    const char **labels;        /* 0x34: the names of the states, 0 at the end */
    const AnimClip **starts;    /* 0x38: for each label the clip with which it begins, or 0. Space for 32. */
    s32 labelCount;             /* 0x3C */

    AnimSequences(const simd::Octaword &name, const AnimClip *clips, s32 clipCount, const char **labels, bool finds);
    virtual ~AnimSequences();
};

extern "C" {
/* --- Making one --- */
/* These are the names of the constructors and destructors in the lists of symbols. */
void Animator_construct(Animator *self, void *object);
void Animator_destruct(Animator *self);
/* Connects the nodes of a coarser level of detail (1 or 2) with those of the finest one. */
void Animator_connectLod(Animator *self, s32 level);

/* --- Nodes --- */
/* The number of the node with this name, -1 if there is none. */
s32 Animator_findNode(Animator *self, const simd::Octaword *name) throw();
/* The same. All callers pass 0 as the third argument, which has no effect. */
s32 Animator_lookUpNode(Animator *self, const simd::Octaword *name, s32 unused) throw();
Animator::Node *Animator_getNode(Animator *self, s32 node) throw();
s32 Animator_getNodeCount(Animator *self) throw();
simd::Octaword Animator_getNodeName(Animator *self, s32 node) throw();
/* Adds a node that the model file does not have; does nothing if there is one with that name. local: its matrix to the parent. */
void Animator_addNode(Animator *self, const simd::Octaword *name, const simd::Octaword *parent, const Matrix *local) throw();

/* --- Motions: each of these begins them anew at time 0 --- */
void Animator_setMotion(Animator *self, s32 motionId) throw();
void Animator_setMotionByName(Animator *self, const simd::Octaword *name) throw();
/* The second is mixed over the first with this weight (0 to 1). */
void Animator_set2Motions(Animator *self, s32 first, s32 second, f32 weight) throw();
/* These begin with the weights 0: set them with Animator_setWeight. */
void Animator_set3Motions(Animator *self, s32 first, s32 second, s32 third) throw();
void Animator_set4Motions(Animator *self, s32 first, s32 second, s32 third, s32 fourth) throw();
void Animator_clearMotions(Animator *self) throw();

/* --- A slot (0 to 3) with its motion --- */
void Animator_setWeight(Animator *self, s32 slot, f32 weight) throw();
void Animator_setTime(Animator *self, s32 slot, f32 seconds) throw();
/* For the first motion; nothing is worked out again if the time is the same. */
void Animator_setFirstTime(Animator *self, f32 seconds) throw();
void Animator_setParts(Animator *self, s32 parts, s32 slot) throw();
/* Moves the time on (also backwards). At an end it goes on from the other one if it loops, otherwise it stops there. 1: it came
 * to an end. */
s32 Animator_advance(Animator *self, u8 loops, s32 slot, f32 seconds) throw();
/* For playMode: called once for each drawn frame. Returns the time of the first motion. */
f32 Animator_play(Animator *self) throw();
s32 Animator_getMotionId(Animator *self, s32 slot) throw();     /* -1 for none */
f32 Animator_getTime(Animator *self, s32 slot) throw();
f32 Animator_getWeight(Animator *self, s32 slot) throw();
f32 Animator_getLength(Animator *self, s32 slot) throw();       /* seconds */

/* --- Matrices, one for each node --- */
Matrix *Animator_getLocalMtxArray(Animator *self) throw();
Matrix *Animator_getModelMtxArray(Animator *self) throw();
/* Those for the model at a level of detail: 0 the finest. 0 if there is no animation yet. */
Matrix *Animator_getLodMtxArray(Animator *self, s32 level) throw();
/* To be called after changing the matrices or postures in place: what depends on them is worked out again. */
void Animator_onModelMtxChanged(Animator *self) throw();        /* nothing depends on them: empty */
void Animator_onLocalMtxChanged(Animator *self) throw();
void Animator_onPostureChanged(Animator *self) throw();

/* --- Simulated nodes --- */
/* Makes the simulation for a node whose name asks for one ("prg_...") and adds it to the animator; otherwise 0. */
AnimSim *AnimSim_create(Animator *animator, const char *nodeName) throw();
/* Once per frame, when the object stands at its new place: moves the simulated nodes and keeps the matrices for the next time. */
void Animator_updateSimulations(Animator *self) throw();

/* --- Sequences of motions --- */
void AnimOptions_clear(AnimOptions *self) throw();
/* Reads the options of a text. 0, or a negative number at the first letter that is no option: minus its place. */
s32 AnimOptions_parse(const char *text, AnimOptions *self) throw();
/* finds: look the labels up at once. */
void AnimSequences_construct(AnimSequences *self, const simd::Octaword *name, const AnimClip *clips, s32 clipCount,
                             const char **labels, u8 finds) throw();
/* Looks up where the sequence of each label begins. Labels that are not in the table keep what they had. */
void AnimSequences_find(AnimSequences *self, const AnimClip *clips, s32 clipCount) throw();
}

#endif
