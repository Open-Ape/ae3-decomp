#include "common.h"
#include "m2c_macros.h"

s32 (***DebugMenuItems_get(s32, s32))(M2C_UNK);
M2C_UNK FilmEffect_construct();
M2C_UNK FilmEffect_destruct();
M2C_UNK operator_delete();
M2C_UNK **operator_new();
M2C_UNK **filmEffect_getInstance();
extern M2C_UNK **buttonHelp_instance __attribute__((weak));
extern M2C_UNK **D_006A5A98 __attribute__((weak));
extern M2C_UNK **D_006A5B00;
extern M2C_UNK **D_006A5B00 __attribute__((weak));

/* The object that draws the film effect and plain colored areas over the picture; made at the first call, deleted if
 * the argument is 1. */
M2C_UNK **filmEffect_getInstance(s32 arg0) {
    void *p = D_006A5B00;
    if (p != NULL && (arg0 & 0xFF)) {
        FilmEffect_destruct(p);
        operator_delete(p);
        D_006A5B00 = NULL;
    } else if (D_006A5B00 == NULL) {
        p = (void *)operator_new(0x10);
        FilmEffect_construct(p);
        D_006A5B00 = p;
    }
    return D_006A5B00;
}
