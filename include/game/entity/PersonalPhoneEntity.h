#ifndef GAME_ENTITY_PERSONALPHONEENTITY_H
#define GAME_ENTITY_PERSONALPHONEENTITY_H

#include "game/entity.h"

/* What the object is made from. */
struct PersonalPhoneEntitySettings {
    simd::Octaword name;
    simd::Octaword place;           /* 0x020: name of its transform */
    simd::Octaword f040;
    simd::Octaword kind;            /* 0x060: "receiver" or "transmitter" */
};

/* A place in the world: the three vectors and the matrix. */
struct PersonalPhoneEntityTransform {
    simd::Vector position, rotation, scale;
    simd::Vector matrix[4];
};

/* The last hits, to count each blow once (func_0044BE58). */
struct PersonalPhoneEntityHits {
    Hit entries[8];
    s32 next;
};

/* A phone that something can hit; the hit gives it speed and an axis to turn around. */
struct PersonalPhoneEntity : Entity {
    u8 pad58[0x60 - 0x58];
    PersonalPhoneEntitySettings settings;   /* 0x060 */
    void **modelsBegin, **modelsEnd, **modelsLimit; /* 0x0E0: vector of the models */
    void *model;                        /* 0x0EC */
    PersonalPhoneEntityTransform transform; /* 0x0F0 */
    s32 f160, f164;
    bool hit;                           /* 0x168 */
    PersonalPhoneEntityHits hits;       /* 0x170 */
    const void *f400;                   /* table of another part */
    simd::Vector f410[8];
    void *f490;                         /* update calls it */
    simd::Vector hitPoint;              /* 0x4A0 */
    simd::Vector hitAxis;               /* 0x4B0 */
    f32 f4C0, f4C4;
    simd::Vector push;                  /* 0x4D0: direction of the last hit */
    s32 f4E0;
    f32 speed;                          /* 0x4E4: grows with each hit */
    s32 f4E8, f4EC;
    f32 f4F0;                           /* counts up */
    f32 hitPower;                       /* 0x4F4 */
    s32 f4F8, f4FC;
    simd::Vector f500;
    bool f510;                          /* set at first if a table has the name of this transmitter */
    bool f511;
    s32 f514, f518;
    f32 hitTime;                        /* 0x51C: counts up; hits do nothing below 0.3 */
    f32 f520;                           /* counts up */
    s32 f524;
    bool inView;                        /* 0x528: what func_00254304 says for its place and the distance 3000 */
    s32 f52C, f530;
    s32 updates;                        /* 0x534 */
    simd::Vector home;                  /* 0x540: where it was at first */

    PersonalPhoneEntity();
    virtual ~PersonalPhoneEntity() throw();
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void update();
};

#endif
