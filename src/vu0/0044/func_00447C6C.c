#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
void func_00105618(void);
void func_00105634(void);
_Bool func_00108AB8(void);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010B1F0(s32);
void func_0010BC58(void);
void func_0010BCD0(void);
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_0010CD9C(void *);
void func_0010EFE0(void *, const char *);
void func_0020AD90(s32 *, s32, s32, s32, s32);
void entities_killKinds(s32);
void func_0026CDE0(f32);
void func_0026CE64(f32);
extern const char D_006B8420[];

/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
typedef float Vec __attribute__((vector_size(16)));

/* The state controller starts at zero in Japan. The later parts also
 * lose 0x20 bytes between the facing vector and the extra models. */
#ifdef VERSION_SCPS_15096
#define PART(offset) (p + ((offset) < 0x210 ? (offset) - 0x10 : (offset) - 0x30))
#else
#define PART(offset) (p + (offset))
#endif
#define FIELD(type, offset) M2C_FIELD(PART(offset), type *, 0)

/* State and fade fields are inferred from the timer tests and paired stores. */
void func_00447C6C(u8 *p)
{
    int state = -1;
    if (!FIELD(u8, 0x88) && !(FIELD(f32, 0x7C) > 0.0f))
        state = FIELD(s32, 0x70);

    switch (state) {
    case -1:
        break;
    case 0: {
        if (!func_00108AB8()) {
            func_001043E8(PART(0x10), 0, 1);
            break;
        }
        f32 duration = 1.5f;
        u8 *part = PART(0x1CE0);
        func_0010CD9C(PART(0x1740));
        func_0010CD9C(PART(0x17C0));
        func_0010CD14(PART(0xF10));
        func_0010CD14(PART(0xB90));
        func_0010CD64(PART(0x11C0), 2.0f);
        FIELD(s32, 0x2140) = 0;
        func_00104470(PART(0x10), 1);
        func_0010EFE0(FIELD(void *, 0xF0), D_006B8420);
        func_0010EFE0(FIELD(void *, 0x210), D_006B8420);
        func_0010EFE0(FIELD(void *, 0x214), D_006B8420);

        f32 time = 0.5f;
        /* matching device: use $f3 for the shared fade value. */
        register f32 zero asm("$f3") = 0.0f;
        /* matching device: retain both operands before the first division. */
        __asm__("" : "+f"(time), "+f"(zero));
        /* matching device: retain the order of the fade stores. */
        FIELD(volatile f32, 0x1BC8) = time;
        FIELD(f32, 0x1BCC) = zero;
        FIELD(volatile f32, 0x1BE0) = zero;
        FIELD(f32, 0x1BD0) = -FIELD(f32, 0x1BC4) / time;
        FIELD(f32, 0x1BDC) = time;
        FIELD(f32, 0x1BE4) = -FIELD(f32, 0x1BD8) / time;

        func_0010A744(part, 0);
        func_0010A73C(part, 0);
        func_0010CD64(PART(0x16C0), 8.0f);

        Vec v = FIELD(Vec, 0x110);
        Vec next = __builtin_mips5900_vmulf(15, v, 15.0f, v);
        FIELD(f32, 0x1D20) = duration;
        Vec diff = __builtin_mips5900_vsub(15, next, FIELD(Vec, 0x1D10), next);
        FIELD(Vec, 0x1D30) = next;
        FIELD(Vec, 0x1D40) = __builtin_mips5900_vmulf(15, diff, 0.66666662693f, diff);

        func_0010B1F0(0);
        func_00105618();
        func_0026CDE0(1.3f);
        func_0010BCD0();
        FIELD(f32, 0x7C) = duration;
        break;
    }

    case 1: {
        int args[4];
        Vec v = FIELD(Vec, 0x110);
        FIELD(s32, 0x1D20) = 0;
        FIELD(Vec, 0x1D10) = __builtin_mips5900_vmulf(15, v, 15.0f, v);
        func_0026CE64(0.5f);
        func_0010BC58();
        func_0020AD90(args, 4, 0, 0, 0);
        entities_killKinds(args[0]);
        func_00104470(PART(0x10), 1);
        break;
    }

    case 2:
        func_00105634();
        break;
    }
}
