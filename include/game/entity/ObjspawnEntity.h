#ifndef GAME_ENTITY_OBJSPAWNENTITY_H
#define GAME_ENTITY_OBJSPAWNENTITY_H

#include "game/entity.h"

/* What the object is made from. 0x190 bytes. */
typedef struct ObjspawnEntitySettings {
    SimdOctaword f000;
    SimdOctaword name;        /* 0x020 */
    SimdOctaword kind;        /* 0x040: "barrel" gives it a state, no other kind does */
    SimdOctaword entries[4];  /* 0x060: the unused ones at the end are empty */
    u8 pad0E0[0x190 - 0xE0];
} ObjspawnEntitySettings;

/* Makes objects of the stage; the state that its settings name does the work. */
#ifdef __cplusplus
struct ObjspawnEntity : Entity {
#else
typedef struct ObjspawnEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    ObjspawnEntitySettings settings;    /* 0x060 */
    void *states;                       /* 0x1F0: state machine */
    s32 count;                          /* 0x1F4: used entries of the settings */
    u8 pad1F8[0x200 - 0x1F8];
#ifdef __cplusplus

    ObjspawnEntity();
    virtual ~ObjspawnEntity() throw();
    virtual void preDraw();
    virtual void draw();
    virtual void update();
};
#else
} ObjspawnEntity;
#endif

#endif
