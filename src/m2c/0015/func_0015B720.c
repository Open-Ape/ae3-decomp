#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015B1E4();
M2C_UNK func_0015B930();

/* The Japanese version takes no arguments and also calls func_0015B4FC. */
#ifdef VERSION_SCPS_15096
void func_0015B720(void) {
    func_0015B1E4();
    func_0015B4FC();
    func_0015B930();
}
#else
void func_0015B720(s32 argc, char **argv) {
    func_0015B1E4(argc, argv);
    func_0015B930();
}
#endif
