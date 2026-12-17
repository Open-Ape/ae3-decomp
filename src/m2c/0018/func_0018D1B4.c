#include "common.h"

typedef struct { u128 a, b; } N;
typedef int v4si __attribute__((vector_size(16)));
typedef v4si R;
typedef struct { u8 pad[0x10]; u8 h10[0x790]; R q7A0; u8 pad2[0xC]; u8 h7BC; } T;
typedef struct { u8 pad[4]; T *t; } A;
extern N D_006D0E50;
s32 *func_00271710(void);
N *func_003714A0(N *, s32 *, N *);
void func_0018DD30(void *, s32);
int func_0017C614(T *, s32);

void func_0018D1B4(A *a) {
    T *s = a->t;
    T *t;
    s32 *x = func_00271710();
    N n = D_006D0E50;
    N r;
    func_003714A0(&r, x, &n);
    v4si v = (v4si)r.a;
    /* matching device: load the key before reloading the target pointer. */
    asm("" : "+r"(v) : : "memory");
    t = a->t;
    /* matching device: delay the member address calculation. */
    asm("" : "+r"(t));
    s->q7A0 = v;
    if (t->h7BC == 0) {
        func_0018DD30(t->h10, 1);
        func_0017C614(a->t, 9);
    } else {
        func_0017C614(t, 1);
    }
}
