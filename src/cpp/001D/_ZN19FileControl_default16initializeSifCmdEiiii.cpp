// bool FileControl_default::initializeSifCmd(int, int, int, int): registers the SIF command handler, sends the
// setup parameters to the IOP side, waits for its reply registers and allocates the transfer buffer.
// SifParam::instance is a function-local static (names in config/cpp_symbols.txt).
#include "common.h"

extern "C" {
extern char D_006DB3C0[];
extern char D_006DB380[];
s32 sceSifAddCmdHandler(s32 cmd, void *func, void *data);
void func_001DCEE0(void *pkt, void *data);
s32 func_001DD130(void *self, s32 cmd, s32 value);
s32 func_00435E80(s32 id);
s32 func_004388F8(s32 reg);
void *func_0036EDAC(s32 size, const char *file, const char *func);
}

struct SifParam {
    SifParam() { a = 0; b = 0; c = 0; d = 0; }
    static SifParam &instance() { static SifParam s; return s; }
    s32 a;
    s32 b;
    s32 c;
    s32 d;
};

// One request slot (16 bytes). The bit-field word and the last word are volatile: retail clears c with a word
// read-modify-write and d, e with separate byte read-modify-writes that GCC would otherwise merge into one store.
struct Entry {
    s32 a;
    s32 b;
    volatile u32 c : 25;
    volatile u8 d : 6;
    volatile u8 e : 1;
    volatile s32 f;
};

// 64-byte aligned (SIF/DMA object): with that alignment the slot array sits at field offset 0 of the layout unit,
// so slot accesses come out as self + i*16 + 0x34.. like retail (also func_001DC968's lbu 0x3F(idx*16 + self)).
struct FileControl_default {
    u8 pad0[8];
    s32 f8;
    u8 *fC;
    u8 *f10;
    u8 *f14;
    u8 *f18;
    u8 *f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0xC];
    Entry e[16];
} __attribute__((aligned(64)));

extern "C" bool _ZN19FileControl_default16initializeSifCmdEiiii(FileControl_default *self, int cmd, int size1,
                                                                int size2, int arg4)
{
    s32 id;
    s32 i;

    sceSifAddCmdHandler(cmd, (void *)func_001DCEE0, self);
    if (!(id = func_001DD130(self, 0x19, SifParam::instance().d)))
        return false;
    while (func_00435E80(id) >= 0)
        ;
    if (!(id = func_001DD130(self, 0x1A, SifParam::instance().c)))
        return false;
    while (func_00435E80(id) >= 0)
        ;
    if (!(id = func_001DD130(self, 0x1B, cmd)))
        return false;
    while (func_00435E80(id) >= 0)
        ;
    if (!(id = func_001DD130(self, 0x1C, size1)))
        return false;
    while (func_00435E80(id) >= 0)
        ;
    if (!(id = func_001DD130(self, 0x1D, size2)))
        return false;
    while (func_00435E80(id) >= 0)
        ;
    if (!(id = func_001DD130(self, 0x1E, arg4)))
        return false;
    while (func_00435E80(id) >= 0)
        ;
    if (!(id = func_001DD130(self, 0x1F, 1)))
        return false;
    while (func_00435E80(id) >= 0)
        ;
    while (!func_004388F8(0x1F))
        ;
    if (!(self->f8 = func_004388F8(0x1E)))
        return false;
    if (!(self->fC = (u8 *)func_0036EDAC(size2, D_006DB3C0, D_006DB380)))
        return false;
    self->f10 = self->fC + size2;
    self->f1C = self->fC;
    self->f18 = self->fC;
    self->f14 = self->fC;
    self->f24 = size1;
    for (i = 0; i < 16; i++) {
        self->e[i].a = 0;
        self->e[i].b = 0;
        self->e[i].c = 0;
        self->e[i].d = 0;
        self->e[i].e = 0;
        self->e[i].f = 0;
    }
    return true;
}
