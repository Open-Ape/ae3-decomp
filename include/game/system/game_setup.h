#ifndef GAME_SYSTEM_GAME_SETUP_H
#define GAME_SYSTEM_GAME_SETUP_H

#include "common.h"

/*
 * Start, one step, and end of the whole game, as main calls them (main_loop.cpp): in which order all parts of it are set up, what
 * is loaded once and stays, and what works in every frame.
 *
 *     main                game_start
 *                           systems: second processor with its modules, graphics chip, files, screen, models, texts
 *     loading picture     game_loadData, in the European version after the choice of the language
 *                           what stays in memory: the folder static/, all tables, sounds, texts
 *     each frame          game_update
 *     end                 game_end: both again, in the opposite order
 */
extern "C" {
/* Called by main once. The Japanese version loads the data here as well. */
#ifdef VERSION_SCPS_15096
void game_start();
#else
void game_start(s32 argc, char **argv);
#endif
/* Loads what stays in memory for the whole game. Called once by LoadScreen_update, which shows the first loading picture; in the
 * European version the player has chosen the language before. */
void game_loadData();
/* One frame of the game: the camera of the models, texts, controllers, vibration, the present scene (title, stage, ...), fades,
 * sound, files. What is to be drawn is only collected; main sends it to the graphics chip. Called by main in each round. */
void game_update();
/* Frees everything and starts another program (reboot_run). main calls it when main_state is MAIN_QUIT. */
void game_end();
/* Loads all data again, probably for another language. main calls it when main_state is MAIN_RESTART; nothing sets that. */
void game_restart();

/*
 * The scratchpad, 16 KB of fast memory inside of the processor, in four parts of 4 KB. The animation calculates the postures of the
 * models there. take does not ask whether a part is in use: each user has a fixed number.
 */
void *scratchpad_take(s32 part);
void scratchpad_giveBack(s32 part);
}

#endif
