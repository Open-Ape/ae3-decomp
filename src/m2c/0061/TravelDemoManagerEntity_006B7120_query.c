#include "common.h"

/* Returns the object's body (self + 8) when the 16-byte type name matches "enemy_manager", else NULL.
 * Retail's pceqw / ppach $zero / nor compare is the EE builtins plus a C ~ on the low 64 bits. */
typedef int v4si __attribute__((mode(V4SI)));
typedef short v8hi __attribute__((mode(V8HI)));

extern v4si D_006CFDB0;
extern v4si D_0071D9E0;

 /* "enemy_manager" */

void *TravelDemoManagerEntity_006B7120_query(u8 *self, v4si name) {
    v4si eq = __builtin_mips5900_pceqw(name, D_0071D9E0);
    v8hi packed = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)eq);
    __int128_t wide = (__int128_t)packed;
    u64 lo = wide;
    if (~lo) {
        return 0;
    }
    return self + 252;
}
