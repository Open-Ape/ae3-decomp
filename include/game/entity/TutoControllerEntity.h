#ifndef GAME_ENTITY_TUTOCONTROLLERENTITY_H
#define GAME_ENTITY_TUTOCONTROLLERENTITY_H

#include "game/entity.h"

/* The controller that the tutorial shows on the screen. It can be turned with the pad. */
struct TutoControllerEntity : Entity {
    u8 pad58[8];
    simd::Octaword controllerName;  /* 0x60: the name it was made with */
    void *model;                    /* 0x80 */
    u8 pad84[0xC];
    simd::Vector matrix[4];         /* 0x90 */
    u8 *trigger;                    /* 0xD0: set when it is to go away */
    void *firstTrack, *lastTrack, *trackLimit; /* 0xD4: list of the two tracks below */
    void *positionTrack;            /* 0xE0 */
    s32 leaving;                    /* 0xE4 */
    u8 padE8[8];
    simd::Octaword motion;          /* 0xF0 */
    f32 time;                       /* 0x110: of the motion */
    bool manual;                    /* 0x114: turned with the pad */
    u8 pad115[3];
    void *angleTrack;               /* 0x118 */
    u8 pad11C[4];
    simd::Vector angles;            /* 0x120 */
    u8 poses[4];                    /* 0x130: map from names to angles */
    s32 f134;
    u8 pad138[8];

    TutoControllerEntity(const simd::Octaword &name, u8 *trigger);
    virtual ~TutoControllerEntity() throw();
    virtual void preDraw();
    virtual void update();
};                                  /* 0x140 */

#endif
