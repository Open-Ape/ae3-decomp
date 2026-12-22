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

extern void func_0054DA28(void *);
extern void func_002D2134(Group *, void *);
extern void func_002D21D8(Group *, void *);
extern char D_006FCD28[];
extern char D_006FCD40[];
extern char D_006FCD50[];
extern char D_006FCD60[];
extern char D_006FCD78[];
extern char D_006FCD90[];
extern char D_006FCD98[];

#ifdef VERSION_SCPS_15096
enum {
    FIRST_RESOURCE = 0x614,
    SECOND_RESOURCE = 0x618
};
#else
enum {
    FIRST_RESOURCE = 0x618,
    SECOND_RESOURCE = 0x61C
};
#endif

s32 func_002D28E8(u8 *self) {
    Group *p;
    void *r;

    p = create();
    *(Group **)(self + 0x54C) = p;
    if (!p) return -1;
    r = func_0038FCC4(manager(), D_006FCD40, D_006FCD28, D_006FCD50);
    if (!r) return -1;
    func_0038D2DC(p, r);
    func_0038D610(p, 0x21);
    func_0038DA5C(p, 4);

    p = create();
    *(Group **)(self + 0x550) = p;
    if (!p) return -1;
    r = func_0038FCC4(manager(), D_006FCD60, D_006FCD28, D_006FCD50);
    if (!r) return -1;
    func_0038D2DC(p, r);
    func_0038D610(p, 0x1B);
    func_0038DA5C(p, 4);
    func_002D2134(p, self + 0x50);

    p = create();
    *(Group **)(self + 0x554) = p;
    if (!p) return -1;
    r = func_0038FCC4(manager(), D_006FCD78, D_006FCD28, D_006FCD50);
    if (!r) return -1;
    func_0038D2DC(p, r);
    func_0038D610(p, 0x1B);
    func_0038DA5C(p, 4);
    func_002D21D8(p, self + 0xA0);
    r = func_0038FCC4(manager(), D_006FCD90, D_006FCD28, D_006FCD50);
    *(void **)(self + FIRST_RESOURCE) = r;
    /* Retail stores zero at address zero on this failure path. */
    if (!r) *(s32 *)r = 0;
    r = func_0038FCC4(manager(), D_006FCD98, D_006FCD28, D_006FCD50);
    *(void **)(self + SECOND_RESOURCE) = r;
    /* Retail stores zero at address zero on this failure path. */
    if (!r) *(s32 *)r = 0;
    func_0054DA28(self);
    return 0;
}
