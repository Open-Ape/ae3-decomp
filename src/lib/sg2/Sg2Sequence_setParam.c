/* matching device: use the Sg2 -O2 -G8 settings for the command switch. */
#include "common.h"

/* Layout inferred from the Sg2 slot initializer and the paired volume updates. */
typedef struct {
    s32 state, field4, id, fieldC;
    s32 left, right, param18, param1C;
    u8 pad[0x10];
    f64 bpm, period, step;
    u8 gap[0x30];
    f64 speed;
} Slot;

extern Slot D_0074E440[8];
extern f64 D_0072C568;
/* matching device: preserve operand order in the two constant products. */
f64 dpmul(f64, f64);
s32 sg2_getTickRate(void);
s32 Sg2Mod_setParam(s32, s32, s32, s32);

s32 Sg2Sequence_setParam(s32 index, s32 cmd, s32 value, s32 second)
{
    if (index >= 0) {
        Slot *p = &D_0074E440[index];
        if (!p->state)
            return -1;
        switch (cmd) {
        case 2:
            p->right = p->left = value;
            Sg2Mod_setParam(p->id, 1, value, second);
            break;
        case 4:
            p->param18 = value;
            Sg2Mod_setParam(p->id, 4, value, second);
            break;
        case 8:
            p->param1C = value;
            Sg2Mod_setParam(p->id, 8, value, second);
            break;
        case 0x10: {
            s32 oldL = p->left;
            s32 oldR = p->right;
            s32 left = value, right = value;
            if (oldR < oldL) {
                right *= oldR;
                right /= oldL;
            } else if (oldL < oldR) {
                left *= oldL;
                left /= oldR;
            }
            D_0074E440[index].left = left;
            D_0074E440[index].right = right;
            Sg2Mod_setParam(D_0074E440[index].id, 0x100, value, second);
            break;
        }
        case 0x20:
            Sg2Mod_setParam(p->id, 0x20, 1, 0);
            break;
        case 0x40:
            Sg2Mod_setParam(p->id, 0x20, 0, 0);
            break;
        case 0x80:
            Sg2Mod_setParam(p->id, 0x200, value, 0);
            break;
        case 0x100:
            Sg2Mod_setParam(p->id, 0x400, value, second);
            break;
        case 0x200: {
            p->bpm = value;
            f64 duration = dpmul(60000000.0, 1.0 / p->bpm);
            /* matching device: prepare the dividend in a0 before the divisor. */
            register f64 one asm("a0") = 1.0;
            /* matching device: leave the divisor move in the call delay slot. */
            asm("" : "+r"(duration) : "r"(one));
            f64 factor = dpmul(1000000.0, one / duration) * p->period;
            p->step = factor * (1.0 / (u32)sg2_getTickRate()) * p->speed * D_0072C568;
            break;
        }
        case 0x400:
            Sg2Mod_setParam(p->id, 0x800, value, 0);
            break;
        case 0x800:
            Sg2Mod_setParam(p->id, 0x1000, value, 0);
            break;
        case 0x1000:
            Sg2Mod_setParam(p->id, 0x2000, value, second);
            break;
        case 0x2000:
            Sg2Mod_setParam(p->id, 0x4000, value, second);
            break;
        case 0x4000:
            Sg2Mod_setParam(p->id, 0x8000, value, second);
            break;
        case 0x8000:
            p->left = value;
            p->right = second;
            Sg2Mod_setParam(p->id, 0x10000, value, second);
            break;
        }
    }
    return 0;
}
