#include "common.h"
#include "m2c_macros.h"

void func_0020BC3C(s32, s32, f32);
/* The tail call also passes the subobject in a0 and zero in a1. */
void func_0020BD78(void *, s32, f32);
void **func_0032161C(void);
int func_003216BC(void);
s32 MessagePipe_takeText(s32, const char *);
void func_0060FA60(void *);
extern s128 D_0071C630;
extern const char D_0071C640[];
extern const char D_0071C648[];

void RAfterCamEntity_update(void *arg0) {
    s32 mode;
    void **manager;

    func_0060FA60(arg0);
    mode = M2C_FIELD(arg0, s32 *, 0xF4);
    switch (mode) {
    case 0:
        if (MessagePipe_takeText(M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 (**)(void *, s128), 8)(arg0, D_0071C630), D_0071C648) != 0) {
            M2C_FIELD(arg0, s32 *, 0xF4) = 1;
            func_0020BD78(arg0 + 0x60, 0, M2C_FIELD(arg0, f32 *, 0xC0));
            return;
        }
        break;
    case 1:
        if (MessagePipe_takeText(M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 (**)(void *, s128), 8)(arg0, D_0071C630), D_0071C640) != 0) {
            M2C_FIELD(arg0, s32 *, 0xF4) = 0;
            manager = func_0032161C();
            M2C_FIELD(*manager, void (**)(void **), 0x18)(manager);
            func_0020BC3C(func_003216BC(), 0, M2C_FIELD(arg0, f32 *, 0xC4));
            return;
        }
        break;
    }
}
