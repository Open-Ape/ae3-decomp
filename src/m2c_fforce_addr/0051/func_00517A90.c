#include "common.h"

/* The request fields and the three output slots are inferred from the calls. */
typedef struct {
    s32 name;
    void *buffer;
    s32 count;
} Request;

_Bool func_001DAF20(void *, u32 *, s32, s32, s32, s32, s32, s32);
_Bool func_001DA880(void *, s32, u8, s32);
u8 func_001DB6A4(void *, s32, s32 *);
_Bool func_001DB798(void *, s32);
_Bool func_001DB428(void *, u32 *, s32, s32, s32, _Bool);
_Bool func_001DB164(void *, u32 *, s32);
void func_0036EDE8(void *);
void func_0049A688(void *);
extern s8 D_0072C7A0;
extern char D_00771798;

/* matching device: -fforce-addr lets the final two calls share the result address. */
void func_00517A90(Request *request)
{
    u32 flags;
    s32 handle, result;
    s32 length;

    if (!D_0072C7A0) {
        func_0049A688(&D_00771798);
        D_0072C7A0 = 1;
    }
    length = request->count * 6;
    if (func_001DAF20(&D_00771798, &flags, request->name, 0x602, 0x1FF, length, 0, 0)
        && func_001DA880(&D_00771798, flags, 1, 0)
        && func_001DB6A4(&D_00771798, flags, &handle) && handle >= 0) {
        func_001DB798(&D_00771798, flags);
        if (func_001DB428(&D_00771798, &flags, handle, (s32)request->buffer, length, 0)
            && func_001DA880(&D_00771798, flags, 1, 0)
            && func_001DB6A4(&D_00771798, flags, &result) && result >= 0) {
            func_001DB798(&D_00771798, flags);
            if (func_001DB164(&D_00771798, &flags, handle)
                && func_001DA880(&D_00771798, flags, 1, 0)
                && func_001DB6A4(&D_00771798, flags, &result) && result >= 0) {
                func_001DB798(&D_00771798, flags);
                func_0036EDE8(request->buffer);
            }
        }
    }
}
