#include "common.h"

struct Key;
extern "C" void Octaword_fromText(Key *, const char *);

struct Key {
    s128 low, high;

    Key() {}
    Key(const char *name) { Octaword_fromText(this, name); }
    Key(const Key &rhs) { low = rhs.low; high = rhs.high; }
    Key &operator=(const Key &rhs) {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
};

#define FIELD(type, off) (*(type *)(data + (off)))

extern "C" {
Key script_getNameOr(void *, int, const char *, Key);
f32 script_getNumber(void *, int, const char *, f32);
void LightHandlerEntitySettings_construct(void *);
void *LightHandlerEntity_create(void *);
extern char D_006E15A0[];
extern char D_006E15C0[];
extern char D_006E15E0[];
extern char D_006E1600[];
extern char D_006E0AF0[];
extern char D_006E1620[];
extern char D_006E1638[];

void script_new_ent_LightHandler(void *state, const char *name) {
    u8 data[0xf0];

    LightHandlerEntitySettings_construct(data);
    FIELD(Key, 0) = Key(name);
    FIELD(Key, 0x20) = script_getNameOr(state, 2, D_006E15A0, FIELD(Key, 0x20));
    FIELD(Key, 0x40) = script_getNameOr(state, 2, D_006E15C0, FIELD(Key, 0x40));
    FIELD(Key, 0x60) = script_getNameOr(state, 2, D_006E15E0, FIELD(Key, 0x60));
    FIELD(Key, 0x80) = script_getNameOr(state, 2, D_006E1600, FIELD(Key, 0x80));
    FIELD(f32, 0xe0) = script_getNumber(state, 2, D_006E0AF0, FIELD(f32, 0xe0));
    FIELD(Key, 0xa0) = script_getNameOr(state, 2, D_006E1620, FIELD(Key, 0xa0));
    FIELD(Key, 0xc0) = script_getNameOr(state, 2, D_006E1638, FIELD(Key, 0xc0));
    LightHandlerEntity_create(data);
}
}
