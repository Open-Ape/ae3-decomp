/* matching device: -mno-check-zero-division omits the trap and -fforce-addr preserves the address calculation. */
#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"
#include "game/entity/BulletEntity_Cannon.h"

/* Each name has two separately compared quadwords. */
struct Name {
    s128 a, b;
    int nonempty() const
    {
        int empty = 0;
        if (sameNameAsm2(a, 0))
            empty = sameNameAsm2(b, 0) != 0;
        int result;
        /* matching device: invert the zero flag before the branch. */
        __asm__("xori %0,%1,1" : "=r"(result) : "r"(empty));
        return result;
    }
};
typedef float Vec __attribute__((vector_size(16)));
extern "C" Vec randomDirectionInSpace();
extern "C" Name Octaword_fromText(const char *);
extern "C" void effects_playAt(u16 *, Name *, Vec);
extern "C" s32 EffectHandle_isAlive(u16 *);
extern "C" void *EffectHandle_placement(u16 *);

/* Leaves an effect, normally smoke, behind the flying ball every fifth frame, a little beside its path. */
extern "C" void BulletEntity_Cannon_leaveTrail(BulletEntity_Cannon *self)
{
    /* The empty name occupies the first 32 bytes of the frame. */
    Name zero;
    if (self->frames % 5 == 0) {
        Name *key = (Name *)((u8 *)self + 0x2E0);
        zero.a = 0;
        /* matching device: keep the second store after the first compare. */
        *(volatile s128 *)&zero.b = 0;
        if (key->nonempty()) {
            Name copy = Octaword_fromText((const char *)key);
            u16 handle[2];
            Vec pos = *(Vec *)&self->transform.position;
            Vec offset = randomDirectionInSpace();
            offset = __builtin_mips5900_vmulf(15, offset, 1.0f, offset);
            offset = __builtin_mips5900_vadd(15, pos, offset, offset);
            effects_playAt(handle, &copy, offset);
            if (EffectHandle_isAlive(handle))
                M2C_FIELD(EffectHandle_placement(handle), s128 *, 0x40) = M2C_FIELD(self, s128 *, 0xB0);
        }
    }
}
