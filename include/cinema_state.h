#ifndef CINEMA_STATE_H
#define CINEMA_STATE_H

#include "common.h"
typedef struct {
    int unknown;
    u8 pending;
    int phase;
    int tail[2];
} CinemaState;
/* Weak linkage preserves the conditional loads in the branch delay slots. */
extern CinemaState *D_006A5A98 __attribute__((weak));
extern void *_Znwj(unsigned int);
extern void func_00132930(CinemaState *);

static inline CinemaState *cinema(void) {
    if (!D_006A5A98) {
        CinemaState *state = _Znwj(sizeof(CinemaState));
        func_00132930(state);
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

/* Empty constraints emit no instructions. Split the lifetime of the state
 * address in s1 and retain the unused s2 save in the retail prologues. */
static inline void release_state_register(void) {
    register int state asm("s1");
    __asm__ volatile ("" : "=r"(state));
}

static inline void preserve_camera_register(void) {
    register int saved asm("s2");
    __asm__ volatile ("" : "=r"(saved));
}

#endif
