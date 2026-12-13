#include "common.h"
#include "m2c_macros.h"

void func_003BD2E0(s128 *, const s128 *);
void func_003B9D78(void *, s128 *, f32);

void func_003B9E20(void *source, s128 *out, f32 position)
{
    void *track = *M2C_FIELD(source, void ***, 8);
    if (track == NULL) {
        func_003BD2E0(out, M2C_FIELD(source, s128 **, 0));
    } else {
        func_003B9D78(track, out, position);
    }
}
