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
u8 func_0020D8FC(void *, int, const char *, u8);
f32 func_0020D9C8(void *, int, const char *, f32);
void func_00497420(void *);
void *func_00382828(void *);
extern char D_006E0AB8[];
extern char D_006E0B68[];
extern char D_006E0B78[];
extern char D_006E0AE0[];
extern char D_006E0B80[];
extern char D_006E0B98[];
extern char D_006E0BA8[];
extern char D_006E0BB8[];
extern char D_006E0BC8[];
extern char D_006E0BD8[];
extern char D_006E0BE8[];
extern char D_006E0BF8[];
extern char D_006E0C00[];
extern char D_006E0C10[];

void func_0020DFFC(void *state) {
    u8 data[0x120];

    func_00497420(data);
    FIELD(Key, 0x20) = func_0020D70C(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = func_0020D70C(state, 2, D_006E0B68, 0);
    FIELD(Key, 0x60) = func_0020D70C(state, 2, D_006E0B78, 0);
    FIELD(Key, 0x80) = func_0020D7F4(state, 2, D_006E0AE0, FIELD(Key, 0x80));
    FIELD(f32, 0xa0) = func_0020D9C8(state, 2, D_006E0B80, FIELD(f32, 0xa0));
    FIELD(f32, 0xa4) = func_0020D9C8(state, 2, D_006E0B98, FIELD(f32, 0xa4));
    FIELD(f32, 0xd0) = func_0020D9C8(state, 2, D_006E0BA8, FIELD(f32, 0xd0));
    FIELD(Key, 0xe0) = func_0020D70C(state, 2, D_006E0BB8, 0);
    FIELD(u8, 0xa8) = func_0020D8FC(state, 2, D_006E0BC8, 0);
    FIELD(u8, 0x100) = func_0020D8FC(state, 2, D_006E0BD8, 0);
    FIELD(f32, 0x110) = func_0020D9C8(state, 2, D_006E0BE8, FIELD(f32, 0x110));
    FIELD(u8, 0x114) = func_0020D8FC(state, 2, D_006E0BF8, FIELD(u8, 0x114));
    FIELD(u8, 0x115) = func_0020D8FC(state, 2, D_006E0C00, FIELD(u8, 0x115));
    FIELD(f32, 0x10c) = func_0020D9C8(state, 2, D_006E0C10, FIELD(f32, 0x10c));
    func_00382828(data);
}
}
