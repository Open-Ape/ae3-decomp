/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for instruction scheduling and register allocation. */
#include "cinema_state.h"

typedef float v4sf __attribute__((vector_size(16)));

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 unk8;
} GroupData;

typedef struct {
    GroupData *data;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Group;

typedef struct {
    u128 *value;
    s32 axis;
} Component;

typedef union {
    f32 value;
    s32 bits;
} Value;

extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_00115884(void *, u128);
extern void func_001158B8(void *, u128);
extern s32 func_00146F04(s32);
extern void func_0038D280(Group *);
extern void func_0038D2DC(Group *, void *);
extern void func_0038D610(Group *, s32);
extern void func_0038D9CC(Group *, s32);
extern void func_0038DA5C(Group *, s32);
extern void func_0038DAC8(Group *, s32, u32);
extern void func_0038DBF8(Group *, f32, u8);
extern s32 func_0038E4BC(Group *, char *);
extern void func_0038F5D4(Group *, s32, f32);
extern void *func_0038FCC4(void *, char *, char *, char *);
extern u128 func_0044BD80(u128, s32, f32);
extern void func_00146AEC(void);

extern s8 D_00633428[];
extern void *D_006A3320;
extern void *D_006A5AA0;
extern char D_006CA848[], D_006CA860[], D_006CA868[], D_006CA878[], D_006CA888[], D_006CA898[], D_006CA8A8[],
    D_006CA8B8[], D_006CA8C8[];
extern u128 D_00730990;
extern u128 D_007309A0;
extern Group *D_007309B0;
extern f32 D_007309B4;
extern Value D_007309B8;
extern f32 D_007309BC;
extern s32 D_007309C0;
extern s32 D_007309C4;
extern s32 D_007309C8[2];
extern s32 D_007309D0[2];
extern s32 D_007309F8;
extern s32 D_007309FC;
extern f32 D_00730A00;
extern f32 D_00730A04;

static inline v4sf Lerp(v4sf from, v4sf to, f32 t) {
    v4sf d = __builtin_mips5900_vsub(15, to, from, from);
    d = __builtin_mips5900_vmulf(15, d, t, d);
    return __builtin_mips5900_vadd(15, from, d, d);
}

static inline Group *NewGroup(void) {
    Group *g = _Znwj(sizeof(Group));
    g->data = 0;
    g->unk8 = 0;
    g->unk4 = 0;
    g->unkC = 0;
    g->unk10 = 0;
    g->unk14 = 0;
    return g;
}

static inline void *Loader(void) {
    if (!D_006A3320) {
        D_006A3320 = _Znwj(1);
    }
    return D_006A3320;
}

void func_00146590(void) {
    if (start(cinema())) {
        Group *g = NewGroup();
        f32 zero;
        f32 width;

        D_007309B0 = g;
        func_0038D2DC(g, func_0038FCC4(Loader(), D_006CA868, D_006CA848, D_006CA860));
        func_0038D610(g, 0x10);
        func_0038DA5C(D_007309B0, 0xC);
        func_0038D280(D_007309B0);
        D_007309C0 = func_0038E4BC(D_007309B0, D_006CA878);
        D_007309C4 = func_0038E4BC(D_007309B0, D_006CA888);
        D_007309C8[0] = func_0038E4BC(D_007309B0, D_006CA898);
        D_007309C8[1] = func_0038E4BC(D_007309B0, D_006CA8A8);
        D_007309D0[0] = func_0038E4BC(D_007309B0, D_006CA8B8);
        D_007309D0[1] = func_0038E4BC(D_007309B0, D_006CA8C8);
        D_007309B8.bits = 0;
        zero = D_007309B8.value;
        func_0038F5D4(D_007309B0, D_007309C0, zero);
        width = D_007309B0->data->unk8;
        D_007309BC = zero;
        D_007309B4 = width - 1.0f;
        func_0038DBF8(D_007309B0, zero, 0);
        D_00730A00 = zero;
        D_00730A04 = 0.08f;
        D_007309F8 = 0;
        D_007309FC = 0;
    }
    if (in_phase(cinema(), 0)) {
        u128 tmp;
        Component c;
        v4sf v = Lerp((v4sf) D_00730990, (v4sf) D_007309A0, D_00730A00);

        func_00115884(D_006A5AA0, (u128) v);
        tmp = (u128) v;
        c.value = (u128 *)&tmp;
        c.axis = 2;
        u128 updated = func_0044BD80(tmp, c.axis, 0.0f);
        /* matching device: order the camera pointer and the modified vector copy. */
        void *cam = D_006A5AA0;
        /* matching device: separate the pointer load from the camera vector store. */
        while (0) {}
        tmp = (u128)updated;
        func_001158B8(cam, tmp);
        if (D_00730A00 >= 1.0f) {
            D_00730A00 = 1.0f;
        } else {
            D_00730A00 = D_00730A00 + D_00730A04;
            D_00730A04 *= 0.93f;
        }
    }
    if (in_phase(cinema(), 2)) {
        func_0038D9CC(D_007309B0, 8);
        if (D_007309FC >= 0x15) {
            func_0038DAC8(D_007309B0, D_007309C4, 8);
        } else {
            func_0038F5D4(D_007309B0, D_007309C4, (f32) D_00633428[D_007309FC]);
        }
        if (D_007309FC == 0) {
            func_0038DAC8(D_007309B0, D_007309D0[0], 8);
            func_0038DAC8(D_007309B0, D_007309D0[1], 8);
        }
        if (func_00146F04(D_007309FC) == -1) {
            func_0038DAC8(D_007309B0, D_007309C8[0], 8);
            func_0038DAC8(D_007309B0, D_007309C8[1], 8);
        }
        func_0038DBF8(D_007309B0, D_007309BC, 0);
        func_0038DAC8(D_007309B0, D_007309D0[0], 8);
        func_0038DAC8(D_007309B0, D_007309D0[1], 8);
        if (D_00730A00 >= 0.8f) {
            if (D_007309BC >= 0.91999996f) {
                D_007309BC = 1.0f;
            } else {
                D_007309BC = D_007309BC + 0.08f;
            }
        }
    }
    if (in_phase(cinema(), 3) && D_00730A00 >= 1.0f) {
        func_0013296C(cinema(), func_00146AEC);
    }
}
