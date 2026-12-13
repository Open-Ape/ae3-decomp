#include "common.h"
#include "m2c_macros.h"

void _ZdlPv(void *);
M2C_UNK func_00374C30(void *);
M2C_UNK func_005D79DC(void *);
M2C_UNK func_005D8040(void *, void *);
M2C_UNK func_005D80A4(void *, void *, M2C_UNK);
extern M2C_UNK D_006B4ED8;

void func_00374A6C(void *arg0) {
    u8 workspace[0x40] __attribute__((aligned(16)));

    void *member;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B4ED8;
    func_00374C30(arg0);
    member = M2C_FIELD(arg0, void **, 0x30);
    if (member != 0) {
        func_005D8040(workspace, member + 8);
        func_005D8040(workspace + 0x10, member + 0x18);
        func_005D8040(workspace + 0x20, workspace);
        func_005D8040(workspace + 0x30, workspace + 0x10);
        func_005D80A4(workspace + 0x20, workspace + 0x30, 0);
        func_005D79DC(member);
        _ZdlPv(member);
    }
}

void func_00374B1C(void *arg0) {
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
        func_005D80A4(workspace + 0x20, workspace + 0x30, 0);
        func_005D79DC(member);
        _ZdlPv(member);
    }
    _ZdlPv(arg0);
}
