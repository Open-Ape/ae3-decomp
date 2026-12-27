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
void IcicleEntitySettings_construct(void *);
void *IcicleEntity_create(void *);
extern char D_006E0AB8[];
extern char D_006E0AC0[];
extern char D_006E0AE0[];
extern char D_006E0C60[];
extern char D_006E0FF8[];
extern char D_006E1010[];
extern char D_006E1020[];
extern char D_006E1030[];
extern char D_006E1040[];

void script_new_ent_Icicle(void *state) {
    u8 data[0xb0];

    IcicleEntitySettings_construct(data);
    FIELD(Key, 0x20) = script_getName(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = script_getName(state, 2, D_006E0AC0, 0);
    FIELD(Key, 0x60) = script_getNameOr(state, 2, D_006E0AE0, FIELD(Key, 0x60));
    FIELD(f32, 0x80) = script_getNumber(state, 2, D_006E0C60, 0);
    FIELD(f32, 0x84) = script_getNumber(state, 2, D_006E0FF8, 0);
    FIELD(f32, 0x88) = script_getNumber(state, 2, D_006E1010, 0);
    FIELD(u8, 0x8c) = script_getFlag(state, 2, D_006E1020, FIELD(u8, 0x8c));
    FIELD(u8, 0x8d) = script_getFlag(state, 2, D_006E1030, FIELD(u8, 0x8d));
    FIELD(Key, 0x90) = script_getNameOr(state, 2, D_006E1040, FIELD(Key, 0x90));
    IcicleEntity_create(data);
}
}
