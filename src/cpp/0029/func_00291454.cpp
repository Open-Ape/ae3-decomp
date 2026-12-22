#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct Vec4 {
    v4si v;

    void set(f32 x, f32 y, f32 z, f32 w)
    {
        v2di xy, zw;
        __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        v = __builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
    }
};

/* A 32-byte name seen as characters or as two quadwords. */
union NameData {
    char text[32];
    u128 q[2];
};

struct Name {
    u128 a, b;

    void clear()
    {
        a = 0;
        /* matching device: the character view makes this store alias the others, which keeps the retail store order */
        ((NameData *)this)->q[1] = 0;
    }
};

/* An object with only a virtual table. */
struct Handler {
    const void *vtable;

    Handler();
};

extern "C" {
extern const u8 D_006AFA90[];
extern Name D_0073FD10, D_0073FD60;
extern Vec4 D_0073FD30, D_0073FD40, D_0073FD50;
extern Handler *D_0063F90C;
void func_00291454(s32 init, s32 priority);
}

inline Handler::Handler()
{
    vtable = D_006AFA90;
}

/* Static initialization of the file: two empty names, three vectors and one heap object. */
void func_00291454(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        D_0073FD10.clear();
        D_0073FD30.set(0.0f, 30.0f, 200.0f, 0.0f);
        D_0073FD40.set(0.0f, 5.0f, 200.0f, 0.0f);
        D_0073FD50.set(0.0f, 3.14159274f, 0.0f, 0.0f);
        D_0073FD60.clear();
        D_0063F90C = new Handler;
    }
}
