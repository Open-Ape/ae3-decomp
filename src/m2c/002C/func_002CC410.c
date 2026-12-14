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

extern void *func_0038E4BC(Group *, char *);
extern char D_006FBD20[];
extern char D_006FBD30[];
extern char D_006FBD40[];
extern char D_006FBD50[];
extern char D_006FBD60[];
extern char D_006FBD70[];

s32 func_002CC410(u8 *self) {
    Group *p;
    void *r;

    p = create();
    *(Group **)(self + 0x34) = p;
    if (!p) return -1;
    r = func_0038FCC4(manager(), D_006FBD30, D_006FBD20, D_006FBD40);
    if (!r) return -1;
    func_0038D2DC(p, r);
    func_0038D610(p, 0x21);
    func_0038DA5C(p, 4);

    p = create();
    *(Group **)(self + 0x38) = p;
    if (!p) return -1;
    r = func_0038FCC4(manager(), D_006FBD50, D_006FBD20, D_006FBD40);
    if (!r) return -1;
    func_0038D2DC(p, r);
    func_0038D610(p, 0x21);
    func_0038DA5C(p, 4);

    p = create();
    *(Group **)(self + 0x3C) = p;
    if (!p) return -1;
    r = func_0038FCC4(manager(), D_006FBD60, D_006FBD20, D_006FBD40);
    if (!r) return -1;
    func_0038D2DC(p, r);
    func_0038D610(p, 0x21);
    func_0038DA5C(p, 4);
    *(void **)(self + 0x20) = func_0038E4BC(p, D_006FBD70);
    *(s32 *)(self + 0x40) = -1;
    *(s32 *)(self + 0x44) = 0;
    return 0;
}
