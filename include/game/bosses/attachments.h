#ifndef GAME_BOSSES_ATTACHMENTS_H
#define GAME_BOSSES_ATTACHMENTS_H

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/boss_base.h"
#include "game/bosses/boss_vector.h"

/* What boss_Attachment_getMatrix returns. */
enum boss_AttachmentPlace {
    PLACE_WORLD = 0,        /* the unit matrix: the attachment does not follow its owner */
    PLACE_POSITION = 1,     /* the position of the owner, without its direction */
    PLACE_OWNER = 2,        /* the matrix of the owner; 3 and 4 do the same */
    PLACE_OWNER_3 = 3,
    PLACE_OWNER_4 = 4,
    PLACE_SCENERY_JOINT = 5, /* a node of the skeleton of the owner's scenery */
    PLACE_MODEL_MARK = 6,   /* a node of the owner's model, read with boss_getBoneMatrixByName */
    PLACE_SCENERY_NODE = 7, /* a node of the owner's scenery, read with boss_getPointMatrix */
    PLACE_MODEL_NODE = 8    /* a node of the owner's model, read with boss_getPointMatrix */
};

/*
 * Something that a boss or a weapon starts and that then stays at a point of it: an effect, a sound, a shake of the camera.
 *
 * They are members of the object that owns them. The constructor enters each one in the list
 * boss_attachments; boss_Manager_update and boss_Manager_preDraw run through that list. An attachment does nothing until it
 * gets an owner. It can start with a delay; the delay stands still during a pause of the owner and ends without a start if
 * the owner changes its state meanwhile.
 */
struct boss_Attachment {
    char node[0x20];        /* 0x04: the node of the model for PLACE_SCENERY_JOINT and above */
    const WorldMatrix *offset; /* 0x24: placed before the matrix of the point, if usesOffset is set */
    f32 delay;              /* 0x28: seconds until the start */
    boss_bossBase *owner;   /* 0x2C */
    s32 place;              /* 0x30: boss_AttachmentPlace */
    s32 ownerState;         /* 0x34: the state of the owner while the delay runs; -1 before the first frame */
    bool usesOffset;        /* 0x38 */
    bool stopsWithIt;       /* 0x39: the running effect or sound ends when this object is deleted */
    bool runsWithoutOwner;  /* 0x3A */

    boss_Attachment() throw();

    virtual void onStart() = 0;             /* 0x00 */
    virtual void onStop();                  /* 0x04 */
    virtual void onUpdate(boss_bossBase *owner) = 0;  /* 0x08: each frame, except during the delay */
    virtual void onPreDraw(boss_bossBase *owner) = 0; /* 0x0C */
    virtual ~boss_Attachment();     /* 0x10, 0x14 */
};

/* Which values of an effect are linked with the running effect, which then reads them in every frame. */
enum boss_EffectFlags {
    EFFECT_POSITION = 1,    /* linked, and boss_Effect_onPreDraw keeps it at the point of the owner */
    EFFECT_DIRECTION = 2,
    EFFECT_SCALE = 4,       /* linked, never written by onPreDraw */
    EFFECT_MATRIX = 8,
    EFFECT_OWN_POSITION = 0x10, /* linked, but only the owner writes it */
    EFFECT_OWN_DIRECTION = 0x20,
    EFFECT_OWN_SCALE = 0x40,
    EFFECT_OWN_MATRIX = 0x80
};

/* Refers to a running effect: valid as long as EffectHandle_isAlive says so. */
struct EffectHandle {
    s16 number, generation;
};

/* An effect, for example fx_zak_ComExp1_m. 0xE0 bytes. */
struct boss_Effect : boss_Attachment {
    simd::Octaword name;    /* 0x40 */
    u128 position;          /* 0x60: simd::Vector, like the next two */
    u128 direction;         /* 0x70 */
    u128 scale;             /* 0x80 */
    WorldMatrix matrix;     /* 0x90 */
    EffectHandle handle;    /* 0xD0: the running effect */
    s32 flags;              /* 0xD4: boss_EffectFlags */

    boss_Effect() throw();
    virtual void onStart();
    virtual void onStop();
    virtual void onUpdate(boss_bossBase *owner);
    virtual void onPreDraw(boss_bossBase *owner);
    virtual ~boss_Effect();
};

/* A sound, for example COM3_Explosion. 0x80 bytes. */
struct boss_Sound : boss_Attachment {
    simd::Octaword name;    /* 0x40 */
    u128 position;          /* 0x60: probably a position; the sound does not use it, it comes from the owner */
    s32 id;                 /* 0x70: number of the running sound */
    f32 unknown_74;         /* 0x74: 1 at first; probably the volume, but onStart always plays with 1 */
    bool started;           /* 0x78: set by onStart, cleared by the next update: no second start in the same frame */
    bool atOwner;           /* 0x79: it comes from the position of the owner; true at first */
    bool shared;            /* 0x7A: of all sounds with this flag only one plays at a time: the voice of a boss (blu_vo_sora) */
    bool replaces;          /* 0x7B: a shared sound that ends the one before it instead of waiting */
    bool loops;             /* 0x7C: it goes on: moves with the owner, and a second start changes nothing */

    boss_Sound();
    virtual void onStart();
    virtual void onStop();
    virtual void onUpdate(boss_bossBase *owner);
    virtual void onPreDraw(boss_bossBase *owner);
    virtual ~boss_Sound();
};

/* Start shakes the picture up and down (cameras_shake, CameraShake_update); a shake that is stronger at that moment goes on instead. 0x4C bytes. */
struct boss_CameraShake : boss_Attachment {
    f32 height;             /* 0x3C: how far up and down, in units of length; less if the camera is near what it shows */
    f32 swings;             /* 0x40: how many swings the whole shake has, whatever its length */
    f32 seconds;            /* 0x44 */
    f32 unknown_48;         /* 0x48: handed over with the others, but the shake does not read it */

    virtual void onStart();
    virtual void onStop();
    virtual void onUpdate(boss_bossBase *owner);
    virtual void onPreDraw(boss_bossBase *owner);
    virtual ~boss_CameraShake() {}
};

/* std::list<boss_Attachment *> of the C++ library. Its iterators have a copy constructor of their own. */
struct boss_AttachmentLink {
    boss_AttachmentLink *next, *previous;
};

struct boss_AttachmentNode : boss_AttachmentLink {
    boss_Attachment *value;
};

struct boss_AttachmentPosition {
    boss_AttachmentLink *link;
    boss_AttachmentPosition(boss_AttachmentLink *l) : link(l) {}
    void advance() { link = link->next; }
    bool operator!=(const boss_AttachmentPosition &other) const { return link != other.link; }
};

struct boss_AttachmentIterator : boss_AttachmentPosition {
    boss_AttachmentIterator(boss_AttachmentLink *l) : boss_AttachmentPosition(l) {}
    boss_AttachmentIterator(const boss_AttachmentIterator &other) : boss_AttachmentPosition(other.link) {}
    boss_Attachment *&operator*() const { return ((boss_AttachmentNode *)link)->value; }
    boss_AttachmentIterator operator++(int) { boss_AttachmentIterator before = *this; advance(); return before; }
    boss_AttachmentIterator &operator++() { advance(); return *this; }
};

/* The value goes into a node through a type with a copy constructor. */
struct boss_AttachmentPointer {
    boss_Attachment *value;
    boss_AttachmentPointer(boss_Attachment *v) : value(v) {}
    boss_AttachmentPointer(const boss_AttachmentPointer &other) : value(other.value) {}
};

extern "C" void *malloc_alloc_allocate(u32 size);
extern "C" void boss_AttachmentList_freeNode(boss_AttachmentLink *node, s32 count);

inline void *operator new(unsigned int, void *place) throw() { return place; }

struct boss_AttachmentList {
    boss_AttachmentNode *head;
    boss_AttachmentIterator begin() { return boss_AttachmentIterator(head->next); }
    boss_AttachmentIterator end() { return boss_AttachmentIterator(head); }
    boss_AttachmentNode *createNode(const boss_AttachmentPointer &value)
    {
        boss_AttachmentNode *node = (boss_AttachmentNode *)malloc_alloc_allocate(sizeof(boss_AttachmentNode));
        new (&node->value) boss_AttachmentPointer(value);
        return node;
    }
    boss_AttachmentIterator insert(boss_AttachmentIterator place, const boss_AttachmentPointer &value)
    {
        boss_AttachmentNode *node = createNode(value);
        node->next = place.link;
        node->previous = place.link->previous;
        place.link->previous->next = node;
        place.link->previous = node;
        return node;
    }
    boss_AttachmentIterator erase(boss_AttachmentIterator place)
    {
        boss_AttachmentLink *next = place.link->next;
        boss_AttachmentLink *previous = place.link->previous;
        boss_AttachmentNode *node = (boss_AttachmentNode *)place.link;
        previous->next = next;
        next->previous = previous;
        boss_AttachmentList_freeNode(node, 1);
        return boss_AttachmentIterator(next);
    }
    void remove(boss_Attachment *const &value);
};

/* The member of boss_Manager that makes and deletes the list. It has no data: the list is in boss_attachments. */
struct boss_Attachments {
    char unused;
};

extern "C" {
extern boss_AttachmentList *boss_attachments;

void boss_Attachments_construct(boss_Attachments *self);
void boss_Attachments_destruct(boss_Attachments *self);
void boss_Attachments_update(boss_Attachments *self);
void boss_Attachments_preDraw(boss_Attachments *self);

void boss_Attachment_construct_base(boss_Attachment *self);
void boss_Attachment_destruct_base(boss_Attachment *self);
void boss_Attachment_setPlace(boss_Attachment *self, s32 place);
void boss_Attachment_setNode(boss_Attachment *self, const char *node);
void boss_Attachment_setStopsWithIt(boss_Attachment *self, s32 stopsWithIt);
WorldMatrix boss_Attachment_getMatrix(boss_Attachment *self);
void boss_Attachment_countDown(boss_Attachment *self, boss_bossBase *owner);
void boss_Attachment_callPreDraw(boss_Attachment *self, boss_bossBase *owner);
/* Starts it at once, after a number of frames or after a number of seconds. */
void boss_Attachment_start(boss_Attachment *self);
void boss_Attachment_startAfterFrames(boss_Attachment *self, s32 frames);
void boss_Attachment_startAfter(boss_Attachment *self, f32 seconds);
/* Ends it, also the delay. An effect may run out; boss_Effect_kill removes it at once. */
void boss_Attachment_stop(boss_Attachment *self);

void boss_Effect_construct(boss_Effect *self);
void boss_Effect_init(boss_Effect *self, boss_bossBase *owner, const char *name, s32 place, s32 flags);
void boss_Effect_setFlags(boss_Effect *self, s32 flags);
void boss_Effect_onStop(boss_Effect *self);
void boss_Effect_kill(boss_Effect *self);

void boss_Sound_construct(boss_Sound *self);
void boss_Sound_init(boss_Sound *self, boss_bossBase *owner, const char *name, bool shared);
void boss_Sound_onStop(boss_Sound *self);
}

#endif
