#include "common.h"
#include "m2c_ee_packed.h"
#include "m2c_macros.h"

void func_001DF98C(s32, u16 *, u16 *);
void func_001E7464(void *, s32);
void func_001E7510(void *, m2c_ee_v4si);
void func_001E7708(void *, m2c_ee_v4si);
s32 func_001E8EB4(const char *, s32);
s32 func_003704E8(s32);
extern const char D_006DBE90[];

/* The two shorts after the 0x1000-byte character buffer receive the range. */
/* matching device: -fno-sched-interblock preserves the two loop headers. */
void func_004CC694(void *self)
{
    u16 text[0x808] __attribute__((aligned(16)));
    s128 size;
    /* matching device: the size and the place share the pair of unit components in s1. */
    register s128 ones asm("s1");
    s128 place;
    u16 *out;
    u16 *start;
    u16 code;
    u16 first;
    s32 id;
    s32 line;
    /* matching device: separate the column counter from the character code. */
    register u32 column asm("t4");

    func_001DF98C(M2C_FIELD(self, s32 *, 0x18), &text[0x800], &text[0x801]);
    start = text;
    first = 0xC0;
    line = 0;
    do {
        out = start;
        code = first;
        column = 0xC0;
        do {
            if (!code)
                *out = 0x20;
            else
                *out = code;
            out++;
            if ((column++ & 0xF) == 0xF)
                *out++ = 0xA;
            code++;
        } while (column < 0xFF);
        first = code;
        line++;
        start = out;
    } while (line <= 0);
    *out = 0;

    id = func_001E8EB4(D_006DBE90, (s32)text);
    M2C_FIELD(self, s32 *, 0x14) = id;
    /* matching device: pack scalar bit patterns before combining the two pairs. */
    ones = m2c_ee_ppacw_bits(1.0f, 1.0f);
    size = m2c_ee_ppacw_bits(0.8f, 0.8f);
    size = m2c_ee_ppacw_bits(ones, size);
    func_001E7708((void *)func_003704E8(id), (m2c_ee_v4si)size);

    u32 bits;
    s32 handle;
    /* matching device: split the 0.1f constant around the handle reload. */
    __asm__("lui %0,0x3dcc" : "=r"(bits));
    /* matching device: order the load after the high half is available. */
    __asm__("lw %0,%1" : "=r"(handle) : "m"(M2C_FIELD(self, s32 *, 0x14)), "r"(bits));
    bits |= 0xCCCD;
    place = m2c_ee_ppacw_bits(ones, m2c_ee_ppacw_bits(bits, 0.5f));
    func_001E7510((void *)func_003704E8(handle), (m2c_ee_v4si)place);
    func_001E7464((void *)func_003704E8(M2C_FIELD(self, s32 *, 0x14)), 1);
}
