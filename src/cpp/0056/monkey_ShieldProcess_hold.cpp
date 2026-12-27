#include "common.h"

struct Pair { s32 a; s32 b; };
struct Limits { u8 pad[0xA4]; f32 max; };
struct Model { u8 pad[0x11D]; bool visible; };
struct Body { u8 pad[0x14]; Model *model; };
struct Mover {
    u8 pad[4];
    Body *body;
    Pair state;
    Limits *limits;
    void *x14; /* type is a guess: not an s32 (its clear does not alias the state words) */
    u8 pad18[0x25];
    bool x3D;
    u8 pad3E[2];
    s32 x40;
    f32 time;
};

extern "C" {
extern Pair D_00707210;
extern Pair D_00707218;
extern f32 game_pictureTime;
s32 monkeyProcess_update(Mover *, s32);

/* The monkey keeps its shield up until a hit strikes it or the time of the guard settings is over. */
s32 monkey_ShieldProcess_hold(Mover *m, s32 arg) {

    Model *model = m->body->model;

    Pair first, second;
    if (m->x40) {
        m->x14 = 0;
        first = D_00707210;
        m->state = first;
        second = first;
        return monkeyProcess_update(m, arg);
    }
    m->time += game_pictureTime;
    if (m->limits->max <= m->time) {
        m->x3D = false;
        model->visible = false;
        second = D_00707218;
        m->state = second;
        first = second;
        return monkeyProcess_update(m, arg);
    }
    return 0;
}
}
