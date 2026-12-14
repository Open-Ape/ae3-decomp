#include "common.h"

typedef struct {
    void *resource;
    int f4, f8, fC, f10, f14, f18;
} Group;

extern void *_Znwj(unsigned int);
extern void *D_006A3320 __attribute__((weak));
extern void *func_0038FCC4(void *, char *, char *, char *);
extern void func_0038D2DC(Group *, void *);
extern void func_0038D610(Group *, int);
extern void func_0038DA5C(Group *, int);
static inline Group *create(void) {
    Group *p = _Znwj(sizeof(Group));
    p->resource = 0;
    p->f8 = 0;
    p->f4 = 0;
    p->fC = 0;
    p->f10 = 0;
    p->f14 = 0;
    return p;
}

static inline void *manager(void) {
    if (!D_006A3320)
        D_006A3320 = _Znwj(1);
    return D_006A3320;
}

extern void func_0038D280(Group *);
extern int func_0035E404(char *);
extern s32 func_0035E4AC(u32);
extern s32 func_0035E678(u32, s32);
extern s32 func_0035E5FC(u32, s32);
extern f32 func_00367E20(s32, f32);
extern s32 D_006981A8;
extern void func_002D9084(Group *, void *);
extern void func_002D91CC(Group *, void *);
extern void func_002D90F8(Group *, void *);
extern void func_002D9270(Group *, void *);
extern void func_002D92FC(Group *, void *);
extern char D_006FD7B0[];
extern char D_006FD7C8[];
extern char D_006FD7D8[];
extern char D_006FD7E8[];
extern char D_006FD7F8[];
extern char D_006FD808[];
extern char D_006FD818[];
extern char D_006FD828[];
extern char D_006FD838[];

s32 func_002D93B8(u8 *self) {
    Group *p;
    void *r;

    p = create();
    *(Group **)(self + 0x1B8) = p;
    if (!p) return -1;
    r = func_0038FCC4(manager(), D_006FD7C8, D_006FD7B0, D_006FD7D8);
    if (!r) return -1;
    func_0038D2DC(p, r);
    func_0038D610(p, 0x21);
    func_0038DA5C(p, 4);

    p = create();
    *(Group **)(self + 0x1B4) = p;
    if (!p) return -1;
    r = func_0038FCC4(manager(), D_006FD7E8, D_006FD7B0, D_006FD7D8);
    if (!r) return -1;
    func_0038D2DC(p, r);
    func_0038D610(p, 0x1B);
    func_0038DA5C(p, 4);
    func_002D9084(p, self + 0x20);

    p = create();
    *(Group **)(self + 0x1C0) = p;
    if (!p) return -1;
    r = func_0038FCC4(manager(), D_006FD7F8, D_006FD7B0, D_006FD7D8);
    if (!r) return -1;
    func_0038D2DC(p, r);
    func_0038D610(p, 0x1B);
    func_0038DA5C(p, 4);
    func_002D91CC(p, self + 0xC0);

    p = create();
    *(Group **)(self + 0x1BC) = p;
    if (!p) return -1;
    r = func_0038FCC4(manager(), D_006FD808, D_006FD7B0, D_006FD7D8);
    if (!r) return -1;
    func_0038D2DC(p, r);
    func_0038D610(p, 0x1B);
    func_0038DA5C(p, 4);
    func_002D90F8(p, self + 0x50);

    p = create();
    *(Group **)(self + 0x1C4) = p;
    if (!p) return -1;
    r = func_0038FCC4(manager(), D_006FD818, D_006FD7B0, D_006FD7D8);
    if (!r) return -1;
    func_0038D2DC(p, r);
    func_0038D610(p, 0x1B);
    func_0038DA5C(p, 4);
    func_002D9270(p, self + 0x110);

    p = create();
    *(Group **)(self + 0x1C8) = p;
    if (!p) return -1;
    r = func_0038FCC4(manager(), D_006FD828, D_006FD7B0, D_006FD7D8);
    if (!r) return -1;
    func_0038D2DC(p, r);
    func_0038D610(p, 0x17);
    func_0038D280(p);
    func_0038DA5C(p, 4);
    func_002D92FC(p, self + 0x150);
    *(int *)(self + 0x1D4) = 0;
    *(s16 *)(self + 0x1CC) = 0;
    *(int *)(self + 0x1D0) = 0;
    {
        int *id = (int *)(self + 0x1DC);
        *id = func_0035E404(D_006FD838);
        if (*id != -1) {
            func_0035E4AC(*id);
            func_0035E678(*id, (s32)(func_00367E20(D_006981A8, 1.0f) * 100.0f));
        }
        func_0035E5FC(*id, 1);
    }
    return 0;
}
