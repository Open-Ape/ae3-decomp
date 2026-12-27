#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern M2C_UNK D_007008B0;
s32 strcmp(void *, void *);

typedef struct { f32 v[4]; } __attribute__((aligned(16))) VQ;
typedef struct { s32 v[4]; } __attribute__((aligned(16))) VI;
/* Called for each placeholder of the area; remembers the box of the deadly water. */
void MGSWaterHazardVisitor_visit(void *arg0, s128 *arg1) {
    s128 *var_s0;
    void *var_s1;

    var_s0 = arg1;
    var_s1 = arg0;
    if (strcmp(var_s0, &D_007008B0) == 0) {
        M2C_FIELD(var_s1, _Bool *, 0x40) = 1;
        M2C_FIELD(var_s1, s128 *, 0x10) = M2C_FIELD(var_s0, s128 *, 0x20);
        M2C_FIELD(var_s1, VQ *, 0x30) = M2C_FIELD(var_s0, VQ *, 0x30);
        M2C_FIELD(var_s1, s128 *, 0x20) = M2C_FIELD(var_s0, s128 *, 0x40);
    }
}
