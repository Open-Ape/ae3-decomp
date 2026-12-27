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
void ForceEntitySettings_construct(void *);
void * ForceEntity_create(void *);
extern char D_006E0AB8[];
extern char D_006E0AD0[];
extern char D_006E0C68[];
extern char D_006E0C70[];
extern char D_006E1210[];
extern char D_006E12D8[];
extern char D_006E12E0[];

void script_new_ent_Force(void *state)
{
    u8 data[0x90];
    ForceEntitySettings_construct(data);
    FIELD(Key, 0x20) = script_getName(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = script_getName(state, 2, D_006E1210, 0);
    FIELD(Key, 0x60) = script_getName(state, 2, D_006E0AD0, 0);
    FIELD(f32, 0x80) = script_getNumber(state, 2, D_006E12D8, 0);
    FIELD(f32, 0x84) = script_getNumber(state, 2, D_006E0C68, 0);
    FIELD(f32, 0x88) = script_getNumber(state, 2, D_006E0C70, FIELD(f32, 0x88));
    FIELD(f32, 0x8C) = script_getNumber(state, 2, D_006E12E0, FIELD(f32, 0x8C));
    ForceEntity_create(data);
}
}
