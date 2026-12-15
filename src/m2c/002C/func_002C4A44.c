#include "common.h"

typedef struct { u128 v; } T;
typedef struct { u8 pad[0x60]; T *f60; } G;
extern G *D_00693A58;
void func_00547AC4(G *);

static inline u128 Get(void) {
    if (D_00693A58->f60 != NULL) {
        return D_00693A58->f60->v;
    }
    return 0;
}

u128 func_002C4A44(void) {
    u128 v;
    if (D_00693A58 == NULL) {
        return 0;
    }
    v = Get();
    func_00547AC4(D_00693A58);
    return v;
}
