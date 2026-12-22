#include "common.h"
#include "m2c_macros.h"

/* Layout inferred from the descriptor calls and state updates. */
typedef struct { f32 start, end, rate; } Params;
typedef struct { s128 text[2]; Params params; } Name;
typedef struct { void *first, *second; } State;

void func_0031AD24(void *);
void func_0031ADC4(void *, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
const char *func_0034367C(void *, const char *, s32);
void *func_00344D90(void *);
void *func_00344DA0(void *);
s32 func_00350970(void);
s32 func_00350D5C(void *, const char *, void *);
s32 func_00350F54(s32, s32, void *);
s32 func_00351218(void *);
extern const State D_0070FF98;
extern const char D_0070FFA0[], D_0070FFB0[], D_0070FFB8[];
extern const f32 D_00710190[];
extern f32 D_00697000, D_00697004, D_0069700C;

void func_005A591C(void *self)
{
    Name name;
    Params params;
    Name fallback;
    Params other;
    void *body = M2C_FIELD(self, void **, 0x20);
    /* Declared before the branch, so that the sum below is formed in the table's register. */
    const u8 *table = (const u8 *)D_00710190;
    M2C_FIELD(body, s32 *, 0x840) = 0x11;
    const char *key = M2C_FIELD(body, u8 *, 0x47E) ? D_0070FFA0 : D_0070FFB8;
    func_0031AD24(&name.params);
    const char *text = func_0034367C(body, key, -1);
    func_0031ADC4(&params, 1.0f, 1.0f);
    if (func_00350D5C(&name, text, &params)) {
        /* matching device: one more write of $f13 after the first descriptor call, so the scheduler
         * loads that call's second float argument before the first. */
        __asm__("" : : : "$f13");
        func_0031AF8C(func_00344DA0(body), &name, 20, 1.0f);
    } else {
        const char *backup = func_0034367C(body, D_0070FFB0, -1);
        Name *alt = &fallback;
        func_0031ADC4(&other, 1.0f, 1.0f);
        func_00350F54((s32)alt, (s32)backup, &other);
        func_0031AF8C(func_00344DA0(body), alt, 20, 1.0f);
    }

    void *actor = M2C_FIELD(self, void **, 0x20);
    s32 index = func_00350970() * 63 + M2C_FIELD(actor, s32 *, 0x844);
    s32 offset = index * 4;
    f32 value = *(const f32 *)(table + offset + 0x4C);
    void *model = M2C_FIELD(func_00344D90(actor), void **, 8);
    void *track = M2C_FIELD(model, void **, 0x148);
#ifdef VERSION_SCPS_15096
    M2C_FIELD(self, s32 *, 0x2C) = (s32)D_0070FF98.first;
    M2C_FIELD(track, f32 *, 0x30) = value * D_00697000 / D_0069700C;
    M2C_FIELD(self, s32 *, 0x30) = (s32)D_0070FF98.second;
    M2C_FIELD(body, f32 *, 0x898) = 0.0f;
#else
    M2C_FIELD(track, f32 *, 0x30) = value * D_00697004;
    M2C_FIELD(body, f32 *, 0x898) = 0.0f;
    M2C_FIELD(self, State *, 0x2C) = D_0070FF98;
#endif
    M2C_FIELD(self, f32 *, 0x44) = -1.0f;
    func_00351218(self);
}
