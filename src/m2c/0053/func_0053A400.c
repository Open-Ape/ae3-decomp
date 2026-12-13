#include "common.h"

typedef struct {
    void **handle;
    u8 enabled;
    u8 padding[3];
    f32 value08;
    f32 value0C;
    f32 value10;
    u32 field14;
    u32 selection;
} SelectionState;

void func_0038F560(void **handle, f32 value);
extern u32 D_00649910[];

void func_0053A400(SelectionState *state, u32 selection, u8 force) {
    s32 value;
    u32 base;
    u32 *entry;

    switch (selection) {
    case 0: value = 2; break;
    case 1: value = 0; break;
    case 2: value = 1; break;
    case 3: value = 6; break;
    case 4: value = 3; break;
    case 5:
    case 9: value = 9; break;
    case 6: value = 10; break;
    case 7: value = 7; break;
    case 8: value = 8; break;
    default: return;
    }

    func_0038F560(state->handle, (f32)value);
    base = (u32)D_00649910;
    /* Keep the table base in a register before adding the selection's byte offset. */
    __asm__("" : "+r"(base));
    entry = (u32 *)(base + selection * sizeof(*entry));
    if (entry[15]) {
        state->enabled = 1;
    } else {
        state->enabled = 0;
    }
    if (state->selection != selection || force) {
        state->value0C = 1.86f;
        state->value10 = 1.0f;
        state->value08 = 0.32f;
    }
    state->selection = selection;
}
