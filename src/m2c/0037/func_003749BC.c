#include "common.h"
#include "m2c_macros.h"

void func_00374C30(void *);
void func_005D79DC(void *);
void func_005D8040(void *, void *);
void *func_005D8064(void *);
void _ZdlPv(void *);
extern M2C_UNK D_006B4ED8;

void func_003749BC(void *arg0) {
    u8 workspace[0x40] __attribute__((aligned(16)));
    void *member;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B4ED8;
    func_00374C30(arg0);
    member = M2C_FIELD(arg0, void **, 0x30);
    if (member != NULL) {
        func_005D8040(workspace, member + 8);
        func_005D8040(workspace + 0x10, member + 0x18);
        func_005D8040(workspace + 0x20, workspace);
        func_005D8040(workspace + 0x30, workspace + 0x10);
        while (M2C_FIELD(workspace, s32 *, 0x20) != M2C_FIELD(workspace, s32 *, 0x30)) {
            func_005D8064(workspace + 0x20);
        }
        func_005D79DC(member);
        _ZdlPv(member);
    }
}
