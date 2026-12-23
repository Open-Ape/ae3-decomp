#include "common.h"
#include "m2c_macros.h"

void func_002A8930(void *, s32);
void *func_002A8F60(void *, void *);
void Octaword_fromText(void *, void *);

void func_002A9030(void *arg0, void *arg1, u8 arg2) {
    u8 workspace[0x20] __attribute__((aligned(16)));
    void *temp_v0;

    Octaword_fromText(workspace, arg1);
    temp_v0 = func_002A8F60(arg0, workspace);
    if (temp_v0 != NULL) {
        func_002A8930(temp_v0, arg2);
    }
}
