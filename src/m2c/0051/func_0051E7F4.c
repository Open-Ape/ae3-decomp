#include "common.h"

/* The environment size and buffer fields follow the packet builder calls. */
typedef struct Obj {
    u8 data[0x1C8];
    u64 frame;
    u64 depth;
} Obj;

extern void **D_00649434;
void func_00285000(Obj *, u64, u64, u64, u64, u64, u64);
u32 func_003B7820(void *);
u64 *func_003AFDD8(u64 *, u16, u8, u32);
s32 func_003B7840(void *, s32);
u32 func_003B7890(void *);
u64 *func_00283F54(void *);
s32 func_003B78B0(void *, s32);
/* matching device: use the out-of-line memcpy call for the environment. */
extern void *copy_packet(void *, const void *, u32) asm("memcpy");

void func_0051E7F4(Obj *self, s32 idx, s32 width, s32 height) {
    void *h;
    u64 *pkt;

    func_00285000(self, width, height, 0x800, 0x800, self->frame, self->depth);
    h = D_00649434[idx++];
    pkt = func_003AFDD8((u64 *)func_003B7820(h), 0xF, 0x10, 0);
    pkt[0] = (1ULL << 60) | 0x800E;
    pkt[1] = 0xE;
    pkt += 2;
    copy_packet(pkt, self, 0xE0);

    /* matching device: retain the packet end in s4 across the copy. */
    register u64 *end asm("s4") = pkt + 0xE0 / 8;
    asm("" : "+r"(end));
    func_003B7840(h, (s32)end);

    void *h2 = D_00649434[idx];
    func_003B78B0(h2, (s32)func_00283F54((void *)func_003B7890(h2)));
}
