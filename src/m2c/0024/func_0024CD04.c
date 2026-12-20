#include "common.h"

/* Partial layout inferred from the state and limit checks. */
typedef struct {
    u8 pad0[8];
    s32 state;
    u8 padC[0x3C];
    s32 *value;
    u8 pad4C[0x18];
    s32 limit;
    u8 pad68[4];
    s32 offset;
    u8 pad70[0xD];
    u8 flag;
} Object;

Object *func_003F7018(void);
s32 func_0024CBFC(Object *obj);
void func_0024CA3C(Object *obj, s32 a, s32 b);
void func_0024C7DC(Object *obj, s32 a);

s32 func_0024CD04(s32 unused, u32 op, s32 a, s32 b)
{
    /* matching device: share the result in t5 across switch exits. */
    register s32 result asm("t5");
    Object *obj = func_003F7018();
    switch (op) {
    case 1:
        if (func_0024CBFC(obj)) {
            result = -2;
            break;
        }
        func_0024CA3C(obj, a, b);
        goto zero;
    case 4:
        obj->state = 10;
        result = 0;
        break;
    case 8: {
        s32 limit;
        if (func_0024CBFC(obj)) {
            result = -2;
            break;
        }
        if (obj->state == 8) {
            result = -2;
            /* matching device: keep this exit separate so the limit load is annulled. */
            asm("");
            break;
        }

        limit = obj->limit;
        if (limit > 0 && limit < obj->offset + *obj->value) {
            result = -2;
            break;
        }
        func_0024C7DC(obj, a);
        obj->flag = 0;
        goto zero;
    }
    case 16:
        if (func_0024CBFC(obj)) {
            result = -2;
            break;
        }
        obj->state = 7;
        goto zero;
    /* Include every opcode in the jump table, even the no-ops. */
    case 2:
    case 3:
    case 5:
    case 6:
    case 7:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    default:
    zero:
        result = 0;
        break;
    }
    return result;
}
