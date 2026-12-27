#ifndef GAME_PLAYER_PLAYER_H
#define GAME_PLAYER_PLAYER_H

/*
 * The player, for everybody who needs him. Four objects:
 *
 *   PlayerEntity   the object of the stage: other objects find it, touch it and hit it (getPlayer)
 *   Player         belongs to it: name, body, state, and the two parts "player" and "main_player" through which other objects
 *                  talk to him
 *   PlayerBody     place, speed, model, controller, counters (player_body.h)
 *   PlayerState    what he does at the moment (states.h)
 *
 * What he has (lives, energy, costume, gadgets) is in PlayerStatus and outlives them (settings.h).
 * docs/game/player.md explains how they work together.
 */

#include "game/entity.h"
#include "game/player/player_body.h"
#include "game/player/settings.h"
#include "game/player/states.h"
#include "game/player/costume.h"

struct Player;
struct PlayerEntity;

/* "player": what everybody may ask and tell the player. The controllable character of the mini game MGS has it as well. */
struct PlayerInterface {
    Player *player;

    PlayerInterface() {}

    virtual s32 getAction();                                    /* 0x00: PlayerAction */
    virtual s32 getVisibility();                                /* 0x04: 0 to 9 */
    virtual void setControlled(bool on, const AxisMatrix *place); /* 0x08 */
    virtual void setVisible(bool on);                           /* 0x0C */
    virtual bool hold(bool on, s32 kind, s32 frames);           /* 0x10 */
};

/* "main_player": what only the player himself has. */
struct MainPlayerInterface {
    Player *player;

    MainPlayerInterface() {}

    virtual bool isControlled();                                /* 0x00 */
    virtual s32 getPosture();                                   /* 0x04 */
    virtual void carry(const AxisMatrix *matrix, s32 mode);     /* 0x08 */
    virtual bool ride(bool on, void *vehicle);                  /* 0x0C */
    virtual void touch();                                       /* 0x10 */
    virtual void getCaught(Entity *who, void *how);             /* 0x14 */
    virtual void dragFrom(u128 point);                          /* 0x18 */
    virtual void takeChosenGadget();                            /* 0x1C, 0x20: in the original file player/normal */
    virtual s32 loseGadget();
    virtual bool removeGadget(s32 gadget);                      /* 0x24 */
    virtual bool dropGadget(s32 gadget, u128 from, u128 to, bool atOnce);  /* 0x28 */
    virtual bool findGadget(s32 gadget, u128 *rotation, u128 *position);   /* 0x2C */
    virtual s32 isModelShown();                                 /* 0x30 */
    virtual void startClear(bool on);                           /* 0x34 */
    virtual void warpIn(f32 time);                              /* 0x38 */
    virtual void clear();                                       /* 0x3C */
    virtual s32 countDoubles();                                 /* 0x40, 0x44: the doubles of the ninja */
    virtual u128 getDoublePosition(s32 number);
    virtual s32 virtual_48();
};

/* A pointer to an object that belongs to its owner and is deleted with it. */
template <class T> struct Owned {
    T *p;

    Owned() {}
    ~Owned() throw() { delete p; }
    void operator=(T *other) { p = other; }
    operator T *() const { return p; }
    T *operator->() const { return p; }
};

struct Player {
    PlayerInterface part;               /* 0x04 */
    MainPlayerInterface mainPart;       /* 0x0C */
    u8 pad14[0xC];
    simd::Octaword name;                /* 0x20: the one of the PlayerEntity */
    Owned<PlayerBody> body;             /* 0x40 */
    Owned<PlayerState> state;           /* 0x44: the TopState */

    Player(const simd::Octaword &name, u128 position, u128 facing);
    virtual ~Player();
};                                      /* 0x50 */

/* "item_chatcher": takes the items that lie in a stage. */
enum ItemKind {
    ITEM_CHIP = 0,          /* "itm_chip_x01" */
    ITEM_CHIPS_5 = 1,       /* "itm_chip_x05" */
    ITEM_CHIPS_10 = 2,      /* "itm_chip_x10" */
    ITEM_BISCUIT = 4,       /* "itm_biscuit_normal" */
    ITEM_BIG_BISCUIT = 5,   /* "itm_biscuit_large" */
    ITEM_EXPLOSIVE_PELLET = 7,
    ITEM_GUIDED_PELLET = 8,
    ITEM_ONE_UP = 9,        /* "itm_1up_boy", "itm_1up_girl" */
    ITEM_ENERGY = 10,       /* "itm_energy_small" */
    ITEM_BIG_ENERGY = 11    /* "itm_energy_big" */
};

struct PlayerItemCatcher {
    void *const *methods;   /* PlayerItemCatcher_collect */
    PlayerEntity *owner;

    PlayerItemCatcher(PlayerEntity *player);
};

/* "force": objects that push the player (wind, moving floors) hand it a matrix. */
struct PlayerForce {
    void *const *methods;   /* PlayerForce_push */
    PlayerEntity *owner;

    PlayerForce(PlayerEntity *player);
};

struct PlayerMatrix {
    u128 x, y, z, w;
    PlayerMatrix();
};

/* A rotation on its way from one value to another. */
struct PlayerTrack {
    f32 time;
    u128 value, start, end;     /* quaternions */
    PlayerMatrix matrix;
    s32 curve;

    PlayerTrack();
    void clear();
};

/* "bar_interface": for the bars that he climbs at. */
struct PlayerBar {
    PlayerTrack track;
    bool active, pending;
    f32 delay, speed;

    PlayerBar();
};

/* "iZone": for switches with a range. */
struct PlayerZone {
    bool active;
    u128 from, to;              /* quaternions */
    PlayerMatrix matrix;

    PlayerZone();
};

/* "iHanger", and behind it "iRope" (functions: 0x0038168C to 0x00382670) */
struct PlayerHanger {
    void *const *methods;
    u8 pad4[0x14];
    u8 rope[0x30];

    PlayerHanger();
};

/* "iDashBall": numbers of the balls for the Dash Hoop. */
struct PlayerDashBall {
    s32 first, count;
    s32 entries[32];

    void clear();
};

/* The player as an object of the stage. query gives out its parts under the names in quotes. */
struct PlayerEntity : Entity {
    Player *player;                 /* 0x58 */
    PlayerInterface *part;          /* 0x5C: "player": &player->part */
    MainPlayerInterface *mainPart;  /* 0x60: "main_player": &player->mainPart */
    PlayerItemCatcher itemCatcher;  /* 0x64: "item_chatcher" */
    PlayerBar bar;                  /* 0x70: "bar_interface" */
    PlayerZone zone;                /* 0x110: "iZone" */
    PlayerForce force;              /* 0x180: "force" */
    PlayerHanger hanger;            /* 0x188: "iHanger"; "iRope" is hanger.rope */
    PlayerDashBall dashBall;        /* 0x1D0: "iDashBall" */
    s32 heroSwitch;                 /* 0x258: "iHeroSwitch" */

    PlayerEntity(const simd::Octaword &name, s32 character, s32 costume, u128 position, u128 facing);
    virtual ~PlayerEntity() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};                                  /* 0x260 */

extern "C" {
extern PlayerEntity *currentPlayer;
Entity *getPlayer();

Player *Player_create(PlayerEntity *entity, s32 character, s32 costume, u128 position, u128 facing);
void Player_construct(Player *self, const simd::Octaword *name, u128 position, u128 facing);
void Player_start(Player *self, PlayerBody *body);
void Player_preDraw(Player *self);
void Player_interact(Player *self);
void Player_update(Player *self);
PlayerState *Player_findState(Player *self, u128 name);
PlayerState *Player_getCostume(Player *self);
void Player_addChips(Player *self, s32 chips);
void Player_addLife(Player *self);

/* The parts of a file name: "pl_b_nrm_run_s". */
simd::Octaword *playerFile_setCharacter(simd::Octaword *name, s32 character);
simd::Octaword *playerFile_setCostume(simd::Octaword *name, s32 costume);
simd::Octaword playerFile_make(const char *kind, s32 character, s32 costume, const char *rest);

/* What the state "Costume" does for the parts "player" and "main_player" (original file player/costume_change). */
void CostumeAction_stopForScene(PlayerState *costume);
bool CostumeAction_setHolding(PlayerState *costume, bool on, s32 kind, s32 frames);
bool CostumeAction_setRiding(PlayerState *costume, bool on, void *vehicle);
void CostumeAction_warpIn(PlayerState *costume, f32 time);
void CostumeAction_clearStage(PlayerState *costume);
void CostumeAction_slowDown(PlayerState *costume, bool on);
void CostumeAction_beginCatch(PlayerState *costume, Entity *who, void *how);
}

#endif
