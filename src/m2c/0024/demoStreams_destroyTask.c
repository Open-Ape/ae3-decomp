#include "common.h"
#include "m2c_macros.h"

M2C_UNK DemoStreamTask_destruct(M2C_UNK *);
extern M2C_UNK D_0073F248;

/* Destroys the process of the demo streams when the program ends. */
void demoStreams_destroyTask(void) {
    DemoStreamTask_destruct(&D_0073F248);
}
