#include "common.h"

typedef struct {
    s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C;
} MemInfo;

typedef struct {
    s32 f0, f4, f8;
    void *err;
} Reent;

void func_00103004(MemInfo *);
s32 fprintf(void *, const char *, ...);

extern Reent *_impure_ptr;
extern const char D_006B8008[];
extern const char D_006B8028[];
extern const char D_006B8048[];

/* prints heap statistics to stderr */
void func_0010319C(void)
{
    MemInfo info;
    func_00103004(&info);
    fprintf(_impure_ptr->err, D_006B8008, info.f14);
    fprintf(_impure_ptr->err, D_006B8028, info.f0 + info.f10);
    fprintf(_impure_ptr->err, D_006B8048, info.f1C + info.f10);
}

