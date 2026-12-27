#ifndef GAME_ENEMIES_ZENMAI_H
#define GAME_ENEMIES_ZENMAI_H

#include "game/enemies/enemy_matrix.h"
#include "game/enemies/node_filter.h"
#include "game/enemies/puppet.h"

/*
 * Zenmai (the word for a clockwork spring; so the scripts of the enemies call it): the wind-up key on the back of an enemy. It is a
 * node of the enemy's model. The scripts that run while the model is made give it to the enemy with two commands:
 *
 *   Zenmai <number> init <node> <axis>         Zenmai_initialize
 *   Zenmai <number> rotate <direction>         Zenmai_show, Zenmai_setDirection, and the spinner starts
 *
 * While the enemy lives the key turns and beats; when it is hit from behind, the key spins fast for a moment. If the last hit comes
 * from behind, the key falls off: from then on it is a piece of debris that jumps over the ground, and the node only follows it.
 * When the debris is over the listener is told, and the enemy drops items at this place.
 */

/* The turning and beating; the file of the monkeys' keys has the functions for it. */
struct KeySpinner {
    s32 state;                          /* 0: still, 1: turns slowly and beats, 2: spins fast for 1.5 seconds */
    f32 angle;                          /* radians */
    f32 scale;
    f32 pulse;
    f32 time;                           /* seconds */
};                                      /* 0x14 */

struct Debris;                          /* a loose piece that falls and jumps: 0x60 bytes */

/* What has come off an enemy. */
struct EnemyDebris {
    enum Piece {
        BODY = 0,                       /* the enemy itself, thrown away as a whole */
        KEY = 1
    };

    Debris *pieces[2];                  /* 0: not there */
};

struct Zenmai;

struct ZenmaiListener {
    virtual void onGone(Zenmai *key);   /* the debris of the key has vanished */
};

struct Zenmai {
    Puppet *puppet;                     /* 0x00: 0 for an enemy without a key */
    s32 node;                           /* 0x04 */
    s32 axis;                           /* 0x08: around which axis of the node it turns: 0 x, 1 y, 2 z */
    bool shown;                         /* 0x0C: false: the node is made as small as a point */
    EnemyMatrix rest;                   /* 0x10: the node in the space of its parent, before the turning */
    EnemyMatrix matrix;                 /* 0x50: the node in the space of the model, in this frame */
    EnemyDebris *debris;                /* 0x90: that of the enemy; may be 0 */
    bool isGone;                        /* 0x94: false only while the key flies around */
    f32 angle;                          /* 0x98: radians */
    f32 direction;                      /* 0x9C: negative: turns the other way; its size has no effect */
    KeySpinner spinner;                 /* 0xA0 */
    NodeFilter onlyKey;                 /* 0xB4: hides everything but the key */
    ZenmaiListener *listener;           /* 0xC4: or 0 */
};                                      /* 0xD0 */

extern "C" {
/* node: the name of the node; if the model has none of this name there is no key. debris: where the pieces of the enemy are. */
void Zenmai_initialize(Zenmai *self, Puppet *puppet, const char *node, s32 axis, EnemyDebris *debris);
/* Between the motion and the drawing of the puppet: turns the node, or puts it where the debris is. */
void Zenmai_preDraw(Zenmai *self);
void Zenmai_update(Zenmai *self);
/* Shows or hides the key. */
void Zenmai_show(Zenmai *self, s32 shown);
/* false: of the whole enemy only the key is drawn. For enemies that are destroyed while their key still flies around. */
void Zenmai_showBody(Zenmai *self, s32 shown);
void Zenmai_setDirection(Zenmai *self, f32 direction);
/* The key comes off the enemy and falls down. */
void Zenmai_fallOff(Zenmai *self);
/* The place of the key in the world. */
u128 Zenmai_getPosition(Zenmai *self);
}

#endif
