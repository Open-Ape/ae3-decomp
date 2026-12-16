#include "common.h"
#include "m2c_macros.h"

int func_0017C39C(void *, int);
int func_0018B5E8(void *, int);

typedef s32 (*Query)(void **);

s32 func_004A1F10(void *self)
{
    s32 state;
    void *owner = M2C_FIELD(self, void **, 8);
    void *other;

    /* matching device: reload the receiver separately from its vtable lookup. */
    if (M2C_FIELD(M2C_FIELD(owner, void **, 8), s32 *, 0x48) != 0 &&
        (state = M2C_FIELD(*M2C_FIELD(owner, void ** const volatile *, 0x4E4), Query *, 8)(
            M2C_FIELD(owner, void ***, 0x4E4))) == 2 &&
        (other = M2C_FIELD(self, void **, 8),
         M2C_FIELD(*M2C_FIELD(other, void ** const volatile *, 0x544), Query *, 8)(
            M2C_FIELD(other, void ***, 0x544)) == state)) {
        func_0018B5E8(M2C_FIELD(self, u8 **, 8) + 0x4D4, 1);
        func_0017C39C(M2C_FIELD(self, void **, 4), 5);
        return 1;
    }
    return 0;
}
