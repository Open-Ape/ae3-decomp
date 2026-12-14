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
u8 func_0020D8FC(void *, int, const char *, u8);
f32 func_0020D9C8(void *, int, const char *, f32);
void lua_pushlightuserdata(void *, void *);
void func_004E17D8(void *);
void *func_003738DC(void *);
extern char D_006E2E08[];
extern char D_006E1648[];
extern char D_006E2E18[];
extern char D_006E2BD0[];
extern char D_006E2E30[];
extern char D_006E2E38[];
extern char D_006E2E40[];

int func_00219454(void *state) {
    u8 data[0x80];

    func_004E17D8(data);
    FIELD(Key, 0x0) = func_0020D7F4(state, 2, D_006E2E08, FIELD(Key, 0x0));
    FIELD(Key, 0x20) = func_0020D7F4(state, 2, D_006E1648, FIELD(Key, 0x20));
    FIELD(Key, 0x50) = func_0020D7F4(state, 2, D_006E2E18, FIELD(Key, 0x50));
    FIELD(f32, 0x70) = func_0020D9C8(state, 2, D_006E2BD0, FIELD(f32, 0x70));
    FIELD(f32, 0x74) = func_0020D9C8(state, 2, D_006E2E30, FIELD(f32, 0x74));
    FIELD(u8, 0x78) = func_0020D8FC(state, 2, D_006E2E38, FIELD(u8, 0x78));
    FIELD(u8, 0x79) = func_0020D8FC(state, 2, D_006E2E40, FIELD(u8, 0x79));
    lua_pushlightuserdata(state, func_003738DC(data));
    return 1;
}
}
