#include "common.h"

void vector_destruct_base_DrawListTexture(void *);

/* Frees the texture numbers of one texture group; used when the vector of groups has moved to a larger block. */
void vector_destroy_DrawListGroup(void *arg0) {
    vector_destruct_base_DrawListTexture(arg0);
    /* matching device: keep the last call from becoming a tail jump. */
    __asm__ volatile ("");
}
