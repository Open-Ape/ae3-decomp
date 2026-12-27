#include "common.h"

u64 udivmoddi4_udivdi3(u64, u64, u64 *);

u64 __udivdi3(u64 arg0, u64 arg1) {
    return udivmoddi4_udivdi3(arg0, arg1, 0);
}
