#include "common.h"
#include "m2c_macros.h"

void EntityHandle_constructOrEmpty(void *, void *);
void EntityHandle_destruct(void *);
M2C_UNK _ZdlPv(void *);
void *_Znwj(M2C_UNK);

/* Chooses the object and the mark of it that a monkey shall follow, for a route point that names both. */
void SnapWatch_setNameAndMark(void **arg0, void *arg1, s128 arg2) {
    void *temp_s0;
    void *temp_v0;

    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        EntityHandle_destruct(temp_s0 + 0x30);
        _ZdlPv(temp_s0);
    }
    temp_v0 = _Znwj(0x40);
    M2C_FIELD(temp_v0, s128 *, 0) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(temp_v0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(temp_v0, s128 *, 0x20) = arg2;
    EntityHandle_constructOrEmpty(temp_v0 + 0x30, NULL);
    *arg0 = temp_v0;
}
