#include "common.h"

struct Key;
extern "C" void func_0035AB88(Key *, const char *);

struct Key {
    s128 low, high;

    Key() {}
    Key(const char *name) { func_0035AB88(this, name); }
    Key(const Key &rhs) { low = rhs.low; high = rhs.high; }
    Key &operator=(const Key &rhs) {
        low = rhs.low;
        high = rhs.high;
        return *this;
    }
};

#define FIELD(type, off) (*(type *)(data + (off)))

extern "C" {
Key func_0020D7F4(void *, int, const char *, Key);
f32 func_0020D9C8(void *, int, const char *, f32);
void func_004E1554(void *);
void *func_0037B6A0(void *);
extern char D_006E15A0[];
extern char D_006E15C0[];
extern char D_006E15E0[];
extern char D_006E1600[];
extern char D_006E0AF0[];
extern char D_006E1620[];
extern char D_006E1638[];

void func_00211310(void *state, const char *name) {
    u8 data[0xf0];

    func_004E1554(data);
    FIELD(Key, 0) = Key(name);
    FIELD(Key, 0x20) = func_0020D7F4(state, 2, D_006E15A0, FIELD(Key, 0x20));
    FIELD(Key, 0x40) = func_0020D7F4(state, 2, D_006E15C0, FIELD(Key, 0x40));
    FIELD(Key, 0x60) = func_0020D7F4(state, 2, D_006E15E0, FIELD(Key, 0x60));
    FIELD(Key, 0x80) = func_0020D7F4(state, 2, D_006E1600, FIELD(Key, 0x80));
    FIELD(f32, 0xe0) = func_0020D9C8(state, 2, D_006E0AF0, FIELD(f32, 0xe0));
    FIELD(Key, 0xa0) = func_0020D7F4(state, 2, D_006E1620, FIELD(Key, 0xa0));
    FIELD(Key, 0xc0) = func_0020D7F4(state, 2, D_006E1638, FIELD(Key, 0xc0));
    func_0037B6A0(data);
}
}
