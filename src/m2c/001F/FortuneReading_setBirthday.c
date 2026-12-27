#include "common.h"
#include "m2c_macros.h"

M2C_UNK FortuneDate_setDate();

/* Sets the birthday of the first or second person from year, month and day; nobody calls it. */
void FortuneReading_setBirthday(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    FortuneDate_setDate(arg0 + (arg1 * 0x1C) + 0x1C, arg2, arg3, arg4);
}
