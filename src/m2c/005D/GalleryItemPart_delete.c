#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK GalleryItemIF_vtable;

/* Destroys the menu part of a gallery item and frees its memory. */
void GalleryItemPart_delete(M2C_UNK **arg0) {
    *arg0 = &GalleryItemIF_vtable;
    operator_delete(arg0);
}
