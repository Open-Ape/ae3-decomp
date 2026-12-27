#ifndef GAME_GAME_STAGE_LOAD_H
#define GAME_GAME_STAGE_LOAD_H

/*
 * Everything that has to be there before the objects of an area can live. When the player enters an area, area_load makes the lists,
 * the collision worlds, the graphs of the ways and the menus; area_addProcesses says what runs in every frame and in which
 * order; area_unload takes all of it away again.
 *
 * The scene of the field calls them (FieldScene_begin at its beginning, FieldScene_end at its end). An area is one map of a stage, see
 * world_info.h. The files of the area are in memory already; its objects are made afterwards.
 *
 * The game in the game, "Mesal Gear Solid", is a field as well (stage_isSnakeGame answers 1), but has none of the menus of the main game.
 */

#include "game/game/scene.h"

#ifdef __cplusplus
extern "C" {
#endif

void area_load(void);
void area_unload(void);

#ifdef __cplusplus
void area_addProcesses(ProcessList *list);  /* the list of the scene */

/* The graphs of the ways, navGraphs: where somebody can go. A monkey is made with the number of its graph. */
enum NavGraphNumber {
    NAV_MONKEY,                         /* nav_monkey.nav */
    NAV_ENEMY,                          /* nav_enemy.nav */
    NAV_EXTRA0,                         /* nav_extra0.nav */
    NAV_COUNT
};

/* Reads the graphs of the area from its file "navigation". The three objects are there already. */
void navGraphs_load(const void *file);
/* The number of a graph by the name of its file. Every unknown name counts as nav_extra0.nav. */
s32 navGraph_findNumber(const char *file);

}

/*
 * The first process of the field. In each pass it runs before all others, so here is what prepares the pass: the collision
 * worlds are emptied before the objects enter themselves, the sticks are read before the player moves.
 *
 * It also opens a section of the time measurement for each pass, which FieldFrameEnd closes. In the finished game the
 * measurement is empty (profiler_beginSection, profiler_endSection), but its texts give the passes their names.
 */
struct FieldFrameBegin : SceneProcess {
    virtual ~FieldFrameBegin() {}
    virtual void begin();
    virtual void update();
    virtual void draw();
    virtual void interact();
    virtual void step();
    virtual void end();
};

/* The last process of the field, which finishes each pass: when all objects have said where they are, the lists are opened for
 * the searches; when all is drawn, the shadows and the pictures for debugging follow. */
struct FieldFrameEnd : SceneProcess {
    virtual ~FieldFrameEnd() {}
    virtual void update();
    virtual void draw();
    virtual void interact();
    virtual void step();
};
#endif

#endif
