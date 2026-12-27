#include "common.h"

/* The two reference increments and data pointers suggest empty strings. */
typedef struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
} Rep;

typedef struct Vec4 {
    s32 x, y, z, w;
} Vec4;

/* The class of demo_player.h. The first two members are pointers there; with float zeros the stores come in the order of
   the original. */
typedef struct Obj {
    f32 f0;
    f32 f4;
    s32 f8;
    s32 fC;
    u8 pad10[9];
    u8 f19;
    u8 pad1A[2];
    s32 f1C;
    char *s20;
    char *s24;
    u8 pad28[8];
    u8 sub30[0x50];
    Vec4 v80;
} Obj;

extern Rep D_00772900;
void allocator_destruct_Char(void *a);
void Subtitles_construct(void *p);
Vec4 *screen_getOptions(void);

/* The constructor of the demo player. */
void DemoPlayer_construct(Obj *self) {
    u128 allocator;

    self->f1C = 0;
    self->f0 = 0.0f;
    D_00772900.ref++;
    self->f4 = 0.0f;
    self->s20 = (char *)(&D_00772900 + 1);
    self->f8 = 0;
    self->fC = 0;
    self->f19 = 0;
    allocator_destruct_Char(&allocator);
    D_00772900.ref++;
    self->s24 = (char *)(&D_00772900 + 1);
    allocator_destruct_Char(&allocator);
    Subtitles_construct(self->sub30);
    self->v80 = *screen_getOptions();
}
