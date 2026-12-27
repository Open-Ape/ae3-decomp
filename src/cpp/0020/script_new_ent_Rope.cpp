#include "common.h"

struct Key {
    s128 low, high;

    Key() {}
    Key(const Key &rhs) { low = rhs.low; high = rhs.high; }
    Key &operator=(const Key &rhs) {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
};

#define FIELD(type, off) (*(type *)(data + (off)))

extern "C" {
Key script_getName(void *, int, const char *, const char *);
Key script_getNameOr(void *, int, const char *, Key);
u8 script_getFlag(void *, int, const char *, u8);
f32 script_getNumber(void *, int, const char *, f32);
void RopeEntitySettings_construct(void *);
void *RopeEntity_create(void *);
extern char D_006E0AB8[];
extern char D_006E0B68[];
extern char D_006E0B78[];
extern char D_006E0AE0[];
extern char D_006E0B80[];
extern char D_006E0B98[];
extern char D_006E0BA8[];
extern char D_006E0BB8[];
extern char D_006E0BC8[];
extern char D_006E0BD8[];
extern char D_006E0BE8[];
extern char D_006E0BF8[];
extern char D_006E0C00[];
extern char D_006E0C10[];

void script_new_ent_Rope(void *state) {
    u8 data[0x120];

    RopeEntitySettings_construct(data);
    FIELD(Key, 0x20) = script_getName(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = script_getName(state, 2, D_006E0B68, 0);
    FIELD(Key, 0x60) = script_getName(state, 2, D_006E0B78, 0);
    FIELD(Key, 0x80) = script_getNameOr(state, 2, D_006E0AE0, FIELD(Key, 0x80));
    FIELD(f32, 0xa0) = script_getNumber(state, 2, D_006E0B80, FIELD(f32, 0xa0));
    FIELD(f32, 0xa4) = script_getNumber(state, 2, D_006E0B98, FIELD(f32, 0xa4));
    FIELD(f32, 0xd0) = script_getNumber(state, 2, D_006E0BA8, FIELD(f32, 0xd0));
    FIELD(Key, 0xe0) = script_getName(state, 2, D_006E0BB8, 0);
    FIELD(u8, 0xa8) = script_getFlag(state, 2, D_006E0BC8, 0);
    FIELD(u8, 0x100) = script_getFlag(state, 2, D_006E0BD8, 0);
    FIELD(f32, 0x110) = script_getNumber(state, 2, D_006E0BE8, FIELD(f32, 0x110));
    FIELD(u8, 0x114) = script_getFlag(state, 2, D_006E0BF8, FIELD(u8, 0x114));
    FIELD(u8, 0x115) = script_getFlag(state, 2, D_006E0C00, FIELD(u8, 0x115));
    FIELD(f32, 0x10c) = script_getNumber(state, 2, D_006E0C10, FIELD(f32, 0x10c));
    RopeEntity_create(data);
}
}
