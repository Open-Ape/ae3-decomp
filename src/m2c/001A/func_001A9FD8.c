#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { u8 pad[0x30]; v4si q30; } T;
typedef struct { u8 pad[0x3A0]; void **h3A0; } S;
int func_00221644(void);
void *func_0018B2C4(void **, v4si *);
int func_0018904C(void *, s32);

s32 func_001A9FD8(S *p, void *q) {
    v4si v;
    if (p->h3A0 != NULL) {
        v4si tmp = ((T *)func_00221644())->q30;
        /* matching device: finish the vector load before setting up the next call. */
        __asm__("" : "+r"(tmp));
        v = tmp;
        if (func_0018B2C4(p->h3A0, &v) != NULL) {
            func_0018904C(q, 2);
        }
    }
    return 0;
}
