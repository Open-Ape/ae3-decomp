#include "cinema_state.h"
#include "m2c_ee_packed.h"

typedef struct MenuManager MenuManager;
typedef struct CinemaChoice CinemaChoice;
typedef struct { s128 name[2]; } CinemaName;

extern MenuManager *D_006A5B08;
extern void func_0038ADB4(MenuManager *);
extern int func_0038AE10(MenuManager *, int, int);
extern void func_0038B5C0(MenuManager *, int, char *, char *, CinemaName *);
extern void func_0038B954(MenuManager *, int, int);
extern void func_0038B048(MenuManager *, int);
extern void func_0038C780(CinemaChoice *);
extern void func_0038C7A0(CinemaChoice *);
extern void func_0038C7B4(CinemaChoice *, int, int, int);
extern void func_0038CB18(CinemaChoice *, s128);
extern void func_0038CB90(CinemaChoice *, int, float);
extern int func_0038CC8C(CinemaChoice *);
extern void func_0038CC98(CinemaChoice *);
extern void func_0038CCB0(CinemaChoice *);
extern void *func_00497C90(int);
extern void func_00125F60(void *, int, void *, int, float);
extern void func_00125E90(void *, int);
extern void *func_0038AA78(void *, int);
extern void func_00362178(CinemaName *);
extern void func_0013296C(CinemaState *, void (*)(void));
extern void func_0013273C(void *, float, float, float);
extern void _ZdlPv(void *);
extern void func_0013F6F0(void);
extern void func_0013F4D8(void);
extern void func_0013E464(void);
typedef struct TextBox TextBox;
extern void func_0012396C(TextBox *);
extern void func_0012397C(TextBox *);
extern void func_00123984(TextBox *, int, int);
extern void func_00124AA0(TextBox *);
extern void func_00123D54(TextBox *);
extern unsigned char func_0012395C(void *);
extern void func_001238A4(void *);
extern void *func_00498AB8(int);
extern s8 *func_0012FB3C(void *);
extern void func_0026CD6C(float);

extern char D_00699D38[];
extern void *D_006A5AAC;
extern CinemaName D_006C9A50, D_006C9A70, D_006C9A90, D_006C9AB0, D_006C9AD0, D_006C9AF0;
extern char D_006C9B10[], D_006C9B20[], D_006C9B30[], D_006C9B38[];
extern TextBox *D_0073078C;
extern int D_00730794;
extern u8 D_00730798;
extern CinemaChoice *D_0073079C;

static inline MenuManager *manager(void) {
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

void func_0013E960(void) {
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        TextBox *box;
        CinemaName *key = &name;
        box = _Znwj(0x60);
        func_0012396C(box);
        D_0073078C = box;
        func_00123984(box, 3, 15);
        D_00730794 = func_0038AE10(m, 4, 15);
        if (func_0012FB3C(D_006A5AAC)[0x6F] >= 10) {
            *key = D_006C9A50;
            func_0038B5C0(m, D_00730794, D_006C9B10, D_006C9B20, key);
        } else {
            *key = D_006C9A70;
            func_0038B5C0(m, D_00730794, D_006C9B10, D_006C9B38, key);
        }
        func_0038B954(m, D_00730794, 1);
        item = _Znwj(0x30);
        func_0038C780(item);
        D_0073079C = item;
        func_0038C7B4(item, 15, 1, 0);
        func_0038CB18(D_0073079C, m2c_ee_vec4_bits(-0.12f, 0.02f, 0, 0));
        func_0038CB90(D_0073079C, 1, 1.0f);
        func_00125F60(func_00497C90(0), 0, D_006C9B30, 0, -1.0f);
        func_00125E90(func_00497C90(0), 1);
        func_0026CD6C(0.1f);
        D_00730798 = 0;
    }
    if (in_phase(cinema(), 1)) {
        char *pad = D_00699D38;
        if (func_0038AA78(pad, 0) == (void *)5) {
            func_0038B048(m, D_00730794);
            {
                CinemaName *key = &name;
                D_00730794 = -1;
                D_00730798 = 1;
                __builtin_memcpy(key, &D_006C9A90, sizeof(*key));
            }
            func_00362178(&name);
            if (func_0012395C(func_00498AB8(0))) {
                func_0013296C(cinema(), func_0013F6F0);
            } else if (func_0038CC8C(D_0073079C)) {
                func_0013296C(cinema(), func_0013F4D8);
            } else {
                func_0013296C(cinema(), func_0013E464);
            }
        }
        if (func_0038AA78(pad, 0) == (void *)6) {
            func_0038CB90(D_0073079C, 1, 0.2f);
            name = D_006C9AB0;
            func_00362178(&name);
        }
        if (func_0038AA78(pad, 0) == (void *)3) {
            func_0038CB90(D_0073079C, 0, 0.2f);
            name = D_006C9AD0;
            func_00362178(&name);
        }
        if (func_0038AA78(pad, 0) == (void *)4) {
            func_0038CB90(D_0073079C, 1, 0.2f);
            name = D_006C9AF0;
            func_00362178(&name);
        }
    }
    if (in_phase(cinema(), 2)) {
        func_00124AA0(D_0073078C);
        func_0038CCB0(D_0073079C);
    }
    if (in_phase(cinema(), 3)) {
        func_001238A4(func_00498AB8(0));
        func_0038CC98(D_0073079C);
        if (D_00730798) {
            CinemaChoice *item = D_0073079C;
            TextBox *box;
            if (item) {
                func_0038C7A0(item);
                _ZdlPv(item);
            }
            func_00123D54(D_0073078C);
            box = D_0073078C;
            if (box) {
                func_0012397C(box);
                _ZdlPv(box);
            }
        }
    }
}
