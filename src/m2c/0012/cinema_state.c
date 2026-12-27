#include "common.h"
extern int CinemaDebug_isLocked(void);

/* Tells the audition whether the debug menu has switched on the load test that goes through the monkeys. */
int CinemaDebug_isMonkeyTestOn(u8 *state) {
    return CinemaDebug_isLocked() ? 0 : state[8];
}

/* Tells the film player whether the debug menu has switched on the load test that plays films without end. */
int CinemaDebug_isScreeningTestOn(u8 *state) {
    return CinemaDebug_isLocked() ? 0 : state[24];
}
