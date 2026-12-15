#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef struct { v4si a; v4si b; } K;
typedef struct { u8 pad[0x3B8]; s32 h3B8; } T;
typedef struct { u8 pad[0xCC]; u8 bCC; } R;
extern u8 D_006B99E8[];
extern u8 D_00649910[];
s32 func_001CEC08(K *);
void *func_00246F88(void *, s32);
T *func_001CEBC4(void *, K *);

void func_00108930(K *p) {
    K k = *p;
    T *t = func_001CEBC4(func_00246F88(D_006B99E8, func_001CEC08(p)), &k);
    if (t != NULL) {
        ((R *)(D_00649910 + t->h3B8))->bCC = 1;
    }
}
