#include "common.h"

struct Key;
extern "C" void Octaword_fromText(Key *, const char *);

struct Key {
    s128 low, high;

    Key() {}
    Key(const char *name) { Octaword_fromText(this, name); }
    Key(const Key &rhs) { __builtin_memcpy(this, &rhs, sizeof(Key)); }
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
extern char D_006E1658[];
int sprintf(char *, const char *, ...);
void FogHandlerEntitySettings_construct(void *);
void *FogHandlerEntity_create(void *);
extern char D_006E1668[];
extern char D_006E1678[];
extern char D_006E1688[];
extern char D_006E1698[];
extern char D_006E16A8[];
extern char D_006E16B8[];

void script_new_ent_FogHandler(void *state, const char *name) {
    u8 data[0x2d0];

    FogHandlerEntitySettings_construct(data);
    FIELD(Key, 0) = Key(name);
    for (unsigned i = 0; i < 16; ++i) {
        char field[64];
        sprintf(field, D_006E1658, i);
        FIELD(Key, 0x20 + i*32) = script_getNameOr(state, 2, field, FIELD(Key, 0x20 + i*32));
    }
    FIELD(Key, 0x220) = script_getName(state, 2, D_006E1668, 0);
    FIELD(Key, 0x260) = script_getName(state, 2, D_006E1678, 0);
    FIELD(Key, 0x240) = script_getName(state, 2, D_006E1688, 0);
    FIELD(Key, 0x280) = script_getName(state, 2, D_006E1698, 0);
    FIELD(Key, 0x2a0) = script_getName(state, 2, D_006E16A8, 0);
    FIELD(f32, 0x2c0) = script_getNumber(state, 2, D_006E16B8, FIELD(f32, 0x2c0));
    FogHandlerEntity_create(data);
}
}
