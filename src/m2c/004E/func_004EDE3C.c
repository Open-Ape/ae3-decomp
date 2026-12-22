#include "common.h"

/* Offsets inferred from the sibling functions that build the same group; names are inferred. */
typedef struct { u8 pad[8]; f32 length; } Clip;
typedef struct { Clip *clip; s32 field4, field8, fieldC, field10, field14, field18; } Group;
typedef struct { Group *group; f32 time, rate; s32 kind; } Fade;
typedef struct { u8 unused; } Loader;

void *_Znwj(u32);
void func_0038D280(Group *);
typedef struct Layout Layout;
void func_0038D2DC(Group *, Layout *);
void func_0038D610(Group *, s32);
void func_0038DA5C(Group *, s32);
void func_0038E0F4(Group *, s32);
s32 func_0038FCC4(Loader *, const char *, const char *, const char *);

/* matching device: the weak declaration makes the compiler annul the delay slot that loads the pointer. */
extern Loader *D_006A3320 __attribute__((weak));
extern const char D_006E5D90[], D_006E5DA0[], D_006E60D0[], D_006E60E8[], D_006E6100[];
extern u8 D_0073B66C;

/* The shared loader is created on first use, then loads the named clip into the group. */
#define LOAD_CLIP(group, name)                                                                      \
    do {                                                                                            \
        const char *left, *right;                                                                   \
        if (!D_006A3320)                                                                            \
            D_006A3320 = _Znwj(sizeof(Loader));                                                     \
        left = D_006E5D90;                                                                          \
        right = D_006E5DA0;                                                                         \
        /* matching device: form both shared arguments in each branch instead of after the merge. */\
        asm("" : "+r"(left), "+r"(right));                                                          \
        func_0038D2DC(group, (Layout *)func_0038FCC4(D_006A3320, name, left, right));               \
    } while (0)

void func_004EDE3C(Fade *self, s32 kind)
{
    Group *group = _Znwj(sizeof(Group));

    group->clip = NULL;
    group->field8 = 0;
    group->field4 = 0;
    group->fieldC = 0;
    group->field10 = 0;
    group->field14 = 0;
    self->group = group;
    if (kind >= 3)
        LOAD_CLIP(group, D_006E60D0);
    else if (D_0073B66C && kind == 0)
        LOAD_CLIP(group, D_006E60E8);
    else
        LOAD_CLIP(group, D_006E6100);
    func_0038D610(group, 17);
    func_0038DA5C(self->group, 12);
    func_0038E0F4(self->group, 5);
    func_0038D280(self->group);
    self->kind = kind;
    self->time = self->group->clip->length - 1.0f;
    self->rate = 0.0f;
}
