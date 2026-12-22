#include "common.h"

void func_003658C8();                               /* static */
extern u8 D_00697F95;

void func_0036352C(void) {
#ifdef VERSION_SCPS_15096
    func_003634D8();
    func_003658C8();
#else
    if (D_00697F95 != 0) {
        func_003634D8();
        func_003658C8();
        D_00697F95 = 0;
    }
#endif
}
