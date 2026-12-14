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
Key func_0020D7F4(void *, int, const char *, Key);
void func_004E165C(void *);
void *func_00377C74(s32);
extern char D_006E0AB8[];
extern char D_006E1430[];
extern char D_006E1440[];
extern char D_006E1450[];
extern char D_006E1468[];
extern char D_006E0AC0[];
extern char D_006E1480[];
extern char D_006E1498[];

void func_00210180(void *state) {
    u8 data[0x100];

    func_004E165C(data);
    FIELD(Key, 0x0) = func_0020D7F4(state, 2, D_006E0AB8, FIELD(Key, 0x0));
    FIELD(Key, 0x40) = func_0020D7F4(state, 2, D_006E1430, FIELD(Key, 0x40));
    FIELD(Key, 0x60) = func_0020D7F4(state, 2, D_006E1440, FIELD(Key, 0x60));
    FIELD(Key, 0x80) = func_0020D7F4(state, 2, D_006E1450, FIELD(Key, 0x80));
    FIELD(Key, 0xa0) = func_0020D7F4(state, 2, D_006E1468, FIELD(Key, 0xa0));
    FIELD(Key, 0x20) = func_0020D7F4(state, 2, D_006E0AC0, FIELD(Key, 0x20));
    FIELD(Key, 0xc0) = func_0020D7F4(state, 2, D_006E1480, FIELD(Key, 0xc0));
    FIELD(Key, 0xe0) = func_0020D7F4(state, 2, D_006E1498, FIELD(Key, 0xe0));
    func_00377C74((s32)data);
}
}
