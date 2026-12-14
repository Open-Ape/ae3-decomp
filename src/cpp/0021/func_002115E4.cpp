#include "common.h"

struct Key;
extern "C" void func_0035AB88(Key *, const char *);

struct Key {
    s128 low, high;

    Key() {}
    Key(const char *name) { func_0035AB88(this, name); }
    Key(const Key &rhs) { __builtin_memcpy(this, &rhs, sizeof(Key)); }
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
extern char D_006E1658[];
int sprintf(char *, const char *, ...);
void func_004E15B0(void *);
void *func_003767B4(void *);
extern char D_006E1668[];
extern char D_006E1678[];
extern char D_006E1688[];
extern char D_006E1698[];
extern char D_006E16A8[];
extern char D_006E16B8[];

void func_002115E4(void *state, const char *name) {
    u8 data[0x2d0];

    func_004E15B0(data);
    FIELD(Key, 0) = Key(name);
    for (unsigned i = 0; i < 16; ++i) {
        char field[64];
        sprintf(field, D_006E1658, i);
        FIELD(Key, 0x20 + i*32) = func_0020D7F4(state, 2, field, FIELD(Key, 0x20 + i*32));
    }
    FIELD(Key, 0x220) = func_0020D70C(state, 2, D_006E1668, 0);
    FIELD(Key, 0x260) = func_0020D70C(state, 2, D_006E1678, 0);
    FIELD(Key, 0x240) = func_0020D70C(state, 2, D_006E1688, 0);
    FIELD(Key, 0x280) = func_0020D70C(state, 2, D_006E1698, 0);
    FIELD(Key, 0x2a0) = func_0020D70C(state, 2, D_006E16A8, 0);
    FIELD(f32, 0x2c0) = func_0020D9C8(state, 2, D_006E16B8, FIELD(f32, 0x2c0));
    func_003767B4(data);
}
}
