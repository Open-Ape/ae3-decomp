/* matching device: -fno-strict-aliasing keeps the row copies and pointer stores in order. */
#include "common.h"
#include "m2c_macros.h"

void Entity_construct_base(void *, const void *, s32, const void *, s32);
void *func_00280190(void *, const void *);
void ***func_00281870(void);
s32 func_00281994(void ****);
extern void *TexScrollEntity_vtable[];
extern char D_00717D70[];

void TexScrollEntity_construct(void *self, void *source)
{
    void *name;
    void **vt;
    s128 first, second;

    Entity_construct_base(self, D_00717D70, 0xF0, source + 0x20, 5);
    name = source + 0x40;
    first = M2C_FIELD(source, s128 *, 0x40);
    M2C_FIELD(self, s128 *, 0xC0) = 0;
    /* matching device: finish the quadword clear before copying the first row. */
    __asm__("sq %1,%0" : "=m"(M2C_FIELD(self, s128 *, 0x60))
            : "r"(first), "m"(M2C_FIELD(self, s128 *, 0xC0)));
    second = M2C_FIELD(source, s128 *, 0xA0);
    /* matching device: split the vtable address around the pointer clear. */
    __asm__("lui %0,%%hi(%1)" : "=r"(vt)
            : "i"(TexScrollEntity_vtable), "m"(M2C_FIELD(self, s128 *, 0x60)));
    __asm__("sw $0,%0" : "=m"(M2C_FIELD(self, void **, 0x58)) : "r"(vt), "r"(second));
    __asm__("addiu %0,%0,%%lo(%1)" : "+r"(vt) : "i"(TexScrollEntity_vtable));
    M2C_FIELD(self, void ***, 0) = vt;
    M2C_FIELD(self, s128 *, 0xD0) = second;
    M2C_FIELD(self, s32 *, 0xE0) = 0;
    M2C_FIELD(self, s128 *, 0x70) = M2C_FIELD(source, s128 *, 0x50);
    M2C_FIELD(self, s128 *, 0xA0) = M2C_FIELD(source, s128 *, 0x60);
    M2C_FIELD(self, s128 *, 0xB0) = M2C_FIELD(source, s128 *, 0x70);
    M2C_FIELD(self, s128 *, 0x80) = M2C_FIELD(source, s128 *, 0x80);
    M2C_FIELD(self, s128 *, 0x90) = M2C_FIELD(source, s128 *, 0x90);
    M2C_FIELD(self, void **, 0x58) = func_00280190((void *)func_00281994((void ****)func_00281870()), name);
}
