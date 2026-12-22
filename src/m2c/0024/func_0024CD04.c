#include "common.h"

/* Part of the demo stream, with the member names of func_0024C164.cpp. The first word of a block is its offset. */
typedef struct {
    u8 pad0[8];
    s32 state;
    u8 padC[0xC];
#ifndef VERSION_SCPS_15096
    s32 transfer; /* the older class has no third request number */
#endif
    void *header;
#ifndef VERSION_SCPS_15096
    void *source; /* the older class loads no map and has no buffer on the IOP */
    s32 destination;
#endif
    u8 pad28[0x20];
    s32 *block;
    u8 pad4C[0x14];
    s32 time;
#ifndef VERSION_SCPS_15096
    s32 scaled; /* the older class has only one of the two times */
#endif
    s32 limit;
    s32 offset;
    u8 pad70[0xD];
    u8 reading;
} Object;

/* The later versions have four more states before these. */
#ifdef VERSION_SCPS_15096
enum { STATE_READY = 3, STATE_STARTING = 4, STATE_ENDED = 6 };
#else
enum { STATE_READY = 7, STATE_STARTING = 8, STATE_ENDED = 10 };
#endif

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
        obj->state = STATE_ENDED;
        result = 0;
        break;
    case 8: {
        s32 time;
        if (func_0024CBFC(obj)) {
            result = -2;
            break;
        }
        if (obj->state == STATE_STARTING) {
            result = -2;
            /* matching device: keep this exit separate so the load of the time is annulled. */
            asm("");
            break;
        }

#ifdef VERSION_SCPS_15096
        time = obj->time;
#else
        time = obj->scaled;
#endif
        if (time > 0 && time < obj->offset + *obj->block) {
            result = -2;
            break;
        }
        func_0024C7DC(obj, a);
        obj->reading = 0;
        goto zero;
    }
    case 16:
        if (func_0024CBFC(obj)) {
            result = -2;
            break;
        }
        obj->state = STATE_READY;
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
