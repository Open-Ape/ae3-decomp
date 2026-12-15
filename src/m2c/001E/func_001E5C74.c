#include "common.h"

typedef struct { u8 pad[0xB8]; char *sB8; void *hBC; } X;
typedef struct { u8 pad[0x18]; X *x; } S;
extern char D_006DB930[];
u32 strlen(const char *);
void *func_001E1FA4(s32, const char *);
void func_001F12B0(char *, s32, void *, s32);

void func_001E5C74(S *p) {
    s32 n = strlen(p->x->sB8);
    s32 m = n * 3;
    p->x->hBC = func_001E1FA4(m, D_006DB930);
    func_001F12B0(p->x->sB8, n, p->x->hBC, m);
}
