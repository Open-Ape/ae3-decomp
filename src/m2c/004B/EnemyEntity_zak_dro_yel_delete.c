#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018A634();
void func_0041A3B0(void *);
void func_004A91BC(void *);
void func_004A91C4(void *, void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK EnemyEntity_vtable;
extern M2C_UNK EnemyEntity_zak_dro_yel_vtable;

void *func_004A7418(void);
extern M2C_UNK EnemyEntity_zak_dro_yel_vtable;

void EnemyEntity_zak_dro_yel_delete(void *a0) {
    *(void **)a0 = &EnemyEntity_zak_dro_yel_vtable;
    func_0018A634();
    func_00190B8C((u8 *)a0 + 0xa0);
    *(void **)a0 = &EnemyEntity_vtable;
    func_004A91C4(func_004A7418(), a0);
    func_004A91BC((u8 *)a0 + 0x58);
    *(void **)a0 = &Entity_vtable;
    func_0041A3B0(a0);
}
