#ifndef GAME_SCRIPTS_TRAP_FUNCTIONS_H
#define GAME_SCRIPTS_TRAP_FUNCTIONS_H

/*
 * Two things for the objects of the stages: flags with a name, which the scripts can read and set too, and the shadow on the
 * floor below barrels, platforms and switches.
 */
#include "game/types.h"
#include "game/entity.h"

/* A row of trap_slut.exdb: the shadow of the trap with this name. */
struct TrapShadowRow {
    u8 pad00[0x20];
    simd::Octaword shape;       /* 0x20: "rectangle" or "circle" in Japanese, otherwise there is no shadow */
    f32 lift;                   /* 0x40: how far it begins above the place */
    f32 blend;                  /* 0x44: only for a rectangle */
    f32 power;                  /* 0x48 */
    f32 x[2], y[2], z[2];       /* 0x4C: two corners; the center of a circle is the second one */
    f32 radius;                 /* 0x64 */

    bool isShape(const simd::Octaword &name) const;
};

/* The rows of a table that are looked for by name. */
struct TrapShadow {
    struct Search {
        TrapShadow *shadow;
        void *table;
        const TrapShadowRow *row;       /* 0 if there is none */

        Search(TrapShadow *shadow);
    } *search;
    simd::Octaword name;        /* 0x10 */

    TrapShadow(const simd::Octaword &name);
    ~TrapShadow() throw();
    void draw(const Matrix &place, Entity *owner);
};                              /* 0x30 */

extern "C" {
/* Flags of the present stage: gone when it is left. 0 if a flag was never set. */
u8 flags_getInStage(const char *name);
void flags_setInStage(const char *name, s32 value);
/* Flags of the whole game: they are saved. */
u8 flags_getInGame(const char *name);
void flags_setInGame(const char *name, s32 value);

/* At the start of the program. */
void flags_create();
void flags_registerScriptFunctions();
}

#endif
