/* matching device: a file of its own for the option -fforce-addr, which keeps each address in a register. */
#include "game/menus/gadget_buttons.h"

/* matching device: the array form with a list builds each row on the stack and copies it to the table. */
inline void *operator new[](__SIZE_TYPE__, void *place) { return place; }

/* As simd::Octaword, but with a constructor that copies the text of a constant. */
struct NewName {
    s128 lo, hi;

    NewName() {}
    NewName(const char *text)
    {
        lo = ((const s128 *)text)[0];
        hi = ((const s128 *)text)[1];
    }
};

/* As StageNames. */
struct NewStageNames {
    NewName name, progress;
};

/* The names of a stage are two constants of 32 bytes: NAME_stage_seaside and NAME_stage_seaside_progress, both "seaside". Only
 * the second one of specter2 is another text, "round2". */
#define NAMES(stage) NAME_stage_##stage[], NAME_stage_##stage##_progress[]
#define STAGE(stage) { NewName(NAME_stage_##stage), NewName(NAME_stage_##stage##_progress) }

extern "C" {
void StepRunner_construct(UiStep *);       /* constructor */
void StepRunner_destruct(UiStep *);       /* destructor */
extern const char NAMES(seaside), NAMES(woods), NAMES(castle), NAMES(boss1);
extern const char NAMES(ciscocity), NAMES(studio), NAMES(halloween), NAMES(western);
extern const char NAMES(boss2), NAMES(onsen), NAMES(snowfesta), NAMES(edotown);
extern const char NAMES(boss3), NAMES(heaven), NAMES(toyhouse), NAMES(iceland);
extern const char NAMES(arabian), NAMES(boss4), NAMES(asia), NAMES(plane);
extern const char NAMES(hong), NAMES(boss5), NAMES(bay), NAMES(tomo);
extern const char NAMES(boss6), NAMES(space), NAMES(specter1), NAMES(specter2);
}

enum { ALL_PRIORITIES = 0xFFFF };

/* Made by the compiler in the original: constructors and destructors of the static objects of the file, warpGate_step
 * and the names of the stages in the order of the story. */
extern "C" void warpGate_initStatics(s32 isConstruction, s32 priority)
{
    s32 otherPriority = priority ^ ALL_PRIORITIES;
    s32 isDestruction = isConstruction ^ 1;
    if ((otherPriority | isDestruction) == 0)
        StepRunner_construct(&warpGate_step);
    /* matching device: the second test starts the count of table instructions again for the first optimization pass. */
    if ((otherPriority | isDestruction) == 0) {
        new (warpGate_stages) NewStageNames[STAGES] = {
            STAGE(seaside),
            STAGE(woods),
            STAGE(castle),
            STAGE(boss1),
            STAGE(ciscocity),
            STAGE(studio),
            STAGE(halloween),
            STAGE(western),
            STAGE(boss2),
            STAGE(onsen),
            STAGE(snowfesta),
            STAGE(edotown),
            STAGE(boss3),
            STAGE(heaven),
            STAGE(toyhouse),
            STAGE(iceland),
            STAGE(arabian),
            STAGE(boss4),
            STAGE(asia),
            STAGE(plane),
            STAGE(hong),
            STAGE(boss5),
            STAGE(bay),
            STAGE(tomo),
            STAGE(boss6),
            STAGE(space),
            STAGE(specter1),
            STAGE(specter2)
        };
    }
    if (((priority ^ ALL_PRIORITIES) | isConstruction) == 0)
        StepRunner_destruct(&warpGate_step);
}
