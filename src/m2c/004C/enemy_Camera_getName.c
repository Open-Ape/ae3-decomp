#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_Camera.h"

extern M2C_UNK D_006D2938;
extern M2C_UNK D_006D2940;

/* Returns Camera for the zak_kiz_cam type and Light for the other variant. */
M2C_UNK *enemy_Camera_getName(enemy_Camera *self) {
    if (self->unknown_7D4 == 0) {
        return &D_006D2940;
    }
    return &D_006D2938;
}
