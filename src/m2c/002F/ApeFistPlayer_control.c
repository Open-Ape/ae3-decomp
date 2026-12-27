#include "common.h"
#include "m2c_macros.h"

/* Table entries have a 0x24-byte stride. The two final words feed the update. */
typedef struct { u8 pad[0x1C]; s32 key, value; } Entry;

extern s32 Task_getStep(void *);
extern void Task_nextStep(void *);
extern void ApeFistChar_forceState(void *, s32);
extern void ApeFistChar_requestState(void *, s32, s32);
extern s32 ApeFistPlayer_findCommand(void *);
extern Entry D_00695FE0[];
extern s32 D_006961B8[];

/* Task of the player's ape: requests the move of the recognised command if it ranks above the present one, or state 1
 * while controls are off. */
void ApeFistPlayer_control(void *self, void *other)
{
    /* matching device: load the fallback in a2 before the flag test. */
    register s32 fallback asm("a2") = -1;
    if (M2C_FIELD(self, u8 *, 0x2D31)) {
        switch (Task_getStep(other)) {
        case 2:
            break;
        case 0:
            ApeFistChar_forceState(self, 1);
            Task_nextStep(other);
            break;
        case 1: {
            Entry *entry = &D_00695FE0[ApeFistPlayer_findCommand(self)];
            if (D_006961B8[M2C_FIELD(self, s32 *, 0x2A8)] < D_006961B8[entry->key]) {
                /* matching device: reload the key for the tail call after the comparison. */
                asm("" : "+r"(entry));
                ApeFistChar_requestState(self, entry->key, entry->value);
            }
            break;
        }
        }
    } else {
        ApeFistChar_requestState(self, 1, fallback);
    }
}
