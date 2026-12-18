/* matching device: -Os -G0 --param max-pending-list-length=5 for this instruction order. */
#include "common.h"
#include "m2c_macros.h"

extern char D_006A6A80;
extern char D_006A6AA8;
extern s8 D_0072C828;
extern s8 D_0072C840;
extern s8 D_0072C868;
extern s8 D_0072C878;
extern s8 D_0072C890;
extern s8 D_0072C8C0;
extern s8 D_0072C8E0;
extern s8 D_0072C8E8;
extern void *D_0072C920;
extern void *D_0072C980;
extern void *D_0072CA40;
extern void *D_0072CAF8;
extern void *D_0072CB10;
extern void *D_0072CB18;
extern void *D_0072CB88;
extern void *D_0072CBE0;

/* The embedded entries and fallback tables are inferred from the repeated pointer assignments. */
#define BIND_ENTRY(offset, entry, guard, fallback) \
    do { \
        if (!(guard)) { \
            (fallback) = &D_006A6AA8; \
            (guard) = 1; \
        } \
        void **selected = (entry); \
        if (!(entry)) \
            selected = &(fallback); \
        M2C_FIELD(self, void ***, offset) = selected; \
    } while (0)

s32 func_00174740(void *self, s32 owner)
{
    M2C_FIELD(self, s32 *, 0x3D4) = owner;
    M2C_FIELD(self, s32 *, 0x424) = owner;
    void **a = self + 0x420;
    M2C_FIELD(self, s32 *, 0x434) = owner;
    void **b = self + 0x430;
    M2C_FIELD(self, s32 *, 0x444) = owner;
    void **c = self + 0x440;
    M2C_FIELD(self, s32 *, 0x454) = owner;
    void **d = self + 0x450;
    M2C_FIELD(self, s32 *, 0x464) = owner;
    M2C_FIELD(self, s32 *, 0x474) = owner;
    M2C_FIELD(self, s32 *, 0x484) = owner;
    void **e = self + 0x460;

    BIND_ENTRY(0x34, a, D_0072C840, D_0072CAF8);
    BIND_ENTRY(0x80, b, D_0072C8C0, D_0072CA40);
    BIND_ENTRY(0xC8, c, D_0072C8E8, D_0072CB88);
    BIND_ENTRY(0xF8, d, D_0072C890, D_0072C920);
    BIND_ENTRY(0x1A8, e, D_0072C868, D_0072CB18);
    void **f = self + 0x470;
    BIND_ENTRY(0x1D8, f, D_0072C828, D_0072C980);
    void **g = self + 0x480;
    BIND_ENTRY(0x218, g, D_0072C878, D_0072CBE0);

    M2C_FIELD(self, void **, 0x2C8) = self + 0x490;
    M2C_FIELD(self, s32 *, 0x214) = M2C_FIELD(M2C_FIELD(self, void **, 8), s32 *, 0x14);
    M2C_FIELD(self, void **, 0x348) = self + 0x4A0;
    M2C_FIELD(self, s32 *, 0x494) = owner;
    M2C_FIELD(self, s32 *, 0x4A4) = owner;
    void **entry = self + 0x3E0;
    if (!D_0072C8E0) {
        D_0072CB10 = &D_006A6A80;
        D_0072C8E0 = 1;
    }
    void **selected = entry;
    if (!entry)
        selected = &D_0072CB10;

    /* matching device: reload the state after the guard test. */
    void *state = M2C_FIELD(self, void *volatile *, 8);
    /* matching device: form the two addresses in t4 and t5 and use t7 for the link. */
    register void *inner asm("t4") = self + 0x5A8;
    register void *outer asm("t5") = self + 0x5B4;
    register void *link asm("t7");
    s32 value;
    /* matching device: store the owner before loading the link. */
    asm volatile("sw %1,%0" : "=m"(M2C_FIELD(self, s32 *, 0x648)) : "r"(owner));
    link = M2C_FIELD(state, void **, 0x4C);
    /* matching device: keep the selection store adjacent to the state load. */
    asm("sw %2,%1\n\tlw %0,%3"
        : "=r"(value), "=m"(M2C_FIELD(self, void ***, 0x38))
        : "r"(selected), "m"(M2C_FIELD(state, s32 *, 0x14)));
    M2C_FIELD(link, void **, 0x14C) = outer;
    M2C_FIELD(self, void **, 0x5A0) = inner;
    M2C_FIELD(self, s32 *, 0x5C0) = value;
    M2C_FIELD(self, s32 *, 0x5BC) = owner;
    M2C_FIELD(self, s32 *, 0x5B0) = owner;
    return 0;
}
