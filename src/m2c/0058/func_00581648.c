#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

static inline s128 SetY(s128 v, f32 y)
{
    s128 low;
    /* matching device: insert the new height before restoring the two high words. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

/* The name occupies two quadwords. The scalar constructor writes the
 * next three floats. Each state record starts with a handler address. */
typedef struct { f32 start, end, rate; } Params;
typedef struct { s128 text[2]; Params params; } Name;
typedef struct { void *first, *second; } State;

void *func_001652F0(u16 *);
void *func_0016533C(u16 *);
void func_001653D0(u16 *);
void *func_00165518(void *, s128 *, s128, s128);
void func_00168AD8(f32, f32);
void func_0031AD78(void *, f32);
void func_0031ADC4(void *, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
s32 func_00323F70(void *);
void func_00332428(void *, s32);
void func_0033E2AC(void *, s32);
void *func_00344DA0(void *);
void *func_00344E88(void *);
s32 func_00350F54(s32, s32, void *);
s32 func_00351218(void *);
void func_00356708(void *, f32, f32);
void Octaword_fromText(void *, const char *);
extern const char D_00709DD0[], D_00709E50[], D_00709E60[];
extern const State D_00709E40, D_00709E48;

s32 func_00581648(void *self)
{
    Name first;
    Params params;
    Name second;
    u16 handle[2];
    s128 key[2];
    Name fallback;
    u8 *body = M2C_FIELD(self, u8 **, 0x20);

    func_0033E2AC(body, 8);
    if (M2C_FIELD(self, u8 *, 0x73)) {
        func_0031ADC4(&params, 3.0f, 28.0f);
        func_00350F54((s32)&first, (s32)D_00709DD0, &params);
        func_0031AD78(&params, 1.0f);
        func_00350F54((s32)&second, (s32)D_00709E50, &params);
        void *node = func_0031AF8C(func_00344DA0(body), &first, 2, 1.0f);
        M2C_FIELD(M2C_FIELD(node, void **, 0x140), s32 *, 0x40) = 1;
        func_0031AF8C(node, &second, 2, 1.0f);

        if (!func_00323F70(M2C_FIELD(body, void **, 4))) {
            Octaword_fromText(key, D_00709E60);
            s128 pos = SetY(M2C_FIELD(body, s128 *, 0x20), M2C_FIELD(body, f32 *, 0x5C));
            s128 size = m2c_ee_vec4_bits(1.0f, 1.0f, 1.0f, 0.0f);
            func_00165518(handle, key, pos, size);
#ifdef VERSION_SCPS_15096
            u16 *slot = (u16 *)((u8 *)self + 0x74);
#else
            u16 *slot = (u16 *)((u8 *)self + 0x76);
#endif
            __builtin_memcpy(slot, handle, sizeof(handle));
            M2C_FIELD(func_001652F0(slot), u8 *, 1) = 1;
            void *effect = func_0016533C(slot);
            M2C_FIELD(effect, s32 *, 0) = 20;
            M2C_FIELD(effect, s32 *, 4) = 0;
            effect = func_0016533C(slot);
            M2C_FIELD(effect, void **, 8) = (u8 *)func_00344E88(body) + 0x30;
            func_001653D0(slot);
            M2C_FIELD(func_001652F0(slot), u16 *, 2) = 0;
            func_00168AD8(1.0f, 0.5f);
        }
        func_00356708(body + 0x10, -1.0f, 0.0f);
    } else {
        func_0031ADC4(&params, 2.5f, 28.0f);
        func_00350F54((s32)&fallback, (s32)D_00709DD0, &params);
        void *node = func_0031AF8C(func_00344DA0(body), &fallback, 2, 1.0f);
        M2C_FIELD(M2C_FIELD(node, void **, 0x140), s32 *, 0x40) = 1;
    }

    func_00332428(body + 0x2E8, 10);
    if (!M2C_FIELD(self, u8 *, 0x73)) {
        M2C_FIELD(self, s32 *, 0x34) = 1;
        M2C_FIELD(self, State *, 0x2C) = D_00709E40;
    } else {
        M2C_FIELD(self, State *, 0x2C) = D_00709E48;
    }
    return func_00351218(self);
}
