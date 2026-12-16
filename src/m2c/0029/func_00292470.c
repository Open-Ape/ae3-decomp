#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;

int func_002B803C(char *);
M2C_UNK func_002B81CC(char *, s32);
s32 func_00362178(const Name *);
void func_0038BE60(void *, s32);
void func_0038D9CC(void *, s32);
void func_0038DBF8(void *, f32, u8);
void func_00528290(void *, s32, f32);
void func_00528454(void *, f32);
void func_005293EC(void *);
M2C_UNK func_005294DC(void *, s32, s32);
void func_0052967C(void *, f32);
u32 func_005299C4(void *);

extern u8 D_00635548;
extern s32 D_006496FC;
extern u8 D_00649910[];
extern M2C_UNK D_00692010;
extern u8 D_00692014;
extern s32 D_00692018;
extern void **D_00692020;
extern void *D_00692024;
extern void *D_00692028;
extern void **D_0069202C;
extern char *D_006A331C;
extern Name D_006EFEA0;
extern Name D_006EFEC0;
extern Name D_006EFEE0;
extern Name D_006EFF00;
extern f32 D_0073FDB0[8];
extern f32 D_0073FDD8;
extern f32 D_0073FDDC;
extern f32 D_0073FDE0;
extern u32 D_0073FDE4;
void func_002922F4(void);

static inline s32 pressed(s32 mask)
{
    return (D_006496FC & mask) != 0;
}

void func_00292470(void)
{
    Name name;
    f32 *active;
    f32 *inactive;
    f32 value;
    f32 otherValue;
    f32 scale;
    f32 raised;
    f32 lowered;
    void **menu;
    void **panel;
    s32 i;
    s32 slot;
    s32 state;
    u32 selection;

    if (D_00692014 == 0) {
        M2C_FIELD(D_00692024, s32 *, 4) = 0;
        M2C_FIELD(D_00692024, s32 *, 0x10) = 0;
        func_005293EC(D_00692028);
        menu = D_0069202C;
        func_0038D9CC(*menu, 4);
        f32 zero = 0.0f;
        M2C_FIELD(menu, f32 *, 8) = zero;
        M2C_FIELD(menu, f32 *, 4) = zero;
        slot = 0;
        D_0073FDE4 = func_005299C4(D_0069202C);
        do {
            D_0073FDB0[slot++] = 0.0f;
        } while (slot < 8);
        D_0073FDD8 = 0.001f;
        D_0073FDDC = 0.001f;
        D_0073FDE0 = 1.0f;
        if (func_002B803C(D_006A331C) != 0) {
            func_002B81CC(D_006A331C, 1);
        }
        D_00692014 = 1;
    }
    func_00528454(D_00692024, 1.0f);
    scale = D_0073FDD8;
    panel = D_00692020;
    func_0038D9CC(*panel, 8);
    func_0038DBF8(*panel, scale, 0);
    if (D_00635548 == 0) {
        /* matching device: keep the first product in f1 across the second scale load. */
        register f32 left asm("$f1") = D_0073FDD8 * 1.24f;
        f32 right = D_0073FDDC;
        f32 rate = 1.86f;
        /* matching device: interleave the first clamp and the second multiply. */
        __asm__("min.s %0,%2,%0\n\tmul.s %1,%1,%3" : "+f"(left), "+f"(right) : "f"(1.0f), "f"(rate));
        D_0073FDD8 = left;
        /* matching device: clamp the second value after the first store. */
        __asm__("min.s %0,%1,%0" : "+f"(right) : "f"(1.0f), "m"(D_0073FDD8));
        D_0073FDDC = right;
    }
    selection = func_005299C4(D_0069202C);
    if (D_0073FDE4 != selection) {
        name = D_006EFEA0;
        func_00362178(&name);
    }
    D_0073FDE4 = selection;
    i = 0;
    do {
        if (D_00635548 == 0) {
            if (i == selection) {
                /* matching device: retain the loop index as the call argument. */
                __asm__ volatile ("" : : "r"(i));
                raised = 1.0f;
                active = &D_0073FDB0[selection];
                value = *active;
                if (!(value >= 1.0f)) {
                    raised = value + 0.1f;
                }
                *active = raised;
                func_005294DC(D_00692028, i, 1);
            } else {
                lowered = 0.0f;
                inactive = &D_0073FDB0[i];
                otherValue = *inactive;
                if (!(otherValue <= 0.0f)) {
                    lowered = otherValue - 0.1f;
                }
                *inactive = lowered;
                func_005294DC(D_00692028, i, 0);
            }
        }
        if (i != 0) {
            func_00528290(D_00692020, i, D_0073FDB0[i]);
        }
        i += 1;
    } while (i < 8);
    func_0052967C(D_00692028, 1.0f);
    if (D_00635548 == 0) {
        if (selection == -1U) {
            if (D_0073FDE0 >= 1.0f) {
                D_0073FDE0 = 1.0f;
            } else {
                D_0073FDE0 += 0.1f;
            }
        } else if (D_0073FDE0 <= 0.0f) {
            D_0073FDE0 = 0.0f;
        } else {
            D_0073FDE0 -= 0.1f;
        }
    }
    f32 fade = D_0073FDE0;
    func_0038DBF8(*D_0069202C, fade, 0);
    if (D_00635548 == 0) {
        if ((pressed(0x200) | pressed(0x80) | pressed(0x8000)) != 0) {
            name = D_006EFEC0;
            func_00362178(&name);
            switch (selection) {
            case 0:
                D_00692018 = 0;
                func_0038BE60(&D_00692010, (s32)&func_002922F4);
                break;
            case 1:
                state = 5;
set_state:
                D_00692018 = state;
                break;
            case 2:
                state = 6;
                goto set_state;
            case 3:
                state = 7;
                goto set_state;
            case 4:
                state = 1;
                goto set_state;
            case 5:
                state = 2;
                goto set_state;
            case 6:
                state = 3;
                goto set_state;
            case 7:
                state = 4;
                goto set_state;
            default:
                D_00692018 = 0;
                break;
            }
            u8 *table = D_00649910;
            s32 offset = D_00692018 * 4;
            /* matching device: keep the field displacement separate from the table base. */
            __asm__("" : "+r"(table));
            if (M2C_FIELD(table + offset, s32 *, 0x1C) != 2) {
                name = D_006EFEE0;
                func_00362178(&name);
            } else {
                goto leave;
            }
        } else if ((pressed(0x100) | pressed(0x40)) != 0) {
            name = D_006EFF00;
            func_00362178(&name);
            D_00692018 = 0;
leave:
            func_0038BE60(&D_00692010, (s32)&func_002922F4);
        }
    }
}
