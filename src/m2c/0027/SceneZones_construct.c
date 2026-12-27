#include "common.h"
#include "m2c_macros.h"

void **operator_new(M2C_UNK);
M2C_UNK SceneZonesImpl_construct(void **);

/* Makes the empty set of zones of a new scene. */
void SceneZones_construct(void ***arg0) {
    void **temp_v0;

    temp_v0 = operator_new(0x2C);
    SceneZonesImpl_construct(temp_v0);
    *arg0 = temp_v0;
}
