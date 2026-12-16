#include "common.h"

typedef struct { s32 f0; u8 *buf; } B;
typedef struct { B b[2]; u8 pad[4]; s32 i14; u8 pad2[4]; u8 b1C, b1D, b1E; } S;
void func_004363D8(u8 *, u8 *);

void func_0023FEB8(S *p) {
    if (p->b1D && p->b1E) {
        s32 n = p->b1C ? 0x100 : 0x10;
        /* matching device: preserve the operand order of the indexed address. */
        B *entry;
        __asm__("addu %0,%1,%2" : "=r"(entry) : "r"(p), "r"(p->i14 * 8));
        u8 *buf = entry->buf;
        func_004363D8(buf, buf + n * 4 - 1);
        p->b1E = 0;
        p->i14 ^= 1;
    }
}
