#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef struct MenuManager MenuManager;
typedef struct CinemaChoice CinemaChoice;
typedef struct Group Group;
typedef int v4si __attribute__((vector_size(16)));
typedef struct { s128 name[2]; } CinemaName;

/* The halves are stored as vectors, as the retail copy orders its loads and stores. */
static inline void copy_name(CinemaName *d, const CinemaName *s) {
    ((v4si *)d->name)[0] = (v4si)s->name[0];
    ((v4si *)d->name)[1] = (v4si)s->name[1];
}

typedef struct {
    u8 pad00[0x24];
    s32 value;
} Entry;

typedef struct {
    u8 pad00[0x64];
    u16 counts[12];
    u8 flags[12];
} Record;

extern void _ZdlPv(void *);
extern void func_0038ADB4(MenuManager *);
extern int func_0038AE10(MenuManager *, int, int);
extern void func_0038B048(MenuManager *, int);
extern void func_0038B5C0(MenuManager *, int, char *, char *, CinemaName *);
extern void func_0038B954(MenuManager *, int, int);
extern void func_0038C780(CinemaChoice *);
extern void func_0038C7A0(CinemaChoice *);
extern void func_0038C7B4(CinemaChoice *, int, int, int);
extern void func_0038CB18(CinemaChoice *, s128);
extern void func_0038CB90(CinemaChoice *, int, float);
extern s32 func_0038CC8C(CinemaChoice *);
extern void func_0038CC98(CinemaChoice *);
extern void func_0038CCB0(CinemaChoice *);
extern void *func_0038AA78(void *, s32);
extern s32 func_00362178(CinemaName *);
extern void func_00117A68(s32, s32, s128);
extern f32 func_00117B04(s32, s32, u32, f32);
extern void func_00117C20(s32, s32, s32);
extern void *func_00497C90(s32);
extern void func_00125F60(void *, int, char *, int, float);
extern void func_00125E90(void *, int);
extern Entry *func_001524C0(s32, s32);
extern s32 func_0012FB3C(void *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern s32 func_00146F04(s32);
extern void func_0038D9CC(Group *, s32);
extern void func_0038DAC8(Group *, s32, u32);
extern void func_0038F5D4(Group *, s32, f32);
extern void func_0014704C(void);
extern void func_00148B84(void);

extern MenuManager *D_006A5B08;
extern s32 D_006A5AA4;
extern void *D_006A5AAC;
extern s32 D_006A5BA0;
extern char D_00699D38[];
extern s8 D_00633428[];
extern char D_006CA930[];
extern char D_006CABC0[];
extern CinemaName D_006CAB20, D_006CAB40, D_006CAB60, D_006CAB80, D_006CABA0;
extern Group *D_007309B0;
extern s32 D_007309C4;
extern s32 D_007309C8[2];
extern s32 D_007309D0[2];
extern u16 D_007309D8;
extern s32 D_007309E0[2];
extern s32 D_007309E8[2];
extern s32 D_007309F0[2];
extern s32 D_007309FC;
extern u8 D_00730D38;
extern s32 D_00730D3C;
extern CinemaChoice *D_00730D40;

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

void func_001484D8(void) {
    CinemaName name;
    MenuManager *m = manager();

    if (start(cinema())) {
        CinemaChoice *item;
        s32 obj;
        s32 id;
        CinemaName *key = &name;

        obj = D_006A5AA4;
        func_00117A68(obj, 0, m2c_ee_vec4_bits(0, 0, 1.0f, 0));
        id = func_0038AE10(m, 4, 0x10);
        copy_name(&name, &D_006CAB20);
        D_00730D3C = id;
        func_0038B5C0(m, id, D_006CA930, D_006CABC0, &name);
        func_0038B954(m, D_00730D3C, 1);
        item = _Znwj(0x30);
        func_0038C780(item);
        D_00730D40 = item;
        func_0038C7B4(D_00730D40, 0x10, 1, 0);
        func_0038CB18(D_00730D40, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        func_0038CB90(D_00730D40, 1, 1.0f);
        func_00125F60(func_00497C90(0), 2, D_006CABC0, 0, -1.0f);
        func_00125E90(func_00497C90(0), 1);
        D_00730D38 = 0;
    }
    if (in_phase(cinema(), 1)) {
        if ((s32) func_0038AA78(D_00699D38, 0) == 5) {
            func_0038B048(m, D_00730D3C);
            D_00730D38 = 1;
            if (func_0038CC8C(D_00730D40)) {
                CinemaName *key = &name;
                Entry *entry;
                Record *record;
                s32 value;
                u16 count;

                __builtin_memcpy(key, &D_006CAB40, sizeof(*key));
                func_00362178(key);
                entry = func_001524C0(D_006A5BA0, 2);
                record = (Record *) func_0012FB3C(D_006A5AAC);
                value = entry->value;
                count = D_007309D8;
                record->flags[value] = D_007309FC;
                record->counts[value] = count;
                func_00117B04(D_006A5AA4, 0, 4, 1.0f);
                func_00117C20(D_006A5AA4, 0, 0);
                func_0013296C(cinema(), func_00148B84);
            } else {
                func_0013296C(cinema(), func_0014704C);
            }
            release(m, &D_007309E0[0]);
            release(m, &D_007309E0[1]);
            release(m, &D_007309E8[0]);
            release(m, &D_007309E8[1]);
            release(m, &D_007309F0[0]);
            release(m, &D_007309F0[1]);
            D_00730D38 = 1;
        } else if ((s32) func_0038AA78(D_00699D38, 0) == 6) {
            name = D_006CAB60;
            func_00362178(&name);
            func_0038CB90(D_00730D40, 1, 0.2f);
        } else if ((s32) func_0038AA78(D_00699D38, 0) == 3) {
            func_0038CB90(D_00730D40, 0, 0.2f);
            name = D_006CAB80;
            func_00362178(&name);
        } else if ((s32) func_0038AA78(D_00699D38, 0) == 4) {
            func_0038CB90(D_00730D40, 1, 0.2f);
            name = D_006CABA0;
            func_00362178(&name);
        }
    }
    if (in_phase(cinema(), 2)) {
        func_0038CCB0(D_00730D40);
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
    }
    if (in_phase(cinema(), 3)) {
        func_0038CC98(D_00730D40);
        if (D_00730D38) {
            CinemaChoice *item = D_00730D40;
            if (item) {
                func_0038C7A0(item);
                _ZdlPv(item);
            }
        }
    }
}
