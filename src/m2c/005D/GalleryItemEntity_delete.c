#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
M2C_UNK GalleryItemPart_destruct();
extern M2C_UNK *Entity_vtable;
extern M2C_UNK *GalleryItemEntity_vtable;

void GalleryItemEntity_delete(M2C_UNK *arg0) {
    M2C_UNK *var_s0;

    var_s0 = arg0;
    *var_s0 = &GalleryItemEntity_vtable;
    GalleryItemPart_destruct((u8 *)arg0 + 0xB4);
    *var_s0 = &Entity_vtable;
    operator_delete(var_s0);
    return;
}
