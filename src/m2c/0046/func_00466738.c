#include "common.h"
#include "m2c_macros.h"

struct Obj_0010E7F0;
struct Self;
typedef struct { s128 a, b; } Name;
typedef int v4si __attribute__((vector_size(16)));

void func_001043E8(void *, s32, u8);
void func_00104434(void *, s32);
void func_00104470(void *, s32);
void func_00105710(void *, s32, const void *);
s128 func_001063BC(s128);
s128 func_001063EC(s128, s128);
/* The second vector is forwarded in a1 to func_00106E84. */
u128 func_0010670C(u128, u128, f32);
void *func_00107118(s32, void *, void *, void *, s32, s32);
s32 func_001082F4(void);
v4si func_00108548(void);
s32 func_0010AD6C(void *, s32);
void func_0010CD14(void **);
void func_0010CD3C(s32, s32);
void func_0010D080(void *, s128);
_Bool func_0010E7F0(struct Obj_0010E7F0 *, const char *);
void func_0010EFE0(u8 *, const char *);
int func_0010F894(char *);
s32 func_001651E4(void *);
void func_0016525C(u16 *, s32);
void *func_00165518(void *, s128 *, s128, s128);
void Octaword_fromText(Name *, const char *);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_0046884C(struct Self *);
s128 func_00468A8C(void *, f32);

extern const char D_006BCC08[];
extern const char D_006BCD20[];
extern const char D_006BCD48[];
extern const char D_006BCD58[];
extern const char D_006BCE50[];
extern s32 D_006BD4A8;
extern s128 D_0072DDC0;

/* The state, timer and effect handle are inferred from the switch and member calls. */
void func_00466738(void *self)
{
    /* matching device: the handle copy has byte alignment. */
    typedef struct { u8 bytes[4]; } Handle;
    Handle result;
    Name copy, name;
    s128 transform[4];
    f32 value;
    f32 angle;
    /* matching device: keep the delay in f20 until the state change. */
    register f32 delay asm("$f20");
    s128 direction;
    s128 newDirection;
    s32 remaining;
    s32 state;
    void *handle;
    void *control;
    void *nextControl;
    void *lastHandle;
    s128 *destination;

    state = -1;
    delay = 0.5f;
    if ((M2C_FIELD(self, u8 *, 0x78) == 0) && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f)) {
        state = M2C_FIELD(self, s32 *, 0x60);
    }
    switch (state) {
    case 0:
        value = M2C_FIELD(self, f32 *, 0x2A74);
        if (value != 1.0f) {
            /* matching device: keep this duration independent of the saved delay. */
            f32 duration = 0.5f;
            M2C_FIELD(self, f32 *, 0x2A7C) = 1.0f;
            M2C_FIELD(self, f32 *, 0x2A78) = duration;
            M2C_FIELD(self, f32 *, 0x2A80) = (1.0f - value) / duration;
            func_0010AD6C(self + 0x150, 1);
        }
        func_0010EFE0(M2C_FIELD(self, u8 **, 0xE0), D_006BCE50);
        func_00104470(self, 1);
        M2C_FIELD(self, s32 *, 0x2DCC) = 3;
        if (func_001651E4(self + 0x4FC) == 0) {
            Octaword_fromText(&name, D_006BCC08);
            copy = name;
            func_00165518(&result, &copy.a, M2C_FIELD(self, s128 *, 0xF0), func_0044BD3C(0.5f, 0.5f, 0.5f, 0.0f));
            *(Handle *)(self + 0x4FC) = result;
            func_0010CD14(self + 0x20C0);
        }
        M2C_FIELD(self, s8 *, 0x7B) = 0;
        M2C_FIELD(self, s8 *, 0x144) = 1;
        func_0010CD14(self + 0x20C0);
        break;

    case 1:
        destination = self + 0x100;
        if (func_001082F4() != 0) {
            direction = func_001063EC(M2C_FIELD(self, s128 *, 0xF0), (s128)func_00108548());
        } else {
            direction = func_001063BC(M2C_FIELD(self, s128 *, 0xF0));
        }
        *destination = func_0010670C(M2C_FIELD(self, s128 *, 0x100), direction, 0.8f);
        if (func_0010E7F0(M2C_FIELD(self, struct Obj_0010E7F0 **, 0xE0), D_006BCD48) != 0) {
            func_00104470(self, 1);
        }
        break;

    case 2:
        handle = self + 0x4FC;
        func_0010EFE0(M2C_FIELD(self, u8 **, 0xE0), D_006BCD58);
        func_00104470(self, 1);
        M2C_FIELD(self, f32 *, 0x6C) = 0.6f;
        if (func_001651E4(handle) != 0) {
            func_0016525C(handle, 1);
            func_0010CD14(self + 0x2140);
        }
        M2C_FIELD(self, s8 *, 0x144) = 0;
        M2C_FIELD(self, s8 *, 0x7B) = 1;
        func_0010CD14(self + 0x2340);
        break;

    case 3:
        func_0046884C(self);
        func_0010CD14(self + 0x23C0);
        func_0010CD14(self + 0x2940);
        func_0010CD14(func_00107118(0, self + 0x1340, self + 0x1640, self + 0x16C0, 0, 0));
        angle = M2C_FIELD(self, f32 *, 0x148);
        remaining = M2C_FIELD(self, s32 *, 0x2DCC) - 1;
        M2C_FIELD(self, s32 *, 0x2DCC) = remaining;
        if (140.0f <= angle ? 146.0f <= angle : remaining <= 0) {
            func_00104434(self, 8);
            M2C_FIELD(self, s32 *, 0x74) = 0;
            M2C_FIELD(self, u8 *, 0x78) = 1;
        } else {
            func_00104470(self, 1);
            M2C_FIELD(self, f32 *, 0x6C) = delay;
        }
        break;

    case 4:
        control = self + 0xB20;
        func_0010CD14(self + 0x1FC0);
        func_00105710(transform, func_0010F894(M2C_FIELD(self, char **, 0xE0)), &D_006BD4A8);
        func_0010D080(control, transform[3]);
        func_0010CD14(control);
        func_00104470(self, 1);
        M2C_FIELD(self, f32 *, 0x6C) = 0.3f;
        break;

    case 5:
        M2C_FIELD(self, f32 *, 0x2A7C) = 0.0f;
        M2C_FIELD(self, f32 *, 0x2A78) = 0.2f;
        M2C_FIELD(self, f32 *, 0x2A80) = (-M2C_FIELD(self, f32 *, 0x2A74) / 0.2f);
        func_0010AD6C(self + 0x150, 0);
        func_00104470(self, 1);
        M2C_FIELD(self, f32 *, 0x6C) = 0.3f;
        break;

    case 6:
        destination = self + 0x100;
        M2C_FIELD(self, s128 *, 0xF0) = func_00468A8C(self, M2C_FIELD(self, f32 *, 0x2AAC));
        if (func_001082F4() != 0) {
            newDirection = func_001063EC(M2C_FIELD(self, s128 *, 0xF0), (s128)func_00108548());
        } else {
            newDirection = func_001063BC(M2C_FIELD(self, s128 *, 0xF0));
        }
        *destination = newDirection;
        func_0010CD14(self + 0x2040);
        nextControl = self + 0xC00;
        func_00105710(transform, func_0010F894(M2C_FIELD(self, char **, 0xE0)), &D_006BD4A8);
        func_0010D080(nextControl, transform[3]);
        func_0010CD3C((s32)nextControl, 1);
        func_00104470(self, 1);
        M2C_FIELD(self, f32 *, 0x6C) = 0.3f;
        break;

    case 7:
        func_00104434(self, 2);
        M2C_FIELD(self, f32 *, 0x2A7C) = 1.0f;
        M2C_FIELD(self, f32 *, 0x2A78) = 0.22f;
        M2C_FIELD(self, f32 *, 0x2A80) = ((1.0f - M2C_FIELD(self, f32 *, 0x2A74)) / 0.22f);
        func_0010AD6C(self + 0x150, 1);
        M2C_FIELD(self, f32 *, 0x6C) = 0.3f;
        break;

    case 8:
        lastHandle = self + 0x4FC;
        if (func_001651E4(lastHandle) != 0) {
            func_0016525C(lastHandle, 1);
            func_0010CD14(self + 0x2140);
        }
        M2C_FIELD(self, s8 *, 0x7B) = 1;
        M2C_FIELD(self, s8 *, 0x144) = 0;
        func_0010EFE0(M2C_FIELD(self, u8 **, 0xE0), D_006BCD20);
        M2C_FIELD(self, s128 *, 0x2DD0) = D_0072DDC0;
        func_001043E8(self, 3, 1);
        break;
    }
}
