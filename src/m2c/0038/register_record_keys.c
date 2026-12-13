#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
s32 func_001D19CC(s32, s128 *);
s32 func_001D1A10(void);
s32 func_00246F88(M2C_UNK *, s32);
extern M2C_UNK D_0071CEA8;

static inline __attribute__((always_inline)) void register_record_key(void *owner, void *source) {
    struct {
        u8 reserved[32];
        s128 key[2];
    } frame;

    s32 table;
    s32 index;
    void *stored_owner;
    void *record;

    M2C_FIELD(owner, s128 *, 0x10) = M2C_FIELD(source, s128 *, 0);
    M2C_FIELD(owner, s128 *, 0x20) = M2C_FIELD(source, s128 *, 0x10);
    record = _Znwj(0xC);
    M2C_FIELD(record, void **, 0) = owner;
    table = func_00246F88(&D_0071CEA8, func_001D1A10());
    stored_owner = M2C_FIELD(record, void **, 0);
    M2C_FIELD(record, s32 *, 4) = table;
    frame.key[0] = M2C_FIELD(stored_owner, s128 *, 0x10);
    frame.key[1] = M2C_FIELD(stored_owner, s128 *, 0x20);
    index = func_001D19CC(table, frame.key);
    M2C_FIELD(owner, void **, 0) = record;
    M2C_FIELD(record, s32 *, 8) = index;
}

void func_00385130(void *owner, void *source) {
    register_record_key(owner, source);
}

void func_003851B8(void *owner, void *source) {
    register_record_key(owner, source);
}
