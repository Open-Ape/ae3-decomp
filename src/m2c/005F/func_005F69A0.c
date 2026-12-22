#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_005F6A98();                            /* extern */

typedef struct { u8 b[64]; } E69A0;
typedef struct { u8 pad[0x18]; E69A0 *cur; E69A0 *first; } S69A0;
static inline void destroy69A0(E69A0 *p) { (void)p; }
void func_005F69A0(S69A0 *arg0) {
    if (arg0->cur != arg0->first) {
        arg0->cur = arg0->cur - 1;
        destroy69A0(arg0->cur);
    } else {
        func_005F6A98(arg0);
    }
}
