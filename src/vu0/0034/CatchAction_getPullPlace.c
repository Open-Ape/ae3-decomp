#include "common.h"
#include "m2c_macros.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

s32 PlayerBody_isInAir(void *);
v4si CatchAction_getStandPlace(void *, v4si);

/* Gives the place to which the player is drawn, so that the gadget comes down on the present monkey. */
v4si CatchAction_getPullPlace(void *self)
{
    void *owner = M2C_FIELD(self, void **, 0x20);
    void *list = M2C_FIELD(owner, void **, 0x40C);
    void *entry = M2C_FIELD(list, void ***, 4)[M2C_FIELD(list, s32 *, 0x1C)];
    v4sf delta = (v4sf)CatchAction_getStandPlace(self, M2C_FIELD(entry, v4si *, 0x10));
    v4sf offset = M2C_FIELD(self, v4sf *, 0xD0);
    v4si pos = (v4si)__builtin_mips5900_vadd(15, delta, offset, delta);

    if (PlayerBody_isInAir(owner) == 0) {
        v4si v = __builtin_mips5900_prot3w(M2C_FIELD(owner, v4si *, 0x300));
        s32 lane;
        v4si low;
        v2di high;

        /* matching device: extract the Y component and insert it in the low doubleword. */
        __asm__("sll %0,%1,0" : "=r"(lane) : "r"(v));
        __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(lane), "r"(pos));
        high = __builtin_mips5900_pcpyud((v2di)pos, (v2di)pos);
        pos = (v4si)__builtin_mips5900_pcpyld(high, (v2di)low);
    }
    return pos;
}
