#include "common.h"
#include "m2c_macros.h"
#include "game/entity/MGSSnakeEntity.h"

M2C_UNK Puppet_applyMotions();
s32 Puppet_setMotion(void *, s32, s32, s32, f32);
M2C_UNK Puppet_setRate(void *, s32, f32);
f32 Puppet_getMotionLength();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Starts a motion of the snake with a given speed and returns how many seconds it takes; 0 if the speed is 0. */
f32 MGSSnakeEntity_playMotion(MGSSnakeEntity *self, s32 arg1, f32 fparg0) {
    M2C_UNK *var_s0;
    f32 var_f20;
    f32 var_f21;
    f32 var_f22;
    void *var_s1;

    var_f21 = fparg0;
    var_f22 = 0.0f;
    var_s1 = self;
    var_s0 = self->model;
    if (Puppet_setMotion(var_s0, arg1, 0, 0, 0.0f) != 0) {
        Puppet_applyMotions(var_s0);
    }
    var_f20 = Puppet_getMotionLength(var_s0, 0, 0);
    if (var_f21 != 1.0f) {
        Puppet_setRate(M2C_FIELD(var_s1, M2C_UNK **, 0x80), 0, var_f21);
        if (var_f21 == 0.0f) {
            var_f20 = 0.0f;
        } else {
            var_f20 /= var_f21;
        }
    }
    return var_f20;
}
