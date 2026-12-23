#include "common.h"
#include "m2c_macros.h"

void Octaword_fromText(void *, void *);
M2C_UNK MessagePipe_send(s32, void *);
M2C_UNK func_0037DD8C(s32, void *, s128);
extern M2C_UNK D_00719488;
extern M2C_UNK D_00719490;
extern M2C_UNK D_00719498;

void func_0037C62C(s32 arg0, s128 arg1, s128 arg2) {
    u8 sp[32];
    Octaword_fromText(sp, &D_00719488);
    MessagePipe_send(arg0, sp);
    Octaword_fromText(sp, &D_00719490);
    func_0037DD8C(arg0, sp, arg1);
    Octaword_fromText(sp, &D_00719498);
    func_0037DD8C(arg0, sp, arg2);
}
