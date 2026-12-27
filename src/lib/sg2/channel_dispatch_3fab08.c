#include "common.h"

unsigned char *D_0072C618;
void *D_0072C614;
void Sg2Mod_requestDelete(void *);
void Sg2Mod_releaseVoices(void *);
void Sg2Mod_cutVoices(void *);

void Sg2Midi_metaEvent(void)
{
    switch (D_0072C618[1]) {
    case 0x3F:
        Sg2Mod_requestDelete(D_0072C614);
        break;
    case 0x2F:
        Sg2Mod_releaseVoices(D_0072C614);
        break;
    case 0x41:
        Sg2Mod_cutVoices(D_0072C614);
        Sg2Mod_requestDelete(D_0072C614);
        break;
    case 0x40:
        Sg2Mod_releaseVoices(D_0072C614);
        Sg2Mod_requestDelete(D_0072C614);
        break;
    }
}
