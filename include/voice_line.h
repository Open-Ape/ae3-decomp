#ifndef VOICE_LINE_H
#define VOICE_LINE_H

/* VOICE_LINE(number): a line of the player's voice, as PlayerEffects_say (plays it) and PlayerEffects_sayWithEcho (plays it with an
   echo) take it.

   The numbers are those of the NTSC-U and PAL versions. Their table of lines, D_00697240, has one entry more than the
   table of the Japanese version, which is older: number 30, the sound "PC_VO_Danage_Fire". Where they play line 30,
   the Japanese version plays line 29 (PlayerEffects_playHurt), and every line after it has a number that is one lower.

   The table has one set of lines for each of the two characters that can be played (player_getCharacter). The last eight
   lines have no text there: PlayerEffects_say puts their name together from the form that the character has taken
   (player_getCostume) and a number from 0 to 7. */

#include "common.h"

#ifdef VERSION_SCPS_15096
#define VOICE_LINE(number) ((number) < 30 ? (number) : (number) - 1)
#else
#define VOICE_LINE(number) (number)
#endif

enum {
    NAMED_VOICE_LINES = VOICE_LINE(42), /* with a text in the table */
    VOICE_LINES = VOICE_LINE(50)        /* all lines: the length of one set */
};

#endif
