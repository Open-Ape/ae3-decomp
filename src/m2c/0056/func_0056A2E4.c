#include "common.h"

typedef struct {
    void *vt;
    void *actor;
    u8 pad8[0x40];
    f32 f48;
} T;

void func_0030FFD0(void *, int);
void func_0056AAB0(T *);
u8 func_0056AD88(T *);

static inline int Bit(int v, int n)
{
    return (u8)((v >> n) & 1);
}

u8 func_0056A2E4(T *p, int arg)
{
    if (Bit(arg, 1)) {
        func_0030FFD0(p->actor, 0);
        return 1;
    } else {
        if (p->f48 == 0.0f)
            func_0056AAB0(p);
        return func_0056AD88(p);
    }
}
