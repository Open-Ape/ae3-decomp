#include "common.h"
#include "m2c_macros.h"

s32 gthread_createKey(M2C_UNK *, M2C_UNK *);
extern s32 D_0069E688;
extern M2C_UNK (*D_0069E690)();
extern M2C_UNK (*D_0069E694)();
extern M2C_UNK D_007696C0;
extern M2C_UNK get_globals_dtor;

/* Creates the key under which each thread keeps its exception state; runs only once. */
void get_globals_init(void) {
    D_0069E688 = gthread_createKey(&D_007696C0, &get_globals_dtor) == 0;
}
