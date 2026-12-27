#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK PlatformPlugin_vtable;

/* Frees the plugin of a platform without extra movement; called when the platform is deleted. */
void PlatformPlugin_delete(M2C_UNK **arg0) {
    *arg0 = &PlatformPlugin_vtable;
    operator_delete(arg0);
}
