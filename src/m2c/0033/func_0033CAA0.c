#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0033C9FC(void *);                      /* extern */

void func_0033CAA0(void *arg0) {
    void *temp_t7;

    func_0033C9FC(M2C_FIELD(arg0, void **, 4));
    temp_t7 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0xC);
    if (temp_t7 != NULL) {
        func_0033BD9C(temp_t7);
    }
}
