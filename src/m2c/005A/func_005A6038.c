#include "common.h"
#include "m2c_macros.h"

/* The name occupies two quadwords. The scalar constructor writes the
 * next three floats. Each state record starts with a handler address. */
typedef struct { f32 start, end, rate; } Params;
typedef struct { s128 text[2]; Params params; } Name;
typedef struct { void *first, *second; } State;

void func_0031ADC4(void *, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
const char *func_0034367C(void *, const char *, s32);
void *func_00344DA0(void *);
s32 func_00350970(void);
s32 func_00350988(void);
s32 func_00350F54(s32, s32, void *);
s32 func_00351218(void *);
extern const State D_00710050;
extern const char D_00710058[];

s32 func_005A6038(void *self)
{
    Name name;
    Params params;
    void *body = M2C_FIELD(self, void **, 0x20);
    s32 special = func_00350988() == 3;

    if (!M2C_FIELD(body, u8 *, 0x47E)) {
        const char *key = func_0034367C(body, D_00710058, -1);
        func_0031ADC4(&params, 1.0f, 1.0f);
        func_00350F54((s32)&name, (s32)key, &params);
        if (special) {
            if (!func_00350970())
                func_0031AF8C(func_00344DA0(body), &name, 0, 0.89f);
            else
                func_0031AF8C(func_00344DA0(body), &name, 5, 1.4f);
        } else {
            f32 rate = func_00350988() == 6 ? 1.2f : 1.0f;
            func_0031AF8C(func_00344DA0(body), &name, 0, rate);
        }
    }
    M2C_FIELD(body, s32 *, 0x840) = 0x16;
    M2C_FIELD(self, State *, 0x2C) = D_00710050;
    M2C_FIELD(self, f32 *, 0x44) = -1.0f;
    return func_00351218(self);
}
