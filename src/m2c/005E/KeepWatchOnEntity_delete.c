#include "common.h"
#include "m2c_macros.h"

void func_0041A3B0(void *);
extern void *Entity_vtable[];
extern void *D_006A8A68[];

void KeepWatchOnEntity_delete(void *arg0) {
    M2C_FIELD(arg0, void **, 0xA0) = D_006A8A68;
    M2C_FIELD(arg0, void **, 0) = Entity_vtable;
    func_0041A3B0(arg0);
}
