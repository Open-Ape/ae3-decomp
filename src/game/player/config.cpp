/*
 * Loads the numbers with which the player moves, and the row of the table of costumes that belongs to the costume that is worn.
 * The table of settings also has names and limits: the developers could change every number while the game ran.
 */

#include "game/player/config.h"

extern "C" {
extern void *currentPlayer;            /* the player as an object of the stage, 0 before it is made */
s32 gameMode_isTimeAttack();                /* one of two kinds of stage in which the row of the first hero counts for both */
s32 gameProgress_isSurvival();
/* Makes the name BEGIN_HERO_COSTUME_END. A costume of -1 is left out, as is an end of 0. */
void playerFile_make(simd::Octaword *name, const char *begin, s32 hero, s32 costume, const char *end);
s32 ExdbCostumeConfig_getTypeName();
s32 ExdbGMechaConfig_getTypeName();
void *configPool_findTable(const char *file, s32 unused);      /* a table that is loaded */
const ExdbCostumeConfig *ExdbCostumeConfig_findRow(void *table, const simd::Octaword *row);
const ExdbGMechaConfig *ExdbGMechaConfig_findRow(void *table, const simd::Octaword *row);
extern const simd::Octaword DEFAULT_COSTUME_ROW;        /* "pl_b_nrm" */
extern const simd::Octaword DEFAULT_MACHINE_ROW;        /* "gm_default" */
}

extern "C" {

/* Gives all settings their normal values and tells the table where they are. */
static inline void setNormalValues(PlayerSettings *self)
{
    f32 *value = &self->runSpeed;
    self->costume = 0;
    for (u32 i = 0; i < PLAYER_SETTING_COUNT; i++) {
        playerSettingTable[i].value = value;
        value++;
        *playerSettingTable[i].value = playerSettingTable[i].normal;
    }
    PlayerSettings_loadCostume(self);
}

/* Called once, when the player is made. */
void PlayerSettings_construct_base(PlayerSettings *self)
{
    setNormalValues(self);
}

void PlayerSettings_construct(PlayerSettings *self)
{
    setNormalValues(self);
}

/* A setting with its name and limits. Nothing in the finished game calls this. */
SettingEntry *PlayerSettings_getEntry(PlayerSettings *, s32 index)
{
    return &playerSettingTable[index];
}

/* Finds the row "pl_HERO_COSTUME" of the costume that is worn. Without one the row of the first hero in normal clothes counts.
 * Called whenever the costume changes (startCostume). */
void PlayerSettings_loadCostume(PlayerSettings *self)
{
    simd::Octaword name;
    simd::Octaword row;
    if (currentPlayer) {
        s32 hero = player_getCharacter();
        if (gameMode_isTimeAttack() || gameProgress_isSurvival())
            hero = 0;
        playerFile_make(&name, "pl", hero, player_getCostume(), 0);
        void *table = configPool_findTable("costumeconfig.exdb", ExdbCostumeConfig_getTypeName());
        row = name;
        self->costume = (CostumeConfig *)ExdbCostumeConfig_findRow(table, &row);
        if (!self->costume) {
            row = DEFAULT_COSTUME_ROW;
            self->costume = (CostumeConfig *)ExdbCostumeConfig_findRow(table, &row);
        }
    }
}

/* The row with this name, or else the one with the other name. */
static inline const ExdbGMechaConfig *findRow(void *table, simd::Octaword row, const simd::Octaword &otherwise)
{
    if (const ExdbGMechaConfig *found = ExdbGMechaConfig_findRow(table, &row))
        return found;
    return ExdbGMechaConfig_findRow(table, &otherwise);
}

/* How strong a machine of the player hits: the row "gm_HERO_KIND", or "gm_default". */
const ExdbGMechaConfig *PlayerSettings_findMachine(PlayerSettings *, const char *kind)
{
    simd::Octaword otherwise = DEFAULT_MACHINE_ROW;
    simd::Octaword name;
    playerFile_make(&name, "gm", player_getCharacter(), -1, kind);
    return findRow(configPool_findTable("gmechaconfig.exdb", ExdbGMechaConfig_getTypeName()), name, otherwise);
}

}
