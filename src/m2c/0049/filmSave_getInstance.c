#include "common.h"
#include "m2c_macros.h"

M2C_UNK FilmSave_construct();
M2C_UNK FilmSave_destruct();
s32 (***DebugMenuItems_get(s32, s32))(M2C_UNK);
M2C_UNK operator_delete();
M2C_UNK **operator_new();
M2C_UNK **filmSave_getInstance();
extern M2C_UNK **buttonHelp_instance __attribute__((weak));
extern M2C_UNK **D_006A5A98 __attribute__((weak));
extern M2C_UNK **D_006A5B04;
extern M2C_UNK **D_006A5B04 __attribute__((weak));

/* The object that remembers the current job on the memory card; made at the first call, deleted if the argument is 1. */
M2C_UNK **filmSave_getInstance(s32 arg0) {
    void *p = D_006A5B04;
    if (p != NULL && (arg0 & 0xFF)) {
        FilmSave_destruct(p);
        operator_delete(p);
        D_006A5B04 = NULL;
    } else if (D_006A5B04 == NULL) {
        p = (void *)operator_new(0x24);
        FilmSave_construct(p);
        D_006A5B04 = p;
    }
    return D_006A5B04;
}
