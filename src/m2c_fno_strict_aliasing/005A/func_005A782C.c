/* matching device: -fno-strict-aliasing for the word copies and float reads. */
#include "common.h"
#include "m2c_macros.h"

f32 func_00344DC4(void *);
f32 func_00344DEC(void *);
f32 func_00345160(void *);
void func_00348C24(s32, s32);
int func_00350970(void);
int func_00350988(void);
extern f32 D_00697000;
extern u8 D_00710190[];

#ifdef VERSION_SCPS_15096
static inline f32 whole_part(f32 x)
{
    f32 whole;
    /* matching device: keep the truncation in a float register (EE GCC always goes through a GPR). */
    __asm__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(whole) : "f"(x));
    return whole;
}
#endif

/* The table has three 0x54-byte groups per index, with a count then 12-byte records. */
void func_005A782C(void *self, u8 *body)
{
    u8 record[0x10] __attribute__((aligned(16)));
    f32 current, limit, scale;
    s32 *group;
    s32 count, mode, index, i;
    u8 *row;

    mode = M2C_FIELD(body, s32 *, 0x840);
    if (mode != 0x15) {
        index = mode == 0x16 ? 2 : 0;
    } else {
        index = 1;
    }
    i = 0;
    group = (s32 *)(func_00350970() * 0xFC + index * 0x54 + (u32)D_00710190);
    count = *group;
    if (count > 0) {
        do {
            row = (u8 *)(i * 0xC + (u32)group);
            ++i;
            /* matching device: copy the limit as a word before reloading it as a float. */
            s32 bits = M2C_FIELD(row, s32 *, 8);
            M2C_FIELD(record, s32 *, 4) = bits;
            limit = M2C_FIELD(record, f32 *, 4);
            M2C_FIELD(record, s32 *, 0) = M2C_FIELD(row, s32 *, 4);
            /* matching device: copy the last float through t5. */
            register f32 time asm("t5") = M2C_FIELD(row, f32 *, 12);
            M2C_FIELD(record, f32 *, 8) = time;
            if (limit < 0.0f) {
                limit = func_00344DEC(body);
            }
            current = func_00344DC4(body);
            if (current <= limit) {
                if (func_00350988() == 0) {
                    M2C_FIELD(body, s32 *, 0x844) = M2C_FIELD(record, s32 *, 0);
                } else {
                    M2C_FIELD(body, s32 *, 0x844) = 0;
                }
                f32 start = M2C_FIELD(record, f32 *, 8);
#ifdef VERSION_SCPS_15096
                if (start >= 0.0f && whole_part(current) + 1.0f == start &&
                    M2C_FIELD(self, f32 *, 0x44) != start) {
                    /* matching device: retain the float until the state update. */
                    __asm__("" : "+f"(start));
                    M2C_FIELD(self, f32 *, 0x44) = start;
                    scale = func_00345160(M2C_FIELD(self, void **, 0x20));
                    s32 value = scale >= 0.98f ? 2 : 0;
                    func_00348C24((s32)(body + 0x3D0), value == 0);
                }
#else
                if (start >= 0.0f && start <= current &&
                    current < start + D_00697000 * 60.0f &&
                    M2C_FIELD(self, f32 *, 0x44) != start) {
                    /* matching device: retain the float until the state update. */
                    __asm__("" : "+f"(start));
                    M2C_FIELD(self, f32 *, 0x44) = start;
                    scale = func_00345160(M2C_FIELD(self, void **, 0x20));
                    s32 value = scale >= 0.98f ? 2 : 0;
                    func_00348C24((s32)(body + 0x3D0), value == 0);
                }
#endif
                break;
            }
        } while (i < count);
    }
}
