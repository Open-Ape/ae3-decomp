#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);
M2C_UNK IpicStreamTask_destruct(M2C_UNK **);
extern M2C_UNK *D_00741930;

/* Destroys the process of the picture streams when the program ends. */
void ipicStreams_destructTask(void) {
    IpicStreamTask_destruct(&D_00741930);
}
