#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(void *);
M2C_UNK vector_destruct_ZonePoint(void *);
M2C_UNK vector_destroyPointers_ZonePoint(s32, s32, M2C_UNK);
void vector_destruct_SceneZone(s32);
void SceneZonePool_destruct(void *);

/* Frees the zones of a scene and the points that wake them, called when the scene is deleted. */
void SceneZones_destruct(void **arg0) {
    void *temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        SceneZonePool_destruct(temp_s0 + 0x18);
        vector_destruct_SceneZone(temp_s0 + 0xC);
        vector_destroyPointers_ZonePoint(M2C_FIELD(temp_s0, s32 *, 0), M2C_FIELD(temp_s0, s32 *, 4), 0);
        vector_destruct_ZonePoint(temp_s0);
        operator_delete(temp_s0);
    }
}
