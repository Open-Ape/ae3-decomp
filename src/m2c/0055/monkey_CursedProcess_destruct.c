#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK TriggerWatch_destruct();
M2C_UNK SnapWatch_destruct();
extern M2C_UNK monkey_Process_vtable;
extern M2C_UNK monkey_CursedProcess_vtable;

/* Destructor for the process of the cursed monkey: releases the trigger watch and the mark that the monkey is fixed to. */
void monkey_CursedProcess_destruct(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &monkey_CursedProcess_vtable;
    TriggerWatch_destruct((u8 *)arg0 + 0x80);
    SnapWatch_destruct((u8 *)var_s0 + 0x10);
    *var_s0 = &monkey_Process_vtable;
    return;
}
