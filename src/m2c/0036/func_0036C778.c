#include "common.h"

/* zlib's zalloc, in the original void *<unnamed>::_malloc(void *, unsigned int, unsigned int). The 32 KB window of
 * inflate comes from the memory manager under the name "gzinf buffer"; everything else from malloc. */
void *func_00101584(u32 size);
void *func_0036EDAC(s32 size, const char *name, const char *function);
extern void *D_0069821C;
extern const char D_00715528[]; /* "gzinf buffer" */
extern const char D_007154E8[]; /* the signature above */

void *func_0036C778(void *opaque, u32 items, u32 size)
{
    u32 bytes = items * size;

    if (bytes != 0x8000)
        return func_00101584(bytes);
    D_0069821C = func_0036EDAC(0x8000, D_00715528, D_007154E8);
    return D_0069821C;
}
