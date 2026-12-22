#include "common.h"
#include "m2c_macros.h"

#ifdef VERSION_SCPS_15096
typedef struct { u64 words[21]; } Record;
#else
/* The input copy spans 0x8C bytes and starts at offset 0x1C. */
typedef struct { s32 words[35]; } Record;
#endif
typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

extern u32 D_006AD570;
extern char D_006DB780[];
s32 func_003705AC(void);
void func_001EF084(void *, s32);
void func_001EF708(void *, const char *);
void *_Znwj(u32);
void func_001ECDEC(void *, void *);
s32 func_001ECD78(char *);

/* matching device: enable VU0 registers and set max-pending-list-length=10 for the store order. */
#ifdef VERSION_SCPS_15096
void func_001E2DE4(void *self, s32 code, const Record *src)
{
    void *item;
    u16 id = code;
    /* matching device: preserve the 16-byte local slot below the saves. */
    u128 scratch;
    __asm__("" : "=m"(scratch));
    v4si pair, vector;
    /* matching device: store the VU constant vector directly. */
    register v4sf unit asm("vf0");

    func_001EF084(self, func_003705AC());
    M2C_FIELD(self, u32 **, 0) = &D_006AD570;
    M2C_FIELD(self, Record *, 0x20) = *src;
    const int level = 255;
    /* matching device: keep the float stores together after setting up the receiver, level and narrowed glyph ID. */
    __asm__("swc1 %2,%0\n\tswc1 %2,%1"
            : "=m"(M2C_FIELD(self, f32 *, 0x120)), "=m"(M2C_FIELD(self, f32 *, 0x124))
            : "f"(0.0f), "r"(self), "r"(level), "r"(id)
            : "memory");
    M2C_FIELD(self, s16 *, 0x18) = id;
    M2C_FIELD(self, s32 *, 0xD4) = 0;
    M2C_FIELD(self, s32 *, 0xD8) = 0;
    M2C_FIELD(self, s32 *, 0xDC) = 0;
    M2C_FIELD(self, s32 *, 0x150) = 0;
    M2C_FIELD(self, s32 *, 0x130) = level;
    M2C_FIELD(self, s8 *, 0x12C) = 1;
    func_001EF708(self, D_006DB780);
    M2C_FIELD(self, s32 *, 0xCC) = level;
    M2C_FIELD(self, s8 *, 0x11C) = 1;
    M2C_FIELD(self, s32 *, 0x14) = 0;
    /* matching device: duplicate the float bits in both pairs. */
    __asm__("ppacw %0,%1,%1" : "=r"(pair) : "r"(1.0f));
    vector = __builtin_mips5900_ppacw(pair, pair);
    M2C_FIELD(self, v4si *, 0xF0) = vector;
    /* matching device: keep the packed vector live between its two stores. */
    __asm__("" : "+r"(vector));
    M2C_FIELD(self, s8 *, 0xC8) = 0;
    M2C_FIELD(self, f32 *, 0xD0) = 1.0f;
    M2C_FIELD(self, f32 *, 0x110) = 1.0f;
    M2C_FIELD(self, v4si *, 0x100) = vector;
    M2C_FIELD(self, s8 *, 0xE0) = 0;
    M2C_FIELD(self, s8 *, 0x114) = 0;
    M2C_FIELD(self, s32 *, 0x128) = 0;
    M2C_FIELD(self, v4sf *, 0x140) = unit;

    if (M2C_FIELD(self, void **, 0xB4)) {
        item = _Znwj(4);
        func_001ECDEC(item, M2C_FIELD(self, void **, 0xB4));
        M2C_FIELD(self, void **, 0x118) = item;
        M2C_FIELD((void *)func_001ECD78(item), s32 *, 0x20) = M2C_FIELD(self, s32 *, 0x40);
    } else {
        M2C_FIELD(self, void **, 0x118) = NULL;
    }
}
#else
void func_001E2DE4(void *self, u16 id, const Record *src)
{
    void *item;
    /* matching device: preserve the 16-byte local slot below the saves. */
    u128 scratch;
    __asm__("" : "=m"(scratch));
    v4si pair, vector;
    /* matching device: store the VU constant vector directly. */
    register v4sf unit asm("vf0");

    func_001EF084(self, func_003705AC());
    M2C_FIELD(self, u32 **, 0) = &D_006AD570;
    M2C_FIELD(self, Record *, 0x1C) = *src;
    const int level = 255;
    /* matching device: keep the paired float stores together after setting up the receiver and level. */
    __asm__("swc1 %2,%0\n\tswc1 %2,%1"
            : "=m"(M2C_FIELD(self, f32 *, 0x100)), "=m"(M2C_FIELD(self, f32 *, 0x104))
            : "f"(0.0f), "r"(self), "r"(level)
            : "memory");
    M2C_FIELD(self, s16 *, 0x18) = id;
    M2C_FIELD(self, s32 *, 0xB4) = 0;
    M2C_FIELD(self, s32 *, 0xB8) = 0;
    M2C_FIELD(self, s32 *, 0xBC) = 0;
    M2C_FIELD(self, s32 *, 0x130) = 0;
    M2C_FIELD(self, s32 *, 0x110) = level;
    M2C_FIELD(self, s8 *, 0x10C) = 1;
    func_001EF708(self, D_006DB780);
    M2C_FIELD(self, s32 *, 0xAC) = level;
    M2C_FIELD(self, s8 *, 0xFC) = 1;
    M2C_FIELD(self, s32 *, 0x14) = 0;
    /* matching device: duplicate the float bits in both pairs. */
    __asm__("ppacw %0,%1,%1" : "=r"(pair) : "r"(1.0f));
    vector = __builtin_mips5900_ppacw(pair, pair);
    M2C_FIELD(self, v4si *, 0xD0) = vector;
    /* matching device: keep the packed vector live between its two stores. */
    __asm__("" : "+r"(vector));
    M2C_FIELD(self, s8 *, 0xA8) = 0;
    M2C_FIELD(self, f32 *, 0xB0) = 1.0f;
    M2C_FIELD(self, f32 *, 0xF0) = 1.0f;
    M2C_FIELD(self, f32 *, 0x134) = 16.0f;
    M2C_FIELD(self, v4si *, 0xE0) = vector;
    M2C_FIELD(self, s8 *, 0xC0) = 0;
    M2C_FIELD(self, s8 *, 0xF4) = 0;
    M2C_FIELD(self, s32 *, 0x108) = 0;
    M2C_FIELD(self, v4sf *, 0x120) = unit;

    if (M2C_FIELD(self, void **, 0x98)) {
        item = _Znwj(4);
        func_001ECDEC(item, M2C_FIELD(self, void **, 0x98));
        M2C_FIELD(self, void **, 0xF8) = item;
        M2C_FIELD((void *)func_001ECD78(item), s32 *, 0x20) = M2C_FIELD(self, s32 *, 0x3C);
    } else {
        M2C_FIELD(self, void **, 0xF8) = NULL;
    }
}
#endif
