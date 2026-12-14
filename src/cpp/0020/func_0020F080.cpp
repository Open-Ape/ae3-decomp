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
void func_004E0948(void *);
void *func_00377DEC(void *);
extern char D_006E0AB8[];
extern char D_006E0AC0[];
extern char D_006E0AE0[];
extern char D_006E0C60[];
extern char D_006E0FF8[];
extern char D_006E1010[];
extern char D_006E1020[];
extern char D_006E1030[];
extern char D_006E1040[];

void func_0020F080(void *state) {
    u8 data[0xb0];

    func_004E0948(data);
    FIELD(Key, 0x20) = func_0020D70C(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = func_0020D70C(state, 2, D_006E0AC0, 0);
    FIELD(Key, 0x60) = func_0020D7F4(state, 2, D_006E0AE0, FIELD(Key, 0x60));
    FIELD(f32, 0x80) = func_0020D9C8(state, 2, D_006E0C60, 0);
    FIELD(f32, 0x84) = func_0020D9C8(state, 2, D_006E0FF8, 0);
    FIELD(f32, 0x88) = func_0020D9C8(state, 2, D_006E1010, 0);
    FIELD(u8, 0x8c) = func_0020D8FC(state, 2, D_006E1020, FIELD(u8, 0x8c));
    FIELD(u8, 0x8d) = func_0020D8FC(state, 2, D_006E1030, FIELD(u8, 0x8d));
    FIELD(Key, 0x90) = func_0020D7F4(state, 2, D_006E1040, FIELD(Key, 0x90));
    func_00377DEC(data);
}
}
