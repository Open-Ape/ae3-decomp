#include "common.h"
#include "m2c_macros.h"

M2C_UNK **operator_new(M2C_UNK);

/* Makes the empty set of zones of a scene. */
void SceneZones_construct_base(M2C_UNK ***arg0) {
    M2C_UNK **temp_v0;

    temp_v0 = operator_new(0x2c);
    SceneZonesImpl_construct(temp_v0);
    *arg0 = temp_v0;
}
