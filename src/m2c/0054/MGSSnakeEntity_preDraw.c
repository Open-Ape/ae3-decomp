#include "common.h"
#include "m2c_macros.h"
#include "game/entity/MGSSnakeEntity.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK Puppet_preDraw(void *);

void MGSSnakeEntity_preDraw(MGSSnakeEntity *self) {
    void *temp_a0;

    temp_a0 = self->model;
    M2C_FIELD(temp_a0, s8 *, 0xA2) = 1;
    Puppet_preDraw(temp_a0);
}
