#include "common.h"

/* matching device: -fno-strict-aliasing preserves the order of the name and key loads. */
typedef int v4si __attribute__((vector_size(16)));
/* The key is passed by value as two aligned quadwords. */
typedef struct { u128 a, b; } Key;

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: pack the ZW pair before the XY constants. */
    v4si xy;
    s128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw((v4si)zw, xy);
}

/* The table at +0xF4 is addressed relative to a subobject at +4. */
typedef struct {
    u8 pad0[0xF0];
    const char *names[3];
} Sub;

typedef struct {
    u8 pad0[0xE0];
    u16 counter, mode;
    u8 padE4[0x1C];
    s32 count;
    s32 handle;
} Self;

s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001F0268(void *);
#ifdef VERSION_SCPS_15096
void func_001E7614(void *, v4si);
#else
void func_001E7614(void *, v4si, u8);
#endif
void func_001E45A0(void *, s32);
void func_001E71C0(void *);
void func_0035AB88(Key *, const char *);
s32 func_001E8BE8(const char *, const char *, Key);
void *func_0038AA78(void *, s32);
s32 func_00362178(const Key *);
void func_0026CCF0(f32);
void func_002D32A4(Self *);
extern Key D_006FD050;
extern char D_00699D38[];
extern char D_006FD070[];
extern char D_006FD078[];
extern char D_006FD088[];

void func_002D32F0(Self *self)
{
    Key key;
    if ((s32)func_0038AA78(D_00699D38, 0) == 5 || (s32)func_0038AA78(D_00699D38, 0) == 6) {
        if (func_0037052C(self->handle) & 0xFF)
            func_001F0268((void *)func_003704E8(self->handle));
        Sub *sub = (Sub *)((u8 *)self + 4);
        if (sub->names[self->count]) {
            key = D_006FD050;
            self->handle = func_001E8BE8(D_006FD070, sub->names[self->count], key);
            func_001E45A0((void *)func_003704E8(self->handle), 0);
#ifdef VERSION_SCPS_15096
            func_001E7614((void *)func_003704E8(self->handle), Vec4(64, 232, 1, 1));
#else
            func_001E7614((void *)func_003704E8(self->handle), Vec4(64, 232, 1, 1), 0);
#endif
            func_001E71C0((void *)func_003704E8(self->handle));
            self->count++;
            func_0035AB88(&key, D_006FD078);
            func_00362178(&key);
        } else {
            /* matching device: prepare the mode in t6 before loading the counter. */
            register s32 mode asm("t6") = 4;
            s32 next = self->counter;
            self->mode = mode;
            /* matching device: store the mode before advancing the counter. */
            asm("" : : "m"(self->mode));
            next += 1;
            /* matching device: release t6 for the floating-point constant address. */
            asm("" : "+r"(next) : : "t6");
            self->counter = next;

            func_0026CCF0(0.3f);
            func_0035AB88(&key, D_006FD088);
            func_00362178(&key);
            func_002D32A4(self);
        }
    }
}
