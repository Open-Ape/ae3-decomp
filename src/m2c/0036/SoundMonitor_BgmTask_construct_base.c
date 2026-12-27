#include "common.h"
#include "m2c_macros.h"
#include "game/sound/SoundMonitor_BgmTask.h"

typedef struct Obj Obj;
typedef struct Deque Deque;
typedef struct Rep {
    s32 len, cap, ref;
} Rep;

extern u8 SoundMonitor_BgmTask_vtable[];
extern Rep D_00772900;

void CTask_construct_base(Obj *, int);
void State_set(void *, s32);
void StateStack_construct(void **);
s32 *StateStack_current(Deque **);
int SHandle_none(void);
void allocator_destruct_Char(void *);

/* Makes a debug task for music with two empty names and no song; copy for derived classes, not used. */
void SoundMonitor_BgmTask_construct_base(SoundMonitor_BgmTask *self)
{
    u8 allocator[16];
    Deque **queue = (Deque **)(&self->unknown_18);
    Rep *rep;
    char *empty;

    CTask_construct_base((Obj *)self, SHandle_none());
    self->vtable = SoundMonitor_BgmTask_vtable;
    StateStack_construct((void **)queue);

    rep = &D_00772900;
    empty = (char *)(rep + 1);
    self->unknown_1C = empty;
    ++rep->ref;
    self->unknown_24 = empty;
    self->unknown_20 = 0;
    ++rep->ref;
    allocator_destruct_Char(allocator);

    M2C_FIELD(self, s32 *, 0x14) = 0;
    State_set(StateStack_current(queue), 3);
    self->unknown_28 = 0;
}
