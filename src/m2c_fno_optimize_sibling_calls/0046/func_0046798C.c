#include "m2c_ee_packed.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
void func_00105378(void *);
void func_00105710(void *, s32, const void *);
void func_00107B3C(void *, const void *, const void *);
void func_00107FC0(void *);
void func_00108990(s32 *, f32);
void func_0010B1F0(s32);
void func_0010BCD0(void);
void func_0010CD14(void *);
void func_0010CD3C(void *, s32);
void func_0010CD64(void *, f32);
void func_0010CD9C(void *);
void func_0010D080(void *, s128);
void func_0010EFE0(void *, const void *);
int func_0010F894(void *);
s32 func_001651E4(void *);
void func_0016525C(void *, s32);
void *func_00165518(void *, s128 *, s128, s128);
void func_00207F90(void *);
typedef struct { s128 a, b; } Name;
Name func_0035AB88(const char *);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_00462C7C(void *, s32);
s32 func_00468528(void *);
extern s32 D_006BCC08;
extern s32 D_006BD1A0;
extern s32 D_006BD2F8;
extern s32 D_006BD4A8;
extern s32 D_006BDD60;
extern s32 D_006BDDA8;
extern s32 D_006BDDC0;

/* State and control fields are inferred from the switch and the repeated calls. */
/* matching device: -fno-optimize-sibling-calls keeps the exit calls in the common return path. */
void func_0046798C(void *self)
{
    typedef struct { u8 bytes[4]; } Handle;
    Handle result;
    Name copy, name;
    s128 transform[4];
    s128 zeros;
    s32 state;
    void *control;
    void *handle;
    void *effect;

    state = -1;
    if ((M2C_FIELD(self, u8 *, 0x78) == 0) && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f)) {
        state = M2C_FIELD(self, s32 *, 0x60);
    }
    switch (state) {
    case 0:
        func_00104470(self, 1);
        M2C_FIELD(self, s128 *, 0xF0) = m2c_ee_vec4_bits(0.0f, 13.0f, -250.0f, 0.0f);
        if (func_001651E4(self + 0x4FC) == 0) {
            name = func_0035AB88((const char *)&D_006BCC08);
            copy = name;
            func_00165518(&result, &copy.a, M2C_FIELD(self, s128 *, 0xF0), func_0044BD3C(0.5f, 0.5f, 0.5f, 0));
            *(Handle *)(self + 0x4FC) = result;
            func_0010CD14(self + 0x20C0);
        }
        M2C_FIELD(self, _Bool *, 0x7B) = 0;
        M2C_FIELD(self, _Bool *, 0x144) = 1;
        func_0010CD14(self + 0x20C0);
        break;
    case -1:
        break;
    case 1:
        control = self + 0xC00;
        handle = self + 0x4FC;
        void *out = (void *)func_0010F894(M2C_FIELD(self, void **, 0xE0));
        /* matching device: prepare the zero lane immediately before setting the byte flag. */
        register s32 zero asm("t6");
        /* matching device: supply the flag in t5 alongside the zero in t6. */
        register s32 flag asm("t5") = 1;
        __asm__("move %0,$0\n\tsb %2,48(%1)" : "=&r"(zero) : "r"(out), "r"(flag) : "memory");
        zeros = m2c_ee_ppacw_bits(zero, zero);
        M2C_FIELD(self, s128 *, 0x130) = m2c_ee_ppacw(zeros, zeros);
        M2C_FIELD(self, s128 *, 0x100) = m2c_ee_ppacw_bits(m2c_ee_ppacw_bits(zero, 1.0f), zeros);
        /* matching device: finish both vector stores before advancing the state. */
        __asm__ volatile ("");
        func_00104470(self, 1);
        M2C_FIELD(self, _Bool *, 0x78) = 1U;
        M2C_FIELD(self, s32 *, 0x74) = 0;
        func_00105710(transform, func_0010F894(M2C_FIELD(self, void **, 0xE0)), &D_006BD4A8);
        func_0010D080(control, transform[3]);
        func_0010CD3C(control, 1);
        if (func_001651E4(handle) != 0) {
            func_0016525C(handle, 1);
            func_0010CD14(self + 0x2140);
        }
        M2C_FIELD(self, _Bool *, 0x7B) = 0;
        M2C_FIELD(self, _Bool *, 0x144) = 0;
        M2C_FIELD(self, f32 *, 0x2A7C) = 1.0f;
        M2C_FIELD(self, f32 *, 0x2A78) = 0.2f;
        M2C_FIELD(self, f32 *, 0x2A80) = (f32) ((1.0f - M2C_FIELD(self, f32 *, 0x2A74)) / 0.2f);
        break;
    case 2:
        func_0010EFE0(M2C_FIELD(self, void **, 0xE0), &D_006BD1A0);
        func_0010CD14(self + 0x6C0);
        func_0010CD14(self + 0x500);
        func_0010CD14(self + 0x5E0);
        func_0010CD64(self + 0x27C0, 0.1f);
        func_00462C7C(self, 0);
        func_00104470(self, 1);
        M2C_FIELD(self, f32 *, 0x6C) = 0.5f;
        func_0010CD14(self + 0x1BC0);
        func_0010CD14(self + 0x21C0);
        func_0010BCD0();
        effect = _Znwj(0xF0);
        func_00107B3C(effect, &D_006BDDA8, &D_006BDDC0);
        M2C_FIELD(self, void **, 0x470) = effect;
        func_00207F90(self + 0x410);
        func_00108990(&D_006BDD60, 0.5f);
        func_0010B1F0(0);
        func_001043E8(M2C_FIELD(self, void **, 0x404), 2, 1);
        break;
    case 3:
        func_00462C7C(self, 1);
        func_0010CD64(self + 0x2540, 3.5f);
        func_00104470(self, 1);
        break;
    case 4:
        if (M2C_FIELD(M2C_FIELD(self, void **, 0x470), u8 *, 0xD4) != 0) {
            func_00105378(self + 0x410);
            func_00107FC0(M2C_FIELD(self, void **, 0x470));
            func_00104470(self, 1);
            func_00108990(&D_006BD2F8, 0.5f);
            func_0010B1F0(1);
        }
        break;
    case 5:
        func_0010CD9C(self + 0x6C0);
        M2C_FIELD(self, _Bool *, 0x145) = 1;
        M2C_FIELD(self, _Bool *, 0x7B) = 1;
        func_001043E8(self, 0xA, 1);
        func_001043E8(self, func_00468528(self), 1);
        break;
    }
}
