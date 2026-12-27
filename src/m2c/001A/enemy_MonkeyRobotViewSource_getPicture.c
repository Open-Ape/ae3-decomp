#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
s32 getTexDb();
s32 TexDb_getPixels();

/* Supplies the 256 by 256 subcamera image and its texture pixel pointer. */
s32 enemy_MonkeyRobotViewSource_getPicture(void *arg0, void *arg1) {
    void *var_s0;
    void *var_s1;

    var_s0 = arg1;
    M2C_FIELD(arg1, s32 *, 0) = 0x100;
    var_s1 = arg0;
    M2C_FIELD(arg1, s32 *, 4) = 0x100;
    M2C_FIELD(var_s0, s32 *, 8) = TexDb_getPixels(getTexDb(), M2C_FIELD(M2C_FIELD(var_s1, void **, 4), s32 *, 0x7BC));
    return 1;
}
