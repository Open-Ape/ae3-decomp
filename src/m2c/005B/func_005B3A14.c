#include "common.h"
#include "m2c_macros.h"

void func_004A04B4(void *, void *);
void func_004A04D8(void *);
void func_005B3744(void *, void *, s32);
void _ZdlPv(void *);
extern char D_006B3DF0[];

void func_005B3A14(void *arg0) {
    u8 workspace[0x40] __attribute__((aligned(16)));
    u8 *member = (u8 *)arg0 + 0x10;

    M2C_FIELD(arg0, void **, 0) = D_006B3DF0;
    func_004A04B4(workspace, (u8 *)arg0 + 0x18);
    func_004A04B4(workspace + 0x10, (u8 *)arg0 + 0x28);
    func_004A04B4(workspace + 0x20, workspace);
    func_004A04B4(workspace + 0x30, workspace + 0x10);
    func_005B3744(workspace + 0x20, workspace + 0x30, 0);
    func_004A04D8(member);
    _ZdlPv(arg0);
}
