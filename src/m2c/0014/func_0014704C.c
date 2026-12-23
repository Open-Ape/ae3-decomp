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
extern s32 func_003704E8(s32);
extern void func_001E3F64(void *, s32);
extern void func_001E4A64(void *, f32, f32, f32, f32, f32, s32);
extern void func_001E4BC4(void *, f32, f32, f32, f32, f32, s32);
extern void func_001E744C(void *, s32);
extern void func_001E7484(void *, s32);
extern void func_001E7490(void *, s32);
extern f32 func_001E74AC(void *, f32);
extern void *func_0025C298(void *, s32);
extern void func_0025CC5C(List *, void *);
typedef struct CinemaTitleEntry CinemaTitleEntry;
extern CinemaTitleEntry *func_0012FE40(void *, s32);
extern s32 *func_0012FEE8(s32, void *);
extern void func_001177C8(Cast *, int, int, u8);
extern void func_0011783C(Cast *, int);
extern void func_001179A8(Cast *, int);
extern void func_00117A28(Cast *, int, s128);
extern s32 **func_00497C90(s32);
extern void func_00125F60(void *, int, char *, int, float);
extern void func_00125E90(void *, int);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0038D9CC(Group *, s32);
extern void func_0038DAC8(Group *, s32, u32);
extern void func_0038DBF8(Group *, f32, u8);
extern void func_0038F5D4(Group *, s32, f32);
extern void func_00148E14(void);

extern MenuManager *D_006A5B08;
extern Cast *D_006A5AA4;
extern void *D_006A5AAC;
extern s32 D_0064968C;
extern Table D_00649910;
extern s32 D_006354CC;
extern u8 D_006354D0;
extern char D_00699D38[];
extern s8 D_00633428[];
extern char D_006CA930[];
extern char D_006CAAC0[];
extern char D_006CAAD0[];
extern char D_006CAAE0[];
extern char D_006CAAF0[];
extern char D_006CAAB0[];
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
extern u8 D_00730CE6;
extern s16 D_00730CE8;
extern s16 D_00730CEA;
extern u8 D_00730CEC;
extern s16 D_00730CEE;
extern char D_00730CF0[];
extern List *D_00730D30;
extern s32 D_00730D34;

typedef struct { s128 *vec; s32 index; } Component;
typedef struct { u8 pad00[0x24]; s32 value; } Entry;
typedef struct { u8 pad00[0x64]; s16 ids[4]; } Record;
typedef struct { s32 unk0; s32 buttons; s32 pad08[2]; f32 axis; } Input;

extern void func_00146E14(void);
extern s32 func_00146F04(s32);
extern s32 func_00146F48(s32);
extern void func_001484D8(void);
extern void func_00125EC8(void *);
extern s32 *func_001524C0(s32, void *);
extern s32 func_0012FB3C(void *);
extern s128 func_00117AA0(Cast *, s32);
extern void func_00117A68(Cast *, s32, s128);
extern u128 func_0044BD80(u128, s32, f32);
extern f32 sinf(f32);
extern f32 cosf(f32);
extern s32 D_006A5BA0;
extern s32 D_007309D8;
extern f32 D_007309DC;
extern Input D_006496F8;
extern CinemaName D_006CA970, D_006CA990, D_006CA9B0, D_006CA9D0, D_006CA9F0;
extern CinemaName D_006CAA10, D_006CAA30, D_006CAA50, D_006CAA70, D_006CAA90;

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
    D_00730D30 = list;
}

static inline void delete_list(List *list) {
    if (list) {
        if (list->entries) {
            _ZdaPv(list->entries);
        }
        _ZdlPv(list);
        D_00730D30 = 0;
    }
}

void func_0014704C(void) {
    CinemaName name;
    char text[16];
    MenuManager *m = manager();

    if (start(cinema())) {
        func_0038DBF8(D_007309B0, 1.0f, 0);
        D_00730CE8 = D_007309F8;
        D_00730CEC = 1;
        D_00730CEA = 0;
        func_0038F5D4(D_007309B0, D_007309C0, (f32) D_00633428[D_007309FC]);
        func_0038F5D4(D_007309B0, D_007309C4, (f32) D_00633428[D_007309FC]);
        D_00730D30 = 0;
        D_007309E0[0] = D_007309E0[1] = -1;
        D_007309E8[0] = D_007309E8[1] = -1;
        D_007309F0[0] = D_007309F0[1] = -1;
        D_00730D34 = 0;
        new_list();
        D_00730CE6 = 0;
        func_00125F60(func_00497C90(0), 1, D_006CAAB0, 0, -1.0f);
        func_00125E90(func_00497C90(0), 4);
        func_00146E14();
    }
    if (in_phase(cinema(), 0)) {
        if (D_00730CEC) {
            s32 id;
            u8 wide;

            if (D_007309E0[D_00730D34] != -1) {
                func_0038B048(m, D_007309E0[D_00730D34]);
                D_007309E0[D_00730D34] = -1;
            }
            if (D_007309E8[D_00730D34] != -1) {
                func_0038B048(m, D_007309E8[D_00730D34]);
                D_007309E8[D_00730D34] = -1;
            }
            if (D_007309F0[D_00730D34] != -1) {
                func_0038B048(m, D_007309F0[D_00730D34]);
                D_007309F0[D_00730D34] = -1;
            }
            id = D_00730D30->entries[D_007309F8].id;
            D_00730D34 ^= 1;
            if (!D_00649910.flags[id]) {
                if (D_007309E0[D_00730D34] == -1) {
                    D_007309E0[D_00730D34] = func_0038AE10(m, 5, 0x10);
                    func_0038B320(m, D_007309E0[D_00730D34], D_006CAAD0, D_006CAAC0);
                    func_0038B954(m, D_007309E0[D_00730D34], 1);
                    func_0038BC98(m, D_007309E0[D_00730D34], m2c_ee_vec4_bits(0.07f, 0.31f, 0, 0));
                    func_0038BC28(m, D_007309E0[D_00730D34], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                }
                if (D_007309E8[D_00730D34] == -1) {
                    D_007309E8[D_00730D34] = func_0038AE10(m, 5, 0x10);
                    func_0038B320(m, D_007309E8[D_00730D34], D_006CAAD0, D_006CAAC0);
                    func_0038B954(m, D_007309E8[D_00730D34], 1);
                    func_0038BC98(m, D_007309E8[D_00730D34], m2c_ee_vec4_bits(0.07f, 0.48f, 0, 0));
                    func_0038BC28(m, D_007309E8[D_00730D34], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                }
                if (D_007309F0[D_00730D34] == -1) {
                    D_007309F0[D_00730D34] = func_0038AE10(m, 5, 0x10);
                    func_0038B320(m, D_007309F0[D_00730D34], D_006CAAD0, D_006CAAC0);
                    func_0038B954(m, D_007309F0[D_00730D34], 1);
#ifdef VERSION_SCPS_15096
                    func_0038BC98(m, D_007309F0[D_00730D34], m2c_ee_vec4_bits(0.63f, 0.305f, 0, 0));
#else
                    wide = D_006354D0;
                    if (D_006354CC == 2 || wide) {
                        func_0038BC98(m, D_007309F0[D_00730D34], m2c_ee_vec4_bits(0.55f, 0.305f, 0, 0));
                    } else {
                        func_0038BC98(m, D_007309F0[D_00730D34], m2c_ee_vec4_bits(0.63f, 0.305f, 0, 0));
                    }
#endif
                    func_0038BC28(m, D_007309F0[D_00730D34], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                }
            } else {
                Item *item;
                char *label = D_00730CF0;

                sprintf(label, D_006CAAE0, id);
                if (D_007309E0[D_00730D34] == -1) {
                    void *view;

                    D_007309E0[D_00730D34] = func_0038AE10(m, 5, 0x10);
                    name = Octaword_fromText(D_006CAAF0);
                    func_0038B5C0(m, D_007309E0[D_00730D34], D_006CAAD0, label, &name);
                    func_0038B954(m, D_007309E0[D_00730D34], 1);
                    func_0038BC98(m, D_007309E0[D_00730D34], m2c_ee_vec4_bits(0.07f, 0.31f, 0, 0));
                    func_0038BC28(m, D_007309E0[D_00730D34], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                    func_001E744C((void *)func_003704E8(func_0038BB5C(m, D_007309E0[D_00730D34])), 1);
                    func_001E7484((void *)func_003704E8(func_0038BB5C(m, D_007309E0[D_00730D34])), 1);
                    func_001E3F64((void *)func_003704E8(func_0038BB5C(m, D_007309E0[D_00730D34])), 0);
                    view = (void *)func_003704E8(func_0038BB5C(m, D_007309E0[D_00730D34]));
                    func_001E4BC4(view, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                    func_001E4A64(view, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
                    {
                        void *v2 = (void *)func_003704E8(func_0038BB5C(m, D_007309E0[D_00730D34]));
                        f32 one = 1.0f;

                        /* matching device: keep zero live across the float argument moves. */
                        __asm__("" : "+f"(one) : "f"(0.0f));
                        func_001E74AC(v2, one);
                    }
                    func_001E7490((void *)func_003704E8(func_0038BB5C(m, D_007309E0[D_00730D34])), 0);
                }
                label = text;
                item = func_0025C298((void *)D_0064968C, D_00730D30->entries[D_007309F8].id);
                {
                    s32 b = item->unk5C;
                    s32 a = item->unk58;

                    func_0037093C(label, a, b);
                }
                { s64 cur = D_007309E8[D_00730D34]; if (cur == -1) {
                    D_007309E8[D_00730D34] = func_0038AE10(m, 5, 0x10);
                    func_0038B320(m, D_007309E8[D_00730D34], D_006CAAD0, label);
                    func_0038B954(m, D_007309E8[D_00730D34], 1);
                    func_0038BC98(m, D_007309E8[D_00730D34], m2c_ee_vec4_bits(0.07f, 0.48f, 0, 0));
                    func_0038BC28(m, D_007309E8[D_00730D34], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                } }
                if (D_007309F0[D_00730D34] == -1) {
                    D_007309F0[D_00730D34] = func_0038AE10(m, 5, 0x10);
                    if (func_0012FE40(D_006A5AAC, D_00730D30->entries[D_007309F8].id)) {
#ifdef VERSION_SCPS_15096
                        func_0038B320(m, D_007309F0[D_00730D34], D_006CAAD0,
                                      (char *)func_0012FE40(D_006A5AAC, D_00730D30->entries[D_007309F8].id));
#else
                        char *other = (char *)func_0012FE40(D_006A5AAC, D_00730D30->entries[D_007309F8].id);
                        name = Octaword_fromText(D_006CAAF0);
                        func_0038B5C0(m, D_007309F0[D_00730D34], D_006CA930, other, &name);
#endif
                    } else {
                        char *other = (char *)func_0012FEE8((s32)D_006A5AAC, (void *)D_007309FC);
                        name = Octaword_fromText(D_006CAAF0);
                        func_0038B5C0(m, D_007309F0[D_00730D34], D_006CA930, other, &name);
                    }
                    func_0038B954(m, D_007309F0[D_00730D34], 1);
#ifdef VERSION_SCPS_15096
                    func_0038BC98(m, D_007309F0[D_00730D34], m2c_ee_vec4_bits(0.63f, 0.305f, 0, 0));
#else
                    wide = D_006354D0;
                    if (D_006354CC == 2 || wide) {
                        func_0038BC98(m, D_007309F0[D_00730D34], m2c_ee_vec4_bits(0.55f, 0.305f, 0, 0));
                    } else {
                        func_0038BC98(m, D_007309F0[D_00730D34], m2c_ee_vec4_bits(0.63f, 0.305f, 0, 0));
                    }
#endif
                    func_0038BC28(m, D_007309F0[D_00730D34], m2c_ee_vec4_bits(0.5f, 0.5f, 0, 0));
                }
            }
            func_001179A8(D_006A5AA4, 0);
            id = D_00730D30->entries[D_007309F8].id;
            if (D_00649910.flags[id]) {
                func_001177C8(D_006A5AA4, 0, id, 1);
                func_0011783C(D_006A5AA4, 0);
                func_00117A28(D_006A5AA4, 0, m2c_ee_vec4_bits(0, 7.0f, 0, 0));
            }
            D_00730CEA = D_007309F8;
            D_00730CEC = 0;
        }
        if (D_00730CE8 == D_007309F8) {
            if (D_00730CEE >= 4) {
                if (D_00730CEA != D_00730CE8) {
                    D_00730CEC = 1;
                }
            } else {
                D_00730CEE++;
            }
        } else {
            func_001179A8(D_006A5AA4, 0);
            D_00730CEE = 0;
            D_00730CEA = -1;
        }
        D_00730CE8 = D_007309F8;
    }
    if (in_phase(cinema(), 1)) {
        Component x, z;
        s128 pos;
        Input *pad = &D_006496F8;
        if ((s32) func_0038AA78(D_00699D38, 0) == 5) {
            s32 id = D_00730D30->entries[D_007309F8].id;
            u8 flags = D_00649910.flags[id];
            if (D_006A5AA4->unk4 == 3 && (u8)(flags & 1)) {
                Entry *entry;
                Record *record;
                register s32 found asm("t4"); /* matching device: keep the flag in t4 across the loop. */
                s32 i;

                s32 context = D_006A5BA0;
                D_007309D8 = id;
                entry = (Entry *)func_001524C0(context, (void *)2);
                record = (Record *)func_0012FB3C(D_006A5AAC);
                /* matching device: keep the loop flag and index initializations distinct. */
                register s32 zero asm("t7") = 0;
                __asm__("move %0,%1" : "=r"(found) : "r"(zero));
                for (i = 0; i < 4; i++) {
                    if (i != entry->value && D_007309D8 == record->ids[i]) found = 1;
                }
                if (!found) {
                    D_00730CE6 = 1;
                    func_0013296C(cinema(), func_001484D8);
                    name = D_006CA970;
                    func_00362178(&name);
                } else {
                    name = D_006CA990;
                    func_00362178(&name);
                }
            } else {
                name = D_006CA9B0;
                func_00362178(&name);
            }
        } else if ((s32) func_0038AA78(D_00699D38, 0) == 6) {
            name = D_006CA9D0;
            func_00362178(&name);
            D_00730CE6 = 1;
            release(m, &D_007309E0[0]);
            release(m, &D_007309E0[1]);
            release(m, &D_007309E8[0]);
            release(m, &D_007309E8[1]);
            release(m, &D_007309F0[0]);
            release(m, &D_007309F0[1]);
            func_0013296C(cinema(), func_00148E14);
        } else if ((s32) func_0038AA78(D_00699D38, 0) == 10) {
            func_00125EC8(func_00497C90(0));
        } else if (pad->buttons & 0x400) {
            if (func_00146F48(D_007309FC) != -1) {
                name = D_006CA9F0;
                func_00362178(&name);
                D_007309FC = func_00146F48(D_007309FC);
                D_007309F8 = 0;
            }
            delete_list(D_00730D30);
            new_list();
            D_00730CEC = 1;
        } else if (pad->buttons & 0x2000) {
            if (func_00146F04(D_007309FC) != -1) {
                name = D_006CAA10;
                func_00362178(&name);
                D_007309FC = func_00146F04(D_007309FC);
                D_007309F8 = 0;
                delete_list(D_00730D30);
                new_list();
                D_00730CEC = 1;
            }
        } else if ((s32) func_0038AA78(D_00699D38, 4) == 3) {
            if (D_007309F8 == 0) {
                if (func_00146F48(D_007309FC) != -1) {
                    name = D_006CAA30;
                    func_00362178(&name);
                    D_007309FC = func_00146F48(D_007309FC);
                    delete_list(D_00730D30);
                    new_list();
                    D_00730CEC = 1;
                    D_007309F8 = D_00730D30->count - 1;
                }
            } else {
                name = D_006CAA50;
                func_00362178(&name);
                D_007309F8--;
            }
        } else if ((s32) func_0038AA78(D_00699D38, 4) == 4) {
            if (D_00730D30->count - 1 == D_007309F8) {
                if (func_00146F04(D_007309FC) != -1) {
                    name = D_006CAA70;
                    func_00362178(&name);
                    D_007309FC = func_00146F04(D_007309FC);
                    D_007309F8 = 0;
                    delete_list(D_00730D30);
                    new_list();
                    D_00730CEC = 1;
                }
            } else {
                name = D_006CAA90;
                func_00362178(&name);
                D_007309F8++;
            }
        }
        pos = func_00117AA0(D_006A5AA4, 0);
        D_007309DC = (D_007309DC - 0.02f) + pad->axis * 0.1f;
        if (D_007309DC >= 3.14f) D_007309DC -= 6.28f;
        if (D_007309DC <= -3.14f) D_007309DC += 6.28f;
        x.vec = &pos;
        x.index = 0;
        {
            f32 v = sinf(D_007309DC);
            s128 *out = x.vec;
            *out = func_0044BD80(*out, x.index, v);
        }
        z.vec = &pos;
        z.index = 2;
        {
            f32 v = cosf(D_007309DC);
            s128 *out = z.vec;
            *out = func_0044BD80(*out, z.index, v);
        }
        func_00117A68(D_006A5AA4, 0, pos);
    }
    if (in_phase(cinema(), 2)) {
        func_0038D9CC(D_007309B0, 8);
        func_0038F5D4(D_007309B0, D_007309C0, (f32) D_00633428[D_007309FC]);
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
    }
    if (in_phase(cinema(), 3) && D_00730CE6) {
        delete_list(D_00730D30);
    }
}
