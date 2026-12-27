#include "common.h"
#include "m2c_macros.h"

void MotionTriggers_construct(void *, void *);
extern M2C_UNK monkey_ShootProcess_vtable;
typedef struct { s32 first, second; } State;
extern State D_00708D40;

void monkey_ShootProcess_construct(void *arg0, s32 arg1, void *arg2, s32 arg3)
{
    void *dst = arg0;
    State init;
    s32 x = D_00708D40.first;
    s32 y = D_00708D40.second;
    /* matching device: distinguish the incoming and saved bases for the two groups of stores. */
    asm("" : "+r"(arg0));
    asm("" : "+r"(dst));
    /* matching device: use two separate word stores for the initial state. */
    asm("sw %1,%0" : "=m"(M2C_FIELD(dst, s32 *, 8)) : "r"(x));
    asm("sw %1,%0" : "=m"(M2C_FIELD(dst, s32 *, 12)) : "r"(y));
    M2C_FIELD(arg0, M2C_UNK **, 0) = &monkey_ShootProcess_vtable;
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    M2C_FIELD(dst, volatile s8 *, 0x1C) = arg3;
    /* matching device: prepare the source address after consuming the flag. */
    asm("" : "+r"(arg2) : "r"(arg3));
    void *src = arg2 + 0x60;

    /* matching device: store the source after the flag. */
    asm("sw %1,%0" : "=m"(M2C_FIELD(dst, void **, 0x18)) : "r"(arg2), "m"(M2C_FIELD(dst, s8 *, 0x1C)));
    /* matching device: form the destination between the source store and stack copy. */
    void *out;
    asm("addiu %0,%1,32" : "=r"(out) : "r"(arg0), "m"(M2C_FIELD(dst, void **, 0x18)));
    asm("" : : "r"(out) : "memory");
    init.first = x;
    init.second = y;

    M2C_FIELD(dst, s32 *, 0x10) = 0;
    M2C_FIELD(dst, s32 *, 0x14) = 0;

    MotionTriggers_construct(out, src);
    M2C_FIELD(dst, s32 *, 0x68) = 0;
    M2C_FIELD(dst, f32 *, 0x64) = -1.0f;
}
