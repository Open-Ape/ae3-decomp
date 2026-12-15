#include "common.h"

extern const void *D_006AB9E0;

struct Handler {
    const void *vt;
    Handler() : vt(&D_006AB9E0) {}
};

struct Table {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const { return i < count ? entries[i] : 0; }
};
struct State {
    u8 pad[0x20];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};

extern "C" int func_0018B5E8(void *, int);
struct Sub {
    u8 pad[0xA2];
    bool flag;
    u8 padA3;
    s32 count;
};
extern "C" void func_00276DF4(Sub *, void *, s32, s32);
extern "C" void *func_002716BC(void);
extern "C" void func_00371424(void *, void *, s32);

extern "C" int func_001A05B4(u8 *p)
{
    static Handler handler;
    Sub *s = *(Sub **)(p + 0x20);
    s->count = 0;
    s->flag = 0;
    func_00276DF4(*(Sub **)(p + 0x20), (*(Table **)(p + 0x78))->get(2), 0, 0);
    f32 k = 0.1f;
    *(f32 *)(p + 0x5C8) = k;
    *(f32 *)(p + 0x5C4) = k;
    *(s32 *)(p + 0x5CC) = 25;
    *(Handler **)(p + 0x5D8) = &handler;
    func_0018B5E8(p + 0x608, 3);
    func_00371424(func_002716BC(), p + 0x2FF0, 1);
    return 0;
}
