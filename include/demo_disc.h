#ifndef DEMO_DISC_H
#define DEMO_DISC_H

/* isDemo(): does the game run from a demo disc?

   The name is inferred. program_readArguments sets the flag for the numbers 1, 3 and 9 to 13 in language_current, and only then hands
   the start-up arguments to demoLibrary_init. That function reads five numbers from them, as the launcher of a demo disc
   passes them (language, picture format, play mode and two time limits). With the flag set, a finished stage shows the
   scene "conte_successful_demo".

   The Japanese version has no flag. It compares the number in place, and only with 1. */

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif
#ifdef VERSION_SCPS_15096
extern s32 language_current;
#else
extern u8 D_00647930;
#endif
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
static inline bool isDemo()
#else
static inline _Bool isDemo(void)
#endif
{
#ifdef VERSION_SCPS_15096
    return language_current == 1;
#else
    return D_00647930;
#endif
}

#endif
