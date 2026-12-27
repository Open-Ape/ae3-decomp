#include "common.h"
#include "m2c_macros.h"

s32 MGSPlayerBody_isButtonHeld(void *, s32);
extern s32 game_buildKind;

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* Something moves the player: adds the shift of the matrix to his movement of this frame, except at a wall or ledge;
 * only mode 3 keeps his gravity. */
void MGSPlayerForce_push(void *self, void *input, s32 mode)
{
    if (game_buildKind == 2 ||
        !MGSPlayerBody_isButtonHeld(M2C_FIELD(self, void **, 4), 13) ||
        !MGSPlayerBody_isButtonHeld(M2C_FIELD(self, void **, 4), 14)) {
        u8 *body = M2C_FIELD(self, u8 **, 4);
        if ((M2C_FIELD(body, u8 *, 0x6F4) ^ 1) & 1) {
            s32 zero = 0;
            s128 vector, high, offset;
            v4sf position;

            /* matching device: keep zero in a general register for the lane pack. */
            __asm__("" : "+r"(zero));
            vector = M2C_FIELD(input, s128 *, 0x30);
            /* matching device: use the scalar zero as the second pair of packed words. */
            __asm__("ppacw %0,%1,%2" : "=r"(high) : "r"(zero), "r"(vector));
            high = (s128)__builtin_mips5900_prot3w((v4si)high);
            offset = (s128)__builtin_mips5900_pcpyld((v2di)high, (v2di)vector);
            position = M2C_FIELD(body, v4sf *, 0x240);
            M2C_FIELD(body, v4sf *, 0x240) = __builtin_mips5900_vadd(15, position, (v4sf)offset, position);
        }
        if (mode != 3)
#ifdef VERSION_SCPS_15096
            M2C_FIELD(body, _Bool *, 0x752) = 1;
#else
            M2C_FIELD(body, _Bool *, 0x756) = 1;
#endif
    }
}
