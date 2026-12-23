#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    f32 unkC;
} Unk516764;

typedef struct {
    u8 pad[0x3C];
    s32 unk3C;
} Unk649434;

extern Unk649434 *D_00649434;
extern s32 D_00649DC4;

s32 func_003AFC08(void *);
s32 func_003B7A00(s32, void *);
s32 func_003B76D0(s32, s32);
u32 func_003B7740(s32, f32);
u64 *func_003AFE58(u64 *, u64, u64);
u64 func_003B1248(s32, s32, s32);
u64 func_003B11D0(s32, s32, s32, s32, f32);
u64 *func_003B0A48(u64 *, u64, u64, u64);
void func_003B7798(s32, s32);

void func_00516764(Unk516764 *arg0) {
    u8 buf[0x20];
    s32 ctx;
    u64 *pkt;
    s32 w;
    s32 x;
    u64 a;
    u64 b;
    u64 c;

    if (arg0->unkC != 0.0f) {
        ctx = D_00649434->unk3C;
        func_003AFC08(buf);
        func_003B76D0(ctx, func_003B7A00(ctx, buf));
        pkt = func_003AFE58(func_003AFE58((u64 *)func_003B7740(ctx, 0.0f), 0x47, 0x3000D), 0x42, 0x44);
        w = D_00649DC4;
        x = 0x800 - w / 2;
        a = func_003B1248(0x7000, x << 4, 0x2FFFFFF);
        b = func_003B1248(0x9000, (x + w) << 4, 0x2FFFFFF);
        c = func_003B11D0(arg0->unk0, arg0->unk4, arg0->unk8, (s32)(u64)(arg0->unkC * 128.0f), 0.0f);
        pkt = func_003B0A48(pkt, a, b, c);
        func_003B7798(ctx, (s32)pkt);
    }
}
