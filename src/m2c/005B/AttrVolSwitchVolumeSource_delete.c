#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK VolumeSource_vtable;

/* Destroys and frees the part that enters the volume into the collision, when the object is deleted. */
void AttrVolSwitchVolumeSource_delete(M2C_UNK **arg0) {
    *arg0 = &VolumeSource_vtable;
    operator_delete(arg0);
}
