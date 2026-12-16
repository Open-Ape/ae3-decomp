#include "cinema_state.h"

typedef struct MenuManager MenuManager;
typedef struct { s128 name[2]; } CinemaName;
extern MenuManager *D_006A5B08;
extern void *D_006A5AAC;
extern int D_0072F344, D_0072F34C;
extern u8 D_0072F348;
extern CinemaName D_006C73D0, D_006C73F0, D_006C7410, D_006C7430, D_006C7450;
extern char D_006C7470[], D_006C7478[], D_006C7488[], D_006C7498[], D_006C74A8[];

void func_0038ADB4(MenuManager *);
int func_0038AE10(MenuManager *, int, int);
void func_0038B5C0(MenuManager *, int, char *, char *, CinemaName *);
void func_0038B048(MenuManager *, int);
s32 func_0012FB3C(void *);
_Bool func_00288498(int, int, int);
void func_00288530(int);
void func_0026CD6C(f32);
void func_0026CCF0(f32);
s32 func_00362178(const CinemaName *);
s32 **func_00497C90(int);
void func_00125F60(void *, int, void *, int, f32);
void func_00125E90(void *, int);
int func_001256E0(void *);
s32 **func_00498A38(int);
void func_0038D0A8(void *, int, f32, f32, f32, f32);
int func_0026CC60(void);
void func_0013296C(CinemaState *, void (*)(void));
void func_0012EAAC(void);

static inline MenuManager *manager(void)
{
    if (!D_006A5B08) {
        MenuManager *m = _Znwj(0x1000);
        func_0038ADB4(m);
        D_006A5B08 = m;
    }
    return D_006A5B08;
}

void func_0012E614(void)
{
    CinemaName name;
    MenuManager *m = manager();
    if (start(cinema())) {
        s8 *rec;
        void *owner = D_006A5AAC;
        D_0072F34C = 0;
        rec = (s8 *)func_0012FB3C(owner);
        if (rec[0x7B] == 0) {
            if (rec[0x80] == 1)
                D_0072F34C = 1;
        } else if (rec[0x7B] == 1) {
            if ((*(u32 *)(rec + 0x80) & 0xFFFF00) == 0x10100)
                D_0072F34C = 2;
        } else if (rec[0x7B] == 2) {
            if (rec[0x83] == 1)
                D_0072F34C = 3;
        }
        if (D_0072F34C) {
            func_00288498(16, 16, 0);
            func_0026CD6C(0.1f);
            D_0072F344 = func_0038AE10(m, 4, 16);
            CinemaName *key = &name;
            switch (D_0072F34C) {
            case 1:
                __builtin_memcpy(key, &D_006C73D0, sizeof(*key));
                func_0038B5C0(m, D_0072F344, D_006C7478, D_006C7488, key);
                rec[0x7B] = 1;
                break;
            case 2:
                __builtin_memcpy(key, &D_006C73F0, sizeof(*key));
                func_0038B5C0(m, D_0072F344, D_006C7478, D_006C74A8, key);
                rec[0x7B] = 2;
                break;
            case 3:
                __builtin_memcpy(key, &D_006C7410, sizeof(*key));
                func_0038B5C0(m, D_0072F344, D_006C7478, D_006C7498, key);
                rec[0x7B] = 3;
                break;
            }
            D_0072F348 = 0;
            func_0026CD6C(0.1f);
            name = D_006C7430;
            func_00362178(&name);
            func_00125F60(func_00497C90(0), 0, D_006C7470, 0, -1.0f);
            func_00125E90(func_00497C90(0), 8);
        }
    }
    cinema();
    if (in_phase(cinema(), 1) && D_0072F34C) {
        if (func_001256E0(func_00497C90(0))) {
            func_0026CCF0(0.1f);
            name = D_006C7450;
            func_00362178(&name);
            D_0072F348 = 1;
        }
    }
    if (in_phase(cinema(), 2) && D_0072F34C)
        func_0038D0A8(func_00498A38(0), 0, 0.0f, 0.0f, 0.0f, 1.0f);
    if (in_phase(cinema(), 3)) {
        if (D_0072F34C) {
            if (D_0072F348 && !func_0026CC60()) {
                func_0038B048(m, D_0072F344);
                func_00288530(16);
                func_0013296C(cinema(), func_0012EAAC);
            }
        } else {
            func_0013296C(cinema(), func_0012EAAC);
        }
    }
}
