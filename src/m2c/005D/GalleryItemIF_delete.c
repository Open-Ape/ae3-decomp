#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK GalleryItemIF_vtable;

/* Destroys the interface for objects that the gallery menu can choose and frees its memory. */
void GalleryItemIF_delete(M2C_UNK **arg0) {
    *arg0 = &GalleryItemIF_vtable;
    operator_delete(arg0);
}
