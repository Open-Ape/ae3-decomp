#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800(M2C_UNK);                    /* extern */
extern M2C_UNK *D_0063F970;

/* The Japanese version replaces an object that is already there; the later versions keep it. */
#ifdef VERSION_SCPS_15096
void func_001ED2B0(void) {
    M2C_UNK *created;
    M2C_UNK *old = D_0063F970;

    if (old != NULL) {
        func_001ED284(old);
        _ZdlPv(old);
    }
    created = func_0041B800(4);
    func_001ED218(created);
    D_0063F970 = created;
}
#else
void func_001ED2B0(void) {
    M2C_UNK *created;

    if (D_0063F970 == NULL) {
        created = func_0041B800(4);
        func_001ED218(created);
        D_0063F970 = created;
    }
}
#endif
