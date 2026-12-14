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

extern _Bool func_00288498(s32, s32, s32);
extern void func_002C2C60(Group *, void *);
extern void func_002C2E8C(Group *, void *);
extern void func_002C2B54(Group *, void *);
extern char D_006F9FF0[];
extern char D_006FA000[];
extern char D_006FA010[];
extern char D_006FA020[];
extern char D_006FA028[];
extern char D_006FA038[];

s32 func_002C2F48(u8 *self) {
    Group *p;
    void *r;

    *(s32 *)(self + 0x298) = 0;
    func_00288498(4, 0x10, 0x20);

    p = create();
    *(Group **)(self + 0x2A0) = p;
    if (!p) return -1;
    r = func_0038FCC4(manager(), D_006FA000, D_006F9FF0, D_006FA010);
    if (!r) return -1;
    func_0038D2DC(p, r);
    func_0038D610(p, 4);
    func_0038DA5C(p, 4);
    func_002C2C60(p, self + 0xB4);

    p = create();
    *(Group **)(self + 0x2A8) = p;
    if (!p) return -1;
    r = func_0038FCC4(manager(), D_006FA020, D_006F9FF0, D_006FA010);
    if (!r) return -1;
    func_0038D2DC(p, r);
    func_0038D610(p, 4);
    func_0038DA5C(p, 4);
    func_002C2E8C(p, self + 0x238);

    p = create();
    *(Group **)(self + 0x2B0) = p;
    if (!p) return -1;
    r = func_0038FCC4(manager(), D_006FA028, D_006F9FF0, D_006FA010);
    if (!r) return -1;
    func_0038D2DC(p, r);
    func_0038D610(p, 4);
    func_0038DA5C(p, 4);
    func_002C2B54(p, self + 0x20);

    p = create();
    *(Group **)(self + 0x2AC) = p;
    if (!p) return -1;
    r = func_0038FCC4(manager(), D_006FA038, D_006F9FF0, D_006FA010);
    if (!r) return -1;
    func_0038D2DC(p, r);
    func_0038D610(p, 4);
    func_0038DA5C(p, 4);
    *(s32 *)(self + 0x2A4) = 0;
    return 0;
}
