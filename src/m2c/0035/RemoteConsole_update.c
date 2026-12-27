#include "common.h"

typedef struct {
    s32 a0;
    void *a4;
    u8 *a8;
    s32 aC;
} S_00358E54;

typedef struct {
    s32 a0;
    s32 a4;
} S_001F273C;

s32 RemoteConnection_updateIfOpen(void *);
S_001F273C *StateStack_current(S_00358E54 *);
s32 State_step(S_001F273C *);
s32 RemoteConnection_receiveLine(void *, void *);
void RemoteCommandList_runLine(void *);
s32 RemoteConnection_startIfOpen(void *);
void State_set(S_001F273C *, s32);

/* Keeps the connection running, starts it after 20 frames, and from then on runs one received command line per frame. */
void RemoteConsole_update(S_00358E54 *self)
{
    s32 r;

    self->aC++;
    RemoteConnection_updateIfOpen(self->a4);
    r = State_step(StateStack_current(self));
    switch (r) {
    case 2:
        if (StateStack_current(self)->a4 == 0x14) {
            RemoteConnection_startIfOpen(self->a4);
            State_set(StateStack_current(self), 3);
        }
        break;
    case 3:
        if (RemoteConnection_receiveLine(self->a4, self->a8 + 0x1C) != 0) {
            RemoteCommandList_runLine(self->a8);
        }
        break;
    }
}
