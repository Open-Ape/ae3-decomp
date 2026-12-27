#ifndef GAME_PLAYER_CONFIG_H
#define GAME_PLAYER_CONFIG_H

/*
 * The rows of the two tables that say what a costume and a machine can do, and the functions that read them. The numbers with
 * which the player moves are in settings.h.
 *
 * The names of the columns are the original ones; docs/game/costumes.md has the list.
 */

#include "game/entity.h"
#include "game/player/settings.h"

/* A row of "costumeconfig.exdb": one for each hero and costume, "pl_b_knt" for example. Read by ExdbCostumeConfig_readRow, which also
 * has the values that hold if a column is missing: 20 seconds, 10 for all damage. */
struct ExdbCostumeConfig {
    simd::Octaword name;            /* 0x00 */
    f32 costumeTime;                /* 0x20 "costume_time": seconds that the costume lasts */
    f32 damageCrouch;               /* 0x24 "damage_cr1": attack while lying */
    f32 damageHip;                  /* 0x28 "damage_hip1": "HipDrop": the drop to the ground out of a jump, in all clothes */
    f32 damageJump;                 /* 0x2C "damage_jp1": attack in the air */
    f32 damageJump2;                /* 0x30 "damage_jp2": attack in the air after a double jump, or a second kind of it */
    f32 damageSpecial[6];           /* 0x34 "damage_sp1" to "damage_sp6" */
    f32 damageStand[4];             /* 0x4C "damage_std1" to "damage_std4": attacks while standing */
};

/* A row of "gmechaconfig.exdb": one for each hero and machine, "gm_b_..." (car, flyer, hoop). */
struct ExdbGMechaConfig {
    simd::Octaword name;
    f32 damage1, damage2;           /* 0x20 "damage1", "damage2" */
};

/* One line in the table of settings: what a menu for the developers needs to show and change a number. */
struct SettingEntry {
    const char *label;              /* "run.speed.XZ" */
    f32 lowest, highest, step;
    f32 normal;                     /* 0x10: the value at the start */
    f32 *value;                     /* 0x14: where the number is now */
};

enum { PLAYER_SETTING_COUNT = 60 };

extern "C" {
extern SettingEntry playerSettingTable[PLAYER_SETTING_COUNT];

/* The two copies of the constructor of PlayerSettings. */
void PlayerSettings_construct_base(PlayerSettings *self);
void PlayerSettings_construct(PlayerSettings *self);
SettingEntry *PlayerSettings_getEntry(PlayerSettings *self, s32 index);
void PlayerSettings_loadCostume(PlayerSettings *self);
/* `kind` is the end of the row's name. */
const ExdbGMechaConfig *PlayerSettings_findMachine(PlayerSettings *self, const char *kind);
}

/* The row of the hero and costume that is worn now. CostumeConfig in settings.h begins after the name of the row (at 0x20), but the
 * pointer points to the name. */
static inline const ExdbCostumeConfig *costumeRow() { return (const ExdbCostumeConfig *)playerSettings->costume; }

#endif
