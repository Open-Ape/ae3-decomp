#include "m2c_ee_packed.h"

/* Build xy first to preserve the EE register allocation. */
static __inline__ __attribute__((always_inline)) s128 pack(float x, float y, float z, float w) {
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* Field meanings inferred from the initial values. */
typedef struct {
    void *vtable;
    s128 position, velocity, scale, size, minimum, maximum;
    int lifetime;
    float elapsed;
} State;
extern char D_006AF798[];

static __inline__ __attribute__((always_inline)) void init_state(State *state) {
    state->vtable = D_006AF798;
    state->position = 0;
    state->size = pack(300, 300, 300, 0);
    state->scale = pack(1, 1, 0, 0);
    state->velocity = pack(0, -0.0003f, 0, 0);
    state->minimum = pack(1000000, 1000000, 1000000, 0);
    state->lifetime = 4000;
    state->elapsed = 0;
    state->maximum = pack(-1000000, -1000000, -1000000, 0);
}

void func_0027DAE8(State *state) {
    init_state(state);
}

void func_0027DB7C(State *state) {
    init_state(state);
}
