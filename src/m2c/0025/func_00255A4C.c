#include "common.h"

/* matching device: compare packed words and collapse the four lane flags. */
static inline int EQ128(u128 a, u128 b)
{
    int r;
    __asm__("pceqw %0, %1, %2\n\t"
            "ppach %0, $0, %0\n\t"
            "nor %0, $0, %0\n\t"
            "sltiu %0, %0, 1"
            : "=r"(r)
            : "r"(a), "r"(b));
    return r;
}

s32 func_00252BFC(void **, const char *);
void func_00252C38(void **);
void **func_00252E1C(void);
int snprintf(char *, u32, const char *, ...);
extern u8 D_006354FC;
extern char D_00649548[128];
extern s128 D_00649650[2];
extern const char D_006EB830[];

void func_00255A4C(const s128 *name)
{
    if (!D_006354FC) {
        s128 a = name[0];
        s128 *cached = D_00649650;
        /* matching device: initialize the result after the two key loads. */
        register s128 b asm("t6") = cached[0];
        s32 same = 0;
        asm("" : "+r"(same) : "r"(a), "r"(b));
        if (EQ128(a, b)) {
            /* matching device: load the second half only after the first comparison. */
            asm volatile("" : : : "memory");
            same = EQ128(name[1], cached[1]) != 0;
        }
        if (!(u8)same) {
            func_00252C38(func_00252E1C());
            snprintf(D_00649548, 0x80, D_006EB830, name);
            func_00252BFC(func_00252E1C(), D_00649548);
            D_00649650[0] = name[0];
            cached[1] = name[1];
        }
    }
}
