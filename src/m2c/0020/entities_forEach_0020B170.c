#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK **D_00647A5C;

static inline u8 func_0020B170_ok(void *e) {
    u8 r = 0;
    if (e != NULL) {
        r = M2C_FIELD(e, u32 *, 0x4C) < 2U;
    }
    return r;
}

void entities_forEach_0020B170(void **arg0) {
    void **p;
    void **end;
    void *e;

    p = (void **)((u8 *)D_00647A5C + 8);
    end = (void **)((u8 *)D_00647A5C + 0x408);
    for (; p != end; p++) {
        e = *p;
        if (func_0020B170_ok(e)) {
            M2C_FIELD(*arg0, void (**)(void **, void *), 8)(arg0, e);
        }
    }
}
