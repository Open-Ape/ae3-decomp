#include "common.h"
#include "m2c_macros.h"

void EntityHandle_constructOrEmpty(void *, void *);
void func_00441F40(void *);
void *_Znwj(u32);

static inline __attribute__((always_inline)) void init_transform_record(void **owner, void *source, s128 value) {
    void *record;

    func_00441F40((u8 *)owner + 0x10);
    record = _Znwj(0x40);
    M2C_FIELD(record, s128 *, 0) = M2C_FIELD(source, s128 *, 0);
    M2C_FIELD(record, s128 *, 0x10) = M2C_FIELD(source, s128 *, 0x10);
    M2C_FIELD(record, s128 *, 0x20) = value;
    EntityHandle_constructOrEmpty(record + 0x30, NULL);
    *owner = record;
}

void func_00314F58(void **owner, void *source, s128 value) {
    init_transform_record(owner, source, value);
}

void func_00314FD0(void **owner, void *source, s128 value) {
    init_transform_record(owner, source, value);
}
