#ifndef GAME_ENTITY_OBJSPAWNENTITY_H
#define GAME_ENTITY_OBJSPAWNENTITY_H

#include "game/entity.h"

/* What the object is made from. 0x190 bytes. */
struct ObjspawnEntitySettings {
    simd::Octaword f000;
    simd::Octaword name;        /* 0x020 */
    simd::Octaword kind;        /* 0x040: "barrel" gives it a state, no other kind does */
    simd::Octaword entries[4];  /* 0x060: the unused ones at the end are empty */
    u8 pad0E0[0x190 - 0xE0];
};

/* Makes objects of the stage; the state that its settings name does the work. */
struct ObjspawnEntity : Entity {
    u8 pad58[0x60 - 0x58];
    ObjspawnEntitySettings settings;    /* 0x060 */
    void *states;                       /* 0x1F0: state machine */
    s32 count;                          /* 0x1F4: used entries of the settings */

    ObjspawnEntity();
    virtual ~ObjspawnEntity() throw();
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};

#endif
