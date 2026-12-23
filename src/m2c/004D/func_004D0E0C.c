#include "common.h"
#include "m2c_macros.h"

void _ZdlPv(void *);
void func_001F6E00(void *);
void func_001F7964(void *);
void func_0025A9DC(void *);
void func_0025B5F0(void *);
void func_0025C26C(void *);
void func_0025D548(void *);
void func_0025D618(void *);
s32 *func_002716BC(void);
void Octaword_fromText(void *, const char *);
void func_00371424(s32 *, s32, s32);
int sprintf(char *, const char *, ...);
extern void *D_0064968C;
extern M2C_UNK D_006AD898;
extern const char D_006DCA58[];

/* Deleting variant of 004D0C9C. The two packed values use the same 0x1C-byte records. */
void func_004D0E0C(u8 *arg0) {
    /* The format buffer and name occupy adjacent 32-byte slots. */
    char buffer[0x20] __attribute__((aligned(16)));
    s128 name[2];
    u32 flag;
    u32 packed;
    void *shared;
    void *owned;
    s32 *manager;
    s32 next;
    s32 index;
    u8 low;
    void **child;
    void *record;

    index = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AD898;
    do {
        next = index + 1;
        /* matching device: compute the next index at the top of each pass. */
        __asm__("" : "+r"(next));
        sprintf(buffer, D_006DCA58, next);
        record = (void *)((index * 0x1C) + (u32)arg0);
        flag = (M2C_FIELD(((index * 4) + arg0), u32 *, 0x2A0) << 0x1E) & 0x40000000;
        low = M2C_FIELD(record, u8 *, 0x270);
        index = next;
        packed = flag | low |
                 (((M2C_FIELD(record, u32 *, 0x26C) << 8) & 0xFF00) |
                  ((M2C_FIELD(record, u32 *, 0x268) << 0x10) & 0x3FFF0000));
        manager = func_002716BC();
        Octaword_fromText(&name, buffer);
        func_00371424(manager, (s32)&name, packed);
    } while (index < 2);
    child = M2C_FIELD(arg0, void ***, 0x238);
    if (child != NULL) {
        M2C_FIELD(*child, void (**)(void **), 4)(child);
    }
    shared = D_0064968C;
    if (shared != 0) {
        func_0025C26C(shared);
        _ZdlPv(shared);
    }
    D_0064968C = 0;
    func_0025D618(M2C_FIELD(arg0, void **, 0x23C));
    owned = M2C_FIELD(arg0, void **, 0x23C);
    if (owned != 0) {
        func_0025D548(owned);
        _ZdlPv(owned);
    }
    func_001F7964(arg0 + 0x310);
    func_0025A9DC(arg0 + 0x2C0);
    func_001F6E00(arg0 + 0x24C);
    func_0025B5F0(arg0);
    _ZdlPv(arg0);
}
