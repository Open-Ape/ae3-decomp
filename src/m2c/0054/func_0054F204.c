#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
M2C_UNK func_00278014(void *);                      /* extern */

void func_0054F204(void *arg0) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0x80);
    M2C_FIELD(temp_a0, s8 *, 0xA2) = 1;
    func_00278014(temp_a0);
}
