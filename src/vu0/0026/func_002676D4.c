/* matching device: -mvu0-use-vf1-vf31 enables the vf0 read. */
#include "common.h"
#include "m2c_ee_packed.h"
typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 holds the constant vector (0, 0, 0, 1). */
register Vec zero asm("vf0");
typedef struct { s128 row[4]; } Matrix;

/* The end pointer is also referenced by its own address inside the loop. */
extern struct { void **first, **last; } D_006496E0;
extern void **D_006496E4;
extern u8 D_006ECDA8[];
void func_0024B820(void *, u32);
void func_0024B828(void *);
void func_00441F40(void *);
void func_002906C8(Matrix *, void *, s32);

void func_002676D4(void)
{
    Matrix m, tmp;
    void **it;
    /* matching device: reload the cursor in t7 after the matrix call. */
    register void **cur asm("t7");
    func_0024B820(D_006ECDA8, 0x8000C0C0);
    /* matching device: use t6 for the initial comparison. */
    register void **begin asm("t6") = D_006496E0.first;
    it = begin;
    if (begin != D_006496E0.last) {
        cur = begin;
        /* matching device: copy the cursor after saving it on the stack. */
        asm("" : "+r"(cur) : "m"(it));
        do {
            void *obj = *cur;
            func_00441F40(&tmp);
            s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)zero));
            s128 y = m2c_ee_pcpyud(w, 0);
            s128 x = m2c_ee_prot3w(y);
            s128 z = m2c_ee_prot3w(x);
            tmp.row[0] = x;
            tmp.row[1] = y;
            tmp.row[2] = z;
            tmp.row[3] = w;
            m = tmp;
            func_002906C8(&m, obj, 0);
            cur = it + 1;
            it = cur;
        } while (cur != D_006496E4);
    }
    func_0024B828(D_006ECDA8);
}
