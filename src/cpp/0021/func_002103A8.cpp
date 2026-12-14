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
Key func_0020D70C(void *, int, const char *, const char *);
Key func_0020D7F4(void *, int, const char *, Key);
f32 func_0020D9C8(void *, int, const char *, f32);
void func_004E0E2C(void *);
void *func_003835CC(void *);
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

void func_002103A8(void *state) {
    u8 data[0xf0];

    func_004E0E2C(data);
    FIELD(Key, 0x0) = func_0020D70C(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x20) = func_0020D70C(state, 2, D_006E0AE0, 0);
    FIELD(Key, 0x40) = func_0020D70C(state, 2, D_006E0A80, 0);
    FIELD(Key, 0x60) = func_0020D70C(state, 2, D_006E0AD0, 0);
    FIELD(f32, 0x80) = func_0020D9C8(state, 2, D_006E0AF0, 0);
    FIELD(f32, 0x84) = func_0020D9C8(state, 2, D_006E14B0, FIELD(f32, 0x84));
    FIELD(f32, 0x88) = func_0020D9C8(state, 2, D_006E14C0, FIELD(f32, 0x88));
    FIELD(Key, 0x90) = func_0020D7F4(state, 2, D_006E0B68, FIELD(Key, 0x90));
    FIELD(Key, 0xb0) = func_0020D7F4(state, 2, D_006E0B78, FIELD(Key, 0xb0));
    FIELD(Key, 0xd0) = func_0020D7F4(state, 2, D_006E14C8, FIELD(Key, 0xd0));
    func_003835CC(data);
}
}
