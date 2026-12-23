#include "common.h"
#include "m2c_macros.h"

s32 func_00165A70(void **, void *);
typedef struct { s128 lo, hi; } Name;
void Octaword_fromText(Name *, const char *);
extern char D_006CDC40[];
extern s8 D_0072C808;
extern Name D_00771DB0;

/* The index and the two copied words are inferred from the loop and field offsets. */
s32 func_00165F80(void **self, void *params) {
    s32 count;
    s32 i;
    s32 index;
    s32 result;
    void **previous;
    void **next;
    void **item;
    void *source;
    void *dest;

    i = 0;
    count = M2C_FIELD(*self, s32 (**)(void **), 0xC)(self);
    while (i < count) {
        item = M2C_FIELD(*self, void **(**)(void **, s32), 0x1C)(self, i++);
        u8 ok = M2C_FIELD(*item, s32 (**)(void **, void *), 0x18)(item, params);
        if (!ok) {
            result = 0;
            goto done;
        }
    }
    index = M2C_FIELD(params, s32 *, 0x2C);

    if ((index > 0) && (index < count)) {
        previous = M2C_FIELD(*self, void **(**)(void **, s32), 0x1C)(self, index - 1);
        if (D_0072C808 == 0) {
            Octaword_fromText(&D_00771DB0, D_006CDC40);
            D_0072C808 = 1;
        }
        source = M2C_FIELD(M2C_FIELD(*previous, void *(**)(void **, Name *), 8)(previous, &D_00771DB0), void **, 0x138);
        do {
            next = M2C_FIELD(*self, void **(**)(void **, s32), 0x1C)(self, index++);
            if (D_0072C808 == 0) {
                Octaword_fromText(&D_00771DB0, D_006CDC40);
                D_0072C808 = 1;
            }
            /* matching device: keep the second lookup after the guard check. */
            while (0) {}
            dest = M2C_FIELD(M2C_FIELD(*next, void *(**)(void **, Name *), 8)(next, &D_00771DB0), void **, 0x138);
            M2C_FIELD(dest, s32 *, 0) = M2C_FIELD(source, s32 *, 0);
            M2C_FIELD(dest, s32 *, 4) = M2C_FIELD(source, s32 *, 4);
        } while (index < count);
    }
    result = func_00165A70(self, params);
done:
    return result;
}
