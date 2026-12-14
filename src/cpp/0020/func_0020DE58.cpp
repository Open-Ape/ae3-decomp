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
void func_004E07AC(void *);
void *func_0037796C(void *);
extern char D_006E0AB8[];
extern char D_006E0AD0[];
extern char D_006E0AE0[];
extern char D_006E0AF0[];
extern char D_006E0B00[];
extern char D_006E0B18[];
extern char D_006E0B20[];
extern char D_006E0B30[];
extern char D_006E0B40[];
extern char D_006E0B50[];

void func_0020DE58(void *state) {
    u8 data[0xc0];

    func_004E07AC(data);
    FIELD(Key, 0x20) = func_0020D70C(state, 2, D_006E0AB8, 0);
    FIELD(Key, 0x40) = func_0020D70C(state, 2, D_006E0AD0, 0);
    FIELD(Key, 0x60) = func_0020D70C(state, 2, D_006E0AE0, 0);
    FIELD(f32, 0x80) = func_0020D9C8(state, 2, D_006E0AF0, 0);
    FIELD(u8, 0x84) = func_0020D8FC(state, 2, D_006E0B00, FIELD(u8, 0x84));
    FIELD(f32, 0x88) = func_0020D9C8(state, 2, D_006E0B18, FIELD(f32, 0x88));
    FIELD(f32, 0x8c) = func_0020D9C8(state, 2, D_006E0B20, FIELD(f32, 0x8c));
    FIELD(f32, 0x90) = func_0020D9C8(state, 2, D_006E0B30, FIELD(f32, 0x90));
    FIELD(f32, 0x94) = func_0020D9C8(state, 2, D_006E0B40, FIELD(f32, 0x94));
    FIELD(Key, 0xa0) = func_0020D7F4(state, 2, D_006E0B50, FIELD(Key, 0xa0));
    func_0037796C(data);
}
}
