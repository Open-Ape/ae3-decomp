#include "common.h"

/* Each name copy uses two consecutive quadwords. */
struct Name { s128 low, high; };

extern "C" {
extern s32 pads_states;
extern s32 D_006B5818, D_006B581C, D_006B5820;
extern s8 D_0072D550;
extern void *D_0072D558;
extern const Name D_00719590, D_007195B0;
void Sg2Slot_keyOffAll();
s32 SHandle_isAlive(void *);
void *SHandle_h2p(void *);
void SoundEffect_stop(void *, s32);
void *sound_play(const Name &);

/* The two counters follow bits 9 and 10. The first frame selects a name by state. */
/* The caller passes its state through a0. This routine only accesses globals. */
void TrapSingleEntity_testSound(void *)
{
    /* matching device: keep the input address across the first counter update. */
    const s32 *keys = &pads_states;
    if (pads_states & 0x200)
        ++D_006B5818;
    else
        D_006B5818 = 0;
    if (*keys & 0x400)
        ++D_006B581C;
    else
        D_006B581C = 0;
    if (D_006B581C > 0)
        Sg2Slot_keyOffAll();
    if (!D_0072D550) {
        D_0072D550 = 1;
        D_0072D558 = 0;
    }

    Name name;
    switch (D_006B5820) {
    case 0:
        if (D_006B5818 == 1) {
            name = D_00719590;
            D_0072D558 = sound_play(name);
            D_006B5820 = 1;
        }
        break;
    case 1:
        if (D_006B5818 == 1 && (u8)SHandle_isAlive(D_0072D558)) {
            SoundEffect_stop(SHandle_h2p(D_0072D558), 1);
            name = D_007195B0;
            D_0072D558 = sound_play(name);
        }
        break;
    }
}
}
