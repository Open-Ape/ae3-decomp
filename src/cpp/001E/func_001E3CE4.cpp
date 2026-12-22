#include "common.h"
#include "m2c_macros.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* matching device: compare four packed words and pack the comparison mask into the low 64 bits. */
static inline s32 equalHalf(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    /* matching device: reduce the packed comparison to a single flag. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(bits));
    return result;
}

/* A name occupies two aligned quadwords at each comparison and copy. */
struct RecordName {
    s128 lo, hi;
    RecordName() {}
    /* matching device: keep a separate copy for by-value name arguments. */
    RecordName(const RecordName &n) { *this = n; }
    /* matching device: short-circuit after the low quadword comparison. */
    bool operator==(RecordName n) const { return equalHalf(lo, n.lo) && equalHalf(hi, n.hi); }
};

extern "C" {
extern RecordName D_006DB7F0;
extern char D_006DB810[];
s32 func_001CAC60();
s32 func_00246F88(void *, s32);
s32 func_001CAC1C(u8 **, const RecordName &);
s32 func_001ECE88(RecordName);
void func_001E3A4C(void *);
}

extern "C" void func_001E3CE4(void *obj, const RecordName &input)
{
    RecordName key;
    s128 lo = input.lo;
    key.lo = lo;
    /* matching device: complete the first store before testing the low half. */
    __asm__("" : "+r"(lo) :: "memory");
    s128 hi = input.hi;
    key.hi = hi;
    RecordName *saved = &key;
    /* matching device: preserve the address of the local name. */
    __asm__("" : "+r"(saved));
    s32 empty = equalHalf(lo, 0) && equalHalf(hi, 0);
    if (!(u8)empty) {
        s32 table = func_00246F88(D_006DB810, func_001CAC60());
        if (table) {
            void *record = (void *)func_001CAC1C((u8 **)table, key);
            if (record) {
#ifdef VERSION_SCPS_15096
                M2C_FIELD(obj, f32 *, 0x50) = M2C_FIELD(record, f32 *, 0xA0);
                M2C_FIELD(obj, s128 *, 0xA0) = M2C_FIELD(record, s128 *, 0x20);
                M2C_FIELD(obj, f32 *, 0x4C) = M2C_FIELD(record, f32 *, 0x94);
                M2C_FIELD(obj, s128 *, 0xB0) = M2C_FIELD(record, s128 *, 0x30);
                M2C_FIELD(obj, f32 *, 0x30) = M2C_FIELD(record, f32 *, 0x74);
                M2C_FIELD(obj, f32 *, 0x2C) = M2C_FIELD(record, f32 *, 0x88);
                M2C_FIELD(obj, f32 *, 0x28) = M2C_FIELD(record, f32 *, 0x6C);
                M2C_FIELD(obj, f32 *, 0x24) = M2C_FIELD(record, f32 *, 0x80);
                M2C_FIELD(obj, f32 *, 0x20) = M2C_FIELD(record, f32 *, 0x70);
                M2C_FIELD(obj, f32 *, 0x1C) = M2C_FIELD(record, f32 *, 0x84);
                M2C_FIELD(obj, f32 *, 0x98) = M2C_FIELD(record, f32 *, 0x7C);
                M2C_FIELD(obj, f32 *, 0x54) = M2C_FIELD(record, f32 *, 0x60);
                M2C_FIELD(obj, f32 *, 0xD4) = M2C_FIELD(record, f32 *, 0x68);
                M2C_FIELD(obj, f32 *, 0x58) = M2C_FIELD(record, f32 *, 0x64);
                M2C_FIELD(obj, f32 *, 0x5C) = M2C_FIELD(record, f32 *, 0x90);
                M2C_FIELD(obj, f32 *, 0x60) = M2C_FIELD(record, f32 *, 0x9C);
                M2C_FIELD(obj, f32 *, 0xC0) = M2C_FIELD(record, f32 *, 0x8C);
                M2C_FIELD(obj, f32 *, 0xC4) = M2C_FIELD(record, f32 *, 0x98);
                M2C_FIELD(obj, s32 *, 0xCC) = M2C_FIELD(record, s32 *, 0xA4);
                M2C_FIELD(obj, f32 *, 0xC8) = M2C_FIELD(record, f32 *, 0x78);
                M2C_FIELD(obj, s32 *, 0xD0) = M2C_FIELD(record, s32 *, 0xA8);
                M2C_FIELD(obj, s32 *, 0x90) = func_001ECE88(M2C_FIELD(record, RecordName *, 0x40));
#else
                M2C_FIELD(obj, f32 *, 0x24) = M2C_FIELD(record, f32 *, 0x8C);
                M2C_FIELD(obj, s128 *, 0x90) = M2C_FIELD(record, s128 *, 0x20);
                M2C_FIELD(obj, f32 *, 0x28) = M2C_FIELD(record, f32 *, 0x74);
                M2C_FIELD(obj, s128 *, 0xA0) = M2C_FIELD(record, s128 *, 0x30);
                M2C_FIELD(obj, f32 *, 0x20) = M2C_FIELD(record, f32 *, 0x6C);
                M2C_FIELD(obj, f32 *, 0x1C) = M2C_FIELD(record, f32 *, 0x84);
                M2C_FIELD(obj, f32 *, 0x18) = M2C_FIELD(record, f32 *, 0x70);
                M2C_FIELD(obj, f32 *, 0x14) = M2C_FIELD(record, f32 *, 0x88);
                M2C_FIELD(obj, f32 *, 0x88) = M2C_FIELD(record, f32 *, 0x7C);
                M2C_FIELD(obj, f32 *, 0x44) = M2C_FIELD(record, f32 *, 0x60);
                M2C_FIELD(obj, f32 *, 0xC4) = M2C_FIELD(record, f32 *, 0x68);
                M2C_FIELD(obj, f32 *, 0x48) = M2C_FIELD(record, f32 *, 0x64);
                M2C_FIELD(obj, f32 *, 0x4C) = M2C_FIELD(record, f32 *, 0x94);
                M2C_FIELD(obj, f32 *, 0x50) = M2C_FIELD(record, f32 *, 0xA0);
                M2C_FIELD(obj, f32 *, 0xB0) = M2C_FIELD(record, f32 *, 0x90);
                M2C_FIELD(obj, f32 *, 0xB4) = M2C_FIELD(record, f32 *, 0x9C);
                M2C_FIELD(obj, f32 *, 0xB8) = M2C_FIELD(record, f32 *, 0x78);
                M2C_FIELD(obj, s32 *, 0xBC) = M2C_FIELD(record, s32 *, 0xA8);
                M2C_FIELD(obj, s32 *, 0xC0) = M2C_FIELD(record, s32 *, 0xAC);
                M2C_FIELD(obj, f32 *, 0xC8) = M2C_FIELD(record, f32 *, 0x80);
                M2C_FIELD(obj, s32 *, 0x80) = func_001ECE88(M2C_FIELD(record, RecordName *, 0x40));
#endif
                func_001E3A4C(obj);
            } else {
#ifdef VERSION_SCPS_15096
                M2C_FIELD(obj, s32 *, 0xD0) = 0;
                M2C_FIELD(obj, s32 *, 0xCC) = 255;
#else
                M2C_FIELD(obj, s32 *, 0xC0) = 0;
                M2C_FIELD(obj, s32 *, 0xBC) = 255;
#endif
            }
        }
    }

    if (!(*saved == D_006DB7F0))
#ifdef VERSION_SCPS_15096
        M2C_FIELD(obj, RecordName *, 0x70) = *saved;
#else
        M2C_FIELD(obj, RecordName *, 0x60) = *saved;
#endif
}
