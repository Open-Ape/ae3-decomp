#include "common.h"

unsigned char *D_0072C618;
void Sg2Midi_libraryExclusive(void);
void Sg2Midi_universalExclusive(void);

void Sg2Midi_exclusive(void) {
    switch (D_0072C618[1]) {
    case 0:
        Sg2Midi_libraryExclusive();
        break;
    case 0x7E:
        break;
    case 0x7F:
        Sg2Midi_universalExclusive();
        break;
    }
}
