#include "demo_stream.h"

DemoStream *func_003F7018(struct AudioWork *work);
u8 func_0024CBFC(DemoStream *stream);
void func_0024CA3C(DemoStream *stream, s32 a, s32 b);
void func_0024C7DC(DemoStream *stream, s32 a);

/* Does what the sound library asks for: a command, an address and a size. */
s32 func_0024CD04(struct AudioWork *work, u32 op, s32 a, s32 b)
{
    /* matching device: share the result in t5 across switch exits. */
    register s32 result asm("t5");
    DemoStream *stream = func_003F7018(work);
    switch (op) {
    case 1:
        if (func_0024CBFC(stream)) {
            result = -2;
            break;
        }
        func_0024CA3C(stream, a, b);
        goto zero;
    case 4:
        stream->state = STREAM_ENDED;
        result = 0;
        break;
    case 8: {
        s32 time;
        if (func_0024CBFC(stream)) {
            result = -2;
            break;
        }
        if (stream->state == STREAM_STARTING) {
            result = -2;
            /* matching device: keep this exit separate so the load of the time is annulled. */
            asm("");
            break;
        }

#ifdef VERSION_SCPS_15096
        time = stream->time;
#else
        time = stream->scaledTime;
#endif
        if (time > 0 && time < stream->blockTime + stream->block->duration) {
            result = -2;
            break;
        }
        func_0024C7DC(stream, a);
        stream->reading = 0;
        goto zero;
    }
    case 16:
        if (func_0024CBFC(stream)) {
            result = -2;
            break;
        }
        stream->state = STREAM_READY;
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
