#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef struct MenuManager MenuManager;
typedef struct Group Group;
typedef struct { s128 name[2]; } CinemaName;

typedef struct {
    s32 id;
    s32 unk4;
} ListEntry;

typedef struct {
    ListEntry *entries;
    s32 count;
} List;

typedef struct {
    u8 pad00[0xCC];
    u8 flags[1];
} Table;

typedef struct {
    u8 pad00[0x58];
    s32 unk58;
    s32 unk5C;
} Item;

typedef struct {
    s32 unk0;
    s32 unk4;
} Cast;

typedef struct {
    u8 pad00[0x14];
    s32 unk14;
} Config;

extern void _ZdlPv(void *);
extern void _ZdaPv(void *);
extern int sprintf(char *, const char *, ...);
extern void func_0038ADB4(MenuManager *);
extern int func_0038AE10(MenuManager *, int, int);
extern void func_0038B048(MenuManager *, int);
extern void func_0038B320(MenuManager *, int, char *, char *);
extern void func_0038B5C0(MenuManager *, int, char *, char *, CinemaName *);
extern void func_0038B954(MenuManager *, int, int);
extern s32 func_0038BB5C(MenuManager *, s32);
extern void func_0038BC28(MenuManager *, int, s128);
extern void func_0038BC98(MenuManager *, int, s128);
extern void *func_0038AA78(void *, s32);
extern s32 func_00362178(CinemaName *);
extern CinemaName Octaword_fromText(const char *);
extern void func_0037093C(char *, s32, s32);
extern void *func_003704E8(s32);
extern void func_001E3F64(void *, s32);
extern void func_001E4A64(void *, f32, f32, f32, f32, f32, s32);
extern void func_001E4BC4(void *, f32, f32, f32, f32, f32, s32);
extern void func_001E744C(void *, s32);
extern void func_001E7484(void *, s32);
extern void func_001E7490(void *, s32);
extern f32 func_001E74AC(void *, f32);
extern Item *func_0025C298(s32, s32);
extern void func_0025CC5C(List *, void *);
extern char *func_0012FE40(void *, s32);
extern char *func_0012FEE8(void *, s32);
extern void func_001177C8(Cast *, int, int, u8);
extern void func_0011783C(Cast *, int);
extern void func_001179A8(Cast *, int);
extern void func_00117A28(Cast *, int, s128);
extern void *func_00497C90(s32);
extern void func_00125F60(void *, int, char *, int, float);
extern void func_00125E90(void *, int);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void *func_0015DA88(void);
extern void func_0015DAD8(void *, s32, s32);
extern void func_0015DAE8(void *, char *);
extern void func_0038D9CC(Group *, s32);
extern void func_0038DAC8(Group *, s32, u32);
extern void func_0038DBF8(Group *, f32, u8);
extern void func_0038F5D4(Group *, s32, f32);
extern void func_00148E14(void);

extern MenuManager *D_006A5B08;
extern Cast *D_006A5AA4;
extern void *D_006A5AAC;
extern Config *D_006A5AB4;
extern s32 D_0064968C;
extern Table D_00649910;
extern s32 D_006354CC;
extern u8 D_006354D0;
extern char D_00699D38[];
extern s8 D_00633440[];
extern char D_006CA930[];
extern char D_006CAAC0[];
extern char D_006CAAD0[];
extern char D_006CAAE0[];
extern char D_006CAAF0[];
extern char D_006CAC08[];
extern char D_006CAC60[];
extern char D_006CAC70[];
extern CinemaName D_006CAC20, D_006CAC40;
extern Group *D_007309B0;
extern s32 D_007309C0;
extern s32 D_007309C4;
extern s32 D_007309C8[2];
extern s32 D_007309D0[2];
extern s32 D_007309E0[2];
extern s32 D_007309E8[2];
extern s32 D_007309F0[2];
extern s32 D_007309F8;
extern s32 D_007309FC;
extern u8 D_00730A10[][32];
extern u8 D_00730D4C;
extern s16 D_00730D4E;
extern s16 D_00730D50;
extern u8 D_00730D52;
extern s16 D_00730D54;
extern char D_00730D58[];
extern List *D_00730D98;
extern s32 D_00730D9C;
extern s32 D_00730DA0;
extern s32 D_00730DA4;
extern s32 D_00730DA8;

static inline MenuManager *manager(void) {
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

static inline void release(MenuManager *m, s32 *slot) {
    if (*slot != -1) {
        func_0038B048(m, *slot);
        *slot = -1;
    }
}

static inline void new_list(void) {
    List *list = _Znwj(sizeof(List));
    func_0025CC5C(list, D_00730A10[D_007309FC]);
    D_00730D98 = list;
}

static inline void delete_list(List *list) {
    if (list) {
        if (list->entries) {
            _ZdaPv(list->entries);
        }
        _ZdlPv(list);
        D_00730D98 = 0;
    }
}

void func_0014915C(void) {
    CinemaName name;
    char text[16];
    MenuManager *m = manager();

    if (start(cinema())) {
        s32 limit;

        func_0038DBF8(D_007309B0, 1.0f, 0);
        D_00730D4E = D_007309F8;
        D_00730D52 = 1;
        D_00730D50 = 0;
        func_0038F5D4(D_007309B0, D_007309C0, (f32) D_00633440[D_007309FC]);
        func_0038F5D4(D_007309B0, D_007309C4, (f32) D_00633440[D_007309FC]);
        D_00730D98 = 0;
        D_007309E0[0] = D_007309E0[1] = -1;
        D_007309E8[0] = D_007309E8[1] = -1;
        D_007309F0[0] = D_007309F0[1] = -1;
        D_00730DA0 = 0;
        new_list();
        D_00730D4C = 0;
        func_00125F60(func_00497C90(0), 0, D_006CAC08, 0, -1.0f);
        func_00125E90(func_00497C90(0), 4);
        D_00730D9C = 0;
        D_00730DA4 = 0;
        limit = D_006A5AB4->unk14;
        if (limit <= 0) {
            limit = 0;
        }
        D_00730DA8 = limit;
    }
    if (in_phase(cinema(), 0)) {
        if (D_00730D52) {
            s32 id;
            u8 wide;

            if (D_007309E0[D_00730DA0] != -1) {
                func_0038B048(m, D_007309E0[D_00730DA0]);
                D_007309E0[D_00730DA0] = -1;
            }
            if (D_007309E8[D_00730DA0] != -1) {
                func_0038B048(m, D_007309E8[D_00730DA0]);
                D_007309E8[D_00730DA0] = -1;
            }
            if (D_007309F0[D_00730DA0] != -1) {
                func_0038B048(m, D_007309F0[D_00730DA0]);
                D_007309F0[D_00730DA0] = -1;
            }
            id = D_00730D98->entries[D_007309F8].id;
            D_00730DA0 ^= 1;
            if (!D_00649910.flags[id]) {
                if (D_007309E0[D_00730DA0] == -1) {
                    D_007309E0[D_00730DA0] = func_0038AE10(m, 5, 0x10);
                    func_0038B320(m, D_007309E0[D_00730DA0], D_006CAAD0, D_006CAAC0);
                    func_0038B954(m, D_007309E0[D_00730DA0], 1);
                    func_0038BC98(m, D_007309E0[D_00730DA0], m2c_ee_vec4_bits(0.07f, 0.31f, 0, 0));
                    func_0038BC28(m, D_007309E0[D_00730DA0], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                }
                if (D_007309E8[D_00730DA0] == -1) {
                    D_007309E8[D_00730DA0] = func_0038AE10(m, 5, 0x10);
                    func_0038B320(m, D_007309E8[D_00730DA0], D_006CAAD0, D_006CAAC0);
                    func_0038B954(m, D_007309E8[D_00730DA0], 1);
                    func_0038BC98(m, D_007309E8[D_00730DA0], m2c_ee_vec4_bits(0.07f, 0.48f, 0, 0));
                    func_0038BC28(m, D_007309E8[D_00730DA0], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                }
                if (D_007309F0[D_00730DA0] == -1) {
                    D_007309F0[D_00730DA0] = func_0038AE10(m, 5, 0x10);
                    func_0038B320(m, D_007309F0[D_00730DA0], D_006CAAD0, D_006CAAC0);
                    func_0038B954(m, D_007309F0[D_00730DA0], 1);
#ifdef VERSION_SCPS_15096
                    func_0038BC98(m, D_007309F0[D_00730DA0], m2c_ee_vec4_bits(0.63f, 0.305f, 0, 0));
#else
                    wide = D_006354D0;
                    if (D_006354CC == 2 || wide) {
                        func_0038BC98(m, D_007309F0[D_00730DA0], m2c_ee_vec4_bits(0.55f, 0.305f, 0, 0));
                    } else {
                        func_0038BC98(m, D_007309F0[D_00730DA0], m2c_ee_vec4_bits(0.63f, 0.305f, 0, 0));
                    }
#endif
                    func_0038BC28(m, D_007309F0[D_00730DA0], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                }
            } else {
                Item *item;
                char *label = D_00730D58;

                sprintf(label, D_006CAAE0, id);
                if (D_007309E0[D_00730DA0] == -1) {
                    void *view;

                    D_007309E0[D_00730DA0] = func_0038AE10(m, 5, 0x10);
                    name = Octaword_fromText(D_006CAAF0);
                    func_0038B5C0(m, D_007309E0[D_00730DA0], D_006CAAD0, label, &name);
                    func_0038B954(m, D_007309E0[D_00730DA0], 1);
                    func_0038BC98(m, D_007309E0[D_00730DA0], m2c_ee_vec4_bits(0.07f, 0.31f, 0, 0));
                    func_0038BC28(m, D_007309E0[D_00730DA0], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                    func_001E744C(func_003704E8(func_0038BB5C(m, D_007309E0[D_00730DA0])), 1);
                    func_001E7484(func_003704E8(func_0038BB5C(m, D_007309E0[D_00730DA0])), 1);
                    func_001E3F64(func_003704E8(func_0038BB5C(m, D_007309E0[D_00730DA0])), 0);
                    view = func_003704E8(func_0038BB5C(m, D_007309E0[D_00730DA0]));
                    func_001E4BC4(view, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                    func_001E4A64(view, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                    {
                        void *v2 = func_003704E8(func_0038BB5C(m, D_007309E0[D_00730DA0]));
                        f32 one = 1.0f;

                        /* matching device: an asm that reads 0.0f keeps the zero register live past
                           func_001E4A64, which gives retail's order of its float argument moves */
                        __asm__("" : "+f"(one) : "f"(0.0f));
                        func_001E74AC(v2, one);
                    }
                    func_001E7490(func_003704E8(func_0038BB5C(m, D_007309E0[D_00730DA0])), 0);
                }
                label = text;
                item = func_0025C298(D_0064968C, D_00730D98->entries[D_007309F8].id);
                {
                    s32 b = item->unk5C;
                    s32 a = item->unk58;

                    func_0037093C(label, a, b);
                }
                { s64 cur = D_007309E8[D_00730DA0]; if (cur == -1) {
                    D_007309E8[D_00730DA0] = func_0038AE10(m, 5, 0x10);
                    func_0038B320(m, D_007309E8[D_00730DA0], D_006CAAD0, label);
                    func_0038B954(m, D_007309E8[D_00730DA0], 1);
                    func_0038BC98(m, D_007309E8[D_00730DA0], m2c_ee_vec4_bits(0.07f, 0.48f, 0, 0));
                    func_0038BC28(m, D_007309E8[D_00730DA0], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                } }
                if (D_007309F0[D_00730DA0] == -1) {
                    D_007309F0[D_00730DA0] = func_0038AE10(m, 5, 0x10);
                    if (func_0012FE40(D_006A5AAC, D_00730D98->entries[D_007309F8].id)) {
                        func_0038B320(m, D_007309F0[D_00730DA0], D_006CAAD0,
                                      func_0012FE40(D_006A5AAC, D_00730D98->entries[D_007309F8].id));
                    } else {
                        char *other = func_0012FEE8(D_006A5AAC, D_007309FC);

                        name = Octaword_fromText(D_006CAAF0);
                        func_0038B5C0(m, D_007309F0[D_00730DA0], D_006CA930, other, &name);
                    }
                    func_0038B954(m, D_007309F0[D_00730DA0], 1);
#ifdef VERSION_SCPS_15096
                    func_0038BC98(m, D_007309F0[D_00730DA0], m2c_ee_vec4_bits(0.63f, 0.305f, 0, 0));
#else
                    wide = D_006354D0;
                    if (D_006354CC == 2 || wide) {
                        func_0038BC98(m, D_007309F0[D_00730DA0], m2c_ee_vec4_bits(0.55f, 0.305f, 0, 0));
                    } else {
                        func_0038BC98(m, D_007309F0[D_00730DA0], m2c_ee_vec4_bits(0.63f, 0.305f, 0, 0));
                    }
#endif
                    func_0038BC28(m, D_007309F0[D_00730DA0], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                }
            }
            func_001179A8(D_006A5AA4, 0);
            id = D_00730D98->entries[D_007309F8].id;
            if (D_00649910.flags[id]) {
                D_00730D9C = id;
                func_001177C8(D_006A5AA4, 0, id, 1);
                func_0011783C(D_006A5AA4, 0);
                func_00117A28(D_006A5AA4, 0, m2c_ee_vec4_bits(0, 7.0f, 0, 0));
            }
            D_00730D50 = D_007309F8;
            D_00730D52 = 0;
        }
        if (D_00730D4E == D_007309F8) {
            if (D_00730D54 >= 4) {
                if (D_00730D50 != D_00730D4E) {
                    D_00730D52 = 1;
                }
            } else {
                D_00730D54++;
            }
        } else {
            func_001179A8(D_006A5AA4, 0);
            D_00730D54 = 0;
            D_00730D50 = -1;
        }
        D_00730D4E = D_007309F8;
    }
    if (in_phase(cinema(), 1)) {
        if ((s32) func_0038AA78(D_00699D38, 0) != 5) {
            if ((s32) func_0038AA78(D_00699D38, 0) == 6) {
                name = D_006CAC20;
                func_00362178(&name);
                D_00730D4C = 1;
                release(m, &D_007309E0[0]);
                release(m, &D_007309E0[1]);
                release(m, &D_007309E8[0]);
                release(m, &D_007309E8[1]);
                release(m, &D_007309F0[0]);
                release(m, &D_007309F0[1]);
                func_0013296C(cinema(), func_00148E14);
            } else if (D_00730DA4++ >= D_00730DA8) {
                if (D_006A5AA4->unk4 == 3) {
                    List *list;

                    name = D_006CAC40;
                    func_00362178(&name);
                    list = D_00730D98;
                    if (list->count - 1 == D_007309F8) {
                        if (D_007309FC != 0x15) {
                            D_007309F8 = 0;
                            D_007309FC++;
                            delete_list(list);
                        } else {
                            D_007309FC = 0;
                            D_007309F8 = 0;
                            delete_list(list);
                        }
                        new_list();
                        D_00730D52 = 1;
                    } else {
                        D_007309F8 = D_007309F8 + 1;
                    }
                    D_00730DA4 = 0;
                }
            }
        }
    }
    if (in_phase(cinema(), 2)) {
        func_0038D9CC(D_007309B0, 8);
        func_0038F5D4(D_007309B0, D_007309C0, (f32) D_00633440[D_007309FC]);
        func_0038F5D4(D_007309B0, D_007309C4, (f32) D_00633440[D_007309FC]);
        if (D_007309FC == 0) {
            func_0038DAC8(D_007309B0, D_007309D0[0], 8);
            func_0038DAC8(D_007309B0, D_007309D0[1], 8);
        }
        if (D_007309FC == 0x15) {
            func_0038DAC8(D_007309B0, D_007309C8[0], 8);
            func_0038DAC8(D_007309B0, D_007309C8[1], 8);
        }
        func_0015DAD8(func_0015DA88(), 0xE0, 0xA0);
        func_0015DAE8(func_0015DA88(), D_006CAC60);
        sprintf((char *) &name, D_006CAC70, D_00730D9C);
        func_0015DAD8(func_0015DA88(), 0xE0, 0xB0);
        func_0015DAE8(func_0015DA88(), (char *) &name);
    }
    if (in_phase(cinema(), 3) && D_00730D4C) {
        delete_list(D_00730D98);
    }
}
