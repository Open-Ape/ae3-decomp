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
void *ScalesEntity_create(void *);
Key Octaword_fromText(const char *);
extern char D_006E0AA8[];
extern char D_006E0AB8[];
extern char D_006E0AC0[];

void script_new_ent_Scales(void *state)
{
    u8 data[0xA0];
    FIELD(Key, 0x0).low = 0;
    FIELD(Key, 0x0).high = 0;
    FIELD(Key, 0x80).low = 0;
    FIELD(Key, 0x80).high = 0;
    FIELD(Key, 0x40).low = 0;
    FIELD(Key, 0x40).high = 0;
    FIELD(Key, 0x20).low = 0;
    FIELD(Key, 0x20).high = 0;
    FIELD(Key, 0x60) = Octaword_fromText(D_006E0AA8);
    FIELD(Key, 0x20) = script_getName(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = script_getName(state, 2, D_006E0AC0, 0);
    ScalesEntity_create(data);
}
}
