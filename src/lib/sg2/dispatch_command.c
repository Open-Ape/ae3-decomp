#include "common.h"

u8 *D_0072C618;
extern void (*Sg2Midi_ControlChange[])(void);

void Sg2Midi_controlChange(void) {
    Sg2Midi_ControlChange[D_0072C618[1]]();
}
