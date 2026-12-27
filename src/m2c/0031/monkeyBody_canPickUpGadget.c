#include "common.h"
#include "m2c_macros.h"

unsigned char senses_seesGadget(char *);
s32 droppedGadget_exists(void);

/* Tells whether a monkey may go for a lost gadget of the player: it is allowed to, has none yet and sees one lying
 * there. */
s32 monkeyBody_canPickUpGadget(void *arg0)
{
    s32 flag = M2C_FIELD(arg0, s32 *, 0xC) & 1;
    /* matching device: preserve the byte conversion after the bit test. */
    asm("" : "+r"(flag));
    if ((flag & 0xFF) && !M2C_FIELD(arg0, s32 *, 0x40)) {
        s32 result = 0;

        if (!M2C_FIELD(arg0, s32 *, 0x34)) {
            if (senses_seesGadget(M2C_FIELD(arg0, char **, 0x20)))
                result = droppedGadget_exists() != 0;
        }

        return result;
    }
    return 0;
}
