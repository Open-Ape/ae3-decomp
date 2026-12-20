#include "common.h"

extern char *strstr(const char *, const char *);
extern s32 strlen(const char *);

/* Inferred from the "_UV" suffix and the adjacent byte stores. */
typedef struct {
    u8 pad0[0x10];
    char name[0x24];
    s8 u;
    s8 v;
} Obj_16D84C;

/* matching device: inline the first clamp so the two destinations stay distinct. */
static inline void SetDigit(s8 *dst, s32 x)
{
    /* matching device: form the first destination before limiting the value. */
    asm("" : : "r"(dst));
    s32 cap = 9;
    /* matching device: load the cap before testing x. */
    asm("" : "+r"(x) : "r"(cap));
    s32 y = x < 10 ? x : cap;
    *dst = x > 0 ? y : 1;
}

void func_0016D84C(Obj_16D84C *self)
{
    char *s = strstr(self->name, "_UV");
    if (s == NULL || strlen(s) != 5) {
        return;
    }

    s32 u = s[3] - '0';
    s32 v = s[4] - '0';
    SetDigit(&self->u, u);

    /* matching device: finish the first store before clamping v. */
    asm volatile("" ::: "memory");
    s8 *dst = &self->v;
    s32 value;
    if (v > 0) {
        /* matching device: keep the destination live on both paths. */
        asm("" : : "r"(dst));
        /* matching device: keep the comparison in t6 for the conditional move. */
        register s32 belowLimit asm("t6") = v < 10;
        value = 9;
        /* matching device: select the digit without a second branch. */
        asm("movn %0,%1,%2" : "+r"(value) : "r"(v), "r"(belowLimit));
    } else {
        /* matching device: use the same destination for the lower bound. */
        asm("" : : "r"(dst));
        value = 1;
    }
    *dst = value;
}
