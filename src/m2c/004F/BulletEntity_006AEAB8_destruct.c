#include "common.h"
#include "m2c_macros.h"

M2C_UNK BulletEntity_006AEAB8_onKill();
extern M2C_UNK Entity_vtable;
extern M2C_UNK BulletEntity_006AEAB8_vtable;

void BulletEntity_006AEAB8_destruct(M2C_UNK **arg0) {
    *arg0 = &BulletEntity_006AEAB8_vtable;
    BulletEntity_006AEAB8_onKill(arg0);
    *arg0 = &Entity_vtable;
}
