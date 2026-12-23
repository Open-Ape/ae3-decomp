#include "common.h"
#include "m2c_macros.h"

void func_0016F7D0(void *);
M2C_UNK func_0018A634();
void func_0041A3B0(void *);
void func_004A91BC(void *);
void func_004A91C4(void *, void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK EnemyEntity_base_vtable;
extern M2C_UNK EnemyEntity_vtable;

void *func_004A7418(void);
void EnemyEntity_base_delete(void *a0) {
    *(void **)a0 = &EnemyEntity_base_vtable;
    func_0018A634();
    func_0016F7D0((u8 *)a0 + 0x80);
    *(void **)a0 = &EnemyEntity_vtable;
    func_004A91C4(func_004A7418(), a0);
    func_004A91BC((u8 *)a0 + 0x58);
    *(void **)a0 = &Entity_vtable;
    func_0041A3B0(a0);
}
