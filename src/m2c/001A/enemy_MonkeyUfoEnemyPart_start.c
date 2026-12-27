#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Sets the UFO's starting health from its profile if one is available. */
void enemy_MonkeyUfoEnemyPart_start(void *arg0) {
    void *temp_t6;
    void *temp_t7;

    temp_t6 = M2C_FIELD(arg0, void **, 4);
    temp_t7 = M2C_FIELD(temp_t6, void **, 0x2C);
    if (temp_t7 != NULL) {
        M2C_FIELD(temp_t6, f32 *, 0x70C) = (f32) M2C_FIELD(temp_t7, f32 *, 0x24);
    }
}
