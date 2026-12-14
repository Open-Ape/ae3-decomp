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
void func_004E0B84(void *);
void *func_0037F8B0(void *);
extern char D_006E0AB8[];
extern char D_006E1210[];
extern char D_006E1220[];
extern char D_006E1230[];
extern char D_006E1240[];
extern char D_006E1250[];
extern char D_006E0B40[];
extern char D_006E1260[];
extern char D_006E1270[];
extern char D_006E0AE0[];
extern char D_006E0A80[];
extern char D_006E0C60[];
extern char D_006E1280[];
extern char D_006E1290[];
extern char D_006E12A0[];
extern char D_006E12B8[];
extern char D_006E12C8[];

void func_0020F678(void *state) {
    u8 data[0x190];

    func_004E0B84(data);
    FIELD(Key, 0x20) = func_0020D70C(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = func_0020D70C(state, 2, D_006E1210, 0);
    FIELD(Key, 0x60) = func_0020D70C(state, 2, D_006E1220, 0);
    FIELD(Key, 0x80) = func_0020D70C(state, 2, D_006E1230, 0);
    FIELD(Key, 0xa0) = func_0020D70C(state, 2, D_006E1240, 0);
    FIELD(Key, 0xc0) = func_0020D70C(state, 2, D_006E1250, 0);
    FIELD(f32, 0x140) = func_0020D9C8(state, 2, D_006E0B40, 0);
    FIELD(f32, 0x144) = func_0020D9C8(state, 2, D_006E1260, 0);
    FIELD(f32, 0x148) = func_0020D9C8(state, 2, D_006E1270, 0);
    FIELD(Key, 0xe0) = func_0020D7F4(state, 2, D_006E0AE0, FIELD(Key, 0xe0));
    FIELD(Key, 0x100) = func_0020D7F4(state, 2, D_006E0A80, FIELD(Key, 0x100));
    FIELD(f32, 0x14c) = func_0020D9C8(state, 2, D_006E0C60, FIELD(f32, 0x14c));
    FIELD(Key, 0x120) = func_0020D7F4(state, 2, D_006E1280, FIELD(Key, 0x120));
    FIELD(u8, 0x150) = func_0020D8FC(state, 2, D_006E1290, FIELD(u8, 0x150));
    FIELD(f32, 0x154) = func_0020D9C8(state, 2, D_006E12A0, FIELD(f32, 0x154));
    FIELD(Key, 0x160) = func_0020D7F4(state, 2, D_006E12B8, FIELD(Key, 0x160));
    FIELD(f32, 0x180) = func_0020D9C8(state, 2, D_006E12C8, FIELD(f32, 0x180));
    func_0037F8B0(data);
}
}
