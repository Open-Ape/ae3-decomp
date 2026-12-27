#include "common.h"
typedef struct { u8 pad[0x1C]; s32 f1C; } G;
extern G pads_states;
typedef struct { u8 pad[0x38]; s32 state; } Sub;
typedef struct { u8 pad[0x50]; Sub *sub; } Obj;
void ScrollConsole_openHistory(Obj *);
void ScrollConsole_closeHistory(Obj *);
/* Opens the copy for scrolling by hand with up and closes it with the square button of the first controller; called
 * after each drawing of a normal console. */
void ScrollConsole_checkHistoryButtons(Obj *self)
{
    G *g = &pads_states;
    Sub *s = self->sub;
    switch (s->state) {
    case 1:
        if (g->f1C & 4) { s->state = 2; ScrollConsole_openHistory(self); }
        break;
    case 2:
        if (g->f1C & 0x100) { s->state = 1; ScrollConsole_closeHistory(self); }
        break;
    }
}
