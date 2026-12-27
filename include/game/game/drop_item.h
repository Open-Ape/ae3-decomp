#ifndef GAME_GAME_DROP_ITEM_H
#define GAME_GAME_DROP_ITEM_H

/*
 * Which items an enemy or a box leaves behind. The table "dropitemprof.exdb" has a row for each kind of enemy and box ("table_12"); all
 * its numbers are weights and counts. Up to three things are rolled for each drop:
 *
 *   chips       always: one of five sets, each with two kinds of chips
 *   energy      only for a player who has a costume; the less energy for costumes there is, the other row is used
 *   biscuits    only while the player's energy is low
 *
 * The items themselves are in chip_items.h.
 */

#include "game/types.h"

#ifdef __cplusplus

enum {
    DROP_SETS = 5,
    DROP_ENERGY_RANGES = 4, DROP_ENERGY_CHOICES = 3,
    DROP_BISCUIT_RANGES = 5, DROP_BISCUIT_CHOICES = 6
};

/* How many of each set of chips fall. */
enum DropAmount {
    DROP_SOME = 0,                  /* 1 to the number of the table, by chance */
    DROP_ALL = 1                    /* the number of the table */
};

/* A row of the table. "Weight": how often this one is chosen, compared with the others. "Width": how large a range is; the
 * ranges stand in a row and begin at 0, and a value above the last one gets nothing. */
struct DropTable {
    simd::Octaword name;            /* 0x000: "table_<number>", or "timeattack_0" for all in the time attack */
    s32 biscuitCount[DROP_BISCUIT_CHOICES];     /* 0x020: how many of dropBiscuitKinds */
    s32 biscuitWeight[DROP_BISCUIT_RANGES][DROP_BISCUIT_CHOICES];   /* 0x038 */
    s32 biscuitWidth[DROP_BISCUIT_RANGES];      /* 0x0B0: of the player's energy, 1 to 100 */
    s32 secondCount[DROP_SETS];     /* 0x0C4: how many of dropSecondKinds */
    s32 firstCount[DROP_SETS];      /* 0x0D8: how many of dropFirstKinds */
    s32 setWeight[DROP_SETS];       /* 0x0EC */
    s32 energyWeight[DROP_ENERGY_RANGES][DROP_ENERGY_CHOICES];      /* 0x100 */
    s32 energyCountWeight[10];      /* 0x130: for 1 to 10 pieces of small energy */
    s32 energyWidth[DROP_ENERGY_RANGES];        /* 0x158: of the energy for costumes, in fifths of what fits in */
};

/* Counts what was rolled, for the test menu. */
struct DropTally {
    s32 sets[DROP_SETS];
    s32 energy[DROP_ENERGY_RANGES][DROP_ENERGY_CHOICES];
    s32 biscuits[DROP_BISCUIT_RANGES][DROP_BISCUIT_CHOICES];
};

extern "C" {
/* amount: DropAmount. table: the number of the row. With a tally nothing is dropped, only counted. Not in Mesal Gear Solid. */
void dropItems(const simd::Vector *position, s32 amount, s32 table, DropTally *tally);
}

#endif

#endif
