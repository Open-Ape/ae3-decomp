#include "common.h"

typedef struct {
    s32 count;
    s32 max_count;
    s32 init_count;
    s32 wait_threads;
    u32 attr;
    u32 option;
} SemaParam;

extern char D_0072B940[];
extern char D_0072B950[];
extern s32 D_006A1EA8;
extern s32 D_006A1EAC;
s32 CreateSema(SemaParam *);

void supplement_crt0(void)
{
    SemaParam s1;
    SemaParam s2;

    s1.max_count = 1;
    s1.init_count = 1;
    s1.option = (u32)D_0072B940;
    s2.max_count = 1;
    s2.init_count = 1;
    s2.option = (u32)D_0072B950;
    D_006A1EA8 = CreateSema(&s1);
    D_006A1EAC = CreateSema(&s2);
}
