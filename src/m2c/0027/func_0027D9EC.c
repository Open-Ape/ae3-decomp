#include "common.h"

typedef struct { u8 pad[0x70]; s32 i70; s32 i74; } S;
extern char D_006ED9F0[], D_006EDA00[];
s32 strcmp(const char *, const char *);

/* matching device: extract the low word of the vector. */
static inline s32 LowWord(u128 v) {
    s32 value;
    __asm__("sll %0,%1,0" : "=r"(value) : "r"(v));
    return value;
}

void func_0027D9EC(S *p, char *s, u128 v) {
    if (strcmp(s, D_006ED9F0) == 0) {
        p->i70 = LowWord(v);
    } else if (strcmp(s, D_006EDA00) == 0) {
        p->i74 = LowWord(v);
    }
}
