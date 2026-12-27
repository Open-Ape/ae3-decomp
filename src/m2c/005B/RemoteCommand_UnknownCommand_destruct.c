#include "common.h"
#include "m2c_macros.h"

M2C_UNK string_Alloc_hider_destruct(void *);
M2C_UNK _ZNSt6vectorISsSaISsEED1Ev(void *);
M2C_UNK allocator_destruct_Char(void *);
M2C_UNK string_Rep_M_dispose(s32, void *);
M2C_UNK string_destruct(void *);
extern M2C_UNK RemoteCommand_vtable;
extern M2C_UNK (*ShotLauncher_vtable)(M2C_UNK **, M2C_UNK);

/* Destructor of the console command for wrong input; frees its name, words and answer. */
void RemoteCommand_UnknownCommand_destruct(void *arg0) {
    u8 sp[0x10];
    void *var_s0;
    void *var_s1;

    var_s0 = arg0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &RemoteCommand_vtable;
    var_s1 = var_s0 + 4;
    string_destruct(arg0 + 0x18);
    string_destruct(var_s0 + 0x14);
    _ZNSt6vectorISsSaISsEED1Ev(var_s0 + 8);
    string_Rep_M_dispose(M2C_FIELD(var_s0, s32 *, 4) - 0xC, sp);
    allocator_destruct_Char(sp);
    string_Alloc_hider_destruct(var_s1);
}
