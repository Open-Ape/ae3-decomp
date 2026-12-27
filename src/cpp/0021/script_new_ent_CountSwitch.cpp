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
Key Octaword_fromText(const char *) throw();
Key script_getName(void *, int, const char *, const char *);
f32 script_getNumber(void *, int, const char *, f32);
void CounterSwitchEntitySettings_construct(void *);
void *CounterSwitchEntity_create(void *);
extern char D_006E1B50[];
extern char D_006E1D38[];
extern char D_006E1CF0[];
extern char D_006E1D48[];
extern char D_006E0AD0[];
extern char D_006E12F0[];
extern char D_006E0AF0[];

void script_new_ent_CountSwitch(void *state, const char *a, const char *b, const char *c) {
    u8 data[0x120];

    CounterSwitchEntitySettings_construct(data);
    FIELD(Key, 0x20) = Octaword_fromText(a);
    FIELD(Key, 0x40) = Octaword_fromText(b);
    FIELD(Key, 0x60) = Octaword_fromText(c);
    FIELD(Key, 0xa0) = script_getName(state, 2, D_006E1B50, 0);
    FIELD(s32, 0xc0) = (s32)script_getNumber(state, 2, D_006E1D38, 0);
    FIELD(f32, 0xc8) = script_getNumber(state, 2, D_006E1CF0, 0.1f);
    FIELD(f32, 0xc4) = script_getNumber(state, 2, D_006E1D48, 3.0f);
    FIELD(Key, 0xd0) = script_getName(state, 2, D_006E0AD0, 0);
    FIELD(Key, 0xf0) = script_getName(state, 2, D_006E12F0, 0);
    FIELD(f32, 0x110) = script_getNumber(state, 2, D_006E0AF0, FIELD(f32, 0x110));
    CounterSwitchEntity_create(data);
}
}
