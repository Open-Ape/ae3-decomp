#ifndef GAME_GAME_PLAYER_STATUS_H
#define GAME_GAME_PLAYER_STATUS_H

/*
 * PlayerStatus: what the player has. There is one, playerStatus. It lives as long as the program, goes from stage to stage and
 * into the save. The words behind the fields are the names under which PlayerStatus_write saves them.
 *
 * For C and C++. The functions are in src/game/game/play_status.cpp.
 */

#include "common.h"

/* Whether the player has a costume, a gadget, an R.C. Car or a dance. */
typedef enum PossessState {
    POSSESS_NOT_YET = 1,
    POSSESS_OWNED = 2
} PossessState;

enum {
    COSTUME_COUNT = 8,              /* number 0 is the normal clothes, which the player always has */
    GADGET_COUNT = 12,
    GADGET_BUTTON_COUNT = 4,
    PELLET_KIND_COUNT = 3,          /* 0 normal, 1 explosive, 2 guided */
    RC_CAR_COUNT = 4,
    DANCE_COUNT = 4,
    MONKEY_COUNT = 570,
    SHOP_ITEM_COUNT = 259
};

typedef struct PlayerStatus {
    s32 character;                  /* 0x00 player_type: 0 the boy, 1 the girl */
    s32 lives;                      /* 0x04 player_left: 0 to 99 */
    f32 energy;                     /* 0x08 player_life: 0 to 100, 20 for each biscuit */
    s32 costume;                    /* 0x0C player_costume: the one that is worn */
    f32 costumeTime;                /* 0x10 costume_timer: seconds that are left for it */
    f32 costumeEnergy;              /* 0x14 player_energy: collected for the next change of clothes */
    f32 costumeEnergyMax;           /* 0x18 player_energy_capacity: 100 for each change, 1100 at most */
    s32 costumes[COSTUME_COUNT];    /* 0x1C costume_possess: PossessState */
    s32 gadgets[GADGET_COUNT];      /* 0x3C gmecha_possess: PossessState */
    s32 buttons[GADGET_BUTTON_COUNT]; /* 0x6C gmecha_assign: the gadget on each of the four buttons */
    s32 currentButton;              /* 0x7C gmecha_currentkey: whose gadget is in the hand */
    s32 pellet;                     /* 0x80 ammo_type: the chosen pellets of the Slingback Shooter */
    s32 pellets[PELLET_KIND_COUNT]; /* 0x84 ammo_count */
    s32 pelletsMax[PELLET_KIND_COUNT]; /* 0x90 ammo_max */
    s32 car;                        /* 0x9C rccar_type: the chosen R.C. Car */
    s32 cars[RC_CAR_COUNT];         /* 0xA0 rccar_poss: PossessState */
    s32 dance;                      /* 0xB0 dance_type: the chosen dance of the magician */
    s32 dances[DANCE_COUNT];        /* 0xB4 dance_poss: PossessState */
    s32 chips;                      /* 0xC4 chip_count: 0 to 9999 */
    s32 chipsMost;                  /* 0xC8 max_chip_count: the most the player ever had at once */
    u8 captured[MONKEY_COUNT];      /* 0xCC capture_flag: 1 for each monkey that was caught */
    u8 shopItems[SHOP_ITEM_COUNT];  /* 0x306 shop_item: 1 for each thing that was bought or found */
} PlayerStatus;                     /* 0x40C */

#ifdef __cplusplus
extern "C" {
#endif

extern PlayerStatus playerStatus;

/* These add to a value (a negative change takes away), keep it within its limits and return the new value. */
s32 PlayerStatus_addLives(PlayerStatus *self, s32 change);
f32 PlayerStatus_addEnergy(PlayerStatus *self, f32 change);
f32 PlayerStatus_addCostumeEnergy(PlayerStatus *self, f32 change);
s32 PlayerStatus_addChips(PlayerStatus *self, s32 change);

void PlayerStatus_raiseCostumeEnergyMax(PlayerStatus *self);        /* room for one more change of clothes */
void PlayerStatus_setPellets(PlayerStatus *self, s32 kind, s32 count);
void PlayerStatus_setPelletsMax(PlayerStatus *self, s32 kind, s32 count);
void PlayerStatus_setChips(PlayerStatus *self, s32 count);
void PlayerStatus_reset(PlayerStatus *self);                        /* the values of a new game */
s32 PlayerStatus_hasCostume(const PlayerStatus *self);              /* 1 if there is a costume beside the normal clothes */

/* For the save: both return the number of bytes; PlayerStatus_read a negative number if the data is wrong. */
s32 PlayerStatus_write(PlayerStatus *self, void *target);
s32 PlayerStatus_read(PlayerStatus *self, const void *source);

#ifdef __cplusplus
}
#endif

#endif
