#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: the two half packs are asm ppacw (z,w first) so they keep the retail order. */
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

typedef struct Obj {
    u8 pad00[0x10];
    char name[0x20];
    s32 handle;
    s32 state;
} Obj;

extern char D_006E6DF8[];
extern char D_006E6E50[];
extern u8 D_00699D38[];
s32 sprintf(char *, const char *, ...);
s32 func_001E8D68(char *, char *);
s32 func_003704E8(s32);
#ifdef VERSION_SCPS_15096
void func_001E7614(s32, v4si);
#else
void func_001E7614(s32, v4si, s32);
#endif
s32 func_0038AA78(void *, s32);
void func_0020B0E4(s32);
void func_0020B114(void);
void func_001F0268(s32);

s32 func_004EF700(Obj *self) {
    char buf[0x80];

    if (self->state == 0) {
        sprintf(buf, D_006E6DF8, self->name);
        self->handle = func_001E8D68(D_006E6E50, buf);
#ifdef VERSION_SCPS_15096
        func_001E7614(func_003704E8(self->handle), Vec4(64.0f, 200.0f, 1.0f, 1.0f));
#else
        func_001E7614(func_003704E8(self->handle), Vec4(64.0f, 200.0f, 1.0f, 1.0f), 0);
#endif
        self->state++;
    } else if (func_0038AA78(D_00699D38, 0) == 5) {
        func_0020B0E4(-1);
        func_0020B114();
        func_001F0268(func_003704E8(self->handle));
        return 0;
    }
    return 1;
}
