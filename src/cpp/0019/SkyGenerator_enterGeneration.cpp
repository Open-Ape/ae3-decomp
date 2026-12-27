#include "common.h"
#include "game/enemies/SkyGenerator.h"

extern const void *SkyGenerator_GenerationAnimContinuation_vtable;

struct Handler_00197F6C {
    const void *vt;
};

struct Table_00197F6C {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const { return i < count ? entries[i] : 0; }
};

struct State_00197F6C {
    u8 pad[0x20];
    void *item;
    s32 timer;
    u8 flag;
    u8 pad29;
    u8 active;
};

extern "C" int enemy_ActionMachine_dispatch(void *, int);

/* Requests the generation animation and arranges a return to Idle when it finishes. */
extern "C" int SkyGenerator_enterGeneration(SkyGenerator *self)
{
    extern s8 D_00733240;
    extern Handler_00197F6C D_00733248;
    if (!D_00733240) {
        D_00733248.vt = &SkyGenerator_GenerationAnimContinuation_vtable;
        /* matching device: keep the guard byte store ahead of the table store. */
        *(volatile s8 *)&D_00733240 = 1;
    }
    State_00197F6C *state = (State_00197F6C *)&self->state;
    state->item = ((Table_00197F6C *)self->table)->get(7);
    state->timer = 0;
    u8 flag = 1;
    state->flag = flag;
    state->active = 1;
    *(Handler_00197F6C **)&self->handler = &D_00733248;
    enemy_ActionMachine_dispatch((u8 *)&self->steps, 3);
    return 0;
}
