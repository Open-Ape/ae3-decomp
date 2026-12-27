#include "common.h"
#include "m2c_macros.h"

void EntityHandle_constructOrEmpty(void *, void *);
void Matrix_construct(void *);
void *_Znwj(u32);

static inline __attribute__((always_inline)) void init_transform_record(void **owner, void *source, s128 value) {
    void *record;

    Matrix_construct((u8 *)owner + 0x10);
    record = _Znwj(0x40);
    M2C_FIELD(record, s128 *, 0) = M2C_FIELD(source, s128 *, 0);
    M2C_FIELD(record, s128 *, 0x10) = M2C_FIELD(source, s128 *, 0x10);
    M2C_FIELD(record, s128 *, 0x20) = value;
    EntityHandle_constructOrEmpty(record + 0x30, NULL);
    *owner = record;
}

/* Prepares to follow a certain mark of the object with the given name; copy for derived classes, not used. */
void SnapWatch_constructWithMark_base(void **owner, void *source, s128 value) {
    init_transform_record(owner, source, value);
}

/* Prepares to follow a certain mark of the object with the given name; nobody is known to call it. */
void SnapWatch_constructWithMark(void **owner, void *source, s128 value) {
    init_transform_record(owner, source, value);
}
