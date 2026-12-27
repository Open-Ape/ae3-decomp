#include "common.h"
#include "m2c_macros.h"

M2C_UNK CTask_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK SoundTester_vtable;

/* Destroys the task with the sound tests and gives back its memory. */
void SoundTester_delete(M2C_UNK **arg0) {
    *arg0 = &SoundTester_vtable;
    CTask_destruct_base(arg0);
    operator_delete(arg0);
}
