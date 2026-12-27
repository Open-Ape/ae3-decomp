/* matching device: disable global common subexpression elimination for the two name tests. */
#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"

void Puppet_setDetailRange(void *, s32, f32, f32);
s128 *monkeyModel_getFarTextureName(s128 *, s32);

/* Shows a monkey with its real size and its detailed model at every distance; used for the giant monkey. */
void monkeyBody_ignoreDistance(void *self)
{
    s128 name[2];
    s32 nameEmpty;
    s32 sourceEmpty;
    void *source;
    /* matching device: set up a0 before testing the source name. */
    register s128 *dst asm("a0") = name;
    void *owner = M2C_FIELD(self, void **, 0);
    /* matching device: load the owner before the source pointer. */
    asm("lw %0,%1" : "=r"(source) : "m"(M2C_FIELD(self, void **, 8)), "r"(owner));
    M2C_FIELD(owner, s8 *, 0xD4) = 1;
    /* matching device: keep the stack address live through both comparisons. */
    asm("" : "+r"(dst));

    sourceEmpty = 0;
    if (emptyNameAsm4(M2C_FIELD(source, s128 *, 0x160))) {
        sourceEmpty = emptyNameAsm4(M2C_FIELD(source, s128 *, 0x170)) != 0;
    }
    if ((u8)sourceEmpty != 0) {
        monkeyModel_getFarTextureName(dst, M2C_FIELD(source, s32 *, 0x3B8));
        nameEmpty = 0;
        if (emptyNameAsm4(name[0])) {
            nameEmpty = emptyNameAsm4(name[1]) != 0;
        }
        if ((nameEmpty ^ 1) == 0)
            return;
    }

    Puppet_setDetailRange(M2C_FIELD(self, void **, 0x14), 0, 0.0f, 1e10f);
    Puppet_setDetailRange(M2C_FIELD(self, void **, 0x14), 1, 1e10f, 1e10f);
}
