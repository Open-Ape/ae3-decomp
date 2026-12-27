#include "common.h"
#include "m2c_macros.h"

void VramBlock_free(void *arg0);

/* Gives back the video memory that a palette occupies, if it has any. */
void GsPalette_releaseVram(void **arg0) {
    void *temp_t7;

    temp_t7 = *arg0;
    if (temp_t7 != NULL) {
        VramBlock_free(temp_t7);
    }
}
