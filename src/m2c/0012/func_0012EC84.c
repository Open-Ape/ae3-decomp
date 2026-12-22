#include "cinema_state.h"
#include "m2c_macros.h"

void func_00125E90(void *, s32);
void func_00125EC8(void *);
void func_00125F60(void *, s32, const char *, s32, f32);
void func_0013296C(CinemaState *, void (*)(void));
void func_0012F2C4(void);
s32 *func_001524C0(void *, s32);
void func_00152638(void *);
s32 func_00152F58(void *);
int func_0015418C(void *);
void *func_0038AA78(void *, s32);
M2C_UNK **func_00497C90(s32);

extern M2C_UNK D_00699D38;
extern char D_006C74C8[];
extern char D_006C74D8[];
extern char D_006C74E8[];
extern char D_006C74F8[];
extern char D_006C7508[];
extern char D_006C7518[];
extern char D_006C7528[];
extern char D_006C7538[];
extern char D_006C7548[];
extern char D_006C7558[];
extern char D_006C7568[];
extern char D_006C7578[];
extern char D_006C7588[];
extern char D_006C7598[];
extern void *D_0072F338;
extern s32 D_0072F33C;
extern s32 D_0072F350;
extern s32 D_0072F354;
extern s32 D_0072F358;
extern s32 D_0072F35C;
extern s32 D_0072F360;
extern u8 D_0072F364;

void func_0012EC84(void)
{
    if (start(cinema())) {
        /* matching device: retain the order of the two initialization stores. */
        *(volatile s32 *)&D_0072F33C = 0;
        *(volatile s32 *)&D_0072F350 = -1;
        D_0072F354 = M2C_FIELD(func_001524C0(D_0072F338, 9), s32 *, 0x24);
        D_0072F358 = M2C_FIELD(func_001524C0(D_0072F338, 1), s32 *, 0x24);
        D_0072F35C = func_0015418C(D_0072F338);
        D_0072F360 = (s32) M2C_FIELD(D_0072F338, _Bool *, 0x17C);
        D_0072F364 = 1;
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (func_0038AA78(&D_00699D38, 0) == (void *)0xA) {
            func_00125EC8(func_00497C90(0));
        } else {
            D_0072F33C = func_00152F58(D_0072F338);
        }
    }
    if (in_phase(cinema(), 2)) {
        s32 index;
        D_0072F364 = 0;
        index = M2C_FIELD(D_0072F338, s32 *, 0x16C);
        if (D_0072F350 != index) {
            D_0072F364 = 1;
        }
        D_0072F350 = M2C_FIELD(D_0072F338, s32 *, 0x16C);
        if (D_0072F354 != M2C_FIELD(func_001524C0(D_0072F338, 9), s32 *, 0x24)) {
            D_0072F364 = 1;
        }
        D_0072F354 = M2C_FIELD(func_001524C0(D_0072F338, 9), s32 *, 0x24);
        if (D_0072F358 != M2C_FIELD(func_001524C0(D_0072F338, 1), s32 *, 0x24)) {
            D_0072F364 = 1;
        }
        D_0072F358 = M2C_FIELD(func_001524C0(D_0072F338, 1), s32 *, 0x24);
        if (D_0072F35C != func_0015418C(D_0072F338)) {
            D_0072F364 = 1;
        }
        D_0072F35C = func_0015418C(D_0072F338);
        if (D_0072F360 != M2C_FIELD(D_0072F338, _Bool *, 0x17C)) {
            D_0072F364 = 1;
        }
        D_0072F360 = (s32) M2C_FIELD(D_0072F338, _Bool *, 0x17C);
        if (D_0072F364 != 0) {
            s32 offset;
            if (M2C_FIELD(D_0072F338, _Bool *, 0x17C)) {
                func_00125E90(func_00497C90(0), 4);
            } else {
                func_00125E90(func_00497C90(0), 6);
            }
            offset = M2C_FIELD(D_0072F338, s32 *, 0x16C) * 4;
            switch (M2C_FIELD((D_0072F338 + offset), u32 *, 0x144)) {
            case 9:
                if (M2C_FIELD(func_001524C0(D_0072F338, 9), s32 *, 0x24) == 0) {
                    func_00125F60(func_00497C90(0), 2, D_006C74C8, 0, -1.0f);
                } else {
                    func_00125F60(func_00497C90(0), 2, D_006C74D8, 0, -1.0f);
                }
                break;
            case 1:
                if (M2C_FIELD(func_001524C0(D_0072F338, 1), s32 *, 0x24) == 0) {
                    func_00125F60(func_00497C90(0), 2, D_006C74F8, 0, -1.0f);
                } else {
                    func_00125F60(func_00497C90(0), 2, D_006C7508, 0, -1.0f);
                }
                break;
            case 2:
                if (M2C_FIELD(D_0072F338, _Bool *, 0x17C)) {
                    switch (func_0015418C(D_0072F338)) {
                    case 0:
                        func_00125F60(func_00497C90(0), 2, D_006C7518, 0, -1.0f);
                        break;
                    case 1:
                        func_00125F60(func_00497C90(0), 2, D_006C7538, 0, -1.2f);
                        break;
                    case 2:
                        func_00125F60(func_00497C90(0), 2, D_006C7528, 0, -1.0f);
                        break;
                    }
                } else {
                    func_00125F60(func_00497C90(0), 2, D_006C7548, 0, -2.0f);
                }
                break;
            case 0:
                func_00125F60(func_00497C90(0), 2, D_006C74E8, 0, -2.0f);
                break;
            case 3:
                func_00125F60(func_00497C90(0), 2, D_006C7558, 0, -1.0f);
                break;
            case 4:
                func_00125F60(func_00497C90(0), 2, D_006C7568, 0, -2.0f);
                break;
            case 6:
                func_00125F60(func_00497C90(0), 2, D_006C7578, 0, -2.0f);
                break;
            case 7:
                func_00125F60(func_00497C90(0), 2, D_006C7588, 0, -2.0f);
                break;
            case 8:
                func_00125F60(func_00497C90(0), 2, D_006C7598, 0, -2.0f);
                break;
            }
        }
        func_00152638(D_0072F338);
    }
    if (in_phase(cinema(), 3)) {
        if (D_0072F33C) {
            func_0013296C(cinema(), func_0012F2C4);
        }
    }
}
