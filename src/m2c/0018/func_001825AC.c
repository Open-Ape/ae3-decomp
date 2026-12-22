#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002801EC(s32, s32);                    /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
extern M2C_UNK D_006AA808;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AA808;
    func_002801EC(M2C_FIELD(arg0, s32 *, 0x200), M2C_FIELD(arg0, s32 *, 0x204));
    if (release)
        func_0041A3B0(arg0);
}

void func_00182554(void *arg0) {
    destroy(arg0, 0);
}

void func_00182580(void *arg0) {
    destroy(arg0, 0);
}

void func_001825AC(void *arg0) {
    destroy(arg0, 1);
}
