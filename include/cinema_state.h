#ifndef CINEMA_STATE_H
#define CINEMA_STATE_H

/* The state of the cinema mode, for C and C++. A scene of this mode is a function. CinemaState_runPhase calls the current one
   once for each phase of a frame, and after phase 4, the last one, it goes on to the next scene if there is one. */

#include "common.h"
#include "cinema_clock.h"

typedef struct {
    void (*scene)(void);
    u8 pending;         /* the scene has not been called yet; start() tells this once */
    int phase;
    void (*next)(void); /* set by CinemaState_setNext */
    u8 unk10;           /* set by CinemaState_showScene and read by CinemaState_isSceneShown */
} CinemaState;

#ifdef __cplusplus
extern "C" {
#endif
/* matching device: weak linkage preserves the conditional loads in the branch delay slots. */
extern CinemaState *D_006A5A98 __attribute__((weak));
extern void *_Znwj(unsigned int);
extern void CinemaState_construct(CinemaState *);
#ifdef __cplusplus
}
#endif

static inline CinemaState *cinema(void) {
    if (!D_006A5A98) {
        CinemaState *state = (CinemaState *)_Znwj(sizeof(CinemaState));
        CinemaState_construct(state);
        D_006A5A98 = state;
    }
    return D_006A5A98;
}

static inline u8 start(CinemaState *state) {
    if (state->pending) {
        state->pending = 0;
        return 1;
    }
    return 0;
}

static inline u8 in_phase(CinemaState *state, int phase) {
    return state->phase == phase;
}

/* matching device: these two emit no instructions. The first ends the lifetime of the state address in s1, the second
   keeps the unused save of s2 in the prologue. */
static inline void release_state_register(void) {
    register int state asm("s1");
    __asm__ volatile ("" : "=r"(state));
}

static inline void preserve_camera_register(void) {
    register int saved asm("s2");
    __asm__ volatile ("" : "=r"(saved));
}

#endif
