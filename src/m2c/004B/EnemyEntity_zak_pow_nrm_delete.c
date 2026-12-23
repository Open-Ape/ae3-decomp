#include "common.h"

extern s32 EnemyEntity_zak_pow_nrm_vtable;
extern s32 EnemyEntity_vtable;
extern s32 Entity_vtable;
void func_0018A634(void *);
void func_0019DD64(void *);
void *func_004A7418(void);
void func_004A91C4(void *, void *);
void func_004A91BC(void *);
void func_0041A3B0(void *);

void EnemyEntity_zak_pow_nrm_delete(void **p) {
    p[0] = &EnemyEntity_zak_pow_nrm_vtable;
    func_0018A634(p);
    func_0019DD64((u8 *)p + 0xB0);
    p[0] = &EnemyEntity_vtable;
    func_004A91C4(func_004A7418(), p);
    func_004A91BC((u8 *)p + 0x58);
    p[0] = &Entity_vtable;
    func_0041A3B0(p);
}
