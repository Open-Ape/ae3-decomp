#ifndef GAME_ENTITY_TUTOCONTROLLERENTITY_H
#define GAME_ENTITY_TUTOCONTROLLERENTITY_H

#include "game/entity.h"

/* A vector that moves to a target in a given time (ValueInterface_reqDst) and is moved on in every frame (ValueInterface_update). */
struct Track {
    u8 pad00[0x60];
    simd::Vector target, speed;         /* 0x60 */
    simd::Vector value;                 /* 0x80 */
    u8 pad90[0x60];
};                                      /* 0xF0 */

/* std::vector<Track *> of GCC 3.2. */
struct TrackList {
    Track **first, **last, **limit;
};

/* std::map<std::string, simd::Vector> of GCC 3.2: angles by name. */
struct ControllerPoses {
    struct Entry {
        char *name;                     /* the letters of a std::string */
        simd::Vector angles;            /* 0x10 */
    };
    struct Node {
        s32 color;
        Node *parent, *left, *right;
        Entry entry;                    /* 0x10 */
    };

    Node *header;                       /* its parent is the root, left and right are the first and the last node */
    u32 count;
    s32 unused;                         /* place of the object that compares; it has no data */
};

struct ControllerModel {
    u8 pad00[0x30];
    u8 isVisible;                       /* 0x30 */
    u8 pad31[0xCB];
    void *motions;                      /* 0xFC: plays the motions of the model */
};

/* The controller that the tutorial shows on the screen (src/game/menus/tutorial_controller.cpp). */
struct TutoControllerEntity : Entity {
    u8 pad58[8];
    simd::Octaword controllerName;      /* 0x60: the name it was made with; it is empty */
    ControllerModel *model;             /* 0x80: "ui_3dpad" */
    u8 pad84[0xC];
    simd::Vector matrix[4];             /* 0x90 */
    u8 *isClosed;                       /* 0xD0: set when it is to go away */
    TrackList tracks;                   /* 0xD4: the two tracks below */
    Track *place;                       /* 0xE0 */
    s32 isLeaving;                      /* 0xE4 */
    u8 padE8[8];
    simd::Octaword motion;              /* 0xF0 */
    f32 time;                           /* 0x110: of the motion */
    bool canBeTurned;                   /* 0x114: with the directional buttons of the second controller; nothing sets it */
    u8 pad115[3];
    Track *turn;                        /* 0x118: the angles of the pose */
    u8 pad11C[4];
    simd::Vector angles;                /* 0x120: turned by hand */
    ControllerPoses poses;              /* 0x130 */
    u8 pad13C[4];

    TutoControllerEntity(const simd::Octaword &name, u8 *isClosed);
    virtual ~TutoControllerEntity() throw();
    virtual void preDraw();
    virtual void update();
};                                      /* 0x140 */

#endif
