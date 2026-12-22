#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

struct Name {
    v4si a, b;
    Name() {}
    Name(const Name &o) : a(o.a), b(o.b) {}
};

struct Items {
    s32 pad0[2];
    s16 ids0[28];
    s16 ids1[28];
    s16 ids2[28];
    f32 pos[28];
    f32 scale[28];
    s32 selected;
    f32 Scale(s32 i) { return scale[i]; }
    f32 Pos(s32 i) { return pos[i]; }
    void Decay(s32 i, f32 step, f32 min) {
        scale[i] -= step;
        if (scale[i] <= min) {
            scale[i] = min;
        }
    }
    void Advance(s32 i, f32 w) {
        if (pos[i] >= w) {
            pos[i] = pos[i] - w;
        } else {
            pos[i] = pos[i] + 1.0f;
        }
    }
};

struct Menu {
    s32 group;
    f32 width;
    s32 unk8[2];
    s16 ids[3][28];
    f32 pos[28];
    f32 scale[28];
    s32 selected;
    Items *Rows() { return (Items *)unk8; }
};

struct Entry { u8 pad[0x40]; };

extern "C" {
void func_0038D9CC(s32, s32);
void func_0038DAC8(s32, s32, u32);
void func_0038DBF8(s32, f32, u8);
f32 func_0038DC78(s32, s32, s32, f32);
void func_0038DEB0(s32, s32, s32, f32, f32, f32);
void func_0038E3D0(s32, s32, s32);
void func_0038F028(s32, s32, f32);
void func_0038F5D4(s32, s32, f32);
void func_0038F998(s32, s32, f32, f32);
s32 func_0025C8D0(Entry *, s32);
s32 func_0025C9E0(Entry *, s32);
void *func_002716BC(void) throw();
Name func_003714A0(void *x, const Name &n) throw();
s32 strcmp(const char *, const char *) throw();
extern s32 D_0073FF28;
extern s32 D_0073FF2C;
extern Name D_006F8340;
extern Name D_006F8360;
extern char D_006F7B00[];
extern char D_006F7B10[];
extern Entry D_0073FF50[];
void func_0053D950(Menu *menu, f32 alpha);
}

/* Is this a demo disc? The Japanese version compares the language number, the later versions keep the answer in a flag. */
#ifdef VERSION_SCPS_15096
extern "C" s32 D_006354CC;
static inline bool isDemo() { return D_006354CC == 1; }
#else
extern "C" u8 D_00647930;
static inline bool isDemo() { return D_00647930; }
#endif

static inline Name Lookup(void *x, Name key) { return func_003714A0(x, key); }
void func_0053D950(Menu *menu, f32 alpha) {
    Name name;
    s32 i;

    func_0038D9CC(menu->group, 8);
    func_0038DBF8(menu->group, alpha, 0);
    if (menu->selected != D_0073FF28) {
        f32 *scale = menu->scale;
        scale[D_0073FF28] = 2.0f;
    }
    menu->selected = D_0073FF28;
    name = Lookup(func_002716BC(), D_006F8340);
    for (i = 0; i < 28; i++) {
        if (i == D_0073FF28) {
            menu->Rows()->Decay(i, 0.08f, 1.2f);
            func_0038E3D0(menu->group, menu->ids[0][i], 1);
            func_0038E3D0(menu->group, menu->ids[1][i], 2);
            func_0038E3D0(menu->group, menu->ids[2][i], 3);
        } else {
            menu->Rows()->Decay(i, 0.32f, 1.0f);
            func_0038E3D0(menu->group, menu->ids[0][i], 4);
            func_0038E3D0(menu->group, menu->ids[1][i], 5);
            func_0038E3D0(menu->group, menu->ids[2][i], 6);
        }
        {
            f32 t = 1.0f - (1.2f - menu->Rows()->Scale(i));
            func_0038DEB0(menu->group, menu->ids[1][i], 1, t, t, t);
        }
        func_0038F998(menu->group, menu->ids[0][i], menu->Rows()->Scale(i), menu->Rows()->Scale(i));
        func_0038F998(menu->group, menu->ids[1][i], menu->Rows()->Scale(i), menu->Rows()->Scale(i));
        if (D_0073FF2C < i) {
            func_0038DAC8(menu->group, menu->ids[0][i], 0xC);
            func_0038DAC8(menu->group, menu->ids[1][i], 0xC);
            func_0038DAC8(menu->group, menu->ids[2][i], 0xC);
        } else {
            if (isDemo() && i != D_0073FF28) {
                func_0038DAC8(menu->group, menu->ids[0][i], 0xC);
                func_0038DAC8(menu->group, menu->ids[1][i], 0xC);
                func_0038DAC8(menu->group, menu->ids[2][i], 0xC);
            }
            func_0038F028(menu->group, menu->ids[0][i], menu->Rows()->pos[i]);
            func_0038F028(menu->group, menu->ids[1][i], menu->Rows()->pos[i]);
            func_0038F028(menu->group, menu->ids[2][i], menu->Rows()->pos[i]);
            if (D_0073FF28 == i) {
                func_0038DC78(menu->group, menu->ids[2][i], 0,
                              (1.0f - menu->Rows()->pos[i] / (menu->width - 1.0f)) * alpha * 0.4f);
            } else {
                func_0038DAC8(menu->group, menu->ids[2][i], 0xC);
            }
            menu->Rows()->Advance(i, menu->width - 1.0f);
            if (i == 0x18) {
                if (D_0073FF2C < 0x19) {
                    func_0038DAC8(menu->group, menu->ids[0][0x18], 0xC);
                }
            } else if (i == 0x1A) {
                if (strcmp((const char *)&name, D_006F7B00) != 0) {
                    func_0038DAC8(menu->group, menu->ids[0][0x1A], 0xC);
                }
            } else if ((i == 0x11) & (strcmp((const char *)&name, D_006F7B00) != 0)) {
                if (strcmp((const char *)&name, D_006F7B10) == 0) {
                    func_0038DAC8(menu->group, menu->ids[0][i], 0xC);
                }
            } else {
                Entry *e = &D_0073FF50[i];
                if (func_0025C9E0(e, 0) == func_0025C8D0(e, 0)) {
                    s32 v = 1;
                    name = Lookup(func_002716BC(), D_006F8360);
                    if (strcmp((const char *)&name, D_006F7B00) == 0) {
                        v = 2;
                    }
                    switch (i) {
                    case 3: case 8: case 12: case 17: case 21: case 24: case 26: case 27:
                        break;
                    default:
                        func_0038F5D4(menu->group, menu->ids[0][i], (f32)v);
                        break;
                    }
                } else if (func_0025C8D0(e, 0) != 0) {
                    switch (i) {
                    case 3:
                        func_0038DAC8(menu->group, menu->ids[0][i], 0xC);
                        break;
                    case 8:
                        func_0038DAC8(menu->group, menu->ids[0][i], 0xC);
                        break;
                    case 12:
                        func_0038DAC8(menu->group, menu->ids[0][i], 0xC);
                        break;
                    case 17:
                        func_0038DAC8(menu->group, menu->ids[0][i], 0xC);
                        break;
                    case 21:
                        func_0038DAC8(menu->group, menu->ids[0][i], 0xC);
                        break;
                    case 24:
                        func_0038DAC8(menu->group, menu->ids[0][i], 0xC);
                        break;
                    case 26:
                        func_0038DAC8(menu->group, menu->ids[0][i], 0xC);
                        break;
                    case 27:
                        func_0038DAC8(menu->group, menu->ids[0][i], 0xC);
                        break;
                    default:
                        func_0038F5D4(menu->group, menu->ids[0][i], 1.0f);
                        break;
                    }
                    if (D_0073FF2C == i) {
                        func_0038DAC8(menu->group, menu->ids[0][i], 0xC);
                    }
                } else {
                    func_0038DAC8(menu->group, menu->ids[0][i], 0xC);
                }
            }
        }
    }
}
