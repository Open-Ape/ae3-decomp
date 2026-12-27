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
f32 script_getNumber(void *, int, const char *, f32);
void StoneSettings_construct(void *);
void *Stone_create(void *);
extern char D_006E0AB8[];
extern char D_006E0AE0[];
extern char D_006E0A80[];
extern char D_006E0AD0[];
extern char D_006E0AF0[];
extern char D_006E14B0[];
extern char D_006E14C0[];
extern char D_006E0B68[];
extern char D_006E0B78[];
extern char D_006E14C8[];

void script_new_ent_Stone(void *state) {
    u8 data[0xf0];

    StoneSettings_construct(data);
    FIELD(Key, 0x0) = script_getName(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x20) = script_getName(state, 2, D_006E0AE0, 0);
    FIELD(Key, 0x40) = script_getName(state, 2, D_006E0A80, 0);
    FIELD(Key, 0x60) = script_getName(state, 2, D_006E0AD0, 0);
    FIELD(f32, 0x80) = script_getNumber(state, 2, D_006E0AF0, 0);
    FIELD(f32, 0x84) = script_getNumber(state, 2, D_006E14B0, FIELD(f32, 0x84));
    FIELD(f32, 0x88) = script_getNumber(state, 2, D_006E14C0, FIELD(f32, 0x88));
    FIELD(Key, 0x90) = script_getNameOr(state, 2, D_006E0B68, FIELD(Key, 0x90));
    FIELD(Key, 0xb0) = script_getNameOr(state, 2, D_006E0B78, FIELD(Key, 0xb0));
    FIELD(Key, 0xd0) = script_getNameOr(state, 2, D_006E14C8, FIELD(Key, 0xd0));
    Stone_create(data);
}
}
