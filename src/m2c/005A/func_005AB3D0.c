#include "common.h"
#include "m2c_macros.h"

/* The two calls to the name constructor use distinct buffers and share the parameter block. */
typedef struct {
    u8 first[0x30];
    f32 params[4];
    u8 second[0x30];
} Names;
typedef struct { s32 first, second; } State;
typedef struct Random Random;
extern Random D_00698E48;
extern const State D_00710BD8;
extern const char D_00710BE0[];

void func_0031ADC4(void *, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
void func_0033E2AC(void *, s32);
void *func_00344DA0(void *);
void func_00345570(void *, f32);
s32 func_00350F54(s32, s32, void *);
s32 func_00351218(void *);
f32 func_0036F548(void *, f32, f32);

#ifdef VERSION_SCPS_15096
typedef float Vec __attribute__((vector_size(16)));

/* A random number between two bounds out of the VU random register: its next value is in 1..2.
 * matching device: this folder does not give the compiler VU registers, so each use names the one it takes. */
#define RANDOM_RANGE(low, high, reg) __extension__ ({ \
    register Vec v asm(reg); \
    register Vec unit asm("vf0"); \
    f32 x; \
    asm volatile("vrnext.x %0,R" : "=j"(v)); \
    v = __builtin_mips5900_vsubbc(1, v, unit, 8, v); \
    /* The low word of the vector as a float. */ \
    asm("sll %0,%1,0" : "=r"(x) : "r"(v)); \
    x * ((high) - (low)) + (low); \
})
#endif

void func_005AB3D0(void *self)
{
    Names names __attribute__((aligned(16)));
    void *body = M2C_FIELD(self, void **, 0x20);
    M2C_FIELD(body, s32 *, 0x48C) = 0x20;
    M2C_FIELD(body, s32 *, 0x840) = 0x22;
    func_0033E2AC(body, 4);
    func_00345570(body, M2C_FIELD(self, f32 *, 0x34));
    f32 value = M2C_FIELD(self, f32 *, 0x38);
    u8 randomize = M2C_FIELD(self, u8 *, 0x3C);
    /* matching device: read the flag and value before the first body update. */
    __asm__("" : : "f"(value), "r"(randomize));
    M2C_FIELD(body, f32 *, 0x24C) = value;
    M2C_FIELD(body, f32 *, 0x254) = value;
    M2C_FIELD(body, f32 *, 0x250) = value;
    M2C_FIELD(body, s32 *, 0x244) = 0;
    M2C_FIELD(body, s32 *, 0x240) = 0;

    void *result;
    if (randomize) {
#ifdef VERSION_SCPS_15096
        s32 end = (s32)RANDOM_RANGE(22.0f, 36.0f, "vf1");
        f32 rate = RANDOM_RANGE(0.1f, 0.4f, "vf2");
        s32 start = (s32)RANDOM_RANGE(14.0f, 24.0f, "vf1");
#else
        s32 end = (s32)func_0036F548(&D_00698E48, 22.0f, 36.0f);
        f32 rate = func_0036F548(&D_00698E48, 0.1f, 0.4f);
        s32 start = (s32)func_0036F548(&D_00698E48, 14.0f, 24.0f);
#endif
        func_0031ADC4(names.params, rate, (f32)end);
        func_00350F54((s32)names.first, (s32)D_00710BE0, names.params);
        result = func_0031AF8C(func_00344DA0(body), names.first, start, 1.0f);
    } else {
        /* matching device: keep the shared parameter address in s0. */
        register f32 *range asm("s0") = names.params;
        u8 *name = names.second;
        func_0031ADC4(range, 1.0f, 17.0f);
        /* matching device: retain the range address across initialization. */
        __asm__("" : "+r"(range));
        func_00350F54((s32)name, (s32)D_00710BE0, range);
        result = func_0031AF8C(func_00344DA0(body), name, 0, 1.0f);
    }
    /* matching device: set up the receiver before enabling the result. */
    register void *out asm("a0") = self;
    M2C_FIELD(M2C_FIELD(result, void **, 0x140), s32 *, 0x40) = 1;
    /* matching device: release t7 for the handler address. */
    __asm__ volatile("" : : : "t7");
    M2C_FIELD(self, State *, 0x2C) = D_00710BD8;
    func_00351218(out);
}
