#include "common.h"
#include "m2c_macros.h"

/* Gives the place and direction of a gallery item to the gallery menu when the item is chosen. */
void GalleryItemPart_getMatrix(void *arg0, void *arg1) {
    void *temp_t6;

    temp_t6 = M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(arg1, s128 *, 0) = (s128) M2C_FIELD(temp_t6, s128 *, 0x60);
    M2C_FIELD(arg1, s128 *, 0x10) = (s128) M2C_FIELD(temp_t6, s128 *, 0x70);
    M2C_FIELD(arg1, s128 *, 0x20) = (s128) M2C_FIELD(temp_t6, s128 *, 0x80);
    M2C_FIELD(arg1, s128 *, 0x30) = (s128) M2C_FIELD(temp_t6, s128 *, 0x90);
}
