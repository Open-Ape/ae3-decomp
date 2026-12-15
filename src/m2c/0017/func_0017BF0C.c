#include "common.h"

typedef struct { u8 pad[0x10]; char *h10; } U;
typedef struct { u8 pad[8]; U *u; u8 pad2[0x4EC]; u8 a4F8[4]; } S;
extern char *D_006A663C;
s32 strncmp(const char *, const char *, u32);
void func_0017C39C(void *, s32);
void func_0018B5E8(void *, s32);

void func_0017BF0C(void *a, void *t, S *p) {
    if (strncmp(p->u->h10 + 0x100, D_006A663C, 3) == 0) {
        func_0017C39C(t, 12);
    } else {
        func_0017C39C(t, 2);
    }
    func_0018B5E8(p->a4F8, 1);
}
