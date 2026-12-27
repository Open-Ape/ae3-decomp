#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Tells the listener, if there is one, that the attack begins and always accepts the request. */
s32 enemy_Attack_tryStart(void *arg0) {
    void (***p)(void *);

    p = M2C_FIELD(arg0, void (****)(void *), 8);
    if (p != NULL) {
        (**p)(p);
    }
    return 1;
}
