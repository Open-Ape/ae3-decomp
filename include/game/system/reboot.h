#ifndef GAME_SYSTEM_REBOOT_H
#define GAME_SYSTEM_REBOOT_H

#include "common.h"

/*
 * Starting the program again from the computer of the developers, to try a new version without touching the console. It works
 * only on a development machine: a normal console has no such computer behind it.
 */
extern "C" {
/* From the remote console, or by the button SELECT of the second controller (not in the finished game). The game ends its
 * current frame first. */
void reboot_request();
/* The main loop asks in every frame and ends if the answer is not 0. */
u8 reboot_isRequested();
/* Loads and starts the program; does not come back. The caller has shut everything down before. */
void reboot_run();
}

#endif
