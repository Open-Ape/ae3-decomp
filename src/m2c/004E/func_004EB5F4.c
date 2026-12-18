#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_004D998C(void *, s32);
void func_004EB7AC(void *);
void func_004EBA44(void *);
void func_004EBAA0(void *);
void func_004EBAE8(void *);
extern s32 D_006AE4F0;

/* Allocation sizes and virtual slots inferred from the four construction paths. */
void func_004EB5F4(void *self)
{
    s32 **active;
    s32 **current;
    s32 **finished;
    s32 **remaining;
    s32 **created;
    s32 **object;

    if (M2C_FIELD(self, u8 *, 5) != 0) {
        if (M2C_FIELD(self, s32 *, 0x10) == 0) {
            M2C_FIELD(self, s32 *, 0x10) = 1;
            switch (M2C_FIELD(self, s32 *, 8)) {
                default:
                    object = _Znwj(0x240);
                    func_004EBA44(object);
                    break;

                case 1:
                    object = _Znwj(0x220);
                    func_004EBAE8(object);
                    break;

                case 3:
                    object = _Znwj(0x1F0);
                    func_004EB7AC(object);
                    M2C_FIELD(object, s32 *, 0x1D0) = 0;
                    M2C_FIELD(object, s32 **, 0) = &D_006AE4F0;
                    M2C_FIELD(object, u8 *, 0x1D4) = 0;
                    M2C_FIELD(object, s32 *, 0x1DC) = 0;
                    func_004D998C((s8 *)object + 0x1E0, 0);
                    func_004D998C((s8 *)object + 0x1E4, 0);
                    break;

                case 2:
                    object = _Znwj(0x210);
                    func_004EBAA0(object);
                    break;
            }

            M2C_FIELD(self, s32 ***, 0x14) = object;
            /* matching device: keep the post-assignment load. */
            created = M2C_FIELD(self, s32 **volatile *, 0x14);
            M2C_FIELD(*created, void (**)(s32 **), 8)(created);
        } else {
            active = M2C_FIELD(self, s32 ***, 0x14);
            M2C_FIELD(*active, void (**)(s32 **), 0xC)(active);
            current = M2C_FIELD(self, s32 ***, 0x14);
            if (M2C_FIELD(*current, u8 (**)(s32 **), 0x18)(current) != 0) {
                finished = M2C_FIELD(self, s32 ***, 0x14);
                M2C_FIELD(self, _Bool *, 5) = 0U;
                M2C_FIELD(self, s32 *, 0x10) = 0;
                M2C_FIELD(*finished, void (**)(s32 **), 0x14)(finished);
                remaining = M2C_FIELD(self, s32 ***, 0x14);
                if (remaining == 0) {
                    M2C_FIELD(self, s32 ***, 0x14) = 0;
                } else {
                    M2C_FIELD(*remaining, void (**)(s32 **), 4)(remaining);
                    M2C_FIELD(self, s32 ***, 0x14) = 0;
                }
            }
        }
    }
}
